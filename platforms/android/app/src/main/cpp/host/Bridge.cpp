#include "Bridge.hpp"
#include "runtime/resources/DxaArchive.hpp"
#include <SDL3/SDL_system.h>
#include <android/asset_manager_jni.h>

namespace bridge {

SharedBridge g_bridge;

std::string jstring_to_utf8(JNIEnv* env, jstring js) {
    if (!js) return {};
    const char* p = env->GetStringUTFChars(js, nullptr);
    if (!p) return {};
    std::string out(p);
    env->ReleaseStringUTFChars(js, p);
    return out;
}

void call_java_activity_void(const char* method_name) {
    JNIEnv* env = static_cast<JNIEnv*>(SDL_GetAndroidJNIEnv());
    jobject activity = static_cast<jobject>(SDL_GetAndroidActivity());
    if (!env || !activity) return;
    jclass cls = env->GetObjectClass(activity);
    if (cls) {
        jmethodID mid = env->GetMethodID(cls, method_name, "()V");
        if (mid) env->CallVoidMethod(activity, mid);
        env->DeleteLocalRef(cls);
    }
    env->DeleteLocalRef(activity);
}


extern "C" {

JNIEXPORT void JNICALL Java_com_thkkd_android_ThkkdActivity_nativeInitEnv(
    JNIEnv* env, jclass /*cls*/, jobject assetManager, jstring assetsDir, jstring savesDir) {
    std::lock_guard<std::mutex> lk(g_bridge.mu);
    if (g_bridge.global_asset_mgr_ref) {
        env->DeleteGlobalRef(g_bridge.global_asset_mgr_ref);
        g_bridge.global_asset_mgr_ref = nullptr;
    }
    if (assetManager) {
        g_bridge.global_asset_mgr_ref = env->NewGlobalRef(assetManager);
        g_bridge.asset_mgr = AAssetManager_fromJava(env, g_bridge.global_asset_mgr_ref);
    }
    g_bridge.assets_dir = jstring_to_utf8(env, assetsDir);
    g_bridge.saves_dir = jstring_to_utf8(env, savesDir);
    g_bridge.env_ready.store(true, std::memory_order_release);
}

JNIEXPORT jboolean JNICALL Java_com_thkkd_android_ThkkdActivity_nativeHasAssets(
    JNIEnv* env, jclass /*cls*/, jstring assetsDir) {
    const std::string dir = jstring_to_utf8(env, assetsDir);
    thkkd::AssetStore store(dir);
    return store.is_ready() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jstring JNICALL Java_com_thkkd_android_ThkkdActivity_nativeImportFiles(
    JNIEnv* env, jclass /*cls*/, jobjectArray filePaths, jstring assetsDir, jobject callback) {
    const std::string dir = jstring_to_utf8(env, assetsDir);
    std::vector<std::string> paths;
    const jsize count = filePaths ? env->GetArrayLength(filePaths) : 0;
    for (jsize i = 0; i < count; ++i) {
        jstring item = static_cast<jstring>(env->GetObjectArrayElement(filePaths, i));
        paths.push_back(jstring_to_utf8(env, item));
        if (item) env->DeleteLocalRef(item);
    }

    jclass cb_cls = callback ? env->GetObjectClass(callback) : nullptr;
    jmethodID on_progress = cb_cls ? env->GetMethodID(cb_cls, "onProgress", "(IILjava/lang/String;)V") : nullptr;

    thkkd::AssetStore store(dir);
    store.cancelled = [] { return g_bridge.cancel_import.load(); };
    std::string err;
    const bool ok = store.import_from_paths(paths, err, [&](int done, int total, const char* status) {
        if (callback && on_progress) {
            jstring jstatus = env->NewStringUTF(status ? status : "");
            env->CallVoidMethod(callback, on_progress, done, total, jstatus);
            if (jstatus) env->DeleteLocalRef(jstatus);
        }
    });
    if (cb_cls) env->DeleteLocalRef(cb_cls);

    if (!ok) {
        return env->NewStringUTF(err.empty() ? "Import failed" : err.c_str());
    }
    return env->NewStringUTF("");
}

JNIEXPORT void JNICALL Java_com_thkkd_android_ThkkdActivity_nativeSetOption(
    JNIEnv* /*env*/, jclass /*cls*/, jint key, jint value) {
    switch (key) {
    case 0: g_bridge.opt_high_refresh.store(value != 0, std::memory_order_release); break;
    case 1: g_bridge.opt_always_hitbox.store(value != 0, std::memory_order_release); break;
    case 2: g_bridge.opt_music.store(value != 0, std::memory_order_release); break;
    case 3: g_bridge.opt_sensitivity.store(value, std::memory_order_release); break;
    case 4: g_bridge.opt_slow_toggle.store(value != 0, std::memory_order_release); break;
    case 5: g_bridge.opt_unlimited_touch.store(value != 0, std::memory_order_release); break;
    case 6: g_bridge.opt_double_tap_bomb.store(value != 0, std::memory_order_release); break;
    default: return;
    }
    g_bridge.settings_dirty.store(true);
}

JNIEXPORT void JNICALL Java_com_thkkd_android_ThkkdActivity_nativeTriggerAction(
    JNIEnv* /*env*/, jclass /*cls*/, jint action) {
    switch (action) {
    case 0: g_bridge.restart_stage.store(true, std::memory_order_release); break;
    case 1: g_bridge.reload_game.store(true, std::memory_order_release); break;
    case 2: g_bridge.modal.store(true); break;
    case 4: g_bridge.modal.store(false); break;
    case 5: g_bridge.cancel_import.store(true); break;
    case 6: g_bridge.cancel_import.store(false); break;
    case 3: g_bridge.edit_layout_req.store(true, std::memory_order_release); break;
    default: break;
    }
}

JNIEXPORT void JNICALL Java_com_thkkd_android_ThkkdActivity_nativeOpenReplay(
    JNIEnv* env, jclass /*cls*/, jstring relPath) {
    std::lock_guard<std::mutex> lk(g_bridge.mu);
    g_bridge.pending_replay_path = jstring_to_utf8(env, relPath);
    g_bridge.replay_pending.store(true);
}

} // extern "C"


}
