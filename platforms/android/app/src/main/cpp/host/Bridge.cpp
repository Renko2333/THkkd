#include "Bridge.hpp"
#include "native/application/Installation.hpp"
#include "runtime/resources/DxaArchive.hpp"
#include "runtime/storage/UserData.hpp"
#include <SDL3/SDL_system.h>
#include <SDL3/SDL_events.h>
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

bool choose_document(kaikeidou::HostAction action, const std::string& path) {
    auto* env = static_cast<JNIEnv*>(SDL_GetAndroidJNIEnv());
    auto activity = static_cast<jobject>(SDL_GetAndroidActivity());
    if (!env || !activity) return false;
    g_bridge.cancel_import = false;
    g_bridge.progress = 0;
    auto cls = env->GetObjectClass(activity);
    auto method = env->GetMethodID(cls, "chooseDocument", "(ILjava/lang/String;)V");
    auto name = env->NewStringUTF(path.c_str());
    if (method) env->CallVoidMethod(activity,method,jint(action),name);
    env->DeleteLocalRef(name);
    env->DeleteLocalRef(cls);
    env->DeleteLocalRef(activity);
    return method != nullptr;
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

JNIEXPORT jstring JNICALL Java_com_thkkd_android_ThkkdActivity_nativeImportFiles(
    JNIEnv* env, jclass, jobjectArray filePaths, jstring assetsDir) {
    thkkd::Installation install(std::filesystem::u8path(jstring_to_utf8(env, assetsDir)));
    auto err = install.prepare(strings(env, filePaths), [] { return g_bridge.cancel_import.load(); },
        [](int done, int total) { g_bridge.progress = done * 100 / total; });
    if (err.empty()) err = install.activate();
    return env->NewStringUTF(err.c_str());
}

JNIEXPORT void JNICALL Java_com_thkkd_android_ThkkdActivity_nativeFinishTransfer(
    JNIEnv* env, jclass, jstring message, jboolean reload) {
    std::lock_guard lock(g_bridge.mu);
    g_bridge.reload = reload;
    g_bridge.message = jstring_to_utf8(env,message);
    SDL_Event event{};
    event.type = SDL_EVENT_USER;
    SDL_PushEvent(&event);
}

JNIEXPORT jboolean JNICALL Java_com_thkkd_android_ThkkdActivity_nativeCancelled(JNIEnv*, jclass) {
    return g_bridge.cancel_import ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT jstring JNICALL Java_com_thkkd_android_ThkkdActivity_nativeImportReplay(JNIEnv* env, jclass, jstring path) {
    std::string relative;
    const auto error = user_data().import_replay(jstring_to_utf8(env, path), relative);
    if (error.empty()) {
        std::lock_guard lock(g_bridge.mu);
        g_bridge.replay = std::move(relative);
    }
    return env->NewStringUTF(error.c_str());
}

JNIEXPORT jstring JNICALL Java_com_thkkd_android_ThkkdActivity_nativeImportSaves(JNIEnv* env, jclass, jobjectArray files) {
    std::vector<std::string> legacy;
    const auto error = user_data().import_saves(strings(env, files),legacy);
    if (error.empty()) {
        std::lock_guard lock(g_bridge.mu);
        g_bridge.legacy = std::move(legacy);
    }
    return env->NewStringUTF(error.c_str());
}

JNIEXPORT jstring JNICALL Java_com_thkkd_android_ThkkdActivity_nativeExportSaves(JNIEnv* env, jclass, jstring output, jintArray result) {
    unsigned skipped = 0;
    const auto error = user_data().export_zip(jstring_to_utf8(env, output), skipped);
    const auto count = static_cast<jint>(skipped);
    env->SetIntArrayRegion(result, 0, 1, &count);
    return env->NewStringUTF(error.c_str());
}
}
}
