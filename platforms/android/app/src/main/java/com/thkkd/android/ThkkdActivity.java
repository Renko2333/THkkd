package com.thkkd.android;

import android.app.AlertDialog;
import android.content.Intent;
import android.os.Build;
import android.os.Bundle;
import android.view.View;
import android.view.WindowManager;
import android.widget.Toast;

import org.libsdl.app.SDLActivity;

import java.io.File;

public class ThkkdActivity extends SDLActivity {

    private static final String PREFS_NAME = "thkkd_prefs";

    private File assetsDir;
    private File savesDir;
    private File importCacheDir;
    private Settings settings;
    private AlertDialog recovery;

    ImportController importer;
    Documents documents;

    public interface ImportProgressCallback {
        void onProgress(int done, int total);
    }

    static native void nativeInitEnv(android.content.res.AssetManager assetManager, String assetsDir, String savesDir);
    static native boolean nativeHasAssets(String assetsDir);
    static native String nativeImportFiles(String[] filePaths, String assetsDir, ImportProgressCallback callback);
    static native void nativeSetOptions(boolean highRefresh, boolean hitbox, boolean music,
        boolean touch, int mode, boolean holdFire, boolean slowToggle, boolean doubleTapBomb, int sensitivity);
    static native void nativeRestartStage();
    static native void nativeReload();
    static native void nativeEditLayout();
    static native void nativeSetModal(boolean modal);
    static native void nativeCancelImport(boolean cancel);
    static native void nativeOpenReplay(String relPath);
    static native String[] nativeListReplays();
    static native String nativeImportReplay(String path);
    static native String nativeImportSaves(String[] paths);
    static native String nativeExportSaves(String output, int[] skipped);

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        assetsDir = new File(getFilesDir(), "assets");
        savesDir = new File(getFilesDir(), "saves");
        importCacheDir = new File(getCacheDir(), "import");
        ImportController.recover(assetsDir);
        savesDir.mkdirs();
        importCacheDir.mkdirs();
        documents = new Documents(this, savesDir);
        importer = new ImportController(this, assetsDir, importCacheDir);

        super.onCreate(savedInstanceState);

        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
            WindowManager.LayoutParams lp = getWindow().getAttributes();
            lp.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_NEVER;
            getWindow().setAttributes(lp);
        }

        settings = new Settings(this, getSharedPreferences(PREFS_NAME, MODE_PRIVATE));
        nativeInitEnv(getAssets(), assetsDir.getAbsolutePath(), savesDir.getAbsolutePath());
    }

    @Override
    protected void onResume() {
        super.onResume();
        hideSystemUi();
    }

    private void hideSystemUi() {
        View decor = getWindow().getDecorView();
        decor.setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                | View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                | View.SYSTEM_UI_FLAG_FULLSCREEN);
    }

    public void promptImportFromNative() {
        runOnUiThread(() -> importer.prompt());
    }

    public void restartUnavailable() {
        runOnUiThread(() -> Toast.makeText(this, "请先在关卡中暂停。", Toast.LENGTH_SHORT).show());
    }

    public void replayFailed() {
        runOnUiThread(() -> Toast.makeText(this, "无法播放该录像，请检查文件。", Toast.LENGTH_LONG).show());
    }

    public void gameFailed() {
        runOnUiThread(() -> {
            if (isFinishing() || isDestroyed() || recovery != null) return;
            recovery = new AlertDialog.Builder(this)
                .setTitle("游戏运行中断")
                .setMessage("可以重新启动游戏，或重新选择原版资源。")
                .setPositiveButton("重新启动", (d, w) -> { nativeReload(); closeSettings(); })
                .setNegativeButton("选择资源", null)
                .setCancelable(false).show();
            recovery.getButton(AlertDialog.BUTTON_NEGATIVE).setOnClickListener(v -> documents.pick(Documents.ASSETS));
        });
    }

    public void showNativeMenuFromNative() {
        runOnUiThread(settings::show);
    }

    void closeSettings() {
        if (recovery != null) {
            recovery.dismiss();
            recovery = null;
        }
        settings.close();
    }

    @Override
    protected void onActivityResult(int request, int result, Intent data) {
        super.onActivityResult(request, result, data);
        if (request < Documents.ASSETS || request > Documents.EXPORT) return;
        if (result == RESULT_OK && data != null) documents.result(request, data);
        else if (request == Documents.ASSETS && !nativeHasAssets(assetsDir.getPath())) importer.prompt();
    }

    @Override
    protected void onDestroy() {
        importer.cancel();
        super.onDestroy();
    }
}
