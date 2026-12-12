package com.thkkd.android;

import android.app.AlertDialog;
import android.content.ClipData;
import android.content.Intent;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.view.View;
import android.view.WindowManager;
import android.widget.Toast;

import org.libsdl.app.SDLActivity;

import java.io.File;
import java.util.ArrayList;
import java.util.List;

public class ThkkdActivity extends SDLActivity {

    private static final int REQ_IMPORT_ASSETS = 1001;
    private static final int REQ_IMPORT_REPLAY = 1002;
    private static final String PREFS_NAME = "thkkd_prefs";

    private File assetsDir;
    private File savesDir;
    private File importCacheDir;
    private Settings settings;

    private ImportController importer;

    public interface ImportProgressCallback {
        void onProgress(int done, int total, String status);
    }

    static native void nativeInitEnv(android.content.res.AssetManager assetManager, String assetsDir, String savesDir);
    static native boolean nativeHasAssets(String assetsDir);
    static native String nativeImportFiles(String[] filePaths, String assetsDir, ImportProgressCallback callback);
    static native void nativeSetOptions(boolean highRefresh, boolean hitbox, boolean music,
        boolean touch, int mode, boolean holdFire, boolean slowToggle, boolean doubleTapBomb, int sensitivity);
    static native void nativeTriggerAction(int action);
    static native void nativeOpenReplay(String relPath);

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        assetsDir = new File(getFilesDir(), "assets");
        savesDir = new File(getFilesDir(), "saves");
        importCacheDir = new File(getCacheDir(), "import");
        ImportController.recover(assetsDir);
        savesDir.mkdirs();
        importCacheDir.mkdirs();
        importer = new ImportController(this, assetsDir, savesDir, importCacheDir);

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
        runOnUiThread(() -> new AlertDialog.Builder(this)
            .setTitle("游戏运行中断")
            .setMessage("可以重新启动游戏，或重新选择原版资源。")
            .setPositiveButton("重新启动", (d, w) -> nativeTriggerAction(1))
            .setNegativeButton("选择资源", (d, w) -> pick(false))
            .setCancelable(false).show());
    }

    public void showNativeMenuFromNative() {
        runOnUiThread(settings::show);
    }

    void pick(boolean replay) {
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("*/*");
        intent.putExtra(Intent.EXTRA_ALLOW_MULTIPLE, !replay);
        startActivityForResult(intent, replay ? REQ_IMPORT_REPLAY : REQ_IMPORT_ASSETS);
    }

    @Override
    protected void onActivityResult(int request, int result, Intent data) {
        super.onActivityResult(request, result, data);
        if (request != REQ_IMPORT_ASSETS && request != REQ_IMPORT_REPLAY) return;
        if (result != RESULT_OK || data == null) {
            if (!nativeHasAssets(assetsDir.getAbsolutePath())) importer.prompt();
            return;
        }
        List<Uri> files = new ArrayList<>();
        ClipData clip = data.getClipData();
        if (clip != null) {
            for (int i = 0; i < clip.getItemCount(); i++) files.add(clip.getItemAt(i).getUri());
        } else if (data.getData() != null) {
            files.add(data.getData());
        }
        importer.start(files, request == REQ_IMPORT_REPLAY);
    }

    @Override
    protected void onDestroy() {
        importer.cancel();
        super.onDestroy();
    }
}
