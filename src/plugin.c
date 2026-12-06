#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wincrypt.h>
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

#if defined(GAME_GTA3)
static int validate_running_gta3_executable(void)
{
    char path[MAX_PATH];
    uint8_t digest[32];
    DWORD path_length;
    DWORD bytes_read;
    DWORD digest_length = (DWORD)sizeof(digest);
    uint8_t buffer[65536];
    HANDLE file = INVALID_HANDLE_VALUE;
    HCRYPTPROV provider = 0;
    HCRYPTHASH hash = 0;
    int valid = 0;

    path_length = GetModuleFileNameA(NULL, path, (DWORD)sizeof(path));
    if (path_length == 0 || path_length >= sizeof(path))
        return 0;

    file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL,
                       OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
        goto cleanup;

    if (!CryptAcquireContextA(&provider, NULL, NULL, PROV_RSA_AES,
                              CRYPT_VERIFYCONTEXT))
        goto cleanup;
    if (!CryptCreateHash(provider, CALG_SHA_256, 0, 0, &hash))
        goto cleanup;

    for (;;) {
        if (!ReadFile(file, buffer, (DWORD)sizeof(buffer), &bytes_read, NULL))
            goto cleanup;
        if (bytes_read == 0)
            break;
        if (!CryptHashData(hash, buffer, bytes_read, 0))
            goto cleanup;
    }

    if (!CryptGetHashParam(hash, HP_HASHVAL, digest, &digest_length, 0))
        goto cleanup;
    valid = digest_length == sizeof(digest)
         && sa_cam_gta3_validate_sha256(digest);

cleanup:
    if (hash) CryptDestroyHash(hash);
    if (provider) CryptReleaseContext(provider, 0);
    if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
    return valid;
}
#endif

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
        && (uintptr_t)executable == UINT32_C(0x00400000)
        && sa_cam_gta3_validate_pe((const uint8_t *)executable, 0x1000u)
        && validate_running_gta3_executable();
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
        fprintf(log, "GTA III executable identity (PE + SHA-256): %s\n",
                supported_executable ? "matched" : "UNSUPPORTED - hooks disabled");
#endif
        fprintf(log, "Camera game hooks are not installed in this development build.\n");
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
