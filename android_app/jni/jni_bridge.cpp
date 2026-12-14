#include <jni.h>
#include <android/native_window_jni.h>
#include <android/log.h>
#include <string>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "MJ_PSP", __VA_ARGS__)

ANativeWindow* g_window = nullptr;
std::string g_iso_path;
std::string g_data_dir;

extern "C" __attribute__((weak)) void start_mj_recomp(const char* iso_path, const char* data_dir, ANativeWindow* window);

extern "C" JNIEXPORT void JNICALL
Java_com_mj_psprecomp_MainActivity_nativeSetSurface(JNIEnv* env, jobject thiz, jobject surface) {
    if (g_window != nullptr) {
        ANativeWindow_release(g_window);
        g_window = nullptr;
    }
    if (surface != nullptr) {
        g_window = ANativeWindow_fromSurface(env, surface);
        LOGI("Surface nativa asignada: %p", g_window);
    }
}

extern "C" JNIEXPORT void JNICALL
Java_com_mj_psprecomp_MainActivity_nativeInitGame(JNIEnv* env, jobject thiz, jstring isoPath, jstring dataDir) {
    const char* cIso = env->GetStringUTFChars(isoPath, nullptr);
    const char* cDir = env->GetStringUTFChars(dataDir, nullptr);
    g_iso_path = cIso;
    g_data_dir = cDir;
    env->ReleaseStringUTFChars(isoPath, cIso);
    env->ReleaseStringUTFChars(dataDir, cDir);

    LOGI("Iniciando MJ Recomp con ISO: %s", g_iso_path.c_str());

    if (start_mj_recomp) {
        start_mj_recomp(g_iso_path.c_str(), g_data_dir.c_str(), g_window);
    }
}
