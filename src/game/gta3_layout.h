#ifndef SA_CAM_GTA3_LAYOUT_H
#define SA_CAM_GTA3_LAYOUT_H

/*
 * GTA III classic PC camera layout.
 *
 * Layout values are from the Plugin-SDK GTA III 1.0/1.1 structure
 * declarations and are being checked against the user's 2002 PE dump.
 * Do not dereference TheCamera until the executable fingerprint has
 * been checked by the runtime.
 */
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SA_CAM_GTA3_IMAGE_BASE          UINT32_C(0x00400000)
#define SA_CAM_GTA3_THE_CAMERA          UINT32_C(0x006FACF8)
#define SA_CAM_GTA3_CAMERA_PROCESS      UINT32_C(0x0046D3F0)
#define SA_CAM_GTA3_CAMERA_SIZE         UINT32_C(0x0000E9D8)

#define SA_CAM_GTA3_CAMERA_ACTIVE_CAM   UINT32_C(0x00000076)
#define SA_CAM_GTA3_CAMERA_CAMS         UINT32_C(0x000001A4)
#define SA_CAM_GTA3_CAM_SIZE            UINT32_C(0x000001A4)
#define SA_CAM_GTA3_CAM_MODE            UINT32_C(0x0000000C)
#define SA_CAM_GTA3_CAM_TIME_ELAPSED     UINT32_C(0x00000094)
#define SA_CAM_GTA3_CAM_TRUE_BETA        UINT32_C(0x0000009C)
#define SA_CAM_GTA3_CAM_TRUE_ALPHA       UINT32_C(0x000000A0)
#define SA_CAM_GTA3_CAM_VERTICAL_ANGLE  UINT32_C(0x000000A8)
#define SA_CAM_GTA3_CAM_HORIZONTAL_ANGLE UINT32_C(0x000000B8)
#define SA_CAM_GTA3_CAM_DISTANCE        UINT32_C(0x000000C0)
#define SA_CAM_GTA3_CAM_DISTANCE_SPEED   UINT32_C(0x000000C4)
#define SA_CAM_GTA3_CAM_MIN_DISTANCE     UINT32_C(0x000000C8)
#define SA_CAM_GTA3_CAM_MAX_DISTANCE     UINT32_C(0x000000CC)
#define SA_CAM_GTA3_CAM_FRONT           UINT32_C(0x00000140)
#define SA_CAM_GTA3_CAM_SOURCE          UINT32_C(0x0000014C)
#define SA_CAM_GTA3_CAM_UP              UINT32_C(0x00000164)
#define SA_CAM_GTA3_CAM_TARGET_ENTITY   UINT32_C(0x00000188)
#define SA_CAM_GTA3_CAM_CAMERA_DISTANCE UINT32_C(0x0000018C)
#define SA_CAM_GTA3_CAM_IDEAL_ALPHA      UINT32_C(0x00000190)

#define SA_CAM_GTA3_CAM_COUNT 3

/* Values from GTA III eCamMode. */
enum SaCamGta3Mode {
    SA_CAM_GTA3_MODE_NONE = 0,
    SA_CAM_GTA3_MODE_TOP_DOWN = 1,
    SA_CAM_GTA3_MODE_GTA_CLASSIC = 2,
    SA_CAM_GTA3_MODE_BEHIND_CAR = 3,
    SA_CAM_GTA3_MODE_FOLLOW_PED = 4,
    SA_CAM_GTA3_MODE_AIMING = 5,
    SA_CAM_GTA3_MODE_DEBUG = 6,
    SA_CAM_GTA3_MODE_SNIPER = 7,
    SA_CAM_GTA3_MODE_ROCKET_LAUNCHER = 8,
    SA_CAM_GTA3_MODE_FIXED = 15,
    SA_CAM_GTA3_MODE_FIRST_PERSON = 16,
    SA_CAM_GTA3_MODE_CAM_ON_A_STRING = 18,
    SA_CAM_GTA3_MODE_FOLLOW_PED_WITH_BIND = 20,
    SA_CAM_GTA3_MODE_BEHIND_BOAT = 22,
    SA_CAM_GTA3_MODE_PLAYER_FALLEN_WATER = 23
};

typedef struct SaCamGta3CameraView {
    const uint8_t *bytes;
} SaCamGta3CameraView;

typedef struct SaCamGta3CamView {
    const uint8_t *bytes;
} SaCamGta3CamView;

typedef struct SaCamGta3Vector {
    float x;
    float y;
    float z;
} SaCamGta3Vector;

static inline float sa_cam_gta3_read_float(const uint8_t *bytes, size_t offset)
{
    float value = 0.0f;
    if (bytes) memcpy(&value, bytes + offset, sizeof(value));
    return value;
}

static inline SaCamGta3Vector sa_cam_gta3_read_vector(const uint8_t *bytes, size_t offset)
{
    SaCamGta3Vector value = { 0.0f, 0.0f, 0.0f };
    if (bytes) memcpy(&value, bytes + offset, sizeof(value));
    return value;
}

/*
 * Returns a view of the active CCam slot, or NULL for an invalid camera
 * pointer / active slot. The caller must first validate the game executable.
 */
static inline SaCamGta3CamView
sa_cam_gta3_active_cam(SaCamGta3CameraView camera)
{
    SaCamGta3CamView result = { NULL };
    uint8_t active;

    if (!camera.bytes)
        return result;

    active = camera.bytes[SA_CAM_GTA3_CAMERA_ACTIVE_CAM];
    if (active >= SA_CAM_GTA3_CAM_COUNT)
        return result;

    result.bytes = camera.bytes + SA_CAM_GTA3_CAMERA_CAMS
                 + (size_t)active * SA_CAM_GTA3_CAM_SIZE;
    return result;
}

static inline uint16_t
sa_cam_gta3_cam_mode(SaCamGta3CamView cam)
{
    uint16_t mode = 0;
    if (cam.bytes)
        memcpy(&mode, cam.bytes + SA_CAM_GTA3_CAM_MODE, sizeof(mode));
    return mode;
}

/* Only ordinary follow modes are eligible for the SA-style controller. */
static inline int sa_cam_gta3_is_follow_mode(uint16_t mode)
{
    return mode == SA_CAM_GTA3_MODE_FOLLOW_PED
        || mode == SA_CAM_GTA3_MODE_FOLLOW_PED_WITH_BIND
        || mode == SA_CAM_GTA3_MODE_BEHIND_CAR;
}

#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
_Static_assert(SA_CAM_GTA3_CAM_MODE == 0x0C, "CCam mode offset changed");
_Static_assert(SA_CAM_GTA3_CAM_VERTICAL_ANGLE == 0xA8, "CCam alpha offset changed");
_Static_assert(SA_CAM_GTA3_CAM_HORIZONTAL_ANGLE == 0xB8, "CCam beta offset changed");
_Static_assert(SA_CAM_GTA3_CAM_FRONT == 0x140, "CCam front offset changed");
_Static_assert(SA_CAM_GTA3_CAM_SOURCE == 0x14C, "CCam source offset changed");
_Static_assert(SA_CAM_GTA3_CAM_UP == 0x164, "CCam up offset changed");
_Static_assert(SA_CAM_GTA3_CAM_TARGET_ENTITY == 0x188, "CCam target offset changed");
#endif

#endif
