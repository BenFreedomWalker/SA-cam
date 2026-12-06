#include "common/camera_math.h"
#include "game/gta3_layout.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define EPSILON 0.0001f

int main(void)
{
    SaCamAngles from = { 3.0f, 0.0f };
    SaCamAngles to = { -3.0f, 1.0f };
    SaCamAngles halfway;
    uint8_t camera_bytes[SA_CAM_GTA3_CAMERA_CAMS
                       + SA_CAM_GTA3_CAM_COUNT * SA_CAM_GTA3_CAM_SIZE];
    SaCamGta3CameraView camera = { camera_bytes };
    SaCamGta3CamView active;
    uint16_t mode = SA_CAM_GTA3_MODE_FOLLOW_PED;
    SaCamGta3Vector front = { 0.0f, 1.0f, 0.0f };

    assert(fabsf(sa_cam_approach(0.0f, 10.0f, 0.5f) - 5.0f) < EPSILON);
    assert(fabsf(sa_cam_approach(0.0f, 10.0f, 2.0f) - 10.0f) < EPSILON);
    assert(fabsf(sa_cam_wrap_angle(4.0f) - (4.0f - 6.28318530718f)) < EPSILON);

    halfway = sa_cam_approach_angles(from, to, 0.5f);
    assert(fabsf(fabsf(halfway.yaw) - 3.14159265359f) < 0.15f);
    assert(fabsf(halfway.pitch - 0.5f) < EPSILON);

    memset(camera_bytes, 0, sizeof(camera_bytes));
    camera_bytes[SA_CAM_GTA3_CAMERA_ACTIVE_CAM] = 2;
    memcpy(camera_bytes + SA_CAM_GTA3_CAMERA_CAMS
           + 2 * SA_CAM_GTA3_CAM_SIZE + SA_CAM_GTA3_CAM_MODE,
           &mode, sizeof(mode));

    active = sa_cam_gta3_active_cam(camera);
    assert(active.bytes == camera_bytes + SA_CAM_GTA3_CAMERA_CAMS
                          + 2 * SA_CAM_GTA3_CAM_SIZE);
    assert(sa_cam_gta3_cam_mode(active) == SA_CAM_GTA3_MODE_FOLLOW_PED);
    assert(sa_cam_gta3_is_follow_mode(sa_cam_gta3_cam_mode(active)));
    assert(sa_cam_gta3_is_follow_mode(SA_CAM_GTA3_MODE_BEHIND_CAR));
    assert(!sa_cam_gta3_is_follow_mode(SA_CAM_GTA3_MODE_AIMING));
    assert(!sa_cam_gta3_is_follow_mode(SA_CAM_GTA3_MODE_SNIPER));
    assert(!sa_cam_gta3_is_follow_mode(SA_CAM_GTA3_MODE_FIXED));
    memcpy(camera_bytes + SA_CAM_GTA3_CAMERA_CAMS + 2 * SA_CAM_GTA3_CAM_SIZE + SA_CAM_GTA3_CAM_FRONT, &front, sizeof(front));
    {
        SaCamGta3Vector read_front = sa_cam_gta3_read_vector(active.bytes, SA_CAM_GTA3_CAM_FRONT);
        assert(fabsf(read_front.x) < EPSILON);
        assert(fabsf(read_front.y - 1.0f) < EPSILON);
        assert(fabsf(read_front.z) < EPSILON);
    }

    camera_bytes[SA_CAM_GTA3_CAMERA_ACTIVE_CAM] = SA_CAM_GTA3_CAM_COUNT;
    assert(sa_cam_gta3_active_cam(camera).bytes == NULL);
    camera.bytes = NULL;
    assert(sa_cam_gta3_active_cam(camera).bytes == NULL);

    puts("camera math and GTA III layout tests passed");
    return 0;
}
