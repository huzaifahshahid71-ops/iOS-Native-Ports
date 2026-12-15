package dev.ttyd.port.bridge;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.ClipData;
import android.content.ComponentName;
import android.content.Intent;
import android.content.UriPermission;
import android.net.Uri;
import android.os.Bundle;
import android.util.TypedValue;
import android.view.View;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;

import java.text.DateFormat;
import java.util.Date;
import java.util.List;

/**
 * The bridge's one screen: the old Paper Cut (JP) or (EU) app's saves, settings and the rest of its folder moved
 * into the universal app (dev.ttyd.port.us), which copies and checks everything (MoveImportActivity there).
 * Nothing here is changed. Only after the universal app says the move finished checked (its result, and its
 * MoveStatusProvider on later opens) is uninstalling this app offered, with a word that it deletes this copy.
 */
public class BridgeActivity extends Activity {
    static final String UNIVERSAL = "dev.ttyd.port.us";
    static final int MOVE = 1;

    private LinearLayout col;
    private String from, name;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        from = getString(R.string.bridge_from);
        name = getString(R.string.app_name);
        int pad = dp(20);
        ScrollView scroll = new ScrollView(this);
        col = new LinearLayout(this);
        col.setOrientation(LinearLayout.VERTICAL);
        col.setPadding(pad, pad, pad, pad);
        scroll.addView(col);
        setContentView(scroll);
    }

    @Override
    protected void onResume() {
        super.onResume();
        refresh();
    }

    private int dp(int v) { return Math.round(v * getResources().getDisplayMetrics().density); }

    private void text(String s, int sp) {
        TextView t = new TextView(this);
        t.setText(s);
        t.setTextSize(TypedValue.COMPLEX_UNIT_SP, sp);
        t.setPadding(0, 0, 0, dp(12));
        col.addView(t);
    }

    private void button(String label, View.OnClickListener click) {
        Button b = new Button(this);
        b.setText(label);
        b.setAllCaps(false);
        b.setOnClickListener(click);
        col.addView(b);
    }

    private boolean universalInstalled() {
        try {
            getPackageManager().getPackageInfo(UNIVERSAL, 0);
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    /** The universal app's word on the move from here: null when it can't say (too old, or not asked yet). */
    private Bundle status() {
        try {
            return getContentResolver().call(Uri.parse("content://" + UNIVERSAL + ".movestatus"), "status", from, null);
        } catch (Exception e) {
            return null;
        }
    }

    private void refresh() {
        col.removeAllViews();
        text("Move to Paper Cut", 22);
        if (!universalInstalled()) {
            text("Paper Cut is one app for every release now. Install it first: the release's "
                    + "papercut-<version>-android-arm64.apk. Then open " + name + " again to move your saves and "
                    + "settings into it.\n\nNothing here is changed or removed.", 16);
            button("Close", v -> finish());
            return;
        }
        Bundle s = status();
        if (s == null && getPackageManager().resolveContentProvider(UNIVERSAL + ".movestatus", 0) == null) {
            text("The Paper Cut on this device is too old to take the move. Update it to the release's "
                    + "papercut-<version>-android-arm64.apk, then open " + name + " again.", 16);
            button("Close", v -> finish());
            return;
        }
        if (s != null && s.getBoolean("imported")) {
            String when = s.getLong("time") > 0
                    ? DateFormat.getDateTimeInstance().format(new Date(s.getLong("time"))) : "";
            text("Your saves and settings are in Paper Cut (moved " + when + ", " + s.getInt("files")
                    + " files, each checked). Open Paper Cut and play once to see them there.", 16);
            text("When you have, you can uninstall " + name + ". Uninstalling it deletes its copy of your saves, so "
                    + "keep it until you've played in Paper Cut.", 16);
            button("Open Paper Cut", v -> openUniversal());
            button("Move again", v -> confirmMove());
            button("Uninstall " + name, v -> confirmUninstall());
            return;
        }
        text("Paper Cut is one app for every release now. This moves " + name + "'s saves, settings and the rest "
                + "of its files into it: they are copied and checked there first. Nothing here is changed or "
                + "removed, so you can always come back.", 16);
        button("Move to Paper Cut", v -> move());
        button("Close", v -> finish());
    }

    private void confirmMove() {
        new AlertDialog.Builder(this)
                .setMessage("Move again? Paper Cut asks before replacing anything it has, and keeps a backup.")
                .setPositiveButton("Move again", (d, w) -> move())
                .setNegativeButton("Cancel", null)
                .show();
    }

    private void move() {
        Intent i = new Intent();
        i.setComponent(new ComponentName(UNIVERSAL, "dev.ttyd.port.MoveImportActivity"));
        i.putExtra("from", from);
        // the disc images picked in here (lasting read access): passed on, so the disc stays linked there
        List<UriPermission> held = getContentResolver().getPersistedUriPermissions();
        ClipData clip = null;
        for (UriPermission p : held) {
            if (!p.isReadPermission()) {
                continue;
            }
            if (clip == null) {
                clip = ClipData.newRawUri("discs", p.getUri());
            } else {
                clip.addItem(new ClipData.Item(p.getUri()));
            }
        }
        if (clip != null) {
            i.setClipData(clip);
            i.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION);
        }
        try {
            startActivityForResult(i, MOVE);
        } catch (Exception e) {
            new AlertDialog.Builder(this).setMessage("Paper Cut's move screen didn't open (" + e.getMessage()
                    + "). Update Paper Cut and try again.").setPositiveButton("OK", null).show();
        }
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        // (refresh() runs in onResume: the universal app's own status says whether it finished checked)
    }

    private void openUniversal() {
        Intent i = getPackageManager().getLaunchIntentForPackage(UNIVERSAL);
        if (i != null) {
            startActivity(i);
        }
    }

    private void confirmUninstall() {
        new AlertDialog.Builder(this)
                .setTitle("Uninstall " + name + "?")
                .setMessage("This deletes " + name + "'s own copy of your saves and settings. Paper Cut has its "
                        + "checked copy. If you haven't played in Paper Cut yet, keep " + name + " until you have.")
                .setPositiveButton("Uninstall", (d, w) -> {
                    Intent i = new Intent(Intent.ACTION_DELETE, Uri.parse("package:" + getPackageName()));
                    startActivity(i);
                })
                .setNegativeButton("Keep it", null)
                .show();
    }
}
