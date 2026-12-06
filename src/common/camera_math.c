#include "common/camera_math.h"

#include <math.h>

#define SA_CAM_PI 3.14159265358979323846f
#define SA_CAM_TAU (2.0f * SA_CAM_PI)

float sa_cam_wrap_angle(float angle)
{
    while (angle > SA_CAM_PI) angle -= SA_CAM_TAU;
    while (angle < -SA_CAM_PI) angle += SA_CAM_TAU;
    return angle;
}

float sa_cam_approach_angle(float current, float target, float factor)
{
    const float delta = sa_cam_wrap_angle(target - current);
    if (factor < 0.0f) factor = 0.0f;
    if (factor > 1.0f) factor = 1.0f;
    return sa_cam_wrap_angle(current + delta * factor);
}

float sa_cam_approach(float current, float target, float factor)
{
    if (factor < 0.0f) factor = 0.0f;
    if (factor > 1.0f) factor = 1.0f;
    return current + (target - current) * factor;
}

SaCamAngles sa_cam_approach_angles(SaCamAngles current, SaCamAngles target, float factor)
{
    SaCamAngles result;
    result.yaw = sa_cam_approach_angle(current.yaw, target.yaw, factor);
    result.pitch = sa_cam_approach(current.pitch, target.pitch, factor);
    return result;
}
