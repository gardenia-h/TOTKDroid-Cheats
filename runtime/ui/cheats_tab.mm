// The menu's Cheats page: Atmosphere-format cheats with live .text/.rodata/code-cave hot-patching,
// auto-restore on toggle off, and Android .txt / .zip file picker import.
#include <SDL3/SDL.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <string>

#ifdef __ANDROID__
#include <jni.h>
#endif

#include "i18n.h"
#include "imgui.h"
#include "option_rows.h"
#include "ui_theme.h"

extern "C" {
#include "../cheatvm.h"
}

static pthread_mutex_t g_lock = PTHREAD_MUTEX_INITIALIZER;
static std::string g_msg;
static bool g_busy;

#ifdef __ANDROID__
extern "C" JNIEXPORT void JNICALL Java_com_totkrecompandroid_TOTKRecompAndroidActivity_nativeCheatImportDone(JNIEnv *env, jclass,
                                                                                                            jstring message) {
    const char *text = env->GetStringUTFChars(message, NULL);
    pthread_mutex_lock(&g_lock);
    g_msg = text ? text : "";
    g_busy = false;
    pthread_mutex_unlock(&g_lock);
    if (text) env->ReleaseStringUTFChars(message, text);
    cheatvm_request_reload();
}

static void import_cheat(void) {
    JNIEnv *env = (JNIEnv *)SDL_GetAndroidJNIEnv();
    jobject act = (jobject)SDL_GetAndroidActivity();
    if (!env || !act) return;
    jclass c = env->GetObjectClass(act);
    jmethodID m = env->GetStaticMethodID(c, "importCheatFile", "(Ljava/lang/String;Ljava/lang/String;)V");
    bool called = false;
    if (m) {
        jstring d = env->NewStringUTF(cheatvm_folder());
        jstring b = env->NewStringUTF(cheatvm_build_id());
        env->CallStaticVoidMethod(c, m, d, b);
        env->DeleteLocalRef(d);
        env->DeleteLocalRef(b);
        called = true;
    }
    if (env->ExceptionCheck()) env->ExceptionClear(), called = false;
    env->DeleteLocalRef(c);
    env->DeleteLocalRef(act);
    pthread_mutex_lock(&g_lock);
    g_busy = called;
    g_msg = called ? "" : "0|Could not open the file picker.";
    pthread_mutex_unlock(&g_lock);
}
#endif

extern "C" void cheats_tab_draw(float scale, bool in_game) {
    opt_begin("##cheats", scale);
    opt_page("Cheats", "Toggle Atmosphere cheats live while playing. Turning one off restores original code.", "Live");

    bool loaded = cheatvm_loaded();
    int count = cheatvm_count();
    int active = cheatvm_active_count();

    opt_section("Cheat file");
    if (loaded) {
        const char *file = cheatvm_file();
        const char *base = strrchr(file, '/');
        opt_info("Loaded file", base ? base + 1 : file, file);
    } else {
        char hint[1400];
        snprintf(hint, sizeof hint, "%s: %s/%s.txt", tr("Auto-scan folder"), cheatvm_folder(), cheatvm_build_id());
        opt_info("No cheat file loaded", NULL, hint);
    }
    if (!in_game) {
        opt_info("Status", tr("Before playing"), tr("Cheats apply live once the game starts."));
    }
    opt_group_end();

    ui::actions_begin();
#ifdef __ANDROID__
    pthread_mutex_lock(&g_lock);
    bool busy = g_busy;
    std::string msg = g_msg;
    pthread_mutex_unlock(&g_lock);
    ui::actions_next("Import cheat (.txt / .zip)", ui::B_PRIMARY);
    if (ui::button("Import cheat (.txt / .zip)", ui::B_PRIMARY, ui::I_NONE, false, busy)) import_cheat();
#endif
    ui::actions_next("Rescan", ui::B_SUBTLE);
    if (ui::button("Rescan", ui::B_SUBTLE)) cheatvm_request_reload();
    if (active > 0) {
        ui::actions_next("Turn all off", ui::B_SUBTLE);
        if (ui::button("Turn all off", ui::B_SUBTLE)) cheatvm_disable_all();
    }
    ui::actions_end();

#ifdef __ANDROID__
    if (busy) {
        ui::notice("Importing cheat file...");
    } else if (msg.size() > 1) {
        char line[512];
        if (msg[0] == '1') snprintf(line, sizeof line, tr("Imported %s."), msg.c_str() + 2);
        else if (msg[0] == '2') snprintf(line, sizeof line, "%s", tr("Import cancelled."));
        else snprintf(line, sizeof line, tr("Import failed: %s"), tr(msg.c_str() + 2));
        ui::notice(line, msg[0] == '0');
    }
#endif

    if (loaded && count > 0) {
        const char *cur_sec = NULL;
        for (int i = 0; i < count; i++) {
            const char *sec = cheatvm_section(i);
            const char *want_sec = (sec && sec[0]) ? sec : "Cheats";
            if (!cur_sec || strcmp(cur_sec, want_sec) != 0) {
                cur_sec = want_sec;
                opt_section(cur_sec);
            }
            const char *why = "";
            bool usable = cheatvm_usable(i, &why);
            bool on = cheatvm_on(i);
            char desc[256] = "";
            if (!usable) {
                snprintf(desc, sizeof desc, tr("Can't run: %s"), why);
                opt_disable_next();
            }
            ImGui::PushID(i);
            if (opt_toggle(cheatvm_name(i), &on, false, desc)) cheatvm_set(i, on);
            ImGui::PopID();
        }
    }

    opt_end();
}
