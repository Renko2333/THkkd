package com.thkkd.android;

import android.content.ClipData;
import android.content.Intent;
import android.database.Cursor;
import android.net.Uri;
import android.os.Build;
import android.os.Environment;
import android.provider.DocumentsContract;
import android.provider.OpenableColumns;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.ArrayList;
import java.util.List;
import java.util.Locale;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import java.util.function.BooleanSupplier;

final class Documents {
    static final int ASSETS = 1001, REPLAY = 1002, SAVES = 1003, EXPORT = 1004;
    static final ExecutorService IO = Executors.newSingleThreadExecutor();
    private final ThkkdActivity owner;
    private final File saves, assets, cache;
    private final File staging;
    private String selected;

    Documents(ThkkdActivity owner, File assets, File saves, File cache) {
        this.assets = assets;
        this.cache = cache;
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
        Intent intent = new Intent(Intent.ACTION_CREATE_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType(path == null ? "application/zip" : "application/octet-stream");
        intent.putExtra(Intent.EXTRA_TITLE, path == null ? "THkkd-saves.zip" : new File(path).getName());
        owner.startActivityForResult(intent, EXPORT);
    }

    private void install(List<Uri> files) throws IOException {
        File dat = new File(cache, "dat.dxa"), bgm = new File(cache, "bgm.dxa"), zip = new File(cache, "input.zip");
        if (files.isEmpty() || files.size() > 2) throw new IOException("请选择两个 DXA 文件或单个 ZIP");
        boolean packed = false;
        for (Uri uri : files) {
            String file = name(uri).toLowerCase(Locale.ROOT);
            if (file.endsWith(".zip") && files.size() == 1) packed = true;
            else if (!file.equals("dat.dxa") && !file.equals("bgm.dxa")) throw new IOException("请选择原版 DXA 或 ZIP 文件");
            copy(uri, packed ? zip : file.equals("dat.dxa") ? dat : bgm, 1024 * 1024 * 1024, ThkkdActivity::nativeCancelled);
        }
        if (!packed && !(dat.isFile() && bgm.isFile()))
            throw new IOException(dat.isFile() ? "请继续选择 bgm.dxa" : "请继续选择 dat.dxa");
        try {
            String[] paths = packed ? new String[]{zip.getPath()} : new String[]{dat.getPath(), bgm.getPath()};
            String error = ThkkdActivity.nativeImportFiles(paths, assets.getPath());
            if (error != null && !error.isEmpty()) throw new IOException(error);
        } finally {
            dat.delete();
            bgm.delete();
            zip.delete();
        }
    }

    private String name(Uri uri) throws IOException {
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

    private void copy(Uri uri, File dst, int limit, BooleanSupplier cancelled) throws IOException {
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
        if (files.isEmpty()) ThkkdActivity.nativeFinishTransfer("", false);
        else process(request, files);
    }

    private void write(Uri uri, String replay, int[] skipped) throws IOException {
        File source = replay == null ? new File(staging, "THkkd-saves.zip") : new File(saves, replay);
        try {
            if (replay == null) {
                String error = ThkkdActivity.nativeExportSaves(source.getPath(), skipped);
                if (!error.isEmpty()) throw new IOException(error);
            }
            try (InputStream in = new FileInputStream(source);
                 OutputStream out = owner.getContentResolver().openOutputStream(uri, "wt")) {
                transfer(in, out, Integer.MAX_VALUE, owner::isDestroyed);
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
        IO.execute(() -> {
            String message = "";
            boolean reload = false;
            try {
                if (!staging.isDirectory() && !staging.mkdirs()) throw new IOException("无法创建临时目录");
                if (kind == EXPORT) {
                    int[] skipped = {0};
                    write(files.get(0), replay, skipped);
                    message = skipped[0] == 0 ? "导出完成" : "已导出，跳过 " + skipped[0] + " 份无效录像";
                } else {
                    if (kind == ASSETS) install(files);
                    else read(kind, files);
                    reload = kind != REPLAY;
                }
            } catch (SecurityException e) {
                message = "无法访问所选文件";
            } catch (IOException e) {
                message = e.getMessage() == null ? "无法访问文件" : e.getMessage();
            }
            if (!owner.isDestroyed()) ThkkdActivity.nativeFinishTransfer(message, reload);
        });
    }
}
