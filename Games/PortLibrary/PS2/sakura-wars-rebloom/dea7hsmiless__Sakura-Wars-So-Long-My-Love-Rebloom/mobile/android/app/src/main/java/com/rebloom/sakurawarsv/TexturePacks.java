package com.rebloom.sakurawarsv;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.List;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;

/**
 * Texture-pack install for the Android launcher.
 *
 * <p>A pack is a folder holding textures_index.tsv plus the PNGs it names. This class owns the
 * whole install: find the manifest wherever a pack author put it, copy or unzip the pack into the
 * launcher's textures folder under a free name, and report how many entries actually resolve.
 *
 * <p>Deliberately free of android.* types so it can be exercised on a desktop JVM, which is how it
 * is tested.
 */
final class TexturePacks {
    static final String MANIFEST = "textures_index.tsv";

    static final String NO_MANIFEST =
            "That .zip has no textures_index.tsv, so the game would ignore it.\n\n"
          + "A texture pack is the manifest plus the PNGs it names. A folder of loose PNGs is not "
          + "a pack, and no pack ships with Rebloom.";

    private TexturePacks() { }

    /**
     * The folder holding textures_index.tsv: the pack root, assets_unpacked/, mods/, or one level
     * down. Returns null when there is no manifest anywhere. The runtime is pointed at this folder,
     * not at the pack's parent.
     */
    static File manifestRoot(File dir) {
        if (dir == null || !dir.isDirectory()) return null;
        File[] known = { dir, new File(dir, "assets_unpacked"), new File(dir, "mods") };
        for (File candidate : known)
            if (new File(candidate, MANIFEST).isFile()) return candidate;
        File[] children = dir.listFiles();
        if (children != null) {
            java.util.Arrays.sort(children);
            for (File child : children)
                if (child.isDirectory() && new File(child, MANIFEST).isFile()) return child;
        }
        return null;
    }

    /**
     * A folder of PCSX2 .dds replacements, or null.
     *
     * Checks the folder itself, the usual PCSX2 layout, one level down and sub/replacements - the
     * shape an archive unpacks to (name/SLUS-xxxxx/replacements/*.dds). Mirrors the Windows and
     * Linux launchers so the same pack works on every platform.
     */
    static File pcsx2Root(File dir) {
        if (dir == null || !dir.isDirectory()) return null;
        File[] known = { dir, new File(dir, "replacements"), new File(dir, "textures/replacements"),
                         new File(dir, "textures") };
        for (File candidate : known)
            if (countDds(candidate) > 0) return candidate;
        File[] children = dir.listFiles();
        if (children != null) {
            java.util.Arrays.sort(children);
            for (File child : children) {
                if (!child.isDirectory()) continue;
                if (countDds(child) > 0) return child;
                File nested = new File(child, "replacements");
                if (countDds(nested) > 0) return nested;
            }
        }
        return null;
    }

    /** How many .dds files sit directly in a folder. */
    static int countDds(File dir) {
        if (dir == null || !dir.isDirectory()) return 0;
        File[] files = dir.listFiles();
        if (files == null) return 0;
        int n = 0;
        for (File f : files)
            if (f.isFile() && f.getName().toLowerCase(java.util.Locale.ROOT).endsWith(".dds")) n++;
        return n;
    }

    /** Manifest lines whose PNG is really there. -1 when there is no manifest at all. */
    static int textureCount(File root) {
        if (root == null) return -1;
        int count = 0;
        try {
            for (String raw : readLines(new File(root, MANIFEST))) {
                String line = raw.trim();
                if (line.isEmpty() || line.startsWith("#")) continue;
                String[] fields = line.split("\t", -1);
                if (fields.length < 6) continue;
                if (new File(root, fields[5].trim()).isFile()) count++;
            }
        } catch (IOException ignored) {
            return 0;
        }
        return count;
    }

    static List<String> readLines(File file) throws IOException {
        List<String> lines = new ArrayList<>();
        FileInputStream in = new FileInputStream(file);
        try {
            byte[] buffer = new byte[8192];
            StringBuilder text = new StringBuilder();
            int n;
            while ((n = in.read(buffer)) > 0) text.append(new String(buffer, 0, n, StandardCharsets.UTF_8));
            for (String line : text.toString().split("\n")) lines.add(line.replace("\r", ""));
        } finally {
            try { in.close(); } catch (IOException ignored) { }
        }
        return lines;
    }

    /** A folder name a pack can be stored under: no separators, no trailing dot, not too long. */
    static String safeName(String name) {
        StringBuilder clean = new StringBuilder();
        String blocked = "\\/:*?\"<>|";
        String text = name == null ? "" : name.trim();
        for (char c : text.toCharArray()) clean.append(blocked.indexOf(c) >= 0 ? ' ' : c);
        String out = clean.toString().trim();
        while (out.endsWith(".")) out = out.substring(0, out.length() - 1).trim();
        if (out.length() > 60) out = out.substring(0, 60).trim();
        return out.isEmpty() ? "texture pack" : out;
    }

    /** The pack's display name from a file name, losing the extension. */
    static String packName(String fileName) {
        String base = fileName == null ? "" : fileName;
        if (base.toLowerCase().endsWith(".zip")) base = base.substring(0, base.length() - 4);
        return safeName(base);
    }

    /** Never writes outside {@code inside}. */
    static boolean inside(File inside, File candidate) {
        try {
            String root = inside.getCanonicalPath() + File.separator;
            return candidate.getCanonicalPath().startsWith(root);
        } catch (IOException e) {
            return false;
        }
    }

    /**
     * Installs a .zip stream into {@code packs}. Returns the installed folder.
     *
     * @throws IOException  when the archive or the disk fails
     * @throws PackException when the archive is readable but is not a pack
     */
    static File installZip(InputStream zip, String fileName, File packs) throws IOException {
        packs.mkdirs();
        File staging = new File(packs, ".incoming-" + Long.toHexString(System.nanoTime()));
        deleteTree(staging);
        if (!staging.mkdirs()) throw new IOException("could not make " + staging);

        boolean keep = false;
        try {
            unzipInto(zip, staging);
            File manifest = manifestRoot(staging);
            if (manifest == null) {
                // Not a manifest pack: accept a PCSX2 .dds pack and flatten it so the .dds files sit
                // at the pack root, where the runtime and the chooser both look for them.
                File ddsRoot = pcsx2Root(staging);
                if (ddsRoot == null) throw new PackException(NO_MANIFEST);
                File flat = new File(packs, ".flat-" + Long.toHexString(System.nanoTime()));
                deleteTree(flat);
                flat.mkdirs();
                File[] items = ddsRoot.listFiles();
                if (items != null)
                    for (File item : items)
                        if (item.isFile()) java.nio.file.Files.copy(item.toPath(),
                                new File(flat, item.getName()).toPath(),
                                java.nio.file.StandardCopyOption.REPLACE_EXISTING);
                deleteTree(staging);
                staging = flat;
            } else if (!manifest.equals(staging)) {
                // The manifest was nested; the runtime wants it at the pack root.
                File flat = new File(packs, ".flat-" + Long.toHexString(System.nanoTime()));
                deleteTree(flat);
                copyTree(manifest, flat);
                deleteTree(staging);
                staging = flat;
            }
            File target = freeName(packs, packName(fileName));
            if (!move(staging, target)) {
                copyTree(staging, target);
                deleteTree(staging);
            }
            if (manifestRoot(target) == null) {
                deleteTree(target);
                throw new PackException(NO_MANIFEST);
            }
            keep = true;
            return target;
        } finally {
            if (!keep) deleteTree(staging);
        }
    }

    /** Installs an already-unpacked folder into {@code packs}. */
    static File installFolder(File folder, File packs) throws IOException {
        if (folder == null || !folder.isDirectory()) throw new IOException("not a folder: " + folder);
        if (manifestRoot(folder) == null && pcsx2Root(folder) == null) throw new PackException(NO_MANIFEST);
        packs.mkdirs();
        File target = freeName(packs, safeName(folder.getName()));
        copyTree(folder, target);
        return target;
    }

    /** Extracts a .zip into {@code target}, skipping anything that would leave it. */
    static void unzipInto(InputStream zip, File target) throws IOException {
        ZipInputStream stream = new ZipInputStream(zip);
        try {
            byte[] buffer = new byte[1 << 16];
            ZipEntry entry;
            while ((entry = stream.getNextEntry()) != null) {
                if (entry.isDirectory()) continue;
                String name = entry.getName();
                if (name == null || name.isEmpty()) continue;
                File file = new File(target, name);
                // A zip entry named ../x or /x must not escape the pack.
                if (!inside(target, file)) continue;
                File parent = file.getParentFile();
                if (parent != null) parent.mkdirs();
                FileOutputStream out = new FileOutputStream(file);
                try {
                    int n;
                    while ((n = stream.read(buffer)) > 0) out.write(buffer, 0, n);
                } finally {
                    try { out.close(); } catch (IOException ignored) { }
                }
            }
        } finally {
            try { stream.close(); } catch (IOException ignored) { }
        }
    }

    static File freeName(File dir, String base) {
        File target = new File(dir, base);
        int n = 2;
        while (target.exists()) target = new File(dir, base + " (" + (n++) + ")");
        return target;
    }

    static boolean move(File from, File to) {
        if (from.renameTo(to)) return true;
        try {
            copyTree(from, to);
            deleteTree(from);
            return true;
        } catch (IOException e) {
            deleteTree(to);
            return false;
        }
    }

    static void copyTree(File from, File to) throws IOException {
        if (from.isDirectory()) {
            if (!to.mkdirs() && !to.isDirectory()) throw new IOException("could not make " + to);
            File[] children = from.listFiles();
            if (children != null) for (File child : children) copyTree(child, new File(to, child.getName()));
            return;
        }
        File parent = to.getParentFile();
        if (parent != null) parent.mkdirs();
        FileInputStream in = new FileInputStream(from);
        FileOutputStream out = new FileOutputStream(to);
        try {
            byte[] buffer = new byte[1 << 16];
            int n;
            while ((n = in.read(buffer)) > 0) out.write(buffer, 0, n);
        } finally {
            try { in.close(); } catch (IOException ignored) { }
            try { out.close(); } catch (IOException ignored) { }
        }
    }

    static void deleteTree(File file) {
        if (file == null || !file.exists()) return;
        File[] children = file.listFiles();
        if (children != null) for (File child : children) deleteTree(child);
        //noinspection ResultOfMethodCallIgnored
        file.delete();
    }

    /** A readable archive that is not a pack. The message is shown to the player as is. */
    static final class PackException extends IOException {
        PackException(String message) { super(message); }
    }
}
