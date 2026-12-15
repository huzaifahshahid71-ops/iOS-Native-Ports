// SPDX-License-Identifier: Apache-2.0
package org.wa2player.android;

import android.app.Activity;
import android.app.Dialog;
import android.graphics.Bitmap;
import android.graphics.Color;
import android.graphics.pdf.PdfRenderer;
import android.os.ParcelFileDescriptor;
import android.view.Gravity;
import android.view.ViewGroup;
import android.view.Window;
import android.widget.Button;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.TextView;

import java.io.File;
import java.io.IOException;

final class Wa2PdfDialog {
    private final Activity activity;
    private final String key;
    private final PdfRenderer pdf;
    private final Dialog dialog;
    private final ImageView image;
    private final TextView counter;
    private final Button previous;
    private final Button next;
    private int index;
    private Bitmap bitmap;

    Wa2PdfDialog(Activity activity, File file, String title) throws IOException {
        this.activity = activity;
        key = file.getPath().replaceFirst("^.*?/Wa2SC/", "");
        ParcelFileDescriptor descriptor = ParcelFileDescriptor.open(file, ParcelFileDescriptor.MODE_READ_ONLY);
        try { pdf = new PdfRenderer(descriptor); }
        catch (IOException | RuntimeException error) { descriptor.close(); throw error; }
        if (pdf.getPageCount() == 0) {
            pdf.close();
            throw new IOException("This PDF has no pages.");
        }
        dialog = new Dialog(activity);
        dialog.requestWindowFeature(Window.FEATURE_NO_TITLE);
        var layout = new LinearLayout(activity);
        layout.setOrientation(LinearLayout.VERTICAL);
        layout.setBackgroundColor(Color.rgb(14, 23, 30));
        var label = new TextView(activity);
        label.setText(title);
        label.setTextSize(18);
        label.setTextColor(Color.WHITE);
        label.setGravity(Gravity.CENTER);
        layout.addView(label);
        image = new ImageView(activity);
        image.setScaleType(ImageView.ScaleType.FIT_CENTER);
        image.setContentDescription(title);
        layout.addView(image, new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, 0, 1));
        var controls = new LinearLayout(activity);
        controls.setGravity(Gravity.CENTER);
        layout.addView(controls);
        previous = button(controls, "Previous");
        previous.setOnClickListener(view -> showPage(index - 1));
        counter = new TextView(activity);
        counter.setTextColor(Color.WHITE);
        counter.setGravity(Gravity.CENTER);
        controls.addView(counter);
        next = button(controls, "Next");
        next.setOnClickListener(view -> showPage(index + 1));
        button(controls, "Close").setOnClickListener(view -> dialog.dismiss());
        dialog.setContentView(layout);
        dialog.setOnDismissListener(unused -> {
            image.setImageDrawable(null);
            if (bitmap != null) bitmap.recycle();
            pdf.close();
        });
        index = activity.getSharedPreferences("wa2-pdf", Activity.MODE_PRIVATE).getInt(key, 0);
        dialog.show();
        dialog.getWindow().setLayout(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT);
        showPage(index);
    }

    private Button button(LinearLayout controls, String text) {
        var control = new Button(activity);
        control.setText(text);
        controls.addView(control);
        return control;
    }

    private void showPage(int page) {
        int selected = Math.max(0, Math.min(pdf.getPageCount() - 1, page));
        try (PdfRenderer.Page view = pdf.openPage(selected)) {
            float scale = 1600f / Math.max(view.getWidth(), view.getHeight());
            Bitmap rendered = Bitmap.createBitmap(Math.max(1, Math.round(view.getWidth() * scale)),
                    Math.max(1, Math.round(view.getHeight() * scale)), Bitmap.Config.ARGB_8888);
            rendered.eraseColor(Color.WHITE);
            try { view.render(rendered, null, null, PdfRenderer.Page.RENDER_MODE_FOR_DISPLAY); }
            catch (RuntimeException error) { rendered.recycle(); throw error; }
            image.setImageBitmap(rendered);
            if (bitmap != null) bitmap.recycle();
            bitmap = rendered;
        } catch (RuntimeException error) {
            counter.setText("Page could not be opened");
            return;
        }
        index = selected;
        counter.setText((index + 1) + " / " + pdf.getPageCount());
        previous.setEnabled(index > 0);
        next.setEnabled(index + 1 < pdf.getPageCount());
        activity.getSharedPreferences("wa2-pdf", Activity.MODE_PRIVATE).edit().putInt(key, index).apply();
    }
}
