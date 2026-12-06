#ifndef SA_CAM_CAMERA_MATH_H
#define SA_CAM_CAMERA_MATH_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SaCamAngles {
    float yaw;
    float pitch;
} SaCamAngles;

float sa_cam_wrap_angle(float angle);
float sa_cam_approach_angle(float current, float target, float factor);
float sa_cam_approach(float current, float target, float factor);
SaCamAngles sa_cam_approach_angles(SaCamAngles current, SaCamAngles target, float factor);

#ifdef __cplusplus
}
#endif

#endif
