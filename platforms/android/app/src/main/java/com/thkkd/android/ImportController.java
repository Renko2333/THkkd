package com.thkkd.android;

import android.app.AlertDialog;
import android.database.Cursor;
import android.net.Uri;
import android.provider.OpenableColumns;
import android.widget.LinearLayout;
import android.widget.ProgressBar;
import android.widget.TextView;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.List;
import java.util.Locale;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

import static com.thkkd.android.ThkkdActivity.*;

final class ImportController {
    private static final ExecutorService IO = Executors.newSingleThreadExecutor();
    private final ThkkdActivity owner;
    private final File assets, saves, cache;
    private volatile boolean cancelled;

    ImportController(ThkkdActivity owner, File assets, File saves, File cache) {
        this.owner = owner;
        this.assets = assets;
        this.saves = saves;
        this.cache = cache;
    }

    private static File previous(File root) {
        return new File(root.getParentFile(), "assets.previous");
    }

    static void recover(File root) {
        File old = previous(root);
        if (!root.exists() && old.exists()) old.renameTo(root);
    }

    private static void clear(File target) throws IOException {
        File[] files = target.listFiles();
        if (files != null) for (File file : files) clear(file);
        if (target.exists() && !target.delete()) throw new IOException("无法清理临时资源");
    }

    void prompt() {
        if (owner.isFinishing() || owner.isDestroyed()) return;
        boolean ready = nativeHasAssets(assets.getPath());
        String missing = new File(cache, "dat.dxa").exists() ? "请继续选择 bgm.dxa。" :
            new File(cache, "bgm.dxa").exists() ? "请继续选择 dat.dxa。" :
            "选择原版 dat.dxa 和 bgm.dxa，或包含两者的 ZIP 文件。两个文件也可以分次选择。";
        AlertDialog.Builder dialog = new AlertDialog.Builder(owner)
            .setTitle("東方海恵堂").setMessage(missing)
            .setPositiveButton("选择文件", (d, w) -> owner.pick(false))
            .setCancelable(ready);
        if (ready) dialog.setNegativeButton("返回游戏", null);
        else dialog.setNegativeButton("退出", (d, w) -> owner.finish());
        dialog.show();
    }

    void cancel() {
        cancelled = true;
        nativeTriggerAction(5);
    }

    private String name(Uri uri) throws IOException {
        try (Cursor c = owner.getContentResolver().query(uri, new String[]{OpenableColumns.DISPLAY_NAME}, null, null, null)) {
            if (c != null && c.moveToFirst() && !c.isNull(0)) return c.getString(0);
        }
        throw new IOException("无法读取文件名");
    }

    private void copy(Uri uri, File dst, int limit) throws IOException {
        File temp = new File(dst.getParentFile(), ".upload");
        try {
            try (InputStream in = owner.getContentResolver().openInputStream(uri);
                 FileOutputStream out = new FileOutputStream(temp)) {
                if (in == null) throw new IOException("无法读取文件");
                byte[] buffer = new byte[131072];
                int n;
                while ((n = in.read(buffer)) != -1) {
                    if (cancelled) throw new IOException("已取消");
                    if ((limit -= n) < 0) throw new IOException("文件过大");
                    out.write(buffer, 0, n);
                }
                out.getFD().sync();
            }
            if (!temp.renameTo(dst)) throw new IOException("无法保存文件");
        } finally {
            temp.delete();
        }
    }

    private boolean install(List<Uri> files, ImportProgressCallback progress) throws IOException {
        File dat = new File(cache, "dat.dxa"), bgm = new File(cache, "bgm.dxa"), zip = new File(cache, "input.zip");
        if (files.isEmpty() || files.size() > 2) throw new IOException("请选择两个 DXA 文件或单个 ZIP");
        boolean packed = false;
        for (Uri uri : files) {
            String file = name(uri).toLowerCase(Locale.ROOT);
            if (file.endsWith(".zip") && files.size() == 1) packed = true;
            else if (!file.equals("dat.dxa") && !file.equals("bgm.dxa")) throw new IOException("请选择原版 DXA 或 ZIP 文件");
            copy(uri, packed ? zip : file.equals("dat.dxa") ? dat : bgm, 1024 * 1024 * 1024);
        }
        if (!packed && !(dat.isFile() && bgm.isFile())) return false;
        File stage = new File(assets.getParentFile(), "assets.import");
        File old = previous(assets);
        clear(stage);
        clear(old);
        try {
            String[] paths = packed ? new String[]{zip.getPath()} : new String[]{dat.getPath(), bgm.getPath()};
            String error = nativeImportFiles(paths, stage.getPath(), progress);
            if (cancelled) throw new IOException("已取消");
            if (error != null && !error.isEmpty()) throw new IOException("资源文件或可用空间异常，请检查后重试。");
            if (assets.exists() && !assets.renameTo(old)) throw new IOException("无法切换资源目录");
            if (!stage.renameTo(assets)) {
                recover(assets);
                throw new IOException("无法保存资源");
            }
            nativeTriggerAction(1);
            if (old.exists()) clear(old);
            return true;
        } finally {
            dat.delete();
            bgm.delete();
            zip.delete();
            clear(stage);
        }
    }

    void start(List<Uri> files, boolean replay) {
        cancelled = false;
        nativeTriggerAction(6);
        nativeTriggerAction(2);
        LinearLayout body = new LinearLayout(owner);
        body.setOrientation(LinearLayout.VERTICAL);
        int gap = Math.round(24 * owner.getResources().getDisplayMetrics().density);
        body.setPadding(gap, gap, gap, 0);
        TextView status = new TextView(owner);
        status.setText(replay ? "正在读取录像" : "正在复制资源");
        ProgressBar bar = new ProgressBar(owner, null, android.R.attr.progressBarStyleHorizontal);
        bar.setIndeterminate(true);
        body.addView(status);
        body.addView(bar);
        AlertDialog dialog = new AlertDialog.Builder(owner).setView(body).setCancelable(false)
            .setNegativeButton("取消", null).show();
        dialog.getButton(AlertDialog.BUTTON_NEGATIVE).setOnClickListener(v -> { cancel(); v.setEnabled(false); });
        IO.execute(() -> {
            boolean done = false;
            String failure = null;
            try {
                if (replay) {
                    if (files.size() != 1 || !name(files.get(0)).toLowerCase(Locale.ROOT).endsWith(".rpy"))
                        throw new IOException("请选择单个 .rpy 录像");
                    File folder = new File(saves, "replay/import");
                    folder.mkdirs();
                    File target = File.createTempFile("replay-", ".rpy", folder);
                    try {
                        copy(files.get(0), target, 24 * 1024 * 1024);
                        nativeOpenReplay("replay/import/" + target.getName());
                    } catch (IOException e) {
                        target.delete();
                        throw e;
                    }
                    done = true;
                } else {
                    done = install(files, (count, total, file) -> owner.runOnUiThread(() -> {
                        bar.setIndeterminate(false);
                        bar.setMax(total);
                        bar.setProgress(count);
                        status.setText("正在处理资源  " + count + " / " + total);
                    }));
                }
            } catch (Exception e) {
                if (!cancelled) failure = e.getMessage();
            }
            boolean again = !done && !replay;
            String message = failure;
            owner.runOnUiThread(() -> {
                dialog.dismiss();
                nativeTriggerAction(4);
                if (owner.isFinishing() || owner.isDestroyed()) return;
                if (message != null) {
                    new AlertDialog.Builder(owner).setTitle("导入失败").setMessage(message)
                        .setCancelable(false).setPositiveButton("确定", (d, w) -> { if (again) prompt(); }).show();
                } else if (again && (!cancelled || !nativeHasAssets(assets.getPath()))) prompt();
            });
        });
    }
}
