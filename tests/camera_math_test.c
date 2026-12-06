#include "common/camera_math.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

#define EPSILON 0.0001f

int main(void)
{
    SaCamAngles from = { 3.0f, 0.0f };
    SaCamAngles to = { -3.0f, 1.0f };
    SaCamAngles halfway;

    assert(fabsf(sa_cam_approach(0.0f, 10.0f, 0.5f) - 5.0f) < EPSILON);
    assert(fabsf(sa_cam_approach(0.0f, 10.0f, 2.0f) - 10.0f) < EPSILON);
    assert(fabsf(sa_cam_wrap_angle(4.0f) - (4.0f - 6.28318530718f)) < EPSILON);

    halfway = sa_cam_approach_angles(from, to, 0.5f);
    assert(fabsf(fabsf(halfway.yaw) - 3.14159265359f) < 0.15f);
    assert(fabsf(halfway.pitch - 0.5f) < EPSILON);

    puts("camera math tests passed");
    return 0;
}
