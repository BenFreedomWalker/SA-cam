#ifndef SA_CAM_CONFIG_H
#define SA_CAM_CONFIG_H

typedef struct SaCamConfig {
    float mouse_sensitivity;
    float follow_smoothing;
    float camera_distance;
    int enabled;
} SaCamConfig;

void sa_cam_config_defaults(SaCamConfig *config);
void sa_cam_config_load(SaCamConfig *config, const char *path);

#endif
