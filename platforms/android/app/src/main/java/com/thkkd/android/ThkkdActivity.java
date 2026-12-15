package com.thkkd.android;

import android.content.ActivityNotFoundException;
import android.content.Intent;
import android.os.Build;
import android.os.Bundle;
import android.view.View;
import android.view.WindowManager;

import org.libsdl.app.SDLActivity;

import java.io.File;

public class ThkkdActivity extends SDLActivity {

    private Documents documents;

    static native void nativeInitEnv(android.content.res.AssetManager assetManager, String assetsDir, String savesDir);
    static native String nativeImportFiles(String[] filePaths, String assetsDir);
    static native void nativeFinishTransfer(String message, boolean reload);
    static native boolean nativeCancelled();
    static native String nativeImportReplay(String path);
    static native String nativeImportSaves(String[] paths);
    static native String nativeExportSaves(String output, int[] skipped);

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        File assetsDir = new File(getFilesDir(), "assets");
        File savesDir = new File(getFilesDir(), "saves");
        File importCacheDir = new File(getCacheDir(), "import");
        savesDir.mkdirs();
        importCacheDir.mkdirs();
        documents = new Documents(this, assetsDir, savesDir, importCacheDir);

        super.onCreate(savedInstanceState);

        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.P) {
            WindowManager.LayoutParams lp = getWindow().getAttributes();
            lp.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_NEVER;
            getWindow().setAttributes(lp);
        }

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

    public void chooseDocument(int action, String path) {
        runOnUiThread(() -> {
            try {
                if (action == 4 || action == 5) documents.export(action == 4 ? null : path);
                else documents.pick(Documents.ASSETS + action - 1);
            } catch (ActivityNotFoundException | SecurityException e) {
                nativeFinishTransfer("无法打开系统文件选择器", false);
            }
        });
    }

    @Override
    protected void onActivityResult(int request, int result, Intent data) {
        super.onActivityResult(request, result, data);
        if (request < Documents.ASSETS || request > Documents.EXPORT) return;
        if (result == RESULT_OK && data != null) documents.result(request, data);
        else nativeFinishTransfer("", false);
    }
}
