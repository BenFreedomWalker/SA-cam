#include "common/config.h"

#include <stdlib.h>
#include <math.h>
#include <windows.h>

static float read_float(const char *path, const char *key, float fallback)
{
    char value[64];
    char *end = NULL;
    float parsed;

    if (GetPrivateProfileStringA("Camera", key, "", value,
                                 (DWORD)sizeof(value), path) == 0)
        return fallback;

    parsed = strtof(value, &end);
    if (end == value || *end != '\0' || !isfinite(parsed))
        return fallback;
    return parsed;
}

void sa_cam_config_defaults(SaCamConfig *config)
{
    if (!config) return;
    config->mouse_sensitivity = 1.0f;
    config->follow_smoothing = 0.18f;
    config->camera_distance = 3.0f;
    config->enabled = 1;
}

void sa_cam_config_load(SaCamConfig *config, const char *path)
{
    if (!config || !path) return;

    sa_cam_config_defaults(config);
    config->mouse_sensitivity = read_float(path, "MouseSensitivity", 1.0f);
    config->follow_smoothing = read_float(path, "FollowSmoothing", 0.18f);
    config->camera_distance = read_float(path, "CameraDistance", 3.0f);
    config->enabled = GetPrivateProfileIntA("Camera", "Enabled", 1, path) != 0;

    if (config->mouse_sensitivity < 0.05f) config->mouse_sensitivity = 0.05f;
    if (config->mouse_sensitivity > 10.0f) config->mouse_sensitivity = 10.0f;
    if (config->follow_smoothing < 0.01f) config->follow_smoothing = 0.01f;
    if (config->follow_smoothing > 1.0f) config->follow_smoothing = 1.0f;
    if (config->camera_distance < 0.5f) config->camera_distance = 0.5f;
    if (config->camera_distance > 20.0f) config->camera_distance = 20.0f;
}
