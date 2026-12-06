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
#define SA_CAM_GTA3_CAM_VERTICAL_ANGLE  UINT32_C(0x000000A8)
#define SA_CAM_GTA3_CAM_HORIZONTAL_ANGLE UINT32_C(0x000000B8)
#define SA_CAM_GTA3_CAM_DISTANCE        UINT32_C(0x000000C0)
#define SA_CAM_GTA3_CAM_FRONT           UINT32_C(0x00000140)
#define SA_CAM_GTA3_CAM_SOURCE          UINT32_C(0x0000014C)
#define SA_CAM_GTA3_CAM_UP              UINT32_C(0x00000164)
#define SA_CAM_GTA3_CAM_TARGET_ENTITY   UINT32_C(0x00000188)

#define SA_CAM_GTA3_CAM_COUNT 3

/* Values from GTA III eCamMode. */
enum SaCamGta3Mode {
    SA_CAM_GTA3_MODE_BEHIND_CAR = 3,
    SA_CAM_GTA3_MODE_FOLLOW_PED = 4,
    SA_CAM_GTA3_MODE_FOLLOW_PED_WITH_BIND = 20
};

typedef struct SaCamGta3CameraView {
    const uint8_t *bytes;
} SaCamGta3CameraView;

typedef struct SaCamGta3CamView {
    const uint8_t *bytes;
} SaCamGta3CamView;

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

#endif
