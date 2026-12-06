#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>

#include "common/config.h"
#if defined(GAME_GTA3)
#include "game/gta3_exe.h"
#endif

#if defined(GAME_GTA3)
#define PLUGIN_NAME "GTA3Cam"
#define GAME_LABEL  "GTA III"
#elif defined(GAME_VICECITY)
#define PLUGIN_NAME "ViceCityCam"
#define GAME_LABEL  "Vice City"
#else
#error "Select GAME_GTA3 or GAME_VICECITY"
#endif

static HMODULE g_module;

static void make_sidecar_path(char *out, size_t capacity, const char *extension)
{
    DWORD length = GetModuleFileNameA(g_module, out, (DWORD)capacity);
    char *dot = NULL;
    char *slash = NULL;

    if (length == 0 || length >= capacity) {
        if (capacity) out[0] = '\0';
        return;
    }

    slash = strrchr(out, '\\');
    dot = strrchr(out, '.');
    if (dot && (!slash || dot > slash))
        *dot = '\0';

    if (strlen(out) + strlen(extension) + 1 >= capacity) {
        out[0] = '\0';
        return;
    }
    strcat(out, extension);
}

static DWORD WINAPI plugin_startup(LPVOID unused)
{
    char ini_path[MAX_PATH];
    char log_path[MAX_PATH];
    FILE *log;
    SaCamConfig config;
#if defined(GAME_GTA3)
    int supported_executable;
    HMODULE executable = GetModuleHandleA(NULL);
    supported_executable = executable != NULL
        && sa_cam_gta3_validate_pe((const uint8_t *)executable, 0x1000u);
#endif

    (void)unused;
    make_sidecar_path(ini_path, sizeof(ini_path), ".ini");
    make_sidecar_path(log_path, sizeof(log_path), ".log");

    sa_cam_config_defaults(&config);
    if (ini_path[0])
        sa_cam_config_load(&config, ini_path);

    if (log_path[0] && (log = fopen(log_path, "a")) != NULL) {
        fprintf(log, "%s loaded for classic PC %s.\n", PLUGIN_NAME, GAME_LABEL);
        fprintf(log, "Configuration: enabled=%d sensitivity=%.2f smoothing=%.2f distance=%.2f\n",
                config.enabled, config.mouse_sensitivity,
                config.follow_smoothing, config.camera_distance);
#if defined(GAME_GTA3)
        fprintf(log, "GTA III executable fingerprint: %s\\n",
                supported_executable ? "matched" : "UNSUPPORTED - hooks disabled");
#endif
        fprintf(log, "Camera game hooks are not installed in this development build.\\n");
        fclose(log);
    }
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID reserved)
{
    (void)reserved;

    if (reason == DLL_PROCESS_ATTACH) {
        HANDLE thread;
        g_module = instance;
        DisableThreadLibraryCalls(instance);
        thread = CreateThread(NULL, 0, plugin_startup, NULL, 0, NULL);
        if (thread) CloseHandle(thread);
    }
    return TRUE;
}
