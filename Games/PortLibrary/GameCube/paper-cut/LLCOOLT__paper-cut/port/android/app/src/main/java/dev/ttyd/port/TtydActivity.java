package dev.ttyd.port;

import android.app.PendingIntent;
import android.content.BroadcastReceiver;
import android.content.ClipData;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.content.pm.PackageInstaller;
import android.content.res.Configuration;
import android.net.Uri;
import android.os.Build;
import android.provider.Settings;
import android.speech.tts.TextToSpeech;
import android.util.Log;
import android.view.Display;
import android.view.DisplayCutout;
import android.view.View;
import android.view.Window;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;

import java.io.File;
import java.io.FileInputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.Charset;
import java.util.Locale;

import dev.encounter.aurora.AuroraSurface;

import org.libsdl.app.SDLActivity;
import org.libsdl.app.SDLSurface;

/**
 * The game's activity: SDL's, with Aurora's surface and a disc pick that
 * outlives the process.
 *
 * libmain.so (the repo's CMake project) has SDL linked in statically and
 * Aurora's SDL_main, which runs the game (port/src/aurora/main_aurora.c). The
 * universal app (port/android/universal) carries one per game version and loads
 * the one this start plays (GameLibrary); before it loads, the player's data is
 * looked after (AppData: a change left part way finished, a restore asked for,
 * the backup before the first start of the universal app).
 */
public class TtydActivity extends SDLActivity {
    private static final String TAG = "ttyd";
    private TtydCompanion companion; // the second screen (TtydCompanion.java)

    /*
     * Text to speech (port/settings/features/speech.cpp): the system's voice,
     * made on the UI thread the first time a line comes, in the game's
     * language; the game's text decoded from its own encoding (Shift-JIS on
     * the Japanese release, Windows-1252 on the others). Each new line cuts
     * off the last. Lines that come while the engine is still starting
     * (its first second or two) aren't dropped: the latest one waits and is
     * said once it is ready, as it would have cut off the ones before.
     */
    private static TextToSpeech sSpeech;
    private static boolean sSpeechReady;
    private static String sSpeechWaiting, sSpeechWaitingLanguage; // (UI thread only)
    private static float sSpeechWaitingRate;

    public static void speechSay(byte[] text, boolean japanese, String language, float rate) {
        if (text == null || text.length == 0 || language == null) {
            return;
        }
        final String words = new String(text, Charset.forName(japanese ? "Shift_JIS" : "windows-1252"));
        final Context context = SDLActivity.getContext();
        if (context == null || words.isEmpty() || !(context instanceof TtydActivity)) {
            return;
        }
        ((TtydActivity) context).runOnUiThread(() -> {
            if (!sSpeechReady) {
                // (starting: the latest line waits for it, said once it's ready)
                sSpeechWaiting = words;
                sSpeechWaitingLanguage = language;
                sSpeechWaitingRate = rate;
            }
            if (sSpeech == null) {
                sSpeech = new TextToSpeech(context, status -> {
                    sSpeechReady = status == TextToSpeech.SUCCESS;
                    final String waiting = sSpeechWaiting;
                    sSpeechWaiting = null;
                    if (sSpeech != null && sSpeechReady && waiting != null) {
                        if (sSpeechWaitingLanguage != null) {
                            sSpeech.setLanguage(Locale.forLanguageTag(sSpeechWaitingLanguage));
                        }
                        sSpeech.setSpeechRate(sSpeechWaitingRate);
                        sSpeech.speak(waiting, TextToSpeech.QUEUE_FLUSH, null, "paper-cut");
                    }
                });
                return;
            }
            if (sSpeechReady) {
                sSpeech.setLanguage(Locale.forLanguageTag(language));
                sSpeech.setSpeechRate(rate);
                sSpeech.speak(words, TextToSpeech.QUEUE_FLUSH, null, "paper-cut");
            }
        });
    }

    public static void speechStop() {
        final Context context = SDLActivity.getContext();
        if (context instanceof TtydActivity) {
            ((TtydActivity) context).runOnUiThread(() -> {
                sSpeechWaiting = null; // (a stop while it starts: nothing said after it)
                if (sSpeech != null && sSpeechReady) {
                    sSpeech.stop();
                }
            });
        }
    }

    @Override
    protected String[] getLibraries() {
        // SDL3 is inside libmain.so (AURORA_SDL3_LINKAGE=static).
        return new String[] {"main"};
    }

    // --- the universal app: one game library per process (GameLibrary) ---

    private static String sGameVersion; // "jp", "us", "eu": the library this process loaded (universal app), or null
    private static String sGameLibrary; // its path
    private static String[] sArguments = new String[0]; // the next start's disc (startVersion)

    @Override
    public void loadLibraries() {
        if (!GameLibrary.isUniversal(this)) {
            super.loadLibraries(); // (a one-version build: its libmain.so)
            SaveDoorProvider.gameLoaded(); // (the save door writes nothing from here on)
            return;
        }
        if (sGameLibrary == null) {
            String version = GameLibrary.chosen(this);
            String path = version != null ? GameLibrary.unpack(this, version) : null;
            if (path == null) {
                throw new UnsatisfiedLinkError("the game library couldn't be unpacked (is the device full?)");
            }
            Log.i(TAG, "game library: libmain_" + version + ".so");
            System.load(path);
            sGameVersion = version;
            sGameLibrary = path;
        }
        SaveDoorProvider.gameLoaded();
    }

    @Override
    protected String getMainSharedObject() {
        return sGameLibrary != null ? sGameLibrary : super.getMainSharedObject();
    }

    @Override
    protected String[] getArguments() { return sArguments; }

    /** The disc and environment startVersion left for this start (taken once), set before SDL starts the game. */
    private void takeNextStart() {
        java.util.List<java.util.List<String>> next = GameLibrary.takeNextStart(this);
        sArguments = next.get(0).toArray(new String[0]);
        for (String pair : next.get(1)) {
            int eq = pair.indexOf('=');
            try {
                android.system.Os.setenv(pair.substring(0, eq), pair.substring(eq + 1), true);
            } catch (android.system.ErrnoException e) {
                Log.w(TAG, "next start: " + pair.substring(0, eq) + " not set: " + e);
            }
        }
        if (sArguments.length > 0) {
            Log.i(TAG, "next start: " + sArguments.length + " argument(s), " + next.get(1).size() + " variable(s)");
        }
    }

    /** The universal app carries version's game library ("jp", "us", "eu"): 1, else 0. Any thread. */
    public static int hasVersion(String version) {
        Context context = SDLActivity.getContext();
        return context != null && GameLibrary.has(context, version) ? 1 : 0;
    }

    /**
     * The launcher's Play of another version's disc (port/settings/launcher_ui.cpp startOnPhone): spec is the
     * version, then "A<argument>" and "E<NAME>=<value>" lines. The next start's library and its disc and
     * environment are written, and the relauncher started (its own process, which ends this one and starts the
     * game's activity again) before this returns; the game's thread then ends this process. 1 when asked.
     */
    public static int startVersion(String spec) {
        final Context context = SDLActivity.getContext();
        if (!(context instanceof android.app.Activity) || spec == null) {
            return 0;
        }
        String[] lines = spec.split("\n");
        String version = lines[0];
        if (!GameLibrary.has(context, version)) {
            return 0;
        }
        java.util.List<String> args = new java.util.ArrayList<>(), env = new java.util.ArrayList<>();
        for (int i = 1; i < lines.length; i++) {
            if (lines[i].startsWith("A")) {
                args.add(lines[i].substring(1));
            } else if (lines[i].startsWith("E")) {
                env.add(lines[i].substring(1));
            }
        }
        if (!GameLibrary.writeNextStart(context, args, env)) {
            return 0;
        }
        GameLibrary.choose(context, version);
        Log.i(TAG, "game library: the next start plays " + version + " (" + args.size() + " argument(s))");
        return relaunch((android.app.Activity) context) ? 1 : 0;
    }

    /** The relauncher started (on the UI thread; waited for here, 5 s at most). */
    static boolean relaunch(final android.app.Activity activity) {
        final java.util.concurrent.CountDownLatch started = new java.util.concurrent.CountDownLatch(1);
        final boolean[] ok = {false};
        activity.runOnUiThread(() -> {
            try {
                Intent i = new Intent(activity, RelaunchActivity.class);
                i.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_NO_ANIMATION);
                i.putExtra(RelaunchActivity.EXTRA_PID, android.os.Process.myPid());
                activity.startActivity(i);
                ok[0] = true;
            } catch (Exception e) {
                Log.e(TAG, "relaunch: " + e);
            }
            started.countDown();
        });
        try {
            started.await(5, java.util.concurrent.TimeUnit.SECONDS);
        } catch (InterruptedException e) {
            return false;
        }
        return ok[0];
    }

    // --- the player's data (AppData): whole-folder backups, restore, the move from the old apps ---

    /** The whole-folder backups, "name\tlabel" lines, newest first ("" for none). Any thread. */
    public static String dataBackups() {
        Context context = SDLActivity.getContext();
        return context != null ? AppData.list(context) : "";
    }

    /** What the start's data step did (AppData.noticeFile: a restore's outcome), taken once ("" for none). */
    public static String dataNotice() {
        Context context = SDLActivity.getContext();
        if (context == null) {
            return "";
        }
        File f = AppData.noticeFile(context);
        String text = GameLibrary.readSmall(f);
        f.delete();
        return text;
    }

    /** A backup put back at the next start (the folders as they are then backed up first); the app started again. */
    public static int restoreDataBackup(String name) {
        Context context = SDLActivity.getContext();
        if (!(context instanceof android.app.Activity) || name == null || name.contains("/")
                || !new File(AppData.backupDir(context), name).isFile()) {
            return 0;
        }
        if (!GameLibrary.writeSmall(AppData.restoreRequest(context), name)) {
            return 0;
        }
        Log.i(TAG, "data: restore of " + name + " at the next start");
        return relaunch((android.app.Activity) context) ? 1 : 0;
    }

    /** An old one-version app still installed: "jp" or "eu", its state (0 none, 1 the old app, 2 its bridge). */
    static int oldAppState(Context context, String from) {
        String pkg = MoveImportActivity.packageOf(context, from);
        try {
            context.getPackageManager().getPackageInfo(pkg, 0);
        } catch (Exception e) {
            return 0;
        }
        return context.getPackageManager().resolveContentProvider(pkg + ".move", 0) != null ? 2 : 1;
    }

    /**
     * The launcher's move section (port/settings/features/app_move.cpp): "from\tstate\tdone" lines for each old
     * one-version app installed (state 1: the old app itself, 2: updated to its bridge; done 1 when its move
     * finished here). Any thread.
     */
    public static String moveNotice() {
        Context context = SDLActivity.getContext();
        if (context == null) {
            return "";
        }
        StringBuilder out = new StringBuilder();
        for (String from : new String[] {"jp", "eu"}) {
            int state = oldAppState(context, from);
            if (state != 0) {
                out.append(from).append('\t').append(state).append('\t')
                        .append(MoveImportActivity.marker(context, from).isFile() ? 1 : 0).append('\n');
            }
        }
        return out.toString();
    }

    /** The move screen for "jp" or "eu" (its own process; it closes the game when it gets that far). */
    public static int moveStart(String from) {
        final Context context = SDLActivity.getContext();
        if (!(context instanceof android.app.Activity) || !("jp".equals(from) || "eu".equals(from))) {
            return 0;
        }
        ((android.app.Activity) context).runOnUiThread(() -> {
            Intent i = new Intent(context, MoveImportActivity.class);
            i.putExtra(MoveImportActivity.EXTRA_FROM, from);
            i.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
            context.startActivity(i);
        });
        return 1;
    }

    /**
     * Once a start, an old one-version app still installed with a move not done: a word about it (the move
     * itself is in Settings > Saves, or straight from here when the old app is its bridge already).
     */
    private static boolean sMoveAsked;

    private void offerMove() {
        if (sMoveAsked || !GameLibrary.isUniversal(this)) {
            return;
        }
        sMoveAsked = true;
        for (String from : new String[] {"jp", "eu"}) {
            int state = oldAppState(this, from);
            File dismissed = new File(AppData.moveDir(this), "notice-dismissed-" + from + ".txt");
            if (state == 0 || MoveImportActivity.marker(this, from).isFile() || dismissed.isFile()) {
                continue;
            }
            String name = MoveImportActivity.nameOf(from);
            android.app.AlertDialog.Builder b = new android.app.AlertDialog.Builder(this,
                    android.R.style.Theme_DeviceDefault_Dialog_Alert);
            b.setTitle(name + " is still installed");
            if (state == 2) {
                b.setMessage("Its saves and settings can move into this app now. They are copied and checked "
                        + "first; nothing in " + name + " changes.");
                b.setPositiveButton("Move now", (d, w) -> moveStart(from));
            } else {
                b.setMessage("Paper Cut is one app for every release now. To bring " + name + "'s saves and "
                        + "settings here, install the release's move-from-" + from + " file over " + name
                        + " (it keeps its data), open it and tap Move. Settings > Saves has this too.");
                b.setPositiveButton("OK", null);
            }
            b.setNegativeButton("Later", null);
            b.setNeutralButton("Don't ask again", (d, w) -> GameLibrary.writeSmall(dismissed, "1"));
            b.show();
            return; // (one at a time)
        }
    }

    /*
     * Invite links (papercut://join/<CODE>, the manifest's intent filter):
     * the whole link to the game as SDL's drop event
     * (port/settings/features/invite.cpp), at the start and while running
     * (singleInstance: a link to the running app comes as a new intent).
     * SDL's own drop of the intent's data is only the link's path.
     */
    private static void passInvite(Intent intent) {
        if (intent != null && intent.getData() != null && "papercut".equals(intent.getData().getScheme())) {
            SDLActivity.onNativeDropFile(intent.getDataString());
        }
    }

    /*
     * Full screen (the system_bars setting off, port/settings/features/window.cpp):
     * the game's SDL window is fullscreen, and SDL's COMMAND_CHANGE_WINDOW_STYLE
     * hides the status and navigation bars (immersive sticky). It sets that once,
     * when the window style changes; after the disc picker, Android's installer
     * or settings, the keyboard, a rotation or a dialog the bars can stay shown,
     * so they are hidden again here (WindowInsetsController on Android 11+, a
     * swipe from an edge shows them for a moment). The picture draws edge to
     * edge and into the display cutout; the on-screen controls keep to the safe
     * area SDL reports (port/src/aurora/layout_aurora.c), as on iOS.
     */
    private void useCutout() {
        Window window = getWindow();
        WindowManager.LayoutParams lp = window.getAttributes();
        int mode = Build.VERSION.SDK_INT >= 30 ? WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_ALWAYS
                                               : WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
        if (lp.layoutInDisplayCutoutMode != mode) {
            // (SDL sets the field without setAttributes, so it may not take)
            lp.layoutInDisplayCutoutMode = mode;
            window.setAttributes(lp);
        }
    }

    private final Runnable applySystemBars = new Runnable() {
        @Override
        public void run() {
            Window window = getWindow();
            if (window == null) {
                return;
            }
            useCutout();
            boolean full = SDLActivity.mFullscreenModeActive;
            if (Build.VERSION.SDK_INT >= 30) {
                window.setDecorFitsSystemWindows(!full);
                WindowInsetsController c = window.getInsetsController();
                if (c != null && full) {
                    c.setSystemBarsBehavior(WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
                    c.hide(WindowInsets.Type.systemBars());
                } else if (c != null) {
                    c.show(WindowInsets.Type.systemBars());
                }
            } else if (full) {
                window.getDecorView().setSystemUiVisibility(View.SYSTEM_UI_FLAG_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                        | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
            }
        }
    };

    private void reapplySystemBars() {
        View decor = getWindow() != null ? getWindow().getDecorView() : null;
        if (decor != null) {
            decor.removeCallbacks(applySystemBars);
            decor.post(applySystemBars);
        }
    }

    /*
     * The device's kind, for the game (read in its environment, so set before
     * SDL starts it):
     *  - a Meta Quest headset (Horizon OS) runs the app as a flat panel; the
     *    controllers' pointer and hand-tracking pinches click it. Those clicks
     *    may come as mouse clicks, so each also counts as a touch
     *    (TTYD_TOUCH_MOUSE=1, port/touch/touch_overlay.cpp): the on-screen
     *    controls and the menus work by pointer. A Bluetooth controller plays
     *    as anywhere.
     *  - a Chromebook (ARC): nothing to set; its keyboard and mouse hide the
     *    on-screen controls until the screen is touched (touch_overlay.cpp),
     *    as a controller does on any device.
     * Each is logged once.
     */
    static boolean isQuest() {
        String maker = Build.MANUFACTURER == null ? "" : Build.MANUFACTURER.toLowerCase(Locale.ROOT);
        String model = Build.MODEL == null ? "" : Build.MODEL.toLowerCase(Locale.ROOT);
        return (maker.contains("oculus") || maker.contains("meta")) && model.contains("quest");
    }

    private void deviceKind() {
        boolean chromebook = getPackageManager().hasSystemFeature("org.chromium.arc")
                || getPackageManager().hasSystemFeature("org.chromium.arc.device_management");
        if (isQuest()) {
            Log.i(TAG, "a Meta Quest (" + Build.MODEL + "): pointer clicks are touches too");
            try {
                if (android.system.Os.getenv("TTYD_TOUCH_MOUSE") == null) {
                    android.system.Os.setenv("TTYD_TOUCH_MOUSE", "1", true);
                }
            } catch (android.system.ErrnoException e) {
                Log.w(TAG, "TTYD_TOUCH_MOUSE not set: " + e);
            }
        } else if (chromebook) {
            Log.i(TAG, "a Chromebook (" + Build.MODEL + ", " + Build.SUPPORTED_ABIS[0] + ")");
        }
    }

    /**
     * Started by RecompLauncher: its Play passes the extra RECOMPLAUNCHER = "1" (its docs/ANDROID.md), set here as
     * the environment variable a computer's launcher sets, so the game leaves updates to it
     * (port/settings/features/update_install.cpp mode()). PrepareActivity hands the intent on whole.
     */
    private static void launcherStart(Intent intent) {
        Object extra = intent != null && intent.getExtras() != null ? intent.getExtras().get("RECOMPLAUNCHER") : null;
        if (extra == null || !"1".equals(String.valueOf(extra))) {
            return;
        }
        try {
            android.system.Os.setenv("RECOMPLAUNCHER", "1", true);
            Log.i(TAG, "started by RecompLauncher: updates are its");
        } catch (android.system.ErrnoException e) {
            Log.w(TAG, "RECOMPLAUNCHER not set: " + e);
        }
    }

    @Override
    protected void onCreate(android.os.Bundle savedInstanceState) {
        useCutout(); // before SDL's setContentView
        deviceKind(); // before SDL starts the game
        if (sGameLibrary == null) { // (the process's first activity: before the game library loads)
            if (!PrepareActivity.done()) { // (started some other way than through PrepareActivity: done here)
                AppData.atStart(this);
                PrepareActivity.markDone();
            }
            takeNextStart();
        }
        launcherStart(getIntent()); // before SDL starts the game
        super.onCreate(savedInstanceState);
        passInvite(getIntent());
        watchNetwork();
    }

    /*
     * Online play (port/src/common/statesync_net_pc.c): the system's default
     * network changing (another Wi-Fi, Wi-Fi to cellular, lost, back) is
     * counted here; the game reads the count (android_pc.c
     * portAndroidNetChanges) and connects again at once, instead of waiting
     * for the old connection to go quiet. ACCESS_NETWORK_STATE (manifest).
     */
    public static volatile int sNetChanges;
    private static android.net.ConnectivityManager.NetworkCallback sNetCallback;

    private void watchNetwork() {
        if (sNetCallback != null) {
            return; // (one for the app's life: a remade activity keeps it)
        }
        try {
            android.net.ConnectivityManager cm =
                (android.net.ConnectivityManager) getApplicationContext().getSystemService(Context.CONNECTIVITY_SERVICE);
            if (cm == null) {
                return;
            }
            sNetCallback = new android.net.ConnectivityManager.NetworkCallback() {
                private android.net.Network current;
                private boolean seen; // (the first is the network the app started on: no change)

                @Override
                public void onAvailable(android.net.Network network) {
                    if (seen && (current == null || !current.equals(network))) {
                        sNetChanges++; // (another network now, or one back after none: connect again)
                    }
                    seen = true;
                    current = network;
                }

                @Override
                public void onLost(android.net.Network network) {
                    if (network.equals(current)) {
                        sNetChanges++;
                        current = null;
                    }
                }
            };
            cm.registerDefaultNetworkCallback(sNetCallback);
        } catch (Exception e) {
            Log.w(TAG, "network callback: " + e);
            sNetCallback = null;
        }
    }

    @Override
    public void onWindowFocusChanged(boolean hasFocus) {
        super.onWindowFocusChanged(hasFocus);
        if (hasFocus) {
            reapplySystemBars();
        }
    }

    @Override
    public void onConfigurationChanged(Configuration newConfig) {
        super.onConfigurationChanged(newConfig);
        reapplySystemBars(); // (a rotation, a keyboard attached: the activity isn't remade)
    }

    /**
     * SDL's window style changed (the setting, the window made) or the bars
     * came back: follow it. While the keyboard is up, SDL's own re-hide (2 s)
     * and the keyboard's closing (createSDLSurface) take care of it.
     */
    @Override
    public void onSystemUiVisibilityChange(int visibility) {
        super.onSystemUiVisibilityChange(visibility);
        if (!keyboardShown) {
            reapplySystemBars();
        }
    }

    private boolean keyboardShown; // (Android 11+: the window's insets say)

    @Override
    protected void onNewIntent(Intent intent) {
        super.onNewIntent(intent);
        setIntent(intent);
        passInvite(intent);
    }

    @Override
    protected void onResume() {
        super.onResume();
        if (companion == null) {
            companion = new TtydCompanion(this);
        }
        companion.start();
        reapplySystemBars();
        offerMove();
    }

    @Override
    protected void onPause() {
        if (companion != null) {
            companion.stop();
        }
        super.onPause();
    }

    @Override
    protected SDLSurface createSDLSurface(Context context) {
        // Tells Aurora when the surface can be drawn to (it drops and rebuilds
        // its swapchain around surfaceDestroyed / surfaceChanged).
        return new AuroraSurface(context) {
            @Override
            public WindowInsets onApplyWindowInsets(View v, WindowInsets insets) {
                WindowInsets result = super.onApplyWindowInsets(v, insets);
                if (Build.VERSION.SDK_INT >= 30) {
                    // the keyboard closed (the launcher's text entry): the bars hidden again
                    boolean shown = insets.isVisible(WindowInsets.Type.ime());
                    if (keyboardShown && !shown) {
                        reapplySystemBars();
                    }
                    keyboardShown = shown;
                } else if (!SDLActivity.mBrokenLibraries) {
                    // Android 9 and 10: SDL reports no safe area there; the
                    // cutout's keeps the controls off the notch
                    DisplayCutout cutout = insets.getDisplayCutout();
                    if (cutout != null) {
                        SDLActivity.onNativeInsetsChanged(cutout.getSafeInsetLeft(), cutout.getSafeInsetRight(),
                                                          cutout.getSafeInsetTop(), cutout.getSafeInsetBottom());
                    } else {
                        SDLActivity.onNativeInsetsChanged(0, 0, 0, 0);
                    }
                }
                return result;
            }
        };
    }

    /**
     * The disc picker (SDL_ShowOpenFileDialog, port/src/aurora/disc_aurora.c)
     * returns a content:// URI, which the game remembers in disc.txt. Android
     * grants access to it only until the app exits unless the grant is made
     * persistable here, before SDL hands the URI to the game.
     */
    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        if (requestCode == PICK_TREE) {
            // the folder picker (pickTree): its tree's read access kept, its URI for pickedTree
            Uri tree = resultCode == RESULT_OK && data != null ? data.getData() : null;
            if (tree != null) {
                keepAccess(tree);
            }
            sPickedTree = tree != null ? tree.toString() : "";
            return;
        }
        if (requestCode == PICK_SYNC) {
            // the sync folder's picker (pickSyncTree): read and write access kept, its URI for pickedSyncTree
            Uri tree = resultCode == RESULT_OK && data != null ? data.getData() : null;
            if (tree != null) {
                try {
                    getContentResolver().takePersistableUriPermission(
                        tree, Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
                } catch (SecurityException e) {
                    Log.w(TAG, "no lasting access to the sync folder " + tree, e);
                }
            }
            sPickedSync = tree != null ? tree.toString() : "";
            return;
        }
        if (resultCode == RESULT_OK && data != null) {
            if (data.getData() != null) {
                keepAccess(data.getData());
            }
            ClipData clip = data.getClipData();
            if (clip != null) {
                for (int i = 0; i < clip.getItemCount(); i++) {
                    keepAccess(clip.getItemAt(i).getUri());
                }
            }
        }
        super.onActivityResult(requestCode, resultCode, data);
    }

    /**
     * A content:// URI the picker gave (port/android/native/android_pc.c,
     * portAndroidContentInfo): null if it can't be read now (gone, or the
     * grant lost), else its size and its name as the file manager shows it,
     * "size\nname". Such a URI is no file path: stat() can't see it, and it
     * often holds no file name (".../document/msf%3A1234"). Called on the
     * game's threads.
     */
    public static String contentInfo(String address) {
        final Context context = SDLActivity.getContext();
        if (context == null || address == null) {
            return null;
        }
        Uri uri = Uri.parse(address);
        android.content.ContentResolver resolver = context.getContentResolver();
        long size = -1;
        String name = null;
        try (android.os.ParcelFileDescriptor fd = resolver.openFileDescriptor(uri, "r")) {
            if (fd == null) {
                return null;
            }
            size = fd.getStatSize();
        } catch (Throwable e) {
            Log.w(TAG, "can't read " + address + ": " + e);
            return null;
        }
        String[] columns = {android.provider.OpenableColumns.DISPLAY_NAME, android.provider.OpenableColumns.SIZE};
        try (android.database.Cursor row = resolver.query(uri, columns, null, null, null)) {
            if (row != null && row.moveToFirst()) {
                if (!row.isNull(0)) {
                    name = row.getString(0);
                }
                if (size < 0 && !row.isNull(1)) {
                    size = row.getLong(1);
                }
            }
        } catch (Exception e) {
            Log.w(TAG, "no name for " + address + ": " + e);
        }
        if (name == null || name.isEmpty()) {
            name = uri.getLastPathSegment() != null ? uri.getLastPathSegment() : "";
            int slash = name.lastIndexOf('/');
            name = slash >= 0 ? name.substring(slash + 1) : name;
        }
        return Math.max(size, 0) + "\n" + name.replace('\n', ' ');
    }

    /**
     * A folder the player picks (port/android/native/android_pc.c, portAndroidPickTree): the remake's
     * music, port/src/common/remake_music_pc.c. Android's own folder picker; the answer waits in
     * sPickedTree (a tree URI, "" cancelled) until pickedTree takes it. listTree and openFd read the files
     * under it through the content resolver, on the game's threads. Nothing is copied.
     */
    private static final int PICK_TREE = 0x7e3a;
    private static volatile String sPickedTree;

    /**
     * Quit (the launcher's, the Start menu's: quit_aurora.c's portQuitNow): the activity and its task closed on the
     * UI thread, so Paper Cut leaves the screen and the recent apps, before the game's thread ends the process (no
     * black screen left behind, nothing kept running). 1 when asked, 0 with no activity.
     */
    public static int finishApp() {
        final Context context = SDLActivity.getContext();
        if (!(context instanceof android.app.Activity)) {
            return 0;
        }
        final android.app.Activity activity = (android.app.Activity) context;
        activity.runOnUiThread(() -> {
            try {
                activity.finishAndRemoveTask();
            } catch (Exception e) {
                activity.finish();
            }
        });
        return 1;
    }

    /**
     * Frame rate (Settings > Display): the game's window asks the display for the mode at its size whose refresh
     * fits the setting ("90", "120"...: the slowest at or above it, else the fastest; "display": the fastest), so a
     * phone that runs apps at 30 or 60 Hz by default shows the frames drawn (an HONOR X6B stayed at 30 fps on 120).
     * Called on the game's thread at each settings apply; the window is changed on the UI thread, only when the
     * mode asked for changes. 1 when asked, 0 with no activity.
     */
    private static int sAskedMode = -1;

    public static int frameRate(String rate) {
        final Context context = SDLActivity.getContext();
        if (!(context instanceof android.app.Activity)) {
            return 0;
        }
        final android.app.Activity activity = (android.app.Activity) context;
        activity.runOnUiThread(() -> {
            try {
                Display d = activity.getWindowManager().getDefaultDisplay();
                Display.Mode now = d.getMode();
                if (now == null) {
                    return;
                }
                float want;
                try {
                    want = "display".equals(rate) ? Float.MAX_VALUE : Float.parseFloat(rate);
                } catch (NumberFormatException e) {
                    want = 60f;
                }
                Display.Mode fit = null, fastest = null;
                for (Display.Mode m : d.getSupportedModes()) {
                    if (m.getPhysicalWidth() != now.getPhysicalWidth() || m.getPhysicalHeight() != now.getPhysicalHeight()) {
                        continue;
                    }
                    if (fastest == null || m.getRefreshRate() > fastest.getRefreshRate()) {
                        fastest = m;
                    }
                    // (119.88 counts as 120)
                    if (m.getRefreshRate() >= want - 1f && (fit == null || m.getRefreshRate() < fit.getRefreshRate())) {
                        fit = m;
                    }
                }
                Display.Mode best = fit != null ? fit : fastest;
                if (best == null || best.getModeId() == sAskedMode) {
                    return;
                }
                sAskedMode = best.getModeId();
                Window w = activity.getWindow();
                WindowManager.LayoutParams lp = w.getAttributes();
                lp.preferredDisplayModeId = best.getModeId();
                w.setAttributes(lp);
                Log.i(TAG, "frame rate " + rate + ": display mode " + best.getRefreshRate() + " Hz (was " +
                               now.getRefreshRate() + ")");
            } catch (Throwable e) {
                Log.w(TAG, "frame rate: no display mode asked", e);
            }
        });
        return 1;
    }

    public static int pickTree() {
        final Context context = SDLActivity.getContext();
        if (!(context instanceof android.app.Activity)) {
            return 0;
        }
        final android.app.Activity activity = (android.app.Activity) context;
        sPickedTree = null;
        activity.runOnUiThread(() -> {
            Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE);
            intent.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION);
            try {
                activity.startActivityForResult(intent, PICK_TREE);
            } catch (Exception e) {
                Log.w(TAG, "no folder picker: " + e);
                sPickedTree = "";
            }
        });
        return 1;
    }

    public static String pickedTree() {
        String picked = sPickedTree;
        sPickedTree = null;
        return picked;
    }

    public static String listTree(String address) {
        final Context context = SDLActivity.getContext();
        if (context == null || address == null) {
            return null;
        }
        Uri tree = Uri.parse(address);
        StringBuilder out = new StringBuilder();
        sListed = 0;
        try {
            listDocuments(context.getContentResolver(), tree,
                          android.provider.DocumentsContract.getTreeDocumentId(tree), "", 0, out);
            if (sListCancel) {
                Log.i(TAG, "listing cancelled after " + sListed + " files: " + address);
                return null;
            }
            if (out.length() >= (32 << 20)) {
                // (loud: the files past the cap can't be found, and the remake's rooms, sounds or music among
                // them fall back to the game's with nothing else said)
                Log.w(TAG, "listing of " + address + " cut at 32 MB of names after " + sListed +
                               " files: files past it can't be found");
            }
            return out.toString();
        } catch (Throwable e) {
            // (a tree moved, deleted or its grant lost; or out of memory on a huge one: an Error is no Exception,
            // and one let through here reached the native side as a pending exception: never the game's end)
            Log.w(TAG, "can't list " + address + ": " + e);
            return null;
        }
    }

    // A listing's files so far (the link's stage counts them: port/src/common/link_wait_pc.c), and Cancel asked
    // (a listing under way stops at its next file and gives none; "0": listings run again, the count from none).
    // Any thread.
    private static volatile int sListed;
    private static volatile boolean sListCancel;

    public static int listTreeCount() {
        return sListed;
    }

    public static int listTreeCancel(String on) {
        sListCancel = "1".equals(on);
        if (!sListCancel) {
            sListed = 0; // (a new link: its count from none)
        }
        return 1;
    }

    // Each file a line: its name, a tab, its document URI, a tab, its path under the folder picked
    // ("msg/US_English_Final/hint.msbt": every language has a hint.msbt, so its name alone finds the wrong
    // one). Folders down to six below the one picked, as the desktop's walk (remake_music_pc.c DEPTH): a
    // folder above romfs picked still reaches sound/stream and character/pera.
    private static void listDocuments(android.content.ContentResolver resolver, Uri tree, String parent, String prefix,
                                      int depth, StringBuilder out) {
        final String[] columns = {android.provider.DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                                  android.provider.DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                                  android.provider.DocumentsContract.Document.COLUMN_MIME_TYPE};
        Uri children = android.provider.DocumentsContract.buildChildDocumentsUriUsingTree(tree, parent);
        try (android.database.Cursor row = resolver.query(children, columns, null, null, null)) {
            while (row != null && !sListCancel && row.moveToNext() && out.length() < (32 << 20)) {
                String id = row.getString(0);
                String name = row.getString(1);
                String mime = row.getString(2);
                if (id == null || name == null) {
                    continue;
                }
                final String clean = name.replace('\t', ' ').replace('\n', ' ');
                if (android.provider.DocumentsContract.Document.MIME_TYPE_DIR.equals(mime)) {
                    if (depth < 6) {
                        listDocuments(resolver, tree, id, prefix + clean + "/", depth + 1, out);
                    }
                    continue;
                }
                Uri document = android.provider.DocumentsContract.buildDocumentUriUsingTree(tree, id);
                out.append(clean).append('\t').append(document).append('\t').append(prefix).append(clean).append('\n');
                sListed++;
            }
        }
    }

    public static int openFd(String address) {
        final Context context = SDLActivity.getContext();
        if (context == null || address == null) {
            return -1;
        }
        try {
            android.os.ParcelFileDescriptor fd = context.getContentResolver().openFileDescriptor(Uri.parse(address), "r");
            return fd != null ? fd.detachFd() : -1;
        } catch (Throwable e) {
            Log.w(TAG, "can't open " + address + ": " + e);
            return -1;
        }
    }

    /**
     * Save sync through a folder (port/android/native/folder_sync_android.c): a folder the player picks with
     * Android's own picker (Google Drive, Dropbox, a Syncthing folder...), read and write access kept across
     * restarts. The answer waits in sPickedSync (a tree URI, "" cancelled) until pickedSyncTree takes it. The
     * card's files are under it as on a computer: <region>/Card A/<name>.gci. Called on the game's threads.
     */
    private static final int PICK_SYNC = 0x7e3b;
    private static volatile String sPickedSync;

    public static int pickSyncTree() {
        final Context context = SDLActivity.getContext();
        if (!(context instanceof android.app.Activity)) {
            return 0;
        }
        final android.app.Activity activity = (android.app.Activity) context;
        sPickedSync = null;
        activity.runOnUiThread(() -> {
            Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE);
            intent.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION |
                            Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION);
            try {
                activity.startActivityForResult(intent, PICK_SYNC);
            } catch (Exception e) {
                Log.w(TAG, "no folder picker: " + e);
                sPickedSync = "";
            }
        });
        return 1;
    }

    public static String pickedSyncTree() {
        String picked = sPickedSync;
        sPickedSync = null;
        return picked;
    }

    // the document id of the folder at path ("USA/Card A") under the tree, made when make is set; null none
    private static String syncDir(android.content.ContentResolver resolver, Uri tree, String path, boolean make)
        throws Exception {
        String parent = android.provider.DocumentsContract.getTreeDocumentId(tree);
        for (String part : path.split("/")) {
            if (part.isEmpty()) {
                continue;
            }
            String found = null;
            final String[] columns = {android.provider.DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                                      android.provider.DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                                      android.provider.DocumentsContract.Document.COLUMN_MIME_TYPE};
            Uri children = android.provider.DocumentsContract.buildChildDocumentsUriUsingTree(tree, parent);
            try (android.database.Cursor row = resolver.query(children, columns, null, null, null)) {
                while (row != null && row.moveToNext()) {
                    if (part.equals(row.getString(1)) &&
                        android.provider.DocumentsContract.Document.MIME_TYPE_DIR.equals(row.getString(2))) {
                        found = row.getString(0);
                        break;
                    }
                }
            }
            if (found == null) {
                if (!make) {
                    return null;
                }
                Uri made = android.provider.DocumentsContract.createDocument(
                    resolver, android.provider.DocumentsContract.buildDocumentUriUsingTree(tree, parent),
                    android.provider.DocumentsContract.Document.MIME_TYPE_DIR, part);
                if (made == null) {
                    return null;
                }
                found = android.provider.DocumentsContract.getDocumentId(made);
            }
            parent = found;
        }
        return parent;
    }

    /** The files in the folder dir under the tree (made if missing): "name\turi\tmodified ms\tsize\n" each, or
     *  null when the tree can't be read (the grant lost, the folder gone). */
    public static String syncList(String address, String dir) {
        final Context context = SDLActivity.getContext();
        if (context == null || address == null || dir == null) {
            return null;
        }
        Uri tree = Uri.parse(address);
        android.content.ContentResolver resolver = context.getContentResolver();
        StringBuilder out = new StringBuilder();
        try {
            String id = syncDir(resolver, tree, dir, true);
            if (id == null) {
                return null;
            }
            final String[] columns = {android.provider.DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                                      android.provider.DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                                      android.provider.DocumentsContract.Document.COLUMN_MIME_TYPE,
                                      android.provider.DocumentsContract.Document.COLUMN_LAST_MODIFIED,
                                      android.provider.DocumentsContract.Document.COLUMN_SIZE};
            Uri children = android.provider.DocumentsContract.buildChildDocumentsUriUsingTree(tree, id);
            try (android.database.Cursor row = resolver.query(children, columns, null, null, null)) {
                while (row != null && row.moveToNext()) {
                    String docId = row.getString(0);
                    String name = row.getString(1);
                    if (docId == null || name == null ||
                        android.provider.DocumentsContract.Document.MIME_TYPE_DIR.equals(row.getString(2))) {
                        continue;
                    }
                    Uri document = android.provider.DocumentsContract.buildDocumentUriUsingTree(tree, docId);
                    out.append(name.replace('\t', ' ').replace('\n', ' ')).append('\t').append(document).append('\t')
                        .append(row.isNull(3) ? 0 : row.getLong(3)).append('\t').append(row.isNull(4) ? 0 : row.getLong(4))
                        .append('\n');
                }
            }
        } catch (Throwable e) {
            Log.w(TAG, "can't list the sync folder " + address + ": " + e);
            return null;
        }
        return out.toString();
    }

    /** A document copied whole to a local file (through a temporary one beside it): 1 done, 0 not. */
    public static int syncRead(String address, String path) {
        final Context context = SDLActivity.getContext();
        if (context == null || address == null || path == null) {
            return 0;
        }
        File to = new File(path), temp = new File(path + ".sync");
        try (InputStream in = context.getContentResolver().openInputStream(Uri.parse(address));
             OutputStream out = new java.io.FileOutputStream(temp)) {
            if (in == null) {
                return 0;
            }
            byte[] buffer = new byte[1 << 16];
            for (int n; (n = in.read(buffer)) > 0;) {
                out.write(buffer, 0, n);
            }
        } catch (Throwable e) {
            Log.w(TAG, "can't copy " + address + " here: " + e);
            temp.delete();
            return 0;
        }
        return temp.renameTo(to) ? 1 : 0;
    }

    /** A local file written as name in the folder dir under the tree (made, or written over): the document's
     *  modified time after it (ms; 0 unknown), -1 failed. */
    public static long syncWrite(String address, String dir, String name, String path) {
        final Context context = SDLActivity.getContext();
        if (context == null || address == null || dir == null || name == null || path == null) {
            return -1;
        }
        Uri tree = Uri.parse(address);
        android.content.ContentResolver resolver = context.getContentResolver();
        try {
            String id = syncDir(resolver, tree, dir, true);
            if (id == null) {
                return -1;
            }
            Uri document = null;
            final String[] columns = {android.provider.DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                                      android.provider.DocumentsContract.Document.COLUMN_DISPLAY_NAME};
            Uri children = android.provider.DocumentsContract.buildChildDocumentsUriUsingTree(tree, id);
            try (android.database.Cursor row = resolver.query(children, columns, null, null, null)) {
                while (row != null && row.moveToNext()) {
                    if (name.equals(row.getString(1))) {
                        String docId = row.getString(0);
                        if (docId != null) {
                            document = android.provider.DocumentsContract.buildDocumentUriUsingTree(tree, docId);
                            break;
                        }
                    }
                }
            }
            if (document == null) {
                document = android.provider.DocumentsContract.createDocument(
                    resolver, android.provider.DocumentsContract.buildDocumentUriUsingTree(tree, id),
                    "application/octet-stream", name);
            }
            if (document == null) {
                return -1;
            }
            try (InputStream in = new FileInputStream(path); OutputStream out = resolver.openOutputStream(document, "wt")) {
                if (out == null) {
                    return -1;
                }
                byte[] buffer = new byte[1 << 16];
                for (int n; (n = in.read(buffer)) > 0;) {
                    out.write(buffer, 0, n);
                }
            }
            long modified = 0;
            final String[] when = {android.provider.DocumentsContract.Document.COLUMN_LAST_MODIFIED};
            try (android.database.Cursor row = resolver.query(document, when, null, null, null)) {
                if (row != null && row.moveToFirst() && !row.isNull(0)) {
                    modified = row.getLong(0);
                }
            }
            return modified;
        } catch (Throwable e) {
            Log.w(TAG, "can't write " + name + " to the sync folder: " + e);
            return -1;
        }
    }

    private void keepAccess(Uri uri) {
        if (uri == null || !"content".equals(uri.getScheme())) {
            return;
        }
        try {
            getContentResolver().takePersistableUriPermission(uri, Intent.FLAG_GRANT_READ_URI_PERMISSION);
        } catch (SecurityException e) {
            Log.w(TAG, "no persistable access to " + uri + "; it must be picked again after a restart", e);
        }
    }

    /**
     * An https:// GET for port/settings/http.cpp (the update check, the mod
     * browser), called on a thread of the game's own: the body goes to
     * httpData in chunks as it arrives, for the transfer at handle. Returns
     * null once it all arrived, else why not. Redirects are followed only
     * to https:// (HttpURLConnection never follows a change of protocol).
     */
    public static String httpGet(String address, String accept, long handle) {
        HttpURLConnection connection = null;
        try {
            URL url = new URL(address);
            if (!"https".equals(url.getProtocol())) {
                return "not an https:// address";
            }
            connection = (HttpURLConnection) url.openConnection();
            connection.setConnectTimeout(15000);
            connection.setReadTimeout(30000);
            connection.setInstanceFollowRedirects(true);
            connection.setUseCaches(false);
            connection.setRequestProperty("User-Agent", "PaperCut");
            if (accept != null) {
                connection.setRequestProperty("Accept", accept);
            }
            int status = connection.getResponseCode();
            if (status != HttpURLConnection.HTTP_OK) {
                return "the server answered " + status;
            }
            if (!"https".equals(connection.getURL().getProtocol())) {
                return "redirected away from https://";
            }
            long total = Math.max(connection.getContentLengthLong(), 0);
            byte[] buffer = new byte[65536];
            try (InputStream in = connection.getInputStream()) {
                int n;
                while ((n = in.read(buffer)) >= 0) {
                    if (n > 0 && !httpData(handle, buffer, n, total)) {
                        return "stopped";
                    }
                }
            }
            return null;
        } catch (Exception e) {
            Log.w(TAG, "download of " + address + " failed", e);
            String message = e.getMessage();
            return message != null ? message : e.toString();
        } finally {
            if (connection != null) {
                connection.disconnect();
            }
        }
    }

    /**
     * An https:// POST for port/settings/http.cpp (the relay's paper notes and
     * leaderboards), as httpGet: body sent with contentType, the answer's body
     * to httpData whatever its status. Returns the status, or -1 when no answer
     * came (no redirects: a POST's answer is the relay's own).
     */
    public static int httpPost(String address, byte[] body, String contentType, long handle) {
        HttpURLConnection connection = null;
        try {
            URL url = new URL(address);
            if (!"https".equals(url.getProtocol())) {
                return -1;
            }
            connection = (HttpURLConnection) url.openConnection();
            connection.setConnectTimeout(15000);
            connection.setReadTimeout(30000);
            connection.setInstanceFollowRedirects(false);
            connection.setUseCaches(false);
            connection.setDoOutput(true);
            connection.setRequestMethod("POST");
            connection.setRequestProperty("User-Agent", "PaperCut");
            connection.setRequestProperty("Content-Type", contentType != null ? contentType : "application/octet-stream");
            connection.setFixedLengthStreamingMode(body.length);
            try (java.io.OutputStream out = connection.getOutputStream()) {
                out.write(body);
            }
            int status = connection.getResponseCode();
            long total = Math.max(connection.getContentLengthLong(), 0);
            byte[] buffer = new byte[65536];
            InputStream stream = status >= 400 ? connection.getErrorStream() : connection.getInputStream();
            if (stream != null) {
                try (InputStream in = stream) {
                    int n;
                    while ((n = in.read(buffer)) >= 0) {
                        if (n > 0 && !httpData(handle, buffer, n, total)) {
                            return -1;
                        }
                    }
                }
            }
            return status;
        } catch (Exception e) {
            Log.w(TAG, "post to " + address + " failed", e);
            return -1;
        } finally {
            if (connection != null) {
                connection.disconnect();
            }
        }
    }

    /**
     * A GPU driver of the player's own (port/android/native/gpu_driver_android.c, GitHub #107): the folder
     * holding libadrenotools' hook libraries, which it loads by path into a linker namespace of its own. The
     * APK keeps its native libraries uncompressed inside it (build.gradle: useLegacyPackaging false), so there
     * is no such folder: the four are copied out of the APK into dest (the app's private storage), again only
     * when the APK is newer than the copies, and dest is returned. An install that has them extracted gets
     * nativeLibraryDir. null when they can't be had. Called on the game's thread before the graphics start.
     */
    private static final String[] GPU_DRIVER_HOOKS = {
            "libhook_impl.so", "libmain_hook.so", "libfile_redirect_hook.so", "libgsl_alloc_hook.so"};

    public static String gpuDriverHooks(String dest) {
        final Context context = SDLActivity.getContext();
        if (context == null || dest == null) {
            return null;
        }
        android.content.pm.ApplicationInfo info = context.getApplicationInfo();
        boolean extracted = true;
        for (String name : GPU_DRIVER_HOOKS) {
            extracted &= new File(info.nativeLibraryDir, name).isFile();
        }
        if (extracted) {
            return info.nativeLibraryDir;
        }
        File dir = new File(dest);
        if (!dir.isDirectory() && !dir.mkdirs()) {
            return null;
        }
        final long apkTime = new File(info.sourceDir).lastModified();
        try (java.util.zip.ZipFile apk = new java.util.zip.ZipFile(info.sourceDir)) {
            for (String name : GPU_DRIVER_HOOKS) {
                java.util.zip.ZipEntry entry = null;
                for (String abi : Build.SUPPORTED_64_BIT_ABIS) {
                    entry = apk.getEntry("lib/" + abi + "/" + name);
                    if (entry != null) {
                        break;
                    }
                }
                if (entry == null) {
                    Log.w(TAG, "gpu driver: " + name + " is not in the APK");
                    return null;
                }
                File out = new File(dir, name);
                if (out.isFile() && out.length() == entry.getSize() && out.lastModified() >= apkTime) {
                    continue; // (this install's copy)
                }
                File part = new File(dir, name + ".part");
                try (InputStream in = apk.getInputStream(entry);
                     OutputStream os = new java.io.FileOutputStream(part)) {
                    byte[] buffer = new byte[1 << 16];
                    int n;
                    while ((n = in.read(buffer)) > 0) {
                        os.write(buffer, 0, n);
                    }
                }
                if (!part.renameTo(out)) {
                    part.delete();
                    return null;
                }
            }
        } catch (Exception e) {
            Log.w(TAG, "gpu driver: the hook libraries can't be copied: " + e);
            return null;
        }
        return dir.getPath();
    }

    /*
     * Updates (port/settings/features/update_check.cpp, docs/UPDATES.md): the
     * release's APK for this app, downloaded to the cache and checked against
     * the release's SHA-256 by the game, then handed to Android's own
     * installer with a PackageInstaller session. Android always asks: the
     * session requires the player's action, so the player taps Install in
     * Android's dialog (never a silent install). Android installs it over
     * this app only when both are signed with the same key.
     */
    private static final String ACTION_INSTALL_RESULT = "dev.ttyd.port.INSTALL_RESULT";
    private static BroadcastReceiver sInstallReceiver;
    private static volatile String sInstallResult; // "code\nmessage" for installResult, once

    /**
     * The APK at path to Android's installer, from the game's threads: 0 when
     * Android's dialog is coming, 1 when this app may not install apps yet
     * (Android's "Install unknown apps" screen for it is opened instead), -1
     * when it failed.
     */
    public static int installApk(String path) {
        final Context context = SDLActivity.getContext();
        if (!(context instanceof TtydActivity) || path == null) {
            return -1;
        }
        final TtydActivity activity = (TtydActivity) context;
        if (!activity.getPackageManager().canRequestPackageInstalls()) {
            activity.runOnUiThread(() -> {
                try {
                    activity.startActivity(new Intent(Settings.ACTION_MANAGE_UNKNOWN_APP_SOURCES,
                            Uri.parse("package:" + activity.getPackageName())));
                } catch (Exception e) {
                    Log.w(TAG, "no Install unknown apps screen", e);
                }
            });
            return 1;
        }
        sInstallResult = null;
        try {
            activity.listenForInstall();
            File file = new File(path);
            PackageInstaller installer = activity.getPackageManager().getPackageInstaller();
            PackageInstaller.SessionParams params =
                    new PackageInstaller.SessionParams(PackageInstaller.SessionParams.MODE_FULL_INSTALL);
            params.setAppPackageName(activity.getPackageName());
            params.setSize(file.length());
            if (Build.VERSION.SDK_INT >= 31) {
                // (an app that installed itself could otherwise update itself without asking)
                params.setRequireUserAction(PackageInstaller.SessionParams.USER_ACTION_REQUIRED);
            }
            int id = installer.createSession(params);
            try (PackageInstaller.Session session = installer.openSession(id)) {
                try (InputStream in = new FileInputStream(file);
                     OutputStream out = session.openWrite("base.apk", 0, file.length())) {
                    byte[] buffer = new byte[65536];
                    int n;
                    while ((n = in.read(buffer)) >= 0) {
                        out.write(buffer, 0, n);
                    }
                    session.fsync(out);
                }
                Intent result = new Intent(ACTION_INSTALL_RESULT).setPackage(activity.getPackageName());
                // mutable: the installer adds the status to it
                int flags = PendingIntent.FLAG_UPDATE_CURRENT | (Build.VERSION.SDK_INT >= 31 ? PendingIntent.FLAG_MUTABLE : 0);
                PendingIntent pending = PendingIntent.getBroadcast(activity, id, result, flags);
                session.commit(pending.getIntentSender());
            }
            return 0;
        } catch (Exception e) {
            Log.w(TAG, "the update's install failed", e);
            return -1;
        }
    }

    /** What became of installApk's install, once: "code\nmessage" (android_pc.h, portAndroidInstallResult), or null. */
    public static String installResult() {
        String result = sInstallResult;
        sInstallResult = null;
        return result;
    }

    // The session's answers: Android's dialog to show, or how it ended.
    private void listenForInstall() {
        if (sInstallReceiver != null) {
            return;
        }
        sInstallReceiver = new BroadcastReceiver() {
            @Override
            public void onReceive(Context context, Intent intent) {
                int status = intent.getIntExtra(PackageInstaller.EXTRA_STATUS, PackageInstaller.STATUS_FAILURE);
                String message = intent.getStringExtra(PackageInstaller.EXTRA_STATUS_MESSAGE);
                Log.i(TAG, "update install: status " + status + (message != null ? " (" + message + ")" : ""));
                switch (status) {
                case PackageInstaller.STATUS_PENDING_USER_ACTION: {
                    Intent confirm = Build.VERSION.SDK_INT >= 33
                            ? intent.getParcelableExtra(Intent.EXTRA_INTENT, Intent.class)
                            : intent.getParcelableExtra(Intent.EXTRA_INTENT);
                    if (confirm != null) {
                        try {
                            startActivity(confirm);
                        } catch (Exception e) {
                            Log.w(TAG, "can't show Android's install dialog", e);
                            sInstallResult = "4\n" + e;
                        }
                    }
                    break;
                }
                case PackageInstaller.STATUS_SUCCESS:
                    break; // (this app is replaced and ends)
                case PackageInstaller.STATUS_FAILURE_ABORTED:
                    sInstallResult = "3\n";
                    break;
                case PackageInstaller.STATUS_FAILURE_CONFLICT:
                case PackageInstaller.STATUS_FAILURE_INCOMPATIBLE:
                    sInstallResult = "2\n" + (message != null ? message : "");
                    break;
                default:
                    sInstallResult = "4\n" + (message != null ? message : "status " + status);
                    break;
                }
            }
        };
        IntentFilter filter = new IntentFilter(ACTION_INSTALL_RESULT);
        if (Build.VERSION.SDK_INT >= 33) {
            registerReceiver(sInstallReceiver, filter, Context.RECEIVER_NOT_EXPORTED);
        } else {
            registerReceiver(sInstallReceiver, filter);
        }
    }

    @Override
    protected void onDestroy() {
        if (sInstallReceiver != null) {
            try {
                unregisterReceiver(sInstallReceiver);
            } catch (Exception e) {
                // (not registered with this activity)
            }
            sInstallReceiver = null;
        }
        super.onDestroy();
    }

    /** A chunk of httpGet's or httpPost's body (port/settings/http.cpp registers it); false stops the transfer. */
    private static native boolean httpData(long handle, byte[] data, int length, long total);
}
