package com.thkkd.android;

import android.app.AlertDialog;
import android.content.SharedPreferences;
import android.view.Gravity;
import android.view.View;
import android.view.ContextThemeWrapper;
import android.graphics.Typeface;
import android.view.Window;
import android.graphics.Color;
import android.content.res.ColorStateList;
import android.graphics.drawable.ColorDrawable;
import android.graphics.drawable.GradientDrawable;
import android.graphics.drawable.RippleDrawable;
import android.widget.AdapterView;
import android.widget.ArrayAdapter;
import android.widget.Spinner;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.SeekBar;
import android.widget.Switch;
import android.widget.TextView;

import org.json.JSONArray;
import org.json.JSONException;
import org.json.JSONObject;

import java.io.BufferedReader;
import java.io.File;
import java.io.IOException;
import java.io.InputStreamReader;
import java.nio.charset.StandardCharsets;
import java.util.HashMap;
import java.util.Map;
import java.util.stream.Collectors;

final class Settings {
    private final ThkkdActivity owner;
    private final SharedPreferences prefs;
    private final int spacing;
    private final JSONArray groups;
    private final Map<String, Object> values = new HashMap<>();
    private AlertDialog panel;
    private TextView title, done;
    private ScrollView scroll;
    private LinearLayout game;
    private boolean changed;

    Settings(ThkkdActivity owner, SharedPreferences prefs) {
        this.owner = owner;
        this.prefs = prefs;
        spacing = Math.round(12 * owner.getResources().getDisplayMetrics().density);
        try (BufferedReader reader = new BufferedReader(new InputStreamReader(
                owner.getAssets().open("settings.json"), StandardCharsets.UTF_8))) {
            groups = new JSONArray(reader.lines().collect(Collectors.joining()));
            Map<String, ?> saved = prefs.getAll();
            for (int i = 0; i < groups.length(); ++i) {
                JSONArray items = groups.getJSONObject(i).getJSONArray("items");
                for (int j = 0; j < items.length(); ++j) {
                    JSONObject item = items.getJSONObject(j);
                    if (!item.has("default")) continue;
                    String id = item.getString("id");
                    Object value = saved.get(key(id));
                    if (id.equals("mode") && value == null && saved.containsKey("unlimited_touch")) {
                        value = prefs.getBoolean("unlimited_touch", true) ? 1 : 0;
                    }
                    values.put(id, value != null ? value : item.get("default"));
                }
            }
        } catch (IOException | JSONException e) {
            throw new IllegalStateException(e);
        }
        apply();
    }

    private static String key(String id) {
        switch (id) {
            case "smooth": return "high_refresh";
            case "hitbox": return "always_hitbox";
            case "music": return "music_enabled";
            case "slowToggle": return "slow_toggle";
            case "doubleTapBomb": return "double_tap_bomb";
            case "gain": return "sensitivity";
            default: return id;
        }
    }

    private boolean enabled(String id) { return (boolean) values.get(id); }
    private int number(String id) { return (int) values.get(id); }

    private void set(String id, Object value) {
        if (value.equals(values.put(id, value))) return;
        SharedPreferences.Editor editor = prefs.edit();
        if (value instanceof Boolean) editor.putBoolean(key(id), (boolean) value);
        else editor.putInt(key(id), (int) value);
        if (id.equals("mode")) editor.remove("unlimited_touch");
        editor.apply();
        changed = true;
    }

    private void apply() {
        ThkkdActivity.nativeSetOptions(enabled("smooth"), enabled("hitbox"), enabled("music"),
            enabled("touch"), number("mode"), enabled("holdFire"), enabled("slowToggle"),
            enabled("doubleTapBomb"), number("gain"));
        changed = false;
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

    private Switch option(LinearLayout col, String id, String label) {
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
        view.setChecked(enabled(id));
        view.setOnCheckedChangeListener((v, checked) -> set(id, checked));
        col.addView(view, -1, -2);
        return view;
    }

    private void movement(LinearLayout parent, String label, JSONArray choices) {
        LinearLayout row = new LinearLayout(owner);
        row.setGravity(Gravity.CENTER_VERTICAL);
        row.addView(text(label, 14, 0xffecf3fb), new LinearLayout.LayoutParams(0, -2, 1));
        ContextThemeWrapper theme = new ContextThemeWrapper(owner, android.R.style.Theme_Material_Dialog_Alert);
        Spinner mode = new Spinner(theme, Spinner.MODE_DROPDOWN);
        String[] names = new String[choices.length()];
        for (int i = 0; i < names.length; ++i) names[i] = choices.optString(i);
        ArrayAdapter<String> adapter = new ArrayAdapter<>(theme, android.R.layout.simple_spinner_item, names);
        adapter.setDropDownViewResource(android.R.layout.simple_spinner_dropdown_item);
        mode.setAdapter(adapter);
        mode.setSelection(number("mode"));
        mode.setOnItemSelectedListener(new AdapterView.OnItemSelectedListener() {
            public void onItemSelected(AdapterView<?> view, View child, int index, long rowId) {
                set("mode", index);
            }
            public void onNothingSelected(AdapterView<?> view) {}
        });
        row.addView(mode, -2, -1);
        parent.addView(row, -1, spacing * 7 / 2);
    }

    private void sensitivity(LinearLayout parent, JSONObject item) {
        TextView label = text("", 13, 0xffc4d8e5);
        parent.addView(label, -1, spacing * 3 / 2);
        SeekBar gain = new SeekBar(owner);
        int min = item.optInt("min");
        gain.setMax(item.optInt("max") - min);
        gain.setProgress(number("gain") - min);
        String prefix = item.optString("label") + "  ";
        label.setText(prefix + number("gain") + "%");
        gain.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            public void onProgressChanged(SeekBar bar, int value, boolean user) {
                label.setText(prefix + (min + value) + "%");
                if (user && !bar.isPressed()) set("gain", min + value);
            }
            public void onStartTrackingTouch(SeekBar bar) {}
            public void onStopTrackingTouch(SeekBar bar) { set("gain", min + bar.getProgress()); }
        });
        parent.addView(gain, -1, spacing * 2);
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
        view.setOnClickListener(v -> task.run());
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(-1, spacing * 7 / 2);
        params.topMargin = spacing / 2;
        col.addView(view, params);
    }

    private void addGroup(LinearLayout row, JSONObject group) {
        LinearLayout col = column(row, group.optString("title"));
        JSONArray items = group.optJSONArray("items");
        for (int i = 0; i < items.length(); ++i) {
            JSONObject item = items.optJSONObject(i);
            String id = item.optString("id");
            String label = item.optString("label");
            switch (id) {
                case "play": action(col, label, () -> owner.documents.pick(Documents.REPLAY)); break;
                case "data": action(col, label, this::showData); break;
                case "restart": action(col, label, () -> { ThkkdActivity.nativeRestartStage(); close(); }); break;
                case "reimport": action(col, label, () -> owner.documents.pick(Documents.ASSETS)); break;
                case "edit": action(col, label, () -> { ThkkdActivity.nativeEditLayout(); close(); }); break;
                case "mode": movement(col, label, item.optJSONArray("choices")); break;
                case "gain": sensitivity(col, item); break;
                case "touch":
                    Switch touch = option(col, id, label);
                    LinearLayout options = new LinearLayout(owner);
                    options.setOrientation(LinearLayout.VERTICAL);
                    options.setVisibility(touch.isChecked() ? View.VISIBLE : View.GONE);
                    touch.setOnCheckedChangeListener((v, checked) -> {
                        set(id, checked);
                        options.setVisibility(checked ? View.VISIBLE : View.GONE);
                    });
                    col.addView(options, -1, -2);
                    col = options;
                    break;
                default: option(col, id, label);
            }
        }
    }

    void close() {
        if (panel != null) panel.dismiss();
        else ThkkdActivity.nativeSetModal(false);
    }

    private void switchPage(LinearLayout page) {
        title.setText(page == game ? "游戏设置" : "存档与录像");
        done.setText(page == game ? "返回游戏" : "返回设置");
        scroll.removeAllViews();
        scroll.addView(page);
        scroll.scrollTo(0, 0);
    }

    private void navigation() {
        if (scroll.getChildAt(0) == game) close();
        else switchPage(game);
    }

    private void rowButton(LinearLayout row, String label, Runnable task) {
        TextView b = button(label, false);
        b.setOnClickListener(view -> task.run());
        LinearLayout.LayoutParams params = new LinearLayout.LayoutParams(-2, spacing * 7 / 2);
        if (row.getChildCount() > 0) params.leftMargin = spacing / 2;
        row.addView(b, params);
    }

    private void showData() {
        LinearLayout list = new LinearLayout(owner);
        list.setOrientation(LinearLayout.VERTICAL);
        LinearLayout tools = new LinearLayout(owner);
        rowButton(tools, "导入存档", () -> owner.documents.pick(Documents.SAVES));
        rowButton(tools, "导出存档", () -> owner.documents.export(null));
        list.addView(tools, -1, -2);
        TextView hint = text("存档 ZIP 包含游戏进度、成绩和录像。也可导入原版存档文件。", 13, 0xffa4b4c5);
        hint.setPadding(0, spacing, 0, spacing);
        list.addView(hint);
        list.addView(text("录像", 15, 0xffb6cbd7));
        String[] replays = ThkkdActivity.nativeListReplays();
        if (replays.length == 0) list.addView(text("暂无录像", 14, 0xffa4b4c5));
        for (String path : replays) {
            LinearLayout row = new LinearLayout(owner);
            row.setGravity(Gravity.CENTER_VERTICAL);
            TextView name = text(new File(path).getName(), 14, 0xffecf3fb);
            row.addView(name, new LinearLayout.LayoutParams(0, -2, 1));
            rowButton(row, "播放", () -> { ThkkdActivity.nativeOpenReplay(path); close(); });
            rowButton(row, "导出", () -> owner.documents.export(path));
            rowButton(row, "删除", () -> owner.documents.remove(path, this::showData));
            row.setPadding(0, spacing / 2, 0, 0);
            list.addView(row);
        }
        switchPage(list);
    }

    void show() {
        LinearLayout body = new LinearLayout(owner);
        body.setOrientation(LinearLayout.VERTICAL);
        body.setPadding(spacing * 3 / 2, spacing, spacing * 3 / 2, spacing * 3 / 2);
        body.setBackground(surface(0xff0b1320, 0xff334454, 1.1f));
        LinearLayout header = new LinearLayout(owner);
        header.setGravity(Gravity.CENTER_VERTICAL);
        title = text("游戏设置", 21, Color.WHITE);
        title.setTypeface(Typeface.SERIF);
        title.setLetterSpacing(.1f);
        header.addView(title, new LinearLayout.LayoutParams(0, -2, 1f));
        done = button("返回游戏", true);
        done.setOnClickListener(v -> navigation());
        header.addView(done, -2, spacing * 7 / 2);
        body.addView(header, -1, spacing * 9 / 2);

        game = new LinearLayout(owner);
        game.setPadding(0, spacing / 2, 0, 0);
        for (int i = 0; i < groups.length(); ++i) addGroup(game, groups.optJSONObject(i));
        scroll = new ScrollView(owner);
        scroll.addView(game);
        body.addView(scroll, -1, -2);
        panel = new AlertDialog.Builder(owner).setView(body).create();
        panel.setOnKeyListener((d, key, event) -> {
            if (key != android.view.KeyEvent.KEYCODE_BACK) return false;
            if (event.getAction() == android.view.KeyEvent.ACTION_UP) navigation();
            return true;
        });
        panel.setOnDismissListener(d -> {
            if (changed) apply();
            panel = null;
            scroll = null;
            game = null;
            title = done = null;
            ThkkdActivity.nativeSetModal(false);
        });
        Window win = panel.getWindow();
        win.setBackgroundDrawable(new ColorDrawable(Color.TRANSPARENT));
        panel.show();
        int width = owner.getResources().getDisplayMetrics().widthPixels;
        win.setLayout(Math.min(width * 94 / 100, spacing * 52), -2);
    }
}
