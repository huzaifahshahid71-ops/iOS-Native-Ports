package dev.ttyd.port;

import android.content.ContentProvider;
import android.content.ContentValues;
import android.database.Cursor;
import android.net.Uri;
import android.os.Bundle;

import java.io.File;

/**
 * For the bridges (port/android/bridge): whether a move from Paper Cut (JP) or (EU) finished here, checked
 * (MoveImportActivity's marker), so a bridge suggests uninstalling the old app only after that. Only apps signed
 * with this app's key may ask (the manifest's signature permission). call("status", "jp"): "imported" (boolean),
 * "time" (ms) and "files" (int).
 */
public class MoveStatusProvider extends ContentProvider {
    @Override
    public boolean onCreate() { return true; }

    @Override
    public Bundle call(String method, String arg, Bundle extras) {
        Bundle out = new Bundle();
        if (!"status".equals(method) || !("jp".equals(arg) || "eu".equals(arg)) || getContext() == null) {
            return out;
        }
        // (call() has no permission check of its own: the manifest's applies to queries and files only)
        if (getContext().checkCallingOrSelfPermission("dev.ttyd.port.permission.MOVE_DATA")
                != android.content.pm.PackageManager.PERMISSION_GRANTED) {
            return out;
        }
        File marker = MoveImportActivity.marker(getContext(), arg);
        String[] parts = GameLibrary.readSmall(marker).split(" ");
        boolean imported = marker.isFile() && parts.length >= 2;
        out.putBoolean("imported", imported);
        if (imported) {
            try {
                out.putLong("time", Long.parseLong(parts[0]));
                out.putInt("files", Integer.parseInt(parts[1]));
            } catch (NumberFormatException e) {
                // (the marker's own words only)
            }
        }
        return out;
    }

    @Override
    public Cursor query(Uri uri, String[] projection, String selection, String[] selectionArgs, String sortOrder) {
        return null;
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
