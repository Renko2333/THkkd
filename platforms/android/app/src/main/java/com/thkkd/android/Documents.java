package com.thkkd.android;

import android.app.AlertDialog;
import android.content.ClipData;
import android.content.ContentResolver;
import android.content.ContentValues;
import android.content.Intent;
import android.database.Cursor;
import android.net.Uri;
import android.os.Build;
import android.os.Environment;
import android.provider.DocumentsContract;
import android.provider.MediaStore;
import android.provider.OpenableColumns;
import android.widget.Toast;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.function.BooleanSupplier;

final class Documents {
    static final int ASSETS = 1001, REPLAY = 1002, SAVES = 1003, EXPORT = 1004;
    static final ExecutorService IO = Executors.newSingleThreadExecutor();
    private final ThkkdActivity owner;
    private final File saves;
    private final File staging;
    private String selected;

    Documents(ThkkdActivity owner, File saves) {
        this.owner = owner;
        this.saves = saves;
        staging = new File(owner.getCacheDir(), "transfers");
    }

    void pick(int kind) {
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("*/*");
        intent.putExtra(Intent.EXTRA_ALLOW_MULTIPLE, kind != REPLAY);
        if (Build.VERSION.SDK_INT >= 26) {
            Uri downloads = DocumentsContract.buildDocumentUri("com.android.externalstorage.documents",
                "primary:" + Environment.DIRECTORY_DOWNLOADS);
            intent.putExtra(DocumentsContract.EXTRA_INITIAL_URI, downloads);
        }
        owner.startActivityForResult(intent, kind);
    }

    void export(String path) {
        selected = path;
        if (Build.VERSION.SDK_INT >= 29) {
            process(EXPORT, java.util.Collections.emptyList());
            return;
        }
        Intent intent = new Intent(Intent.ACTION_CREATE_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType(path == null ? "application/zip" : "application/octet-stream");
        intent.putExtra(Intent.EXTRA_TITLE, path == null ? "THkkd-saves.zip" : new File(path).getName());
        owner.startActivityForResult(intent, EXPORT);
    }

    void remove(String name, Runnable refresh) {
        new AlertDialog.Builder(owner).setMessage("删除录像「" + new File(name).getName() + "」？")
            .setNegativeButton("取消", null).setPositiveButton("删除", (d, w) -> {
                if (new File(saves, name).delete()) refresh.run();
                else Toast.makeText(owner, "无法删除录像", Toast.LENGTH_SHORT).show();
            }).show();
    }

    String name(Uri uri) throws IOException {
        try (Cursor c = owner.getContentResolver().query(uri, new String[]{OpenableColumns.DISPLAY_NAME}, null, null, null)) {
            if (c != null && c.moveToFirst() && !c.isNull(0)) {
                String value = c.getString(0);
                if (!value.isEmpty() && !value.startsWith(".") && !value.contains("/") && !value.contains("\\")) return value;
            }
        }
        throw new IOException("无法读取文件名");
    }

    private void transfer(InputStream in, OutputStream out, int limit, BooleanSupplier cancelled) throws IOException {
        if (in == null || out == null) throw new IOException("无法打开文件");
        byte[] buffer = new byte[131072];
        int n;
        while ((n = in.read(buffer)) != -1) {
            if (cancelled.getAsBoolean()) throw new IOException("已取消");
            if ((limit -= n) < 0) throw new IOException("文件过大");
            out.write(buffer, 0, n);
        }
    }

    void copy(Uri uri, File dst, int limit, BooleanSupplier cancelled) throws IOException {
        File temp = new File(dst.getParentFile(), ".upload");
        try {
            try (InputStream in = owner.getContentResolver().openInputStream(uri);
                 FileOutputStream out = new FileOutputStream(temp)) {
                transfer(in, out, limit, cancelled);
            }
            if (!temp.renameTo(dst)) throw new IOException("无法保存文件");
        } finally {
            temp.delete();
        }
    }

    void result(int request, Intent data) {
        List<Uri> files = new ArrayList<>();
        ClipData clip = data.getClipData();
        if (clip != null) {
            for (int i = 0; i < clip.getItemCount(); ++i) files.add(clip.getItemAt(i).getUri());
        } else if (data.getData() != null) files.add(data.getData());
        if (files.isEmpty()) return;
        if (request == ASSETS) owner.importer.start(files);
        else if (request == SAVES) {
            new AlertDialog.Builder(owner).setMessage("导入将覆盖同名存档和录像，并重新启动游戏。继续吗？")
                .setNegativeButton("取消", null)
                .setPositiveButton("导入", (d, w) -> process(request, files)).show();
        } else process(request, files);
    }

    private void write(Uri uri, String replay, int[] skipped) throws IOException {
        File source = replay == null ? new File(staging, "THkkd-saves.zip") : new File(saves, replay);
        try {
            if (replay == null) {
                String error = ThkkdActivity.nativeExportSaves(source.getPath(), skipped);
                if (!error.isEmpty()) throw new IOException(error);
            }
            ContentResolver resolver = owner.getContentResolver();
            boolean pending = uri == null;
            ContentValues values = new ContentValues();
            if (pending) {
                values.put(MediaStore.MediaColumns.DISPLAY_NAME, source.getName());
                values.put(MediaStore.MediaColumns.MIME_TYPE, replay == null ? "application/zip" : "application/octet-stream");
                values.put(MediaStore.MediaColumns.RELATIVE_PATH, Environment.DIRECTORY_DOWNLOADS + "/THkkd");
                values.put(MediaStore.MediaColumns.IS_PENDING, 1);
                uri = resolver.insert(MediaStore.Downloads.EXTERNAL_CONTENT_URI, values);
                if (uri == null) throw new IOException("无法创建导出文件");
            }
            try {
                try (InputStream in = new FileInputStream(source);
                     OutputStream out = resolver.openOutputStream(uri, "w")) {
                    transfer(in, out, Integer.MAX_VALUE, owner::isDestroyed);
                }
                if (pending) {
                    values.clear();
                    values.put(MediaStore.MediaColumns.IS_PENDING, 0);
                    if (resolver.update(uri, values, null, null) != 1) throw new IOException("无法保存文件");
                    pending = false;
                }
            } finally {
                if (pending) resolver.delete(uri, null, null);
            }
        } finally {
            if (replay == null) source.delete();
        }
    }

    private void read(int kind, List<Uri> uris) throws IOException {
        boolean replay = kind == REPLAY;
        if (replay && uris.size() != 1) throw new IOException("请选择单个录像");
        ArrayList<String> paths = new ArrayList<>();
        try {
            int remaining = (replay ? 24 : 512) * 1024 * 1024;
            for (Uri uri : uris) {
                File file = new File(staging, name(uri));
                if (paths.contains(file.getPath())) throw new IOException("文件重名");
                paths.add(file.getPath());
                copy(uri, file, remaining, owner::isDestroyed);
                remaining -= (int) file.length();
            }
            String error = replay ? ThkkdActivity.nativeImportReplay(paths.get(0)) :
                ThkkdActivity.nativeImportSaves(paths.toArray(new String[0]));
            if (!error.isEmpty()) throw new IOException(error);
        } finally {
            for (String path : paths) new File(path).delete();
        }
    }

    private void process(int kind, List<Uri> files) {
        String replay = selected;
        selected = null;
        AlertDialog pending = new AlertDialog.Builder(owner)
            .setMessage(kind == EXPORT ? "正在导出" : "正在读取文件").setCancelable(false).show();
        IO.execute(() -> {
            String failure = null;
            int[] skipped = {0};
            try {
                if (!staging.isDirectory() && !staging.mkdirs()) throw new IOException("无法创建临时目录");
                if (kind == EXPORT) write(files.isEmpty() ? null : files.get(0), replay, skipped);
                else read(kind, files);
            } catch (SecurityException e) {
                failure = "无法访问所选文件，请从本机存储进入对应目录后重试。";
            } catch (IOException e) {
                failure = e.getMessage() == null ? "无法访问文件" : e.getMessage();
            }
            String message = failure;
            owner.runOnUiThread(() -> {
                if (owner.isFinishing() || owner.isDestroyed()) return;
                pending.dismiss();
                if (message != null) {
                    new AlertDialog.Builder(owner).setTitle(kind == EXPORT ? "导出失败" : "导入失败")
                        .setMessage(message).setPositiveButton("确定", null).show();
                } else if (kind == EXPORT) {
                    String result = files.isEmpty() ? "已保存到 Download/THkkd" : "导出完成";
                    if (skipped[0] > 0) result += "，跳过 " + skipped[0] + " 份无效录像";
                    Toast.makeText(owner, result, Toast.LENGTH_SHORT).show();
                } else {
                    if (kind == SAVES) ThkkdActivity.nativeReload();
                    owner.closeSettings();
                }
            });
        });
    }
}
