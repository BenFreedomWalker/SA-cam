#ifndef SA_CAM_GTA3_EXE_H
#define SA_CAM_GTA3_EXE_H

#include <stddef.h>
#include <stdint.h>

/* Exact PE identity supplied for the target classic GTA III executable. */
#define SA_CAM_GTA3_PE_TIMESTAMP   UINT32_C(0x3CCECE14)
#define SA_CAM_GTA3_PE_IMAGE_SIZE UINT32_C(0x00582000)
#define SA_CAM_GTA3_PE_ENTRY_RVA  UINT32_C(0x001C1E70)

int sa_cam_gta3_validate_pe(const uint8_t *image, size_t mapped_size);
int sa_cam_gta3_validate_sha256(const uint8_t digest[32]);

#endif
