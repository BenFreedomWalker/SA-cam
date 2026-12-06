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
    SA_CAM_GTA3_MODE_MODELVIEW = 9,
    SA_CAM_GTA3_MODE_BILL = 10,
    SA_CAM_GTA3_MODE_SYPHON = 11,
    SA_CAM_GTA3_MODE_CIRCLE = 12,
    SA_CAM_GTA3_MODE_CHEESY_ZOOM = 13,
    SA_CAM_GTA3_MODE_WHEEL_CAM = 14,
    SA_CAM_GTA3_MODE_FIXED = 15,
    SA_CAM_GTA3_MODE_FIRST_PERSON = 16,
    SA_CAM_GTA3_MODE_FLYBY = 17,
    SA_CAM_GTA3_MODE_CAM_ON_A_STRING = 18,
    SA_CAM_GTA3_MODE_REACTION = 19,
    SA_CAM_GTA3_MODE_FOLLOW_PED_WITH_BIND = 20,
    SA_CAM_GTA3_MODE_CHRIS = 21,
    SA_CAM_GTA3_MODE_BEHIND_BOAT = 22,
    SA_CAM_GTA3_MODE_PLAYER_FALLEN_WATER = 23,
    SA_CAM_GTA3_MODE_CAM_ON_TRAIN_ROOF = 24,
    SA_CAM_GTA3_MODE_CAM_RUNNING_SIDE_TRAIN = 25,
    SA_CAM_GTA3_MODE_BLOOD_ON_THE_TRACKS = 26,
    SA_CAM_GTA3_MODE_PASSENGER = 27,
    SA_CAM_GTA3_MODE_SYPHON_CRIM_IN_FRONT = 28,
    SA_CAM_GTA3_MODE_PED_DEAD = 29,
    SA_CAM_GTA3_MODE_PILLOWS_PAPS = 30,
    SA_CAM_GTA3_MODE_LOOK_AT_CARS = 31,
    SA_CAM_GTA3_MODE_ARREST_CAM_ONE = 32,
    SA_CAM_GTA3_MODE_ARREST_CAM_TWO = 33,
    SA_CAM_GTA3_MODE_M16_FIRST_PERSON = 34,
    SA_CAM_GTA3_MODE_SPECIAL_FIXED_FOR_SYPHON = 35,
    SA_CAM_GTA3_MODE_FIGHT_CAM = 36,
    SA_CAM_GTA3_MODE_TOP_DOWN_PED = 37,
    SA_CAM_GTA3_MODE_SNIPER_RUNABOUT = 38,
    SA_CAM_GTA3_MODE_ROCKET_LAUNCHER_RUNABOUT = 39,
    SA_CAM_GTA3_MODE_FIRST_PERSON_RUNABOUT = 40,
    SA_CAM_GTA3_MODE_M16_FIRST_PERSON_RUNABOUT = 41,
    SA_CAM_GTA3_MODE_FIGHT_CAM_RUNABOUT = 42,
    SA_CAM_GTA3_MODE_EDITOR = 43,
    SA_CAM_GTA3_MODE_HELI_CANNON_FIRST_PERSON = 44
};

typedef struct SaCamGta3CameraView {
    const uint8_t *bytes;
} SaCamGta3CameraView;

typedef struct SaCamGta3CamView {
    const uint8_t *bytes;
} SaCamGta3CamView;

typedef struct SaCamGta3MutableCamView {
    uint8_t *bytes;
} SaCamGta3MutableCamView;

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

static inline float sa_cam_gta3_cam_vertical_angle(SaCamGta3CamView cam)
{
    return sa_cam_gta3_read_float(cam.bytes, SA_CAM_GTA3_CAM_VERTICAL_ANGLE);
}

static inline float sa_cam_gta3_cam_horizontal_angle(SaCamGta3CamView cam)
{
    return sa_cam_gta3_read_float(cam.bytes, SA_CAM_GTA3_CAM_HORIZONTAL_ANGLE);
}

static inline float sa_cam_gta3_cam_distance(SaCamGta3CamView cam)
{
    return sa_cam_gta3_read_float(cam.bytes, SA_CAM_GTA3_CAM_DISTANCE);
}

static inline void sa_cam_gta3_write_float(SaCamGta3MutableCamView cam,
                                            size_t offset, float value)
{
    if (cam.bytes)
        memcpy(cam.bytes + offset, &value, sizeof(value));
}

static inline void sa_cam_gta3_set_vertical_angle(SaCamGta3MutableCamView cam,
                                                   float value)
{
    sa_cam_gta3_write_float(cam, SA_CAM_GTA3_CAM_VERTICAL_ANGLE, value);
}

static inline void sa_cam_gta3_set_horizontal_angle(SaCamGta3MutableCamView cam,
                                                     float value)
{
    sa_cam_gta3_write_float(cam, SA_CAM_GTA3_CAM_HORIZONTAL_ANGLE, value);
}

static inline void sa_cam_gta3_set_distance(SaCamGta3MutableCamView cam,
                                             float value)
{
    sa_cam_gta3_write_float(cam, SA_CAM_GTA3_CAM_DISTANCE, value);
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
_Static_assert(SA_CAM_GTA3_CAM_TIME_ELAPSED == 0x94, "CCam elapsed-time offset changed");
_Static_assert(SA_CAM_GTA3_CAM_TRUE_BETA == 0x9C, "CCam true-beta offset changed");
_Static_assert(SA_CAM_GTA3_CAM_TRUE_ALPHA == 0xA0, "CCam true-alpha offset changed");
_Static_assert(SA_CAM_GTA3_CAM_VERTICAL_ANGLE == 0xA8, "CCam vertical-angle offset changed");
_Static_assert(SA_CAM_GTA3_CAM_HORIZONTAL_ANGLE == 0xB8, "CCam horizontal-angle offset changed");
_Static_assert(SA_CAM_GTA3_CAM_DISTANCE == 0xC0, "CCam distance offset changed");
_Static_assert(SA_CAM_GTA3_CAM_FRONT == 0x140, "CCam front offset changed");
_Static_assert(SA_CAM_GTA3_CAM_SOURCE == 0x14C, "CCam source offset changed");
_Static_assert(SA_CAM_GTA3_CAM_UP == 0x164, "CCam up offset changed");
_Static_assert(SA_CAM_GTA3_CAM_TARGET_ENTITY == 0x188, "CCam target offset changed");
_Static_assert(SA_CAM_GTA3_CAM_IDEAL_ALPHA == 0x190, "CCam ideal-alpha offset changed");
_Static_assert(SA_CAM_GTA3_CAM_SIZE == 0x1A4, "CCam size changed");
_Static_assert(SA_CAM_GTA3_CAMERA_CAMS == 0x1A4, "CCamera camera-array offset changed");
_Static_assert(SA_CAM_GTA3_CAMERA_ACTIVE_CAM == 0x76, "CCamera active-index offset changed");
_Static_assert(SA_CAM_GTA3_CAMERA_SIZE == 0xE9D8, "CCamera size changed");
#endif

#endif
