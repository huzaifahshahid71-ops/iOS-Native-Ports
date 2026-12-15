// SPDX-License-Identifier: Apache-2.0
package org.wa2player.android;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.ActivityNotFoundException;
import android.content.ContentResolver;
import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageInfo;
import android.database.Cursor;
import android.media.AudioAttributes;
import android.media.AudioFocusRequest;
import android.media.AudioManager;
import android.net.Uri;
import android.os.Build;
import android.os.PowerManager;
import android.os.ParcelFileDescriptor;
import android.system.Os;
import android.system.OsConstants;
import android.system.ErrnoException;
import android.os.StatFs;
import android.os.VibrationEffect;
import android.os.Vibrator;
import android.os.VibratorManager;
import android.provider.DocumentsContract;
import android.provider.DocumentsContract.Document;
import android.view.InputDevice;
import org.godotengine.godot.Godot;
import org.godotengine.godot.plugin.GodotPlugin;
import org.godotengine.godot.plugin.UsedByGodot;
import org.json.JSONException;
import org.json.JSONObject;

import java.io.BufferedInputStream;
import java.io.BufferedOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.Locale;
import java.util.Set;
import java.util.concurrent.ConcurrentLinkedQueue;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.concurrent.atomic.AtomicReference;

public final class Wa2Android extends GodotPlugin {
    private static final int PICKER = 0x5742;
    private static final int BUFFER_SIZE = 256 * 1024;
    private static final long FREE_MARGIN = 32L * 1024 * 1024;
    private static final Set<String> GAME_EXTENSIONS = new HashSet<>(java.util.Arrays.asList(
            "pak", "cfg", "txt", "yaml", "yml", "srt", "ass", "vtt", "pdf", "ogg", "wav", "mp3", "wmv", "wma",
            "mp4", "png", "jpeg", "jpg", "webp", "tga", "json", "gz", "lrc", "csv", "lst", "map",
            "htm", "html", "css", "js", "aac", "m4a", "opus", "flac"));
    private static final String[] DOCUMENT_COLUMNS = {
            Document.COLUMN_DOCUMENT_ID, Document.COLUMN_DISPLAY_NAME, Document.COLUMN_MIME_TYPE, Document.COLUMN_SIZE
    };

    private enum Mode { OPEN, CREATE, TREE, ARCHIVE }

    private static final class Request {
        final String id;
        final File file;
        final long limit;
        final Mode mode;

        Request(String id, String path, long limit, Mode mode) {
            this.id = id;
            this.file = new File(path);
            this.limit = limit;
            this.mode = mode;
        }
    }

    private static final class Entry {
        final Uri uri;
        final File destination;
        final long size;

        Entry(Uri uri, File destination, long size) {
            this.uri = uri;
            this.destination = destination;
            this.size = size;
        }
    }

    private final ConcurrentLinkedQueue<String> results = new ConcurrentLinkedQueue<>();
    private final AtomicReference<Request> pending = new AtomicReference<>();
    private final ExecutorService worker = Executors.newSingleThreadExecutor();
    private AudioManager audio;
    private AudioFocusRequest focusRequest;
    private Vibrator storyVibrator;
    private volatile boolean audioFocused = true;
    private boolean requestingFocus;
    private final AudioManager.OnAudioFocusChangeListener focusListener = change -> {
        if (!requestingFocus) return;
        if (change == AudioManager.AUDIOFOCUS_GAIN) audioFocused = true;
        else if (change == AudioManager.AUDIOFOCUS_LOSS || change == AudioManager.AUDIOFOCUS_LOSS_TRANSIENT)
            audioFocused = false;
    };

    public Wa2Android(Godot godot) { super(godot); }

    @Override public String getPluginName() { return "Wa2Android"; }

    @Override public void onMainResume() {
        Activity activity = getActivity();
        if (activity == null) return;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
            VibratorManager manager = activity.getSystemService(VibratorManager.class);
            storyVibrator = manager == null ? null : manager.getDefaultVibrator();
        } else storyVibrator = activity.getSystemService(Vibrator.class);
        activity.setVolumeControlStream(AudioManager.STREAM_MUSIC);
        audio = (AudioManager) activity.getSystemService(Context.AUDIO_SERVICE);
        updateAudioFocus();
    }

    // Android resumes the activity before Godot can load a game or its settings.
    @UsedByGodot public boolean mixesOtherAudio() {
        Activity activity = getActivity();
        return activity != null && activity.getSharedPreferences("wa2_audio", Context.MODE_PRIVATE)
                .getBoolean("mix", false);
    }

    @UsedByGodot public void setMixOtherAudio(boolean enabled) {
        Activity activity = getActivity();
        if (activity == null) return;
        activity.getSharedPreferences("wa2_audio", Context.MODE_PRIVATE).edit().putBoolean("mix", enabled).apply();
        activity.runOnUiThread(this::updateAudioFocus);
    }

    @UsedByGodot public boolean resetProgressPreferences() {
        Activity activity = getActivity();
        if (activity == null) return false;
        boolean audioCleared = activity.getSharedPreferences("wa2_audio", Context.MODE_PRIVATE).edit().clear().commit();
        boolean pdfCleared = activity.getSharedPreferences("wa2-pdf", Context.MODE_PRIVATE).edit().clear().commit();
        activity.runOnUiThread(this::updateAudioFocus);
        return audioCleared && pdfCleared;
    }

    private void updateAudioFocus() {
        if (audio == null) return;
        if (mixesOtherAudio()) {
            abandonFocus();
            audioFocused = true;
            return;
        }
        if (requestingFocus) return;
        requestingFocus = true;
        int result;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            var attributes = new AudioAttributes.Builder().setUsage(AudioAttributes.USAGE_GAME)
                    .setContentType(AudioAttributes.CONTENT_TYPE_MUSIC).build();
            focusRequest = new AudioFocusRequest.Builder(AudioManager.AUDIOFOCUS_GAIN)
                    .setAudioAttributes(attributes).setOnAudioFocusChangeListener(focusListener).build();
            result = audio.requestAudioFocus(focusRequest);
        } else result = audio.requestAudioFocus(focusListener, AudioManager.STREAM_MUSIC, AudioManager.AUDIOFOCUS_GAIN);
        audioFocused = result == AudioManager.AUDIOFOCUS_REQUEST_GRANTED;
        requestingFocus = audioFocused;
    }

    private void abandonFocus() {
        if (!requestingFocus || audio == null) return;
        requestingFocus = false;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O && focusRequest != null) audio.abandonAudioFocusRequest(focusRequest);
        else audio.abandonAudioFocus(focusListener);
        focusRequest = null;
    }

    @Override public void onMainPause() {
        if (storyVibrator != null) {
            storyVibrator.cancel();
            storyVibrator = null;
        }
        abandonFocus();
        audio = null;
    }

    @UsedByGodot public boolean hasAudioFocus() { return audioFocused; }

    @UsedByGodot public void playStoryHaptic(int[] milliseconds, int[] amplitudes, String controllerName, boolean controllerOnly) {
        Activity activity = getActivity();
        if (activity == null || milliseconds.length == 0 || milliseconds.length != amplitudes.length) return;
        activity.runOnUiThread(() -> {
            if (activity.isFinishing() || activity.isDestroyed()) return;
            Vibrator controller = controllerOnly || !controllerName.isEmpty() ? storyController(controllerName) : null;
            playStoryWaveform(controller == null && !controllerOnly ? storyVibrator : controller, milliseconds, amplitudes);
        });
    }

    private static Vibrator storyController(String name) {
        Vibrator soleController = null;
        int controllers = 0;
        for (int id : InputDevice.getDeviceIds()) {
            InputDevice device = InputDevice.getDevice(id);
            if (device == null || (!device.supportsSource(InputDevice.SOURCE_GAMEPAD) &&
                    !device.supportsSource(InputDevice.SOURCE_JOYSTICK))) continue;
            controllers++;
            Vibrator vibrator = Build.VERSION.SDK_INT >= Build.VERSION_CODES.S
                    ? device.getVibratorManager().getDefaultVibrator() : device.getVibrator();
            if (vibrator == null || !vibrator.hasVibrator()) continue;
            if (device.getName().equalsIgnoreCase(name)) return vibrator;
            soleController = vibrator;
        }
        // Godot may give a pad its standardized name instead of the OS name.
        return controllers == 1 ? soleController : null;
    }

    private static void playStoryWaveform(Vibrator vibrator, int[] milliseconds, int[] amplitudes) {
        if (vibrator == null || !vibrator.hasVibrator()) return;
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O && vibrator.hasAmplitudeControl()) {
            long[] timings = new long[milliseconds.length];
            for (int index = 0; index < timings.length; index++) timings[index] = milliseconds[index];
            vibrator.vibrate(VibrationEffect.createWaveform(timings, amplitudes, -1));
            return;
        }

        // The legacy format alternates off and on, beginning with an off interval.
        long[] timings = new long[milliseconds.length + 1];
        int last = 0;
        for (int index = 0; index < milliseconds.length; index++) {
            if ((amplitudes[index] > 0) != (last % 2 == 1)) last++;
            timings[last] += milliseconds[index];
        }
        vibrator.vibrate(java.util.Arrays.copyOf(timings, last + 1), -1);
    }

    @UsedByGodot public String buildLabel() {
        Activity activity = getActivity();
        if (activity == null) return "";
        try {
            PackageInfo info = activity.getPackageManager().getPackageInfo(activity.getPackageName(), 0);
            long code = Build.VERSION.SDK_INT >= Build.VERSION_CODES.P ? info.getLongVersionCode() : info.versionCode;
            return info.versionName + " · Build " + code;
        } catch (android.content.pm.PackageManager.NameNotFoundException error) { return ""; }
    }

    @UsedByGodot public String pollResult() {
        String item = results.poll();
        return item == null ? "" : item;
    }

    @UsedByGodot public boolean isPowerSaveMode() {
        Activity activity = getActivity();
        if (activity == null) return false;
        PowerManager power = (PowerManager) activity.getSystemService(Context.POWER_SERVICE);
        return power != null && power.isPowerSaveMode();
    }

    @UsedByGodot public void openDocument(String request, String path, long limit) {
        launch(new Request(request, path, limit, Mode.OPEN), new Intent(Intent.ACTION_OPEN_DOCUMENT)
                .addCategory(Intent.CATEGORY_OPENABLE).setType("*/*"));
    }

    @UsedByGodot public void openGameArchive() {
        launch(new Request("game_archive", "", 0, Mode.ARCHIVE), new Intent(Intent.ACTION_OPEN_DOCUMENT)
                .addCategory(Intent.CATEGORY_OPENABLE).setType("*/*"));
    }

    @UsedByGodot public void createDocument(String request, String path) {
        Request operation = new Request(request, path, Long.MAX_VALUE, Mode.CREATE);
        if (!operation.file.isFile() || !operation.file.canRead()) {
            result(operation, "error", "The save was not available to export.");
            return;
        }
        launch(operation, new Intent(Intent.ACTION_CREATE_DOCUMENT).addCategory(Intent.CATEGORY_OPENABLE)
                .setType("application/octet-stream").putExtra(Intent.EXTRA_TITLE, operation.file.getName()));
    }

    @UsedByGodot public void previewPdf(String path, String title) {
        Activity activity = getActivity();
        if (activity == null) return;
        activity.runOnUiThread(() -> {
            try { new Wa2PdfDialog(activity, new File(path), title); }
            catch (IOException | RuntimeException error) {
                new AlertDialog.Builder(activity).setTitle(title).setMessage("This PDF could not be opened.")
                        .setPositiveButton("Close", null).show();
            }
        });
    }

    @UsedByGodot public void openTree(String path) {
        launch(new Request("game", path, Long.MAX_VALUE, Mode.TREE), new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE));
    }

    private void launch(Request operation, Intent intent) {
        if (!pending.compareAndSet(null, operation)) {
            result(operation, "error", "Close the current file picker or wait for the import to finish.");
            return;
        }
        Activity activity = getActivity();
        if (activity == null) {
            finish(operation, "error", "The Android file picker is unavailable.");
            return;
        }
        activity.runOnUiThread(() -> {
            try { activity.startActivityForResult(intent, PICKER); }
            catch (ActivityNotFoundException | SecurityException error) {
                finish(operation, "error", "The Android file picker could not open.");
            }
        });
    }

    @Override public void onMainActivityResult(int requestCode, int resultCode, Intent data) {
        if (requestCode != PICKER) return;
        Request operation = pending.get();
        if (operation == null) return;
        Uri uri = data == null ? null : data.getData();
        if (resultCode != Activity.RESULT_OK || uri == null) {
            finish(operation, "cancel", "");
            return;
        }
        Activity activity = getActivity();
        if (activity == null) {
            finish(operation, "error", "The Android file picker closed before returning a file.");
            return;
        }
        ContentResolver resolver = activity.getContentResolver();
        worker.execute(() -> copySelection(resolver, operation, uri));
    }

    private void copySelection(ContentResolver resolver, Request operation, Uri uri) {
        File partial = new File(operation.file.getPath() + ".part");
        try {
            switch (operation.mode) {
                case TREE: copyTree(resolver, uri, operation.file); break;
                case ARCHIVE:
                    try (ParcelFileDescriptor file=resolver.openFileDescriptor(uri,"r")) {
                        if(file==null)throw new IOException("The selected ZIP could not be opened.");
                        try { Os.lseek(file.getFileDescriptor(),0,OsConstants.SEEK_SET); }
                        catch(ErrnoException error) { throw new IOException("Download the ZIP to your device and select the local copy.",error); }
                        finish(operation,"done",Integer.toString(file.detachFd()));
                    }
                    return;
                case OPEN:
                    requireSpace(operation.file.getParentFile(), 0);
                    try (InputStream input = resolver.openInputStream(uri);
                         FileOutputStream output = new FileOutputStream(partial)) {
                        transfer(input, output, operation.limit, operation.file.getParentFile());
                        output.getFD().sync();
                    }
                    if (!partial.renameTo(operation.file)) throw new IOException("Could not publish the imported document.");
                    break;
                case CREATE:
                    try (InputStream input = new FileInputStream(operation.file);
                         OutputStream output = resolver.openOutputStream(uri, "wt")) {
                        transfer(input, output, operation.limit, null);
                    }
                    break;
            }
            finish(operation, "done", "");
        } catch (IOException | RuntimeException error) {
            if (operation.mode == Mode.TREE) remove(operation.file);
            else if (operation.mode == Mode.OPEN) remove(partial);
            String message = error instanceof IOException ? error.getMessage() : "Android could not access the selected item. Choose a local file or folder and retry.";
            finish(operation, "error", message);
        }
    }

    private static void copyTree(ContentResolver resolver, Uri tree, File root) throws IOException {
        ArrayList<Entry> files = new ArrayList<>();
        listTree(resolver, tree, DocumentsContract.getTreeDocumentId(tree), root, files, new HashSet<>(), 0);
        if (files.isEmpty()) throw new IOException("There are no supported game files in that folder.");
        long bytes = 0;
        for (Entry entry : files) {
            if (entry.size > Long.MAX_VALUE - bytes) throw new IOException("The selected game folder is too large.");
            bytes += entry.size;
        }
        requireSpace(root.getParentFile(), bytes);
        for (Entry entry : files) {
            File parent = entry.destination.getParentFile();
            if (!parent.isDirectory() && !parent.mkdirs()) throw new IOException("Could not create the import folder.");
            try (InputStream input = resolver.openInputStream(entry.uri);
                 FileOutputStream output = new FileOutputStream(entry.destination)) {
                long copied = transfer(input, output, Long.MAX_VALUE, parent);
                if (entry.size > 0 && entry.size != copied) throw new IOException("A game file changed or was only partly copied. Select the folder again.");
                output.getFD().sync();
            }
        }
    }

    private static void listTree(ContentResolver resolver, Uri tree, String id, File parent,
                                 ArrayList<Entry> files, Set<String> visited, int depth) throws IOException {
        if (depth > 12) throw new IOException("Select the prepared game folder itself.");
        if (visited.size() >= 4096 || !visited.add(id)) throw new IOException("The provider returned too many or duplicate folders.");
        Uri children = DocumentsContract.buildChildDocumentsUriUsingTree(tree, id);
        HashSet<String> names = new HashSet<>();
        try (Cursor cursor = resolver.query(children, DOCUMENT_COLUMNS, null, null, null)) {
            if (cursor == null) throw new IOException("The selected folder could not be read.");
            while (cursor.moveToNext()) {
                String name = cursor.getString(1);
                if (name == null || name.isEmpty() || name.startsWith(".") || name.indexOf('/') >= 0 || name.indexOf('\\') >= 0) continue;
                String folded = name.toLowerCase(Locale.ROOT);
                if (Document.MIME_TYPE_DIR.equals(cursor.getString(2))) {
                    if (folded.equals("sav") || folded.equals("saves") || folded.equals("recovery")) continue;
                    if (!names.add(folded)) throw new IOException("The game folder contains duplicate names with different capitalization.");
                    listTree(resolver, tree, cursor.getString(0), new File(parent, name), files, visited, depth + 1);
                } else {
                    int dot = folded.lastIndexOf('.');
                    if (!folded.equals("subtitles") && (dot < 0 || !GAME_EXTENSIONS.contains(folded.substring(dot + 1)))) continue;
                    if (!names.add(folded)) throw new IOException("The game folder contains duplicate names with different capitalization.");
                    if (files.size() >= 20_000) throw new IOException("The selected folder contains too many files. Select the prepared game folder itself.");
                    Uri document = DocumentsContract.buildDocumentUriUsingTree(tree, cursor.getString(0));
                    files.add(new Entry(document, new File(parent, name), Math.max(0, cursor.getLong(3))));
                }
            }
        }
    }

    private static void requireSpace(File folder, long bytes) throws IOException {
        long available = new StatFs(folder.getPath()).getAvailableBytes();
        if (available - FREE_MARGIN < bytes)
            throw new IOException(String.format(Locale.getDefault(),
                    "Not enough internal storage to import. Needs %.2f GB free at this step. Available %.2f GB.",
                    (bytes + (double)FREE_MARGIN) / 1_000_000_000, available / 1_000_000_000.0));
    }

    private static long transfer(InputStream source, OutputStream destination, long limit, File disk) throws IOException {
        if (source == null || destination == null) throw new IOException("The selected file could not be opened.");
        var input = new BufferedInputStream(source, BUFFER_SIZE);
        var output = new BufferedOutputStream(destination, BUFFER_SIZE);
        byte[] buffer = new byte[BUFFER_SIZE];
        long total = 0;
        long nextCheck = 0;
        for (int read; (read = input.read(buffer)) != -1;) {
            if (read > limit - total) throw new IOException("The selected file exceeds the size limit.");
            if (disk != null && total >= nextCheck) {
                requireSpace(disk, read);
                nextCheck = total + FREE_MARGIN;
            }
            output.write(buffer, 0, read);
            total += read;
        }
        output.flush();
        return total;
    }

    private static void remove(File file) {
        File[] children = file.listFiles();
        if (children != null) for (File child : children) remove(child);
        file.delete();
    }

    private void finish(Request operation, String status, String message) {
        pending.compareAndSet(operation, null);
        result(operation, status, message);
    }

    private void result(Request operation, String status, String message) {
        try {
            results.add(new JSONObject().put("request", operation.id).put("status", status)
                    .put("path", operation.file.getPath()).put("message", message == null ? "" : message).toString());
        } catch (JSONException error) { throw new IllegalStateException(error); }
    }
}
