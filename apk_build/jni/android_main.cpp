#include <android_native_app_glue.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <android/log.h>
#include <android/asset_manager.h>
#include <sys/stat.h>
#include <pthread.h>
#include <unistd.h>
#include <cstdio>
#include <cstring>
#include <string>

extern "C" {
#include "psprecomp/cpu.h"
#include "psprecomp/mem.h"
#include "psprecomp/dispatch.h"
#include "psprecomp/hle.h"
#include "psprecomp/module.h"

void psp_recomp_register(void);
}

static std::string g_internal_dir;
static bool g_game_started = false;
static uint32_t g_fb[480 * 272];
static const char* GAME_DATA_DIR = "/storage/emulated/0/MJ_PSP_DATA";

void trace_log(const char* msg) {
    FILE* f = fopen("/sdcard/Android/data/com.ubisoft.mjexperience.nativeport/files/boot_trace.txt", "a");
    if (f) {
        fprintf(f, "%s\n", msg);
        fflush(f);
        fclose(f);
    }
}

void extract_single_asset(AAssetManager* mgr, const char* asset_name, const std::string& dest_path) {
    AAsset* asset = AAssetManager_open(mgr, asset_name, AASSET_MODE_STREAMING);
    if (!asset) return;
    FILE* f = fopen(dest_path.c_str(), "wb");
    if (f) {
        char buf[65536];
        int n;
        while ((n = AAsset_read(asset, buf, sizeof(buf))) > 0) fwrite(buf, 1, n, f);
        fclose(f);
    }
    AAsset_close(asset);
}

void* psp_game_thread(void* arg) {
    trace_log("[Thread] Entrando a psp_game_thread");
    freopen("/sdcard/Android/data/com.ubisoft.mjexperience.nativeport/files/psprecomp_out.log", "w", stderr);
    freopen("/sdcard/Android/data/com.ubisoft.mjexperience.nativeport/files/psprecomp_out.log", "a", stdout);

    trace_log("[Thread] 1. psp_mem_init()");
    if (psp_mem_init() != 0) {
        trace_log("[Thread] ERROR: psp_mem_init fallo");
        return nullptr;
    }

    trace_log("[Thread] 2. Inicializando CPU y HLE");
    psp_cpu_reset();
    setenv("PSPRECOMP_REAL_THREADS", "ON", 1); psp_hle_init();
    psp_sysmem_init();    psp_sysmem_register();
    psp_threadman_init(); psp_threadman_register();
    psp_intrman_init();   psp_intrman_register();
    psp_power_init();     psp_power_register();
    psp_display_init();   psp_display_register();
    psp_ge_init();        psp_ge_register();
    psp_sas_init();       psp_sas_register();
    psp_io_init();        psp_io_register();
    psp_misc_init();      psp_misc_register();

    psp_io_set_root(GAME_DATA_DIR);

    trace_log("[Thread] 3. psp_recomp_register()");
    psp_recomp_register();

    std::string eboot_path = std::string(GAME_DATA_DIR) + "/EBOOT.elf";
    struct stat st;
    if (stat(eboot_path.c_str(), &st) != 0) {
        eboot_path = g_internal_dir + "/EBOOT.elf";
    }

    psp_module mod;
    memset(&mod, 0, sizeof(mod));
    trace_log("[Thread] 4. psp_module_load()");
    if (psp_module_load(eboot_path.c_str(), 0x01800000u, &mod) != 0) {
        trace_log("[Thread] ERROR: psp_module_load fallo");
        return nullptr;
    }

    char buf[128];
    snprintf(buf, sizeof(buf), "[Thread] 5. psp_module_start(entry=0x%08X, gp=0x%08X)", mod.entry, mod.gp);
    trace_log(buf);
    psp_module_start(&mod);
    trace_log("[Thread] 6. Juego finalizado normalmente");
    return nullptr;
}

int32_t handle_input(struct android_app* app, AInputEvent* event) {
    if (AInputEvent_getType(event) == AINPUT_EVENT_TYPE_MOTION) {
        int32_t action = AMotionEvent_getAction(event) & AMOTION_EVENT_ACTION_MASK;
        if (action == AMOTION_EVENT_ACTION_UP || action == AMOTION_EVENT_ACTION_POINTER_UP) {
            psp_ctrl_set(0, 128, 128);
            return 1;
        }
        float x = AMotionEvent_getX(event, 0);
        float y = AMotionEvent_getY(event, 0);
        int32_t w = ANativeWindow_getWidth(app->window);
        int32_t h = ANativeWindow_getHeight(app->window);
        uint32_t btns = 0;

        if (x < w * 0.4f) {
            if (y < h * 0.35f) btns |= 0x0010;
            else if (y > h * 0.65f) btns |= 0x0040;
            else if (x < w * 0.2f) btns |= 0x0080;
            else btns |= 0x0020;
        } else if (x > w * 0.6f) {
            if (y < h * 0.35f) btns |= 0x1000;
            else if (y > h * 0.65f) btns |= 0x4000;
            else if (x < w * 0.8f) btns |= 0x8000;
            else btns |= 0x2000;
        } else {
            btns |= 0x0008;
        }
        psp_ctrl_set(btns, 128, 128);
        return 1;
    }
    return 0;
}

void android_main(struct android_app* state) {
    remove("/sdcard/Android/data/com.ubisoft.mjexperience.nativeport/files/boot_trace.txt");
    trace_log("[Main] 1. android_main iniciado");

    g_internal_dir = state->activity->internalDataPath ? state->activity->internalDataPath : "/data/local/tmp";
    mkdir(g_internal_dir.c_str(), 0755);
    state->onInputEvent = handle_input;

    EGLDisplay display = EGL_NO_DISPLAY;
    EGLSurface surface = EGL_NO_SURFACE;
    EGLContext context = EGL_NO_CONTEXT;
    GLuint tex = 0, prog = 0, vao = 0;

    state->onAppCmd = [](struct android_app* app, int32_t cmd) {
        if (cmd == APP_CMD_INIT_WINDOW && app->window != nullptr && !g_game_started) {
            trace_log("[Main] 2. APP_CMD_INIT_WINDOW recibido");
            std::string eboot_dest = g_internal_dir + "/EBOOT.elf";
            extract_single_asset(app->activity->assetManager, "EBOOT.elf", eboot_dest);

            pthread_t tid;
            pthread_attr_t attr;
            pthread_attr_init(&attr);
            pthread_attr_setstacksize(&attr, 8 * 1024 * 1024);
            pthread_create(&tid, &attr, psp_game_thread, nullptr);
            pthread_detach(tid);
            pthread_attr_destroy(&attr);
            g_game_started = true;
        }
    };

    int events;
    struct android_poll_source* source;
    bool gl_ready = false;

    while (true) {
        while (ALooper_pollOnce(gl_ready ? 0 : -1, nullptr, &events, (void**)&source) >= 0) {
            if (source) source->process(state, source);
            if (state->destroyRequested) return;
        }

        if (state->window && !gl_ready) {
            display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
            eglInitialize(display, nullptr, nullptr);
            const EGLint attribs[] = {
                EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
                EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
                EGL_BLUE_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_RED_SIZE, 8,
                EGL_NONE
            };
            EGLConfig cfg = nullptr; EGLint ncfg = 0;
            eglChooseConfig(display, attribs, &cfg, 1, &ncfg);
            surface = eglCreateWindowSurface(display, cfg, state->window, nullptr);
            const EGLint ctxAttr[] = { EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE };
            context = eglCreateContext(display, cfg, EGL_NO_CONTEXT, ctxAttr);
            eglMakeCurrent(display, surface, surface, context);

            int32_t win_w = ANativeWindow_getWidth(state->window);
            int32_t win_h = ANativeWindow_getHeight(state->window);
            glViewport(0, 0, win_w, win_h);

            glGenTextures(1, &tex);
            glBindTexture(GL_TEXTURE_2D, tex);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 480, 272, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

            const char* vs = "attribute vec2 aPos; attribute vec2 aUv; varying vec2 vUv; void main(){ gl_Position = vec4(aPos, 0.0, 1.0); vUv = aUv; }";
            const char* fs = "precision mediump float; varying vec2 vUv; uniform sampler2D uTex; void main(){ gl_FragColor = texture2D(uTex, vUv); }";
            GLuint v = glCreateShader(GL_VERTEX_SHADER); glShaderSource(v, 1, &vs, nullptr); glCompileShader(v);
            GLuint f = glCreateShader(GL_FRAGMENT_SHADER); glShaderSource(f, 1, &fs, nullptr); glCompileShader(f);
            prog = glCreateProgram(); glAttachShader(prog, v); glAttachShader(prog, f);
            glBindAttribLocation(prog, 0, "aPos");
            glBindAttribLocation(prog, 1, "aUv");
            glLinkProgram(prog);
            glUseProgram(prog);

            static const float quad[] = {
                -1.0f, -1.0f,  0.0f, 1.0f,
                 1.0f, -1.0f,  1.0f, 1.0f,
                -1.0f,  1.0f,  0.0f, 0.0f,
                 1.0f,  1.0f,  1.0f, 0.0f
            };
            GLuint vbo = 0;
            glGenBuffers(1, &vbo);
            glBindBuffer(GL_ARRAY_BUFFER, vbo);
            glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
            glEnableVertexAttribArray(1);
            glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

            gl_ready = true;
        }

        if (gl_ready) {
            psp_display_read(g_fb);
            glBindTexture(GL_TEXTURE_2D, tex);
            glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 480, 272, GL_RGBA, GL_UNSIGNED_BYTE, g_fb);
            glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
            eglSwapBuffers(display, surface);
            usleep(16000);
        }
    }
}
