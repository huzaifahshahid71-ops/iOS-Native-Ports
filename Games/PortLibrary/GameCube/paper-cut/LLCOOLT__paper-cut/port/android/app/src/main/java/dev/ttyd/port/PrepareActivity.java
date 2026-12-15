package dev.ttyd.port;

import android.app.Activity;
import android.content.Intent;
import android.content.res.ColorStateList;
import android.graphics.BitmapFactory;
import android.graphics.Color;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.view.Gravity;
import android.view.View;
import android.view.Window;
import android.view.WindowManager;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.ProgressBar;
import android.widget.TextView;
import java.io.File;
import java.io.InputStream;
import java.nio.charset.StandardCharsets;
import java.util.Locale;

/**
 * The app's first screen: what has to happen to the player's data before the game reads it (AppData.atStart:
 * a journal finished, a restore asked for, the first start's whole-folder backup) runs here on a thread of its own,
 * with a screen saying so and how far it is, never a blank screen; then the game (TtydActivity) with this start's
 * intent. With nothing to do it only passes the start on (translucent: nothing shows). The game starts only after
 * that work has finished and the backup has been read back whole, so nothing touches the data before it.
 */
public class PrepareActivity extends Activity {
    private static volatile boolean sDone; // (once a process: the game's own later starts skip this)

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        if (sDone || !AppData.needsWork(this)) {
            sDone = true;
            go();
            return;
        }
        final int lang = language();
        final float dp = getResources().getDisplayMetrics().density;
        final int w = getResources().getDisplayMetrics().widthPixels, h = getResources().getDisplayMetrics().heightPixels;
        final boolean latin = lang != 5 && lang != 7 && lang != 10 && lang != 11; // (Fredoka has no Cyrillic, CJK)
        Typeface bold = latin ? font("Fredoka-Bold.ttf") : null, medium = latin ? font("Fredoka-Medium.ttf") : null;

        FrameLayout root = new FrameLayout(this);
        root.setBackgroundColor(Color.rgb(24, 14, 34)); // the stage, dark
        int curtain = Math.max(w, h) * 7 / 100;
        View left = new View(this), right = new View(this);
        left.setBackgroundColor(Color.rgb(196, 32, 42));
        right.setBackgroundColor(Color.rgb(196, 32, 42));
        root.addView(left, new FrameLayout.LayoutParams(curtain, FrameLayout.LayoutParams.MATCH_PARENT, Gravity.START));
        root.addView(right, new FrameLayout.LayoutParams(curtain, FrameLayout.LayoutParams.MATCH_PARENT, Gravity.END));

        LinearLayout card = new LinearLayout(this); // the paper card
        card.setOrientation(LinearLayout.VERTICAL);
        card.setGravity(Gravity.CENTER_HORIZONTAL);
        GradientDrawable paper = new GradientDrawable();
        paper.setColor(Color.rgb(255, 247, 228));
        paper.setCornerRadius(18 * dp);
        paper.setStroke((int) (3 * dp), Color.rgb(190, 156, 116));
        card.setBackground(paper);
        card.setElevation(12 * dp);
        card.setPadding((int) (32 * dp), (int) (22 * dp), (int) (32 * dp), (int) (22 * dp));

        ImageView logo = new ImageView(this);
        try (InputStream in = getAssets().open("start_screen/logo.png")) {
            logo.setImageBitmap(BitmapFactory.decodeStream(in));
        } catch (Exception e) {
            logo.setVisibility(View.GONE);
        }
        logo.setClipToOutline(true);
        GradientDrawable round = new GradientDrawable();
        round.setCornerRadius(16 * dp);
        logo.setBackground(round);
        int logoSize = (int) (Math.min(84 * dp, Math.min(w, h) * 0.22f));
        card.addView(logo, new LinearLayout.LayoutParams(logoSize, logoSize));

        final TextView text = new TextView(this);
        text.setTextColor(Color.rgb(59, 36, 22));
        text.setTextSize(22);
        text.setGravity(Gravity.CENTER);
        if (bold != null) {
            text.setTypeface(bold);
        } else {
            text.setTypeface(Typeface.DEFAULT_BOLD);
        }
        text.setText(TEXT[lang][READY]);
        LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT);
        lp.topMargin = (int) (14 * dp);
        card.addView(text, lp);

        final ProgressBar bar = new ProgressBar(this, null, android.R.attr.progressBarStyleHorizontal);
        bar.setMax(100);
        bar.setProgressTintList(ColorStateList.valueOf(Color.rgb(196, 32, 42)));
        bar.setProgressBackgroundTintList(ColorStateList.valueOf(Color.rgb(232, 210, 172)));
        bar.setScaleY(2.5f);
        LinearLayout.LayoutParams bp = new LinearLayout.LayoutParams(LinearLayout.LayoutParams.MATCH_PARENT,
                (int) (12 * dp));
        bp.topMargin = (int) (16 * dp);
        card.addView(bar, bp);

        TextView note = new TextView(this);
        note.setTextColor(Color.rgb(108, 80, 58));
        note.setTextSize(15);
        note.setGravity(Gravity.CENTER);
        if (medium != null) {
            note.setTypeface(medium);
        }
        note.setText(TEXT[lang][NOTE]);
        LinearLayout.LayoutParams np = new LinearLayout.LayoutParams(LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.WRAP_CONTENT);
        np.topMargin = (int) (14 * dp);
        card.addView(note, np);

        root.addView(card, new FrameLayout.LayoutParams(Math.max(w, h) * 6 / 10, FrameLayout.LayoutParams.WRAP_CONTENT,
                Gravity.CENTER));
        setContentView(root);
        final Handler ui = new Handler(Looper.getMainLooper());
        final Runnable tick = new Runnable() {
            @Override
            public void run() {
                if (sDone) {
                    go();
                    return;
                }
                String step = AppData.sStep;
                String want = TEXT[lang][step.equals("backup") ? BACKUP : step.equals("restore") ? RESTORE : READY];
                if (!want.contentEquals(text.getText())) {
                    text.setText(want);
                }
                bar.setProgress(AppData.sProgress);
                ui.postDelayed(this, 100);
            }
        };
        ui.post(tick);
        new Thread(() -> {
            try {
                AppData.atStart(getApplicationContext());
            } finally {
                sDone = true;
            }
        }, "papercut-prepare").start();
    }

    @Override
    public void onBackPressed() {
        // (the work goes on with or without this screen; leaving it only hides it)
        if (sDone) {
            super.onBackPressed();
        } else {
            moveTaskToBack(true);
        }
    }

    private void go() {
        if (isFinishing()) {
            return;
        }
        String warning = AppData.sStartWarning;
        if (warning != null) { // (the first start's backup not made: said now, and in Settings > Saves)
            AppData.sStartWarning = null;
            android.widget.Toast.makeText(getApplicationContext(), warning, android.widget.Toast.LENGTH_LONG).show();
        }
        Intent start = new Intent(getIntent());
        start.setClass(this, GameActivity.class);
        startActivity(start);
        overridePendingTransition(0, 0);
        finish();
    }

    /** Whether this process's prepare step has run (TtydActivity does it itself when started some other way). */
    static boolean done() { return sDone; }

    static void markDone() { sDone = true; }

    // --- the words, in the launcher's 12 languages (menu_language less one; the same table as iOS's,
    // port/include/port/start_screen_text.h) ---
    private static final int READY = 0, BACKUP = 1, RESTORE = 2, NOTE = 3;
    private static final String[] CODES = {"en", "de", "fr", "es", "it", "ja", "pt", "ru", "pl", "nl", "zh", "ko"};
    private static final String[][] TEXT = {
        {"Getting your saves ready...", "Backing up your saves before the update...", "Putting your backup back...",
         "Paper Cut starts by itself when this is done. Please keep it open."},
        {"Deine Spielstände werden vorbereitet...", "Deine Spielstände werden vor dem Update gesichert...",
         "Deine Sicherung wird zurückgespielt...", "Paper Cut startet danach von selbst. Bitte lass es geöffnet."},
        {"Préparation de tes sauvegardes...", "Sauvegarde de tes parties avant la mise à jour...",
         "Restauration de ta copie de sauvegarde...", "Paper Cut démarre tout seul ensuite. Garde-le ouvert."},
        {"Preparando tus partidas...", "Haciendo una copia de tus partidas antes de la actualización...",
         "Restaurando tu copia de seguridad...", "Paper Cut se abrirá solo al terminar. Déjalo abierto."},
        {"Preparazione dei salvataggi...", "Backup dei tuoi salvataggi prima dell'aggiornamento...",
         "Ripristino del tuo backup...", "Paper Cut si avvia da solo al termine. Tienilo aperto."},
        {"セーブデータを準備しています…", "アップデートの前にセーブデータをバックアップしています…",
         "バックアップを元に戻しています…", "終わると Paper Cut が自動で始まります。開いたままにしてください。"},
        {"Preparando seus saves...", "Fazendo backup dos seus saves antes da atualização...",
         "Restaurando seu backup...", "O Paper Cut abre sozinho quando terminar. Deixe-o aberto."},
        {"Готовим ваши сохранения...", "Делаем резервную копию сохранений перед обновлением...",
         "Восстанавливаем резервную копию...", "Paper Cut запустится сам, когда всё будет готово. Не закрывайте его."},
        {"Przygotowywanie zapisów...", "Tworzenie kopii zapasowej zapisów przed aktualizacją...",
         "Przywracanie kopii zapasowej...", "Paper Cut uruchomi się sam po zakończeniu. Nie zamykaj go."},
        {"Je opslagbestanden worden klaargezet...", "Je opslagbestanden worden geback-upt vóór de update...",
         "Je back-up wordt teruggezet...", "Paper Cut start vanzelf als dit klaar is. Laat het open."},
        {"正在准备你的存档…", "正在更新前备份你的存档…", "正在恢复你的备份…", "完成后 Paper Cut 会自动启动，请不要关闭。"},
        {"세이브 데이터를 준비하는 중…", "업데이트 전에 세이브 데이터를 백업하는 중…", "백업을 되돌리는 중…",
         "끝나면 Paper Cut이 자동으로 시작됩니다. 닫지 말아 주세요."},
    };

    /** settings.txt's menu_language (0 Auto, 1 English ... 12 Korean); Auto or none: the system's; else English. */
    private int language() {
        try {
            String all = new String(java.nio.file.Files.readAllBytes(new File(getFilesDir(), "settings.txt").toPath()),
                    StandardCharsets.UTF_8);
            for (String line : all.split("\n")) {
                if (line.startsWith("menu_language=")) {
                    int v = Integer.parseInt(line.substring(14).trim());
                    if (v >= 1 && v <= 12) {
                        return v - 1;
                    }
                }
            }
        } catch (Exception ignored) {
            // (no settings yet: the system's language)
        }
        String sys = Locale.getDefault().getLanguage();
        for (int i = 0; i < CODES.length; i++) {
            if (CODES[i].equals(sys)) {
                return i;
            }
        }
        return 0;
    }

    private Typeface font(String name) {
        try {
            return Typeface.createFromAsset(getAssets(), "start_screen/" + name);
        } catch (Exception e) {
            return null;
        }
    }
}
