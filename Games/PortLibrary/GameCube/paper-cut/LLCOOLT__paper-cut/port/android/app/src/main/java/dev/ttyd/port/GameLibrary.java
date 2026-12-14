package dev.ttyd.port;

import android.content.Context;
import android.content.pm.PackageInfo;
import android.os.Build;
import android.util.Log;

import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.util.ArrayList;
import java.util.List;

/**
 * The universal app's game libraries (port/android/universal/build.gradle): every game version's libmain.so, as
 * the APK's compressed assets native/<abi>/libmain_<jp|us|eu>.lib (".lib": the build stores ".so" assets
 * uncompressed) (a 99 MB library is about a third of that in the
 * download). The one this start plays is unpacked into the app's no-backup folder the first time it is needed
 * after an install or update (once; the other versions' copies are removed, so only one is ever kept) and loaded
 * from there: one game library per process, since every one holds SDL and the whole game.
 *
 * Which version: region.txt in the no-backup folder, written by the launcher's Play of another version's disc
 * (startVersion: the app then starts again on that library, port/settings/launcher_ui.cpp) and by a move from the
 * old one-version apps; without it the US release's, whose launcher sends any other disc to its own library.
 *
 * A single-version build (the jp, us and eu flavors of port/android/app) has no such assets: it loads its own
 * libmain.so from the APK as before.
 */
final class GameLibrary {
    private static final String TAG = "ttyd";
    static final String[] VERSIONS = {"jp", "us", "eu"};

    private GameLibrary() {}

    /** The ABI folder of the APK's assets that has the game libraries for this device, or null (a one-version APK). */
    static String assetAbi(Context context) {
        for (String abi : Build.SUPPORTED_ABIS) {
            try {
                String[] names = context.getAssets().list("native/" + abi);
                if (names != null && names.length > 0) {
                    return abi;
                }
            } catch (Exception e) {
                // (none for this ABI)
            }
        }
        return null;
    }

    static boolean isUniversal(Context context) { return assetAbi(context) != null; }

    /** The app carries version's library (the universal app: each one it was built with). */
    static boolean has(Context context, String version) {
        String abi = assetAbi(context);
        if (abi == null || version == null) {
            return false;
        }
        try (InputStream in = context.getAssets().open("native/" + abi + "/libmain_" + version + ".lib")) {
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    static File regionFile(Context context) { return new File(context.getNoBackupFilesDir(), "region.txt"); }

    static String readSmall(File f) {
        try {
            return new String(Files.readAllBytes(f.toPath()), StandardCharsets.UTF_8).trim();
        } catch (Exception e) {
            return "";
        }
    }

    static boolean writeSmall(File f, String text) {
        File part = new File(f.getPath() + ".part");
        try (FileOutputStream out = new FileOutputStream(part)) {
            out.write(text.getBytes(StandardCharsets.UTF_8));
            out.getFD().sync();
        } catch (Exception e) {
            part.delete();
            return false;
        }
        return part.renameTo(f);
    }

    /** The version this start plays: region.txt's when the app has it, else the US release's (else the first). */
    static String chosen(Context context) {
        String want = readSmall(regionFile(context));
        if (has(context, want)) {
            return want;
        }
        if (has(context, "us")) {
            return "us";
        }
        for (String v : VERSIONS) {
            if (has(context, v)) {
                return v;
            }
        }
        return null;
    }

    static void choose(Context context, String version) {
        if (!writeSmall(regionFile(context), version)) {
            Log.w(TAG, "game library: region.txt not written");
        }
    }

    /**
     * Version's library unpacked (if this install's copy isn't there yet) and its path; null when it can't be
     * (no room: the reason in the log, and SDL's error dialog says the library couldn't load).
     */
    static String unpack(Context context, String version) {
        String abi = assetAbi(context);
        if (abi == null) {
            return null;
        }
        File dir = new File(context.getNoBackupFilesDir(), "game");
        if (!dir.isDirectory() && !dir.mkdirs()) {
            return null;
        }
        String name = "libmain_" + version + ".so";
        File lib = new File(dir, name);
        File stamp = new File(dir, name + ".stamp");
        String want;
        try {
            PackageInfo info = context.getPackageManager().getPackageInfo(context.getPackageName(), 0);
            want = info.lastUpdateTime + " " + info.getLongVersionCode() + " " + abi;
        } catch (Exception e) {
            want = "?";
        }
        if (lib.isFile() && want.equals(readSmall(stamp))) {
            Log.i(TAG, "game library: " + name + " (" + lib.length() + " bytes, unpacked before)");
            removeOthers(dir, name);
            return lib.getPath();
        }
        long started = System.nanoTime();
        File part = new File(dir, name + ".part");
        stamp.delete();
        lib.setWritable(true);
        try (InputStream in = context.getAssets().open("native/" + abi + "/libmain_" + version + ".lib");
             FileOutputStream out = new FileOutputStream(part)) {
            byte[] buffer = new byte[1 << 18];
            int n;
            while ((n = in.read(buffer)) > 0) {
                out.write(buffer, 0, n);
            }
            out.getFD().sync();
        } catch (Exception e) {
            Log.e(TAG, "game library: " + name + " couldn't be unpacked: " + e);
            part.delete();
            return null;
        }
        if (!part.renameTo(lib)) {
            part.delete();
            return null;
        }
        lib.setReadOnly(); // (code loaded at run time is kept read-only, as Android 14 asks of it)
        writeSmall(stamp, want);
        removeOthers(dir, name);
        Log.i(TAG, "game library: " + name + " unpacked (" + lib.length() + " bytes, "
                + (System.nanoTime() - started) / 1000000 + " ms)");
        return lib.getPath();
    }

    private static void removeOthers(File dir, String keep) {
        File[] files = dir.listFiles();
        if (files == null) {
            return;
        }
        for (File f : files) {
            String n = f.getName();
            if (!n.startsWith(keep) && n.startsWith("libmain_")) {
                f.setWritable(true);
                if (!f.delete()) {
                    Log.w(TAG, "game library: " + n + " not removed");
                }
            }
        }
    }

    // --- the next start's disc and environment (startVersion), taken once ---

    static File nextStartFile(Context context) { return new File(context.getNoBackupFilesDir(), "next_start.txt"); }

    /** What startVersion left for this start: [0] the arguments, [1] NAME=value lines. Read once (removed). */
    static List<List<String>> takeNextStart(Context context) {
        List<String> args = new ArrayList<>(), env = new ArrayList<>();
        File f = nextStartFile(context);
        // (one left by a start that never came, a minute or more ago, is dropped: never a stale disc or save warp)
        if (f.isFile() && System.currentTimeMillis() - f.lastModified() < 60000) {
            for (String line : readSmall(f).split("\n")) {
                if (line.startsWith("A")) {
                    args.add(line.substring(1));
                } else if (line.startsWith("E") && line.indexOf('=') > 1) {
                    env.add(line.substring(1));
                }
            }
        }
        f.delete();
        List<List<String>> both = new ArrayList<>();
        both.add(args);
        both.add(env);
        return both;
    }

    static boolean writeNextStart(Context context, List<String> args, List<String> env) {
        StringBuilder text = new StringBuilder();
        for (String a : args) {
            text.append('A').append(a).append('\n');
        }
        for (String e : env) {
            text.append('E').append(e).append('\n');
        }
        return writeSmall(nextStartFile(context), text.toString());
    }
}
