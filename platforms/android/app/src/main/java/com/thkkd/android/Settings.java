package com.thkkd.android;

import android.app.AlertDialog;
import android.content.SharedPreferences;
import android.view.Gravity;
import android.graphics.Typeface;
import android.view.Window;
import android.graphics.Color;
import android.content.res.ColorStateList;
import android.graphics.drawable.ColorDrawable;
import android.graphics.drawable.GradientDrawable;
import android.graphics.drawable.RippleDrawable;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.SeekBar;
import android.widget.Switch;
import android.widget.TextView;

final class Settings {
    private static final String[] KEYS = {"high_refresh", "always_hitbox", "music_enabled", "sensitivity", "slow_toggle", "unlimited_touch", "double_tap_bomb"};
    private final ThkkdActivity owner;
    private final SharedPreferences prefs;
    private final int spacing;
    private AlertDialog panel;

    Settings(ThkkdActivity owner, SharedPreferences prefs) {
        this.owner = owner;
        this.prefs = prefs;
        spacing = Math.round(12 * owner.getResources().getDisplayMetrics().density);
    }

    static void apply(SharedPreferences prefs) {
        for (int i = 0; i < KEYS.length; ++i) {
            int value = i == 3 ? prefs.getInt(KEYS[i], 100) : (prefs.getBoolean(KEYS[i], true) ? 1 : 0);
            ThkkdActivity.nativeSetOption(i, value);
        }
    }

    private GradientDrawable surface(int fill, int stroke, float radius) {
        GradientDrawable drawable = new GradientDrawable();
        drawable.setColor(fill);
        drawable.setCornerRadius(radius * spacing);
        drawable.setStroke(1, stroke);
        return drawable;
    }

    private TextView text(String label, int size, int color) {
        TextView view = new TextView(owner);
        view.setText(label);
        view.setTextSize(size);
        view.setTextColor(color);
        view.setGravity(Gravity.CENTER_VERTICAL);
        view.setTypeface(Typeface.create("sans-serif-medium", Typeface.NORMAL));
        return view;
    }

    private LinearLayout column(LinearLayout row, String title) {
        LinearLayout col = new LinearLayout(owner);
        col.setOrientation(LinearLayout.VERTICAL);
        col.setPadding(spacing, spacing, spacing, spacing);
        col.setBackground(surface(0xff111925, 0x284d627a, .65f));
        TextView heading = text(title, 14, 0xffb6cbd7);
        heading.setLetterSpacing(.1f);
        col.addView(heading, -1, spacing * 2);
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(0, -1, 1f);
        if (row.getChildCount() > 0) params.leftMargin = spacing;
        row.addView(col, params);
        return col;
    }

    private void option(LinearLayout col, int id, String label) {
        Switch view = new Switch(owner);
        view.setText(label);
        view.setTextSize(14);
        view.setTextColor(0xffecf3fb);
        view.setShowText(false);
        view.setMinHeight(spacing * 7 / 2);
        view.setSwitchPadding(spacing / 2);
        int[][] states = {{android.R.attr.state_checked}, {}};
        view.setThumbTintList(new ColorStateList(states, new int[]{0xffd8e2df, 0xffb0bfcb}));
        view.setTrackTintList(new ColorStateList(states, new int[]{0xff536f7e, 0xff395065}));
        view.setChecked(prefs.getBoolean(KEYS[id], true));
        view.setOnCheckedChangeListener((v, enabled) -> {
            prefs.edit().putBoolean(KEYS[id], enabled).apply();
            ThkkdActivity.nativeSetOption(id, enabled ? 1 : 0);
        });
        col.addView(view, -1, -2);
    }

    private TextView button(String label, boolean primary) {
        TextView view = text(label, 14, primary ? 0xff172435 : 0xffe0edf7);
        view.setGravity(Gravity.CENTER);
        view.setPadding(spacing, 0, spacing, 0);
        view.setBackground(new RippleDrawable(ColorStateList.valueOf(0x38c8fffb),
            surface(primary ? 0xffd8e2df : 0xff1a2636, primary ? 0x00d8e2df : 0xff334454, .52f), null));
        return view;
    }

    private void action(LinearLayout col, String label, Runnable task) {
        TextView view = button(label, false);
        view.setOnClickListener(v -> { panel.dismiss(); task.run(); });
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(-1, spacing * 7 / 2);
        params.topMargin = spacing / 2;
        col.addView(view, params);
    }

    void show() {
        LinearLayout body = new LinearLayout(owner);
        body.setOrientation(LinearLayout.VERTICAL);
        body.setPadding(spacing * 3 / 2, spacing, spacing * 3 / 2, spacing * 3 / 2);
        body.setBackground(surface(0xff0b1320, 0xff334454, 1.1f));
        LinearLayout header = new LinearLayout(owner);
        header.setGravity(Gravity.CENTER_VERTICAL);
        TextView title = text("游戏设置", 21, Color.WHITE);
        title.setTypeface(Typeface.SERIF);
        title.setLetterSpacing(.1f);
        header.addView(title, new LinearLayout.LayoutParams(0, -2, 1f));
        TextView done = button("返回游戏", true);
        done.setOnClickListener(v -> panel.dismiss());
        header.addView(done, -2, spacing * 7 / 2);
        body.addView(header, -1, spacing * 9 / 2);

        LinearLayout row = new LinearLayout(owner);
        row.setPadding(0, spacing / 2, 0, 0);
        LinearLayout display = column(row, "画面与声音");
        option(display, 0, "高刷新率");
        option(display, 1, "判定点常显");
        option(display, 2, "背景音乐");
        action(display, "导入并播放录像", () -> owner.pick(true));
        action(display, "重新导入资源", () -> owner.pick(false));
        LinearLayout controls = column(row, "触控");
        option(controls, 4, "点按切换低速");
        option(controls, 5, "移动不限速");
        option(controls, 6, "双击使用符卡");
        TextView label = text("", 13, 0xffc4d8e5);
        controls.addView(label, -1, spacing * 3 / 2);
        SeekBar gain = new SeekBar(owner);
        gain.setMax(200);
        int current = prefs.getInt(KEYS[3], 100);
        gain.setProgress(current - 100);
        label.setText("灵敏度  " + current + "%");
        gain.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            public void onProgressChanged(SeekBar bar, int value, boolean user) {
                label.setText("灵敏度  " + (100 + value) + "%");
                ThkkdActivity.nativeSetOption(3, value + 100);
            }
            public void onStartTrackingTouch(SeekBar bar) {}
            public void onStopTrackingTouch(SeekBar bar) {
                prefs.edit().putInt(KEYS[3], bar.getProgress() + 100).apply();
            }
        });
        controls.addView(gain, -1, spacing * 2);
        action(controls, "自定义按键位置", () -> ThkkdActivity.nativeTriggerAction(3));
        action(controls, "重开当前面", () -> ThkkdActivity.nativeTriggerAction(0));
        ScrollView scroll = new ScrollView(owner);
        scroll.addView(row);
        body.addView(scroll, -1, -2);
        panel = new AlertDialog.Builder(owner).setView(body).create();
        panel.setOnDismissListener(d -> ThkkdActivity.nativeTriggerAction(4));
        Window win = panel.getWindow();
        win.setBackgroundDrawable(new ColorDrawable(Color.TRANSPARENT));
        panel.show();
        int width = owner.getResources().getDisplayMetrics().widthPixels;
        win.setLayout(Math.min(width * 94 / 100, spacing * 52), -2);
    }
}
