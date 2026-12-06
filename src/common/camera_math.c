#include "common/camera_math.h"

#include <math.h>

#define SA_CAM_PI 3.14159265358979323846f
#define SA_CAM_TAU (2.0f * SA_CAM_PI)

float sa_cam_wrap_angle(float angle)
{
    if (!isfinite(angle)) return 0.0f;
    while (angle > SA_CAM_PI) angle -= SA_CAM_TAU;
    while (angle < -SA_CAM_PI) angle += SA_CAM_TAU;
    return angle;
}

float sa_cam_approach_angle(float current, float target, float factor)
{
    float delta;
    if (!isfinite(current)) current = 0.0f;
    if (!isfinite(target)) target = current;
    if (!isfinite(factor)) factor = 0.0f;
    delta = sa_cam_wrap_angle(target - current);
    if (factor < 0.0f) factor = 0.0f;
    if (factor > 1.0f) factor = 1.0f;
    return sa_cam_wrap_angle(current + delta * factor);
}

float sa_cam_approach(float current, float target, float factor)
{
    if (!isfinite(current)) current = 0.0f;
    if (!isfinite(target)) target = current;
    if (!isfinite(factor)) factor = 0.0f;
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

SaCamAngles sa_cam_apply_mouse_delta(SaCamAngles current, float delta_x,
                                     float delta_y, float sensitivity,
                                     float smoothing, float min_pitch,
                                     float max_pitch)
{
    SaCamAngles target;

    if (!isfinite(current.yaw)) current.yaw = 0.0f;
    if (!isfinite(current.pitch)) current.pitch = 0.0f;
    if (!isfinite(delta_x)) delta_x = 0.0f;
    if (!isfinite(delta_y)) delta_y = 0.0f;
    if (!isfinite(min_pitch) || !isfinite(max_pitch)) {
        min_pitch = -1.57079632679f;
        max_pitch = 1.57079632679f;
    }
    if (!isfinite(sensitivity)) sensitivity = 0.0f;
    if (!isfinite(smoothing)) smoothing = 0.0f;
    if (sensitivity < 0.0f) sensitivity = 0.0f;
    if (smoothing < 0.0f) smoothing = 0.0f;
    if (smoothing > 1.0f) smoothing = 1.0f;
    if (min_pitch > max_pitch) {
        const float swap = min_pitch;
        min_pitch = max_pitch;
        max_pitch = swap;
    }

    target.yaw = sa_cam_wrap_angle(current.yaw + delta_x * sensitivity);
    target.pitch = current.pitch + delta_y * sensitivity;
    if (target.pitch < min_pitch) target.pitch = min_pitch;
    if (target.pitch > max_pitch) target.pitch = max_pitch;

    return sa_cam_approach_angles(current, target, smoothing);
}
