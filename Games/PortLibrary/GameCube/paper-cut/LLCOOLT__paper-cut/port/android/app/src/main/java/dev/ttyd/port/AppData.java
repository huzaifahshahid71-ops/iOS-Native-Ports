package dev.ttyd.port;

import android.content.Context;
import android.system.Os;
import android.util.Log;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.RandomAccessFile;
import java.nio.channels.FileChannel;
import java.nio.channels.FileLock;
import java.nio.charset.CharacterCodingException;
import java.nio.charset.CodingErrorAction;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.text.SimpleDateFormat;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Date;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Locale;
import java.util.Map;
import java.util.zip.ZipEntry;
import java.util.zip.ZipFile;
import java.util.zip.ZipInputStream;
import java.util.zip.ZipOutputStream;

/**
 * The player's data kept safe through the move to the universal app (one APK for every game version, 0.7.0):
 *
 * - Backups: a whole-folder zip of the user folder (the internal files folder: saves, settings, the library, the
 *   rest) and the external files folder, but no disc image (the player's own file, 1.4 GB, and never changed by
 *   any of this) and nothing the game makes again (art_cache, pack_cache, remake_music). Made before the first start of the
 *   universal app (an update in place from a one-version US app: the game's own migrations then run on the data
 *   as before), before each move from an old one-version app, and before each restore. Kept in the no-backup
 *   folder (data_backups/), every one checked by reading it back before anything relies on it.
 * - Changes are all-or-nothing: the new files are first unpacked into a staging folder beside each data folder
 *   and checked (a move's against the old app's own SHA-256 list, a backup's against its zip CRCs); then a journal
 *   of the renames is written and synced, and the renames are made. Killed before the journal is complete:
 *   nothing was changed (the staging is dropped at the next start). Killed after: the next start finishes the
 *   renames (each staged file is checked already). A rename replaces one file at once, never half of one.
 * - A restore (Settings > Saves, from the launcher: TtydActivity.restoreDataBackup) runs at the next start, before
 *   the game library loads, with a backup of the folders as they are first, so a restore can be undone too.
 *
 * Every step runs under move/lock (across processes: the game's and the move screen's).
 */
final class AppData {
    static final String TAG = "ttyd";
    static final String STAGING_NAME = ".papercut-move-staging"; // (in the external folder; skipped by backups)
    private static final long BIG_FILE = 256L << 20; // a file this big goes into no backup (listed instead)

    private AppData() {}

    // --- places ---

    static File userDir(Context c) { return c.getFilesDir(); }

    static File externalDir(Context c) { return c.getExternalFilesDir(null); }

    static File moveDir(Context c) {
        File d = new File(c.getNoBackupFilesDir(), "move");
        d.mkdirs();
        return d;
    }

    static File backupDir(Context c) {
        File d = new File(c.getNoBackupFilesDir(), "data_backups");
        d.mkdirs();
        return d;
    }

    /** The staging folder for root ("files" or "external"): on the same file system as root's folder. */
    static File stagingFor(Context c, String root) {
        if ("external".equals(root)) {
            File ext = externalDir(c);
            return ext == null ? null : new File(ext, STAGING_NAME);
        }
        return new File(moveDir(c), "staging_files");
    }

    static File rootDir(Context c, String root) { return "external".equals(root) ? externalDir(c) : userDir(c); }

    // --- the lock ---

    static final class Lock implements AutoCloseable {
        private final RandomAccessFile file;
        private final FileLock lock;

        private Lock(RandomAccessFile file, FileLock lock) {
            this.file = file;
            this.lock = lock;
        }

        @Override
        public void close() {
            try {
                lock.release();
            } catch (IOException e) {
                // (closing releases it too)
            }
            try {
                file.close();
            } catch (IOException e) {
                // nothing more to do
            }
        }
    }

    /** move/lock held (null if another process holds it: wait is false, or it wasn't free within the wait). */
    static Lock lock(Context c, boolean wait) {
        try {
            RandomAccessFile f = new RandomAccessFile(new File(moveDir(c), "lock"), "rw");
            FileChannel ch = f.getChannel();
            FileLock l = wait ? ch.lock() : ch.tryLock();
            if (l == null) {
                f.close();
                return null;
            }
            return new Lock(f, l);
        } catch (Exception e) {
            Log.w(TAG, "data: no lock: " + e);
            return null;
        }
    }

    // --- small helpers ---

    static String stamp() { return new SimpleDateFormat("yyyyMMdd-HHmmss", Locale.ROOT).format(new Date()); }

    static boolean isDiscImage(String name) {
        String n = name.toLowerCase(Locale.ROOT);
        for (String ext : new String[] {".iso", ".gcm", ".rvz", ".ciso", ".gcz", ".wbfs", ".wia", ".tgc", ".nkit", ".z64", ".n64", ".v64"}) {
            if (n.endsWith(ext)) {
                return true;
            }
        }
        return false;
    }

    /** Left out of backups: disc images, the caches the game makes again, the move's own staging. */
    static boolean skipInBackup(String rel, File f) {
        String first = rel.contains("/") ? rel.substring(0, rel.indexOf('/')) : rel;
        // (what the game makes again from the player's own copies: the art recipes' images, texture pack caches,
        // the remake's music taken from the player's remake)
        return first.equals("art_cache") || first.equals("pack_cache") || first.equals("remake_music") || (first.equals("remake") && rel.length() > 7) || first.equals("spm_disc")
                || first.equals("cache") || first.equals(STAGING_NAME)
                || first.startsWith("dawn_cache.db") || first.startsWith("pipeline_cache.db") // (the GPU's caches)
                || isDiscImage(rel) || (f.isFile() && f.length() > BIG_FILE);
    }

    /** Not brought over by a move (each app's own; asking about them would only be noise): the GPU's caches, the
     * run records (crash and memory notes), the window layout. */
    static boolean notMoved(String rel) {
        return rel.startsWith("dawn_cache.db") || rel.startsWith("pipeline_cache.db") || rel.startsWith("flight_record")
                || rel.startsWith("memory_record") || rel.equals("imgui.ini") || rel.startsWith("art_cache/")
                || rel.startsWith("pack_cache/") || rel.startsWith(STAGING_NAME);
    }

    static void listFiles(File dir, String prefix, List<String> out) {
        File[] files = dir.listFiles();
        if (files == null) {
            return;
        }
        Arrays.sort(files);
        for (File f : files) {
            String rel = prefix.isEmpty() ? f.getName() : prefix + "/" + f.getName();
            if (f.isDirectory()) {
                listFiles(f, rel, out);
            } else if (f.isFile()) {
                out.add(rel);
            }
        }
    }

    static String sha256(File f) throws IOException {
        try (InputStream in = new FileInputStream(f)) {
            return sha256(in, null);
        }
    }

    /** The SHA-256 of in's bytes (copied to out on the way when out isn't null). */
    static String sha256(InputStream in, java.io.OutputStream out) throws IOException {
        MessageDigest md;
        try {
            md = MessageDigest.getInstance("SHA-256");
        } catch (Exception e) {
            throw new IOException(e);
        }
        byte[] buffer = new byte[1 << 17];
        int n;
        while ((n = in.read(buffer)) > 0) {
            md.update(buffer, 0, n);
            if (out != null) {
                out.write(buffer, 0, n);
            }
        }
        StringBuilder hex = new StringBuilder();
        for (byte b : md.digest()) {
            hex.append(String.format(Locale.ROOT, "%02x", b));
        }
        return hex.toString();
    }

    static void deleteTree(File f) {
        if (f == null || !f.exists()) {
            return;
        }
        File[] kids = f.isDirectory() ? f.listFiles() : null;
        if (kids != null) {
            for (File k : kids) {
                deleteTree(k);
            }
        }
        if (!f.delete()) {
            Log.w(TAG, "data: not removed: " + f);
        }
    }

    static long usable(File dir) { return dir == null ? 0 : dir.getUsableSpace(); }

    // --- backups ---

    static final class BackupResult {
        final File zip;
        final String error;
        final List<String> leftOut;

        BackupResult(File zip, String error, List<String> leftOut) {
            this.zip = zip;
            this.error = error;
            this.leftOut = leftOut;
        }
    }

    /** True when either data folder holds anything a backup would keep. */
    static boolean hasData(Context c) {
        for (String root : new String[] {"files", "external"}) {
            File dir = rootDir(c, root);
            List<String> files = new ArrayList<>();
            if (dir != null) {
                listFiles(dir, "", files);
            }
            for (String rel : files) {
                if (!skipInBackup(rel, new File(dir, rel))) {
                    return true;
                }
            }
        }
        return false;
    }

    /**
     * A whole-folder backup (reason: a short word for its name: "before-0.7.0", "before-move-from-jp"...), written
     * to a .part file, read back in full (each entry's CRC) and only then named .zip. Caller holds the lock.
     */
    static BackupResult backup(Context c, String reason) {
        File dir = backupDir(c);
        File zip = freeName(dir, "papercut-backup-" + stamp() + "-" + reason);
        File part = new File(zip.getPath() + ".part");
        List<String> leftOut = new ArrayList<>();
        long need = 0;
        Map<String, File> entries = new LinkedHashMap<>();
        for (String root : new String[] {"files", "external"}) {
            File base = rootDir(c, root);
            if (base == null) {
                continue;
            }
            List<String> files = new ArrayList<>();
            listFiles(base, "", files);
            for (String rel : files) {
                File f = new File(base, rel);
                if (skipInBackup(rel, f)) {
                    if (isDiscImage(rel) || f.length() > BIG_FILE) {
                        leftOut.add(root + "/" + rel);
                    }
                    continue;
                }
                entries.put(root + "/" + rel, f);
                need += f.length();
            }
        }
        if (usable(dir) < need + (64L << 20)) {
            return new BackupResult(null, "not enough free space for a backup (" + (need >> 20) + " MB needed)",
                    leftOut);
        }
        try (ZipOutputStream out = new ZipOutputStream(new FileOutputStream(part))) {
            StringBuilder notes = new StringBuilder("Paper Cut backup (" + reason + "), " + new Date() + "\n");
            notes.append("files/: the user folder (saves, settings, library); external/: the external files folder.\n");
            for (String l : leftOut) {
                notes.append("not in this backup (a disc image or a very large file, never changed by the move): ")
                        .append(l).append('\n');
            }
            out.putNextEntry(new ZipEntry("papercut-backup.txt"));
            out.write(notes.toString().getBytes(StandardCharsets.UTF_8));
            out.closeEntry();
            byte[] buffer = new byte[1 << 17];
            long written = 0;
            for (Map.Entry<String, File> e : entries.entrySet()) {
                ZipEntry ze = new ZipEntry(e.getKey());
                ze.setTime(e.getValue().lastModified());
                out.putNextEntry(ze);
                try (InputStream in = new FileInputStream(e.getValue())) {
                    int n;
                    while ((n = in.read(buffer)) > 0) {
                        out.write(buffer, 0, n);
                        written += n;
                        sProgress = need > 0 ? (int) (written * 90 / need) : 0; // (the read-back: the last tenth)
                    }
                }
                out.closeEntry();
            }
            out.finish();
            out.flush();
        } catch (Exception e) {
            part.delete();
            return new BackupResult(null, "the backup couldn't be written (" + e.getMessage() + ")", leftOut);
        }
        sProgress = 90;
        String bad = checkZip(part, entries.size() + 1);
        sProgress = 100;
        if (bad != null) {
            part.delete();
            return new BackupResult(null, "the backup didn't read back whole (" + bad + ")", leftOut);
        }
        if (!part.renameTo(zip)) {
            part.delete();
            return new BackupResult(null, "the backup couldn't be named", leftOut);
        }
        Log.i(TAG, "data: backup " + zip.getName() + " (" + entries.size() + " files, " + zip.length() + " bytes)");
        return new BackupResult(zip, null, leftOut);
    }

    /** A backup's file not taken yet: two in the same second (a restore undone at once) mustn't meet. */
    static File freeName(File dir, String base) {
        File f = new File(dir, base + ".zip");
        for (int n = 2; f.exists() || new File(f.getPath() + ".part").exists(); n++) {
            f = new File(dir, base + "-" + n + ".zip");
        }
        return f;
    }

    /** null when zip reads back whole (count entries, every CRC right), else what's wrong. */
    static String checkZip(File zip, int count) {
        int seen = 0;
        byte[] buffer = new byte[1 << 17];
        try (ZipInputStream in = new ZipInputStream(new FileInputStream(zip))) {
            ZipEntry e;
            while ((e = in.getNextEntry()) != null) {
                while (in.read(buffer) > 0) {
                    // (reading to the end checks the CRC)
                }
                seen++;
            }
        } catch (Exception e) {
            return e.toString();
        }
        return count < 0 || seen == count ? null : seen + " entries of " + count;
    }

    /** The backups, newest first: "name\tlabel" lines. */
    static String list(Context c) {
        File[] files = backupDir(c).listFiles((d, n) -> n.startsWith("papercut-backup-") && n.endsWith(".zip"));
        if (files == null) {
            return "";
        }
        Arrays.sort(files, (a, b) -> b.getName().compareTo(a.getName()));
        StringBuilder out = new StringBuilder();
        for (File f : files) {
            out.append(f.getName()).append('\t').append(label(f.getName())).append(" (")
                    .append(Math.max(1, f.length() >> 20)).append(" MB)").append('\n');
        }
        return out.toString();
    }

    static String label(String name) {
        // papercut-backup-YYYYMMDD-HHMMSS-<reason>.zip
        String rest = name.substring("papercut-backup-".length(), name.length() - 4);
        if (rest.length() < 16) {
            return rest;
        }
        String when = rest.substring(0, 4) + "-" + rest.substring(4, 6) + "-" + rest.substring(6, 8) + " "
                + rest.substring(9, 11) + ":" + rest.substring(11, 13);
        String reason = rest.length() > 16 ? rest.substring(16) : "";
        if (reason.matches(".*-\\d+$") && !reason.equals("before-0.7.0")) {
            reason = reason.substring(0, reason.lastIndexOf('-')); // (a second backup in the same second)
        }
        String why = reason.equals("before-0.7.0") ? "before the update to one app for every release"
                : reason.startsWith("before-move-from-") ? "before the move from Paper Cut ("
                        + reason.substring(17).toUpperCase(Locale.ROOT) + ")"
                : reason.equals("before-restore") ? "before a restore"
                : reason.startsWith("moved-from-") ? "what the move from Paper Cut ("
                        + reason.substring(11).toUpperCase(Locale.ROOT) + ") brought and wasn't used"
                : reason;
        return when + ", " + why;
    }

    // --- the journal: all-or-nothing renames ---

    static File journal(Context c) { return new File(moveDir(c), "journal.txt"); }

    /** Writes and syncs the journal of moves (staged file -> its place), then makes them; marker written after. */
    static boolean commit(Context c, List<String[]> moves, String label, File marker, String markerText) {
        StringBuilder text = new StringBuilder("papercut-journal 1\nlabel ").append(label).append('\n');
        for (String[] m : moves) {
            text.append("M ").append(m[0]).append('\t').append(m[1]).append('\n');
        }
        if (marker != null) {
            text.append("K ").append(marker.getPath()).append('\t').append(markerText.replace('\n', ' ')).append('\n');
        }
        text.append("commit\n");
        if (!GameLibrary.writeSmall(journal(c), text.toString())) {
            return false;
        }
        return rollForward(c);
    }

    /**
     * A committed journal's renames finished (any left by a start or a move that was ended part way), then the
     * staging folders dropped; with no committed journal, a staging folder left is a move or restore that never
     * got that far, and goes (the data was never touched). Caller holds the lock. True when nothing is left to do.
     */
    static boolean rollForward(Context c) {
        File j = journal(c);
        boolean ok = true;
        if (j.isFile()) {
            String text = GameLibrary.readSmall(j);
            if (text.endsWith("commit")) {
                int moved = 0;
                for (String line : text.split("\n")) {
                    if (line.startsWith("M ")) {
                        String[] m = line.substring(2).split("\t", 2);
                        File from = new File(m[0]), to = new File(m[1]);
                        if (!from.exists()) {
                            continue; // (moved already, before an end part way)
                        }
                        to.getParentFile().mkdirs();
                        try {
                            Os.rename(from.getPath(), to.getPath());
                            moved++;
                        } catch (Exception e) {
                            Log.e(TAG, "data: " + from + " not put in place: " + e);
                            ok = false;
                        }
                    } else if (line.startsWith("K ")) {
                        String[] m = line.substring(2).split("\t", 2);
                        GameLibrary.writeSmall(new File(m[0]), m.length > 1 ? m[1] : "");
                    }
                }
                Log.i(TAG, "data: journal done (" + moved + " files put in place)");
            } else {
                Log.i(TAG, "data: an unfinished journal dropped: nothing had been changed");
            }
            if (ok) {
                j.delete();
            }
        }
        if (ok) {
            deleteTree(stagingFor(c, "files"));
            deleteTree(stagingFor(c, "external"));
        }
        return ok;
    }

    // --- checks on files brought in ---

    /** null when a file brought in looks like what it should be (a memory card file, settings), else why not. */
    static String checkContent(String rel, File f) {
        String name = f.getName().toLowerCase(Locale.ROOT);
        try {
            if (name.endsWith(".gci")) {
                long len = f.length();
                if (len < 0x40 || (len - 0x40) % 0x2000 != 0) {
                    return rel + " isn't a whole memory card file";
                }
                byte[] head = new byte[4];
                try (InputStream in = new FileInputStream(f)) {
                    if (in.read(head) != 4) {
                        return rel + " can't be read";
                    }
                }
                if (head[0] != 'G' || head[1] != '8' || head[2] != 'M') {
                    return rel + " isn't a Paper Mario save";
                }
            } else if (rel.equals("settings.txt")) {
                String text = StandardCharsets.UTF_8.newDecoder().onMalformedInput(CodingErrorAction.REPORT)
                        .decode(java.nio.ByteBuffer.wrap(java.nio.file.Files.readAllBytes(f.toPath()))).toString();
                for (String line : text.split("\n")) {
                    String l = line.trim();
                    if (!l.isEmpty() && !l.startsWith("#") && l.indexOf('=') <= 0) {
                        return "settings.txt has a line that isn't a setting";
                    }
                }
            }
        } catch (CharacterCodingException e) {
            return rel + " isn't text";
        } catch (IOException e) {
            return rel + " can't be read";
        }
        return null;
    }

    // --- restore (at a start, before the game library loads) ---

    static File restoreRequest(Context c) { return new File(moveDir(c), "restore.txt"); }

    /** The result of the last restore or start-time step, for the player (a line; "" for none), taken once. */
    static File noticeFile(Context c) { return new File(moveDir(c), "notice.txt"); }

    /**
     * At each start of the game's activity, before the library loads: a journal left finished; a restore asked
     * for done; the first start of this app's whole-folder era backed up. Quick when there is nothing to do.
     */
    /** What atStart is doing, for PrepareActivity's screen: "backup", "restore" or "" and a percentage (its thread's). */
    static volatile String sStep = "";
    static volatile int sProgress;

    /** Whether atStart has anything to do at this start (a journal to finish, a restore asked for, the first start's
     * backup not made yet): PrepareActivity shows its screen only then. */
    static boolean needsWork(Context c) {
        File stageFiles = stagingFor(c, "files"), stageExt = stagingFor(c, "external");
        return journal(c).isFile() || restoreRequest(c).isFile()
                || (stageFiles != null && stageFiles.exists()) || (stageExt != null && stageExt.exists()) // (a move cut off)
                || (!new File(moveDir(c), "backup-before-0.7.0.txt").isFile() && hasData(c));
    }

    /** A first-start backup that couldn't be made, for PrepareActivity to say at once (null: none). */
    static volatile String sStartWarning;

    /** Backups a process ended part way left as .part files (a kill or a power loss while one was written): every
     * backup is written under the lock, so with the lock held any .part left is a dead one, and it only takes space. */
    static void dropPartBackups(Context c) {
        File[] parts = backupDir(c).listFiles((d, n) -> n.endsWith(".zip.part"));
        if (parts != null) {
            for (File p : parts) {
                Log.i(TAG, "data: a backup cut off part way dropped: " + p.getName());
                p.delete();
            }
        }
    }

    static void atStart(Context c) {
        try (Lock l = lock(c, false)) {
            if (l == null) {
                Log.i(TAG, "data: the move screen is busy: nothing done at this start");
                return;
            }
            if (!rollForward(c)) {
                GameLibrary.writeSmall(noticeFile(c), "A change to your data couldn't finish: it is tried again at "
                        + "the next start. Your saves are safe.");
                return; // (nothing more over a journal that isn't done)
            }
            dropPartBackups(c);
            File request = restoreRequest(c);
            if (request.isFile()) {
                String name = GameLibrary.readSmall(request);
                request.delete();
                sStep = "restore";
                String result = restore(c, name);
                GameLibrary.writeSmall(noticeFile(c), result);
            }
            File done = new File(moveDir(c), "backup-before-0.7.0.txt");
            if (!done.isFile()) {
                if (!hasData(c)) {
                    GameLibrary.writeSmall(done, "nothing to back up (a new install), " + new Date());
                } else {
                    sStep = "backup";
                    BackupResult b = backup(c, "before-0.7.0");
                    if (b.zip != null) {
                        GameLibrary.writeSmall(done, b.zip.getName());
                    } else {
                        Log.w(TAG, "data: the first start's backup wasn't made: " + b.error + " (tried again next start)");
                        // (the player is told, here and in Settings > Saves: nothing was changed, and why)
                        sStartWarning = "Paper Cut couldn't back up your saves before the update: " + b.error
                                + ". Nothing was changed. Free some space; it tries again at the next start.";
                        GameLibrary.writeSmall(noticeFile(c), sStartWarning);
                    }
                }
            }
        }
    }

    /** Backup name put back (its files over the folders' own; files it doesn't have stay); a line for the player. */
    static String restore(Context c, String name) {
        File zip = new File(backupDir(c), name);
        if (name.contains("/") || !zip.isFile()) {
            return "The backup to restore isn't there any more. Nothing was changed.";
        }
        String bad = checkZip(zip, -1);
        if (bad != null) {
            return "That backup is damaged (" + bad + "). Nothing was changed.";
        }
        BackupResult before = backup(c, "before-restore");
        if (before.zip == null) {
            return "Nothing was restored: " + before.error + ". Free some space and try again.";
        }
        List<String[]> moves = new ArrayList<>();
        try (ZipFile z = new ZipFile(zip)) {
            long need = 0;
            for (ZipEntry e : java.util.Collections.list(z.entries())) {
                need += Math.max(0, e.getSize());
            }
            if (usable(userDir(c)) < need + (32L << 20)) {
                return "Nothing was restored: not enough free space. Free some space and try again.";
            }
            byte[] buffer = new byte[1 << 17];
            for (ZipEntry e : java.util.Collections.list(z.entries())) {
                String n = e.getName();
                int slash = n.indexOf('/');
                if (e.isDirectory() || slash < 0 || n.contains("..")) {
                    continue;
                }
                String root = n.substring(0, slash), rel = n.substring(slash + 1);
                File base = rootDir(c, root), stage = stagingFor(c, root);
                if (base == null || stage == null || !(root.equals("files") || root.equals("external"))) {
                    continue;
                }
                File staged = new File(stage, rel);
                staged.getParentFile().mkdirs();
                try (InputStream in = z.getInputStream(e); FileOutputStream out = new FileOutputStream(staged)) {
                    int k;
                    while ((k = in.read(buffer)) > 0) {
                        out.write(buffer, 0, k);
                    }
                    out.getFD().sync();
                }
                staged.setLastModified(e.getTime());
                moves.add(new String[] {staged.getPath(), new File(base, rel).getPath()});
            }
        } catch (Exception e) {
            deleteTree(stagingFor(c, "files"));
            deleteTree(stagingFor(c, "external"));
            return "Nothing was restored: the backup couldn't be unpacked (" + e.getMessage() + ").";
        }
        if (!commit(c, moves, "restore " + name, null, null)) {
            return "The restore didn't finish: it is finished at the next start.";
        }
        Log.i(TAG, "data: restored " + name + " (" + moves.size() + " files)");
        return "Restored the backup from " + label(name) + ". What was there before is in a new backup, "
                + before.zip.getName() + ".";
    }
}
