#include "common/camera_math.h"
#include "game/gta3_layout.h"
#include "game/gta3_exe.h"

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
    SaCamAngles controlled;
    uint8_t gta3_digest[32] = {
        0xB8, 0xDF, 0x59, 0xD7, 0x57, 0x0C, 0xC6, 0x0A,
        0x39, 0x11, 0xAD, 0xE3, 0x38, 0x57, 0x89, 0xCF,
        0x4C, 0x25, 0x70, 0x46, 0x0D, 0xF7, 0x14, 0xB1,
        0x47, 0x73, 0x48, 0x9E, 0x0B, 0xFB, 0xA7, 0x44
    };
    uint8_t pe_image[0x200];
    uint8_t camera_bytes[SA_CAM_GTA3_CAMERA_CAMS
                       + SA_CAM_GTA3_CAM_COUNT * SA_CAM_GTA3_CAM_SIZE];
    SaCamGta3CameraView camera = { camera_bytes };
    SaCamGta3CamView active;
    SaCamGta3MutableCamView mutable_active;
    uint16_t mode = SA_CAM_GTA3_MODE_FOLLOW_PED;
    SaCamGta3Vector front = { 0.0f, 1.0f, 0.0f };

    assert(fabsf(sa_cam_approach(0.0f, 10.0f, 0.5f) - 5.0f) < EPSILON);
    assert(fabsf(sa_cam_approach(0.0f, 10.0f, 2.0f) - 10.0f) < EPSILON);
    assert(fabsf(sa_cam_wrap_angle(4.0f) - (4.0f - 6.28318530718f)) < EPSILON);
    assert(sa_cam_wrap_angle(INFINITY) == 0.0f);
    assert(sa_cam_wrap_angle(NAN) == 0.0f);
    assert(sa_cam_approach_angle(NAN, INFINITY, 0.5f) == 0.0f);

    halfway = sa_cam_approach_angles(from, to, 0.5f);
    assert(fabsf(fabsf(halfway.yaw) - 3.14159265359f) < 0.15f);
    assert(fabsf(halfway.pitch - 0.5f) < EPSILON);
    controlled = sa_cam_apply_mouse_delta(
        (SaCamAngles){ 3.0f, 0.0f }, 1.0f, 0.5f, 0.5f, 1.0f,
        -0.75f, 0.75f);
    assert(fabsf(controlled.yaw - sa_cam_wrap_angle(3.5f)) < EPSILON);
    assert(fabsf(controlled.pitch - 0.25f) < EPSILON);
    controlled = sa_cam_apply_mouse_delta(
        (SaCamAngles){ 0.0f, 0.7f }, 0.0f, 1.0f, 1.0f, 1.0f,
        -0.75f, 0.75f);
    assert(fabsf(controlled.pitch - 0.75f) < EPSILON);
    controlled = sa_cam_apply_mouse_delta(
        (SaCamAngles){ 0.0f, 0.0f }, 1.0f, 1.0f, 1.0f, 0.0f,
        -1.0f, 1.0f);
    assert(fabsf(controlled.yaw) < EPSILON);
    assert(fabsf(controlled.pitch) < EPSILON);
    controlled = sa_cam_apply_mouse_delta(
        (SaCamAngles){ NAN, INFINITY }, NAN, INFINITY, NAN, NAN,
        -1.0f, 1.0f);
    assert(fabsf(controlled.yaw) < EPSILON);
    assert(fabsf(controlled.pitch) < EPSILON);

    assert(sa_cam_gta3_validate_sha256(gta3_digest));
    gta3_digest[0] ^= 1;
    assert(!sa_cam_gta3_validate_sha256(gta3_digest));
    gta3_digest[0] ^= 1;

    memset(pe_image, 0, sizeof(pe_image));
    pe_image[0] = 'M'; pe_image[1] = 'Z';
    pe_image[0x3C] = 0x80;
    pe_image[0x80] = 'P'; pe_image[0x81] = 'E';
    pe_image[0x84] = 0x4C; pe_image[0x85] = 0x01;
    pe_image[0x88] = 0x14; pe_image[0x89] = 0xCE;
    pe_image[0x8A] = 0xCE; pe_image[0x8B] = 0x3C;
    pe_image[0x94] = 0xE0; pe_image[0x95] = 0x00;
    pe_image[0x98] = 0x0B; pe_image[0x99] = 0x01;
    pe_image[0xA8] = 0x70; pe_image[0xA9] = 0x1E;
    pe_image[0xAA] = 0x1C;
    pe_image[0xB4] = 0x00; pe_image[0xB5] = 0x00;
    pe_image[0xB6] = 0x40; pe_image[0xB7] = 0x00;
    pe_image[0xD0] = 0x00; pe_image[0xD1] = 0x20;
    pe_image[0xD2] = 0x58; pe_image[0xD3] = 0x00;
    assert(sa_cam_gta3_validate_pe(pe_image, sizeof(pe_image)));
    assert(!sa_cam_gta3_validate_pe(pe_image, 0x90));
    pe_image[0x88] ^= 1;
    assert(!sa_cam_gta3_validate_pe(pe_image, sizeof(pe_image)));
    pe_image[0x88] ^= 1;
    pe_image[0x84] ^= 1;
    assert(!sa_cam_gta3_validate_pe(pe_image, sizeof(pe_image)));
    pe_image[0x84] ^= 1;
    pe_image[0xA8] ^= 1;
    assert(!sa_cam_gta3_validate_pe(pe_image, sizeof(pe_image)));
    pe_image[0xA8] ^= 1;
    pe_image[0xB6] ^= 1;
    assert(!sa_cam_gta3_validate_pe(pe_image, sizeof(pe_image)));
    pe_image[0xB6] ^= 1;
    pe_image[0xD2] ^= 1;
    assert(!sa_cam_gta3_validate_pe(pe_image, sizeof(pe_image)));
    pe_image[0xD2] ^= 1;

    memset(camera_bytes, 0, sizeof(camera_bytes));
    camera_bytes[SA_CAM_GTA3_CAMERA_ACTIVE_CAM] = 2;
    memcpy(camera_bytes + SA_CAM_GTA3_CAMERA_CAMS
           + 2 * SA_CAM_GTA3_CAM_SIZE + SA_CAM_GTA3_CAM_MODE,
           &mode, sizeof(mode));

    active = sa_cam_gta3_active_cam(camera);
    assert(active.bytes == camera_bytes + SA_CAM_GTA3_CAMERA_CAMS
                          + 2 * SA_CAM_GTA3_CAM_SIZE);
    assert(sa_cam_gta3_cam_mode(active) == SA_CAM_GTA3_MODE_FOLLOW_PED);
    mutable_active.bytes = (uint8_t *)active.bytes;
    sa_cam_gta3_set_vertical_angle(mutable_active, 0.25f);
    sa_cam_gta3_set_horizontal_angle(mutable_active, -1.5f);
    sa_cam_gta3_set_distance(mutable_active, 4.0f);
    assert(fabsf(sa_cam_gta3_cam_vertical_angle(active) - 0.25f) < EPSILON);
    assert(fabsf(sa_cam_gta3_cam_horizontal_angle(active) + 1.5f) < EPSILON);
    assert(fabsf(sa_cam_gta3_cam_distance(active) - 4.0f) < EPSILON);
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
