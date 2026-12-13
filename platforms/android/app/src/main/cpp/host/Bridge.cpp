#include "Bridge.hpp"
#include "runtime/resources/DxaArchive.hpp"
#include "runtime/storage/UserData.hpp"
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


static std::vector<std::string> strings(JNIEnv* env, jobjectArray filePaths) {
    std::vector<std::string> paths;
    const jsize count = filePaths ? env->GetArrayLength(filePaths) : 0;
    for (jsize i = 0; i < count; ++i) {
        jstring item = static_cast<jstring>(env->GetObjectArrayElement(filePaths, i));
        paths.push_back(jstring_to_utf8(env, item));
        if (item) env->DeleteLocalRef(item);
    }

    return paths;
}

static thkkd::UserData user_data() {
    std::lock_guard lock(g_bridge.mu);
    return thkkd::UserData(g_bridge.saves_dir);
}

static void queue_replay(std::string name) {
    std::lock_guard lock(g_bridge.mu);
    g_bridge.pending_replay_path = std::move(name);
    g_bridge.replay_pending.store(true);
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
    return store.load_index() ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jstring JNICALL Java_com_thkkd_android_ThkkdActivity_nativeImportFiles(
    JNIEnv* env, jclass /*cls*/, jobjectArray filePaths, jstring assetsDir, jobject callback) {
    const std::string dir = jstring_to_utf8(env, assetsDir);
    const auto paths = strings(env, filePaths);
    jclass cb_cls = callback ? env->GetObjectClass(callback) : nullptr;
    jmethodID on_progress = cb_cls ? env->GetMethodID(cb_cls, "onProgress", "(II)V") : nullptr;

    thkkd::AssetStore store(dir);
    store.cancelled = [] { return g_bridge.cancel_import.load(); };
    std::string err;
    const bool ok = store.import_from_paths(paths, err, [&](int done, int total) {
        if (on_progress) env->CallVoidMethod(callback, on_progress, done, total);
    });
    if (cb_cls) env->DeleteLocalRef(cb_cls);

    if (!ok) {
        return env->NewStringUTF(err.empty() ? "资源导入失败" : err.c_str());
    }
    return env->NewStringUTF("");
}

JNIEXPORT void JNICALL Java_com_thkkd_android_ThkkdActivity_nativeSetOptions(
    JNIEnv*, jclass, jboolean high_refresh, jboolean hitbox, jboolean music, jboolean touch,
    jint mode, jboolean hold_fire, jboolean slow_toggle, jboolean double_tap_bomb, jint sensitivity) {
    std::lock_guard<std::mutex> lock(g_bridge.mu);
    g_bridge.options = {high_refresh != 0, hitbox != 0, music != 0, {touch != 0, mode,
                        hold_fire != 0, slow_toggle != 0, double_tap_bomb != 0, sensitivity}};
    g_bridge.settings_dirty.store(true, std::memory_order_release);
}

JNIEXPORT void JNICALL Java_com_thkkd_android_ThkkdActivity_nativeRestartStage(JNIEnv*, jclass) {
    g_bridge.restart_stage = true;
}

JNIEXPORT void JNICALL Java_com_thkkd_android_ThkkdActivity_nativeReload(JNIEnv*, jclass) {
    g_bridge.reload_game = true;
}

JNIEXPORT void JNICALL Java_com_thkkd_android_ThkkdActivity_nativeEditLayout(JNIEnv*, jclass) {
    g_bridge.edit_layout_req = true;
}

JNIEXPORT void JNICALL Java_com_thkkd_android_ThkkdActivity_nativeSetModal(JNIEnv*, jclass, jboolean modal) {
    g_bridge.modal = modal;
}

JNIEXPORT void JNICALL Java_com_thkkd_android_ThkkdActivity_nativeCancelImport(JNIEnv*, jclass, jboolean cancel) {
    g_bridge.cancel_import = cancel;
}

JNIEXPORT void JNICALL Java_com_thkkd_android_ThkkdActivity_nativeOpenReplay(
    JNIEnv* env, jclass /*cls*/, jstring relPath) {
    queue_replay(jstring_to_utf8(env, relPath));
}

JNIEXPORT jobjectArray JNICALL Java_com_thkkd_android_ThkkdActivity_nativeListReplays(JNIEnv* env, jclass) {
    const auto files = user_data().replays();
    auto result = env->NewObjectArray(files.size(), env->FindClass("java/lang/String"), nullptr);
    for (std::size_t i = 0; i < files.size(); ++i) {
        auto name = env->NewStringUTF(files[i].c_str());
        env->SetObjectArrayElement(result, i, name);
        env->DeleteLocalRef(name);
    }
    return result;
}

JNIEXPORT jstring JNICALL Java_com_thkkd_android_ThkkdActivity_nativeImportReplay(JNIEnv* env, jclass, jstring path) {
    std::string relative;
    const auto error = user_data().import_replay(jstring_to_utf8(env, path), relative);
    if (error.empty()) queue_replay(std::move(relative));
    return env->NewStringUTF(error.c_str());
}

JNIEXPORT jstring JNICALL Java_com_thkkd_android_ThkkdActivity_nativeImportSaves(JNIEnv* env, jclass, jobjectArray files) {
    const auto error = user_data().import_saves(strings(env, files));
    return env->NewStringUTF(error.c_str());
}

JNIEXPORT jstring JNICALL Java_com_thkkd_android_ThkkdActivity_nativeExportSaves(JNIEnv* env, jclass, jstring output, jintArray result) {
    unsigned skipped;
    const auto error = user_data().export_zip(jstring_to_utf8(env, output), skipped);
    const auto count = static_cast<jint>(skipped);
    env->SetIntArrayRegion(result, 0, 1, &count);
    return env->NewStringUTF(error.c_str());
}
}
}
