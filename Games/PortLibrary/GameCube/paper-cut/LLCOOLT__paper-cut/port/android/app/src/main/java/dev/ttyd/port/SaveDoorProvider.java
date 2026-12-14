package dev.ttyd.port;

import android.content.ComponentName;
import android.content.ContentProvider;
import android.content.ContentValues;
import android.content.Context;
import android.content.pm.PackageManager;
import android.content.pm.ProviderInfo;
import android.database.Cursor;
import android.net.Uri;
import android.os.Bundle;
import android.os.ParcelFileDescriptor;
import android.util.Log;

import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.IOException;
import java.nio.file.Files;
import java.util.ArrayList;
import java.util.List;

/**
 * Cloud saves in RecompLauncher on Android: its "save door" (its docs/DEVELOPERS.md, "Save door: cloud saves for
 * Android builds that keep saves private"), written here for Paper Cut. The saves stay where they always were, in the
 * app's internal files folder (the user folder: USA, JAP and EUR, the memory cards; Save files, the save library), so
 * nothing moves and nothing is lost: an update in place, the move from the old one-version apps, a restore (AppData)
 * and the folder sync all see the same files as before. Only RecompLauncher may open the door: its package name, as
 * Android vouches for the caller, and the SHA-256 of the certificate its releases are signed with; anyone else gets
 * a SecurityException. Only the folders the manifest names (meta-data "recomplauncher.saves", in order: the same as
 * recomplauncher.json's saves, without settings.txt) are reachable, never a path out of them.
 *
 * What the launcher asks (call):
 * - "info": "version" (1) and "places" (how many folders).
 * - "list": every file in them as "<folder number>/<path>", with "sizes" and "times" (ms); links and the launcher's
 *   own unfinished files (*.rl-part) left out; more than MOST_FILES files, or deeper than DEEPEST: "error" instead.
 * - "move" (arg the .rl-part file it wrote, extras "to"): put in place by a rename, the part synced to storage
 *   first, so the game never finds half a save (as the game's own writes, .tmp and a rename). "ok".
 * - "delete" (arg a file): a save the launcher's copy hasn't, removed, and the folders it leaves empty. "ok".
 * and openFile: "r" any file; any other mode only a *.rl-part file, made with its folders.
 *
 * Nothing is written while the game runs in this process (its library loaded: TtydActivity) or while a change to the
 * player's data holds AppData's lock (a move, a restore): the launcher copies saves while the game is closed, and a
 * game in the background would write its own over a restored one. Reading is always allowed.
 */
public final class SaveDoorProvider extends ContentProvider {
    static final int VERSION = 1;

    private static final String TAG = "ttyd";
    private static final String LAUNCHER = "com.recomplauncher.app";
    // SHA-256 of RecompLauncher's release signing certificate (its docs/android/RecompSaveDoor.java says so)
    private static final String LAUNCHER_CERT_SHA256 = "d8da33070e8d7a714ec7fc5af25bec00656410276c8b9b9d7d13e7996cace3c5";
    private static final String PLACES = "recomplauncher.saves";
    private static final String PART = ".rl-part";
    private static final int MOST_FILES = 4000;
    private static final int DEEPEST = 24;

    // the game's library loaded in this process (TtydActivity.loadLibraries): its saves may be in its memory now
    private static volatile boolean sGameLoaded;

    /** TtydActivity: the game is starting in this process; the door writes nothing from here on (reads go on). */
    static void gameLoaded() {
        sGameLoaded = true;
    }

    @Override
    public boolean onCreate() {
        return true;
    }

    // --- who may ask ---

    private boolean launcherAsks() {
        final String caller;
        try {
            caller = getCallingPackage();
        } catch (SecurityException e) {
            return false;
        }
        if (!LAUNCHER.equals(caller)) {
            return false;
        }
        try {
            // (minSdk 28: hasSigningCertificate is always there; a rotated or several-signer certificate is
            // Android's own question to answer)
            return getContext().getPackageManager().hasSigningCertificate(LAUNCHER, hex(LAUNCHER_CERT_SHA256),
                    PackageManager.CERT_INPUT_SHA256);
        } catch (RuntimeException e) {
            return false;
        }
    }

    private void onlyLauncher() {
        if (!launcherAsks()) {
            throw new SecurityException("Only RecompLauncher may use Paper Cut's save door.");
        }
    }

    /** Whether writes may happen now (see the class's note); with the lock held when it says yes. */
    private AppData.Lock writeLock() {
        if (sGameLoaded) {
            Log.i(TAG, "save door: the game is running, nothing written");
            return null;
        }
        AppData.Lock lock = AppData.lock(getContext(), false);
        if (lock == null) {
            Log.i(TAG, "save door: a change to the data is under way, nothing written");
        }
        return lock;
    }

    // --- the folders ---

    /** The manifest's folders, in order ("{files}/USA;{files}/JAP;..."); one that can't be made out is left out. */
    private List<File> places() {
        final Context c = getContext();
        final List<File> out = new ArrayList<>();
        String spec = null;
        try {
            ProviderInfo info = c.getPackageManager().getProviderInfo(new ComponentName(c, SaveDoorProvider.class),
                    PackageManager.GET_META_DATA);
            spec = info.metaData != null ? info.metaData.getString(PLACES) : null;
        } catch (PackageManager.NameNotFoundException e) {
            // (nothing named)
        }
        if (spec == null) {
            return out;
        }
        for (String one : spec.split("[;\\n]")) {
            File f = place(c, one.trim());
            if (f != null) {
                out.add(f);
            }
        }
        return out;
    }

    private static File place(Context c, String spec) {
        File root;
        String rest;
        if (spec.startsWith("{files}")) {
            root = c.getFilesDir();
            rest = spec.substring("{files}".length());
        } else if (spec.startsWith("{data}")) {
            root = new File(c.getApplicationInfo().dataDir);
            rest = spec.substring("{data}".length());
        } else if (spec.startsWith("{external}")) {
            root = c.getExternalFilesDir(null);
            rest = spec.substring("{external}".length());
        } else {
            return null;
        }
        if (root == null) {
            return null;
        }
        for (String part : rest.split("/")) {
            if (part.isEmpty()) {
                continue;
            }
            if (!plain(part)) {
                return null;
            }
            root = new File(root, part);
        }
        return root;
    }

    private static boolean plain(String name) {
        return !name.isEmpty() && !name.equals(".") && !name.equals("..") && name.indexOf('/') < 0
                && name.indexOf('\\') < 0 && name.indexOf('\0') < 0;
    }

    /** "<folder number>/<path>" (as segments) to its file, or null for anything but a plain path inside the folder. */
    private File resolve(List<String> parts) {
        if (parts == null || parts.size() < 2) {
            return null;
        }
        final List<File> places = places();
        final int index;
        try {
            index = Integer.parseInt(parts.get(0));
        } catch (NumberFormatException e) {
            return null;
        }
        if (index < 0 || index >= places.size()) {
            return null;
        }
        final File root = places.get(index);
        File f = root;
        for (int k = 1; k < parts.size(); k++) {
            if (!plain(parts.get(k))) {
                return null;
            }
            f = new File(f, parts.get(k));
        }
        try {
            // (a link inside the folder could point anywhere: only what is really inside it counts)
            final String top = root.getCanonicalPath() + File.separator;
            return f.getCanonicalPath().startsWith(top) ? f : null;
        } catch (IOException e) {
            return null;
        }
    }

    private File resolve(String path) {
        if (path == null) {
            return null;
        }
        final List<String> parts = new ArrayList<>();
        for (String p : path.split("/", -1)) {
            parts.add(p);
        }
        return resolve(parts);
    }

    // --- what the launcher asks ---

    @Override
    public Bundle call(String method, String arg, Bundle extras) {
        onlyLauncher();
        final Bundle out = new Bundle();
        switch (method) {
            case "info":
                out.putInt("version", VERSION);
                out.putInt("places", places().size());
                return out;
            case "list":
                return list();
            case "move":
                return move(arg, extras != null ? extras.getString("to") : null);
            case "delete":
                return delete(arg);
            default:
                return null;
        }
    }

    private Bundle list() {
        final List<String> paths = new ArrayList<>();
        final List<Long> sizes = new ArrayList<>();
        final List<Long> times = new ArrayList<>();
        final List<File> places = places();
        final Bundle out = new Bundle();
        for (int i = 0; i < places.size(); i++) {
            if (!walk(places.get(i), String.valueOf(i), paths, sizes, times, 0)) {
                out.putString("error", "Too many files in " + places.get(i).getName());
                return out;
            }
        }
        final long[] s = new long[sizes.size()];
        final long[] t = new long[times.size()];
        for (int k = 0; k < s.length; k++) {
            s[k] = sizes.get(k);
            t[k] = times.get(k);
        }
        out.putStringArray("files", paths.toArray(new String[0]));
        out.putLongArray("sizes", s);
        out.putLongArray("times", t);
        return out;
    }

    private static boolean walk(File dir, String prefix, List<String> paths, List<Long> sizes, List<Long> times,
                                int depth) {
        final File[] kids = dir.listFiles();
        if (kids == null) {
            return true; // (a folder not made yet: no saves there)
        }
        if (depth > DEEPEST) {
            return false;
        }
        for (File f : kids) {
            final String name = f.getName();
            if (name.endsWith(PART) || Files.isSymbolicLink(f.toPath())) {
                continue;
            }
            final String path = prefix + "/" + name;
            if (f.isDirectory()) {
                if (!walk(f, path, paths, sizes, times, depth + 1)) {
                    return false;
                }
            } else if (f.isFile()) {
                if (paths.size() >= MOST_FILES) {
                    return false; // (refused whole rather than cut short: a backup never quietly misses files)
                }
                paths.add(path);
                sizes.add(f.length());
                times.add(f.lastModified());
            }
        }
        return true;
    }

    private Bundle move(String from, String to) {
        final Bundle out = new Bundle();
        out.putBoolean("ok", false);
        final File a = resolve(from);
        final File b = resolve(to);
        if (a == null || b == null || !from.endsWith(PART) || !a.isFile() || b.isDirectory()) {
            return out;
        }
        try (AppData.Lock lock = writeLock()) {
            if (lock == null) {
                return out;
            }
            // the part on storage before it takes the save's name: a power cut after the rename never leaves a
            // save that's only half there
            try (FileOutputStream sync = new FileOutputStream(a, true)) {
                sync.getFD().sync();
            } catch (IOException e) {
                Log.w(TAG, "save door: " + a.getName() + " not synced: " + e);
                return out;
            }
            final File dir = b.getParentFile();
            if (dir != null && !dir.isDirectory() && !dir.mkdirs()) {
                return out;
            }
            final boolean ok = a.renameTo(b); // (one file replaced at once, as rename(2) does)
            out.putBoolean("ok", ok);
            if (ok) {
                Log.i(TAG, "save door: " + to + " restored");
            }
        }
        return out;
    }

    private Bundle delete(String path) {
        final Bundle out = new Bundle();
        out.putBoolean("ok", false);
        final File f = resolve(path);
        if (f == null || !f.isFile()) {
            return out;
        }
        try (AppData.Lock lock = writeLock()) {
            if (lock == null) {
                return out;
            }
            final boolean ok = f.delete();
            out.putBoolean("ok", ok);
            if (ok) {
                // the folders it leaves empty, up to (not including) the save folder itself
                File dir = f.getParentFile();
                for (int k = path.split("/").length - 2; k > 0 && dir != null; k--) {
                    final String[] left = dir.list();
                    if (left == null || left.length > 0 || !dir.delete()) {
                        break;
                    }
                    dir = dir.getParentFile();
                }
            }
        }
        return out;
    }

    @Override
    public ParcelFileDescriptor openFile(Uri uri, String mode) throws FileNotFoundException {
        onlyLauncher();
        final File f = resolve(uri.getPathSegments());
        if (f == null) {
            throw new FileNotFoundException("Not a save file.");
        }
        if ("r".equals(mode)) {
            return ParcelFileDescriptor.open(f, ParcelFileDescriptor.MODE_READ_ONLY);
        }
        // writes only ever to a part file, put in place by move
        if (!f.getName().endsWith(PART)) {
            throw new FileNotFoundException("Write to a part file first.");
        }
        if (sGameLoaded) {
            throw new FileNotFoundException("Paper Cut is running: close it first.");
        }
        final File dir = f.getParentFile();
        if (dir != null && !dir.isDirectory() && !dir.mkdirs()) {
            throw new FileNotFoundException("Couldn't make " + dir.getName());
        }
        return ParcelFileDescriptor.open(f, ParcelFileDescriptor.MODE_WRITE_ONLY | ParcelFileDescriptor.MODE_CREATE
                | ParcelFileDescriptor.MODE_TRUNCATE);
    }

    // --- the rest of a ContentProvider: unused ---

    @Override
    public Cursor query(Uri uri, String[] projection, String selection, String[] selectionArgs, String sortOrder) {
        onlyLauncher();
        return null;
    }

    @Override
    public String getType(Uri uri) {
        return null;
    }

    @Override
    public Uri insert(Uri uri, ContentValues values) {
        onlyLauncher();
        return null;
    }

    @Override
    public int delete(Uri uri, String selection, String[] selectionArgs) {
        onlyLauncher();
        return 0;
    }

    @Override
    public int update(Uri uri, ContentValues values, String selection, String[] selectionArgs) {
        onlyLauncher();
        return 0;
    }

    private static byte[] hex(String s) {
        final byte[] out = new byte[s.length() / 2];
        for (int i = 0; i < out.length; i++) {
            out[i] = (byte) Integer.parseInt(s.substring(i * 2, i * 2 + 2), 16);
        }
        return out;
    }
}
