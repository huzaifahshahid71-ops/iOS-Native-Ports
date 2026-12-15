package dev.ttyd.port.bridge;

import android.content.ContentProvider;
import android.content.ContentValues;
import android.database.Cursor;
import android.database.MatrixCursor;
import android.net.Uri;
import android.os.ParcelFileDescriptor;
import android.util.Log;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.InputStream;
import java.security.MessageDigest;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import java.util.Locale;

/**
 * This old app's files, read-only, for the universal app (its MoveImportActivity), which only apps signed with
 * this app's key may read (the manifest's signature permission):
 *
 * - content://<app id>.move/manifest: every file of the user folder ("files": the internal files folder, where
 *   the game keeps saves, settings and the library) and the external files folder ("external"), one row each:
 *   root, path, size, mtime, sha256. The caches the game makes again (art_cache, pack_cache) are left out.
 * - content://<app id>.move/file/<root>/<path>: one of them, opened for reading.
 *
 * Nothing is ever written, changed or removed here.
 */
public class BridgeProvider extends ContentProvider {
    static final String TAG = "ttyd-bridge";

    @Override
    public boolean onCreate() { return true; }

    File root(String name) {
        if (getContext() == null) {
            return null;
        }
        return "external".equals(name) ? getContext().getExternalFilesDir(null)
                : "files".equals(name) ? getContext().getFilesDir() : null;
    }

    static boolean skip(String rel) {
        String first = rel.contains("/") ? rel.substring(0, rel.indexOf('/')) : rel;
        return first.equals("art_cache") || first.equals("pack_cache");
    }

    static void list(File dir, String prefix, List<String> out) {
        File[] files = dir.listFiles();
        if (files == null) {
            return;
        }
        Arrays.sort(files);
        for (File f : files) {
            String rel = prefix.isEmpty() ? f.getName() : prefix + "/" + f.getName();
            if (skip(rel)) {
                continue;
            }
            if (f.isDirectory()) {
                list(f, rel, out);
            } else if (f.isFile()) {
                out.add(rel);
            }
        }
    }

    static String sha256(File f) throws IOException {
        MessageDigest md;
        try {
            md = MessageDigest.getInstance("SHA-256");
        } catch (Exception e) {
            throw new IOException(e);
        }
        byte[] buffer = new byte[1 << 17];
        try (InputStream in = new FileInputStream(f)) {
            int n;
            while ((n = in.read(buffer)) > 0) {
                md.update(buffer, 0, n);
            }
        }
        StringBuilder hex = new StringBuilder();
        for (byte b : md.digest()) {
            hex.append(String.format(Locale.ROOT, "%02x", b));
        }
        return hex.toString();
    }

    @Override
    public Cursor query(Uri uri, String[] projection, String selection, String[] selectionArgs, String sortOrder) {
        if (!"manifest".equals(uri.getLastPathSegment())) {
            return null;
        }
        MatrixCursor c = new MatrixCursor(new String[] {"root", "path", "size", "mtime", "sha256"});
        for (String name : new String[] {"files", "external"}) {
            File base = root(name);
            if (base == null) {
                continue;
            }
            List<String> files = new ArrayList<>();
            list(base, "", files);
            for (String rel : files) {
                File f = new File(base, rel);
                try {
                    c.addRow(new Object[] {name, rel, f.length(), f.lastModified(), sha256(f)});
                } catch (IOException e) {
                    Log.w(TAG, "manifest: " + rel + " can't be read: " + e);
                    return null; // (all or nothing: the move doesn't go on with a file missing)
                }
            }
        }
        Log.i(TAG, "manifest: " + c.getCount() + " files");
        return c;
    }

    @Override
    public ParcelFileDescriptor openFile(Uri uri, String mode) throws FileNotFoundException {
        if (!"r".equals(mode)) {
            throw new FileNotFoundException("read only");
        }
        List<String> seg = uri.getPathSegments();
        if (seg.size() < 3 || !"file".equals(seg.get(0))) {
            throw new FileNotFoundException(uri.toString());
        }
        File base = root(seg.get(1));
        if (base == null) {
            throw new FileNotFoundException(uri.toString());
        }
        String rel = String.join("/", seg.subList(2, seg.size()));
        try {
            File f = new File(base, rel).getCanonicalFile();
            if (!f.getPath().startsWith(base.getCanonicalPath() + File.separator) || !f.isFile()) {
                throw new FileNotFoundException(rel);
            }
            return ParcelFileDescriptor.open(f, ParcelFileDescriptor.MODE_READ_ONLY);
        } catch (IOException e) {
            throw new FileNotFoundException(rel);
        }
    }

    @Override
    public String getType(Uri uri) { return null; }

    @Override
    public Uri insert(Uri uri, ContentValues values) { return null; }

    @Override
    public int delete(Uri uri, String selection, String[] selectionArgs) { return 0; }

    @Override
    public int update(Uri uri, ContentValues values, String selection, String[] selectionArgs) { return 0; }
}
