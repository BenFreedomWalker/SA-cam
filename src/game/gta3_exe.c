#include "game/gta3_exe.h"

#define PE_DOS_MAGIC       UINT16_C(0x5A4D)
#define PE_NT_MAGIC        UINT32_C(0x00004550)
#define PE_MACHINE_I386    UINT16_C(0x014C)
#define PE_OPTIONAL_PE32   UINT16_C(0x010B)
#define PE_TIMESTAMP_OFF   8u
#define PE_OPTIONAL_SIZE_OFF 20u
#define PE_OPTIONAL_OFF    24u
#define PE_ENTRY_RVA_OFF   16u
#define PE_IMAGE_BASE_OFF  28u
#define PE_IMAGE_SIZE_OFF  56u

static uint16_t read_u16(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

static uint32_t read_u32(const uint8_t *p)
{
    return (uint32_t)p[0]
         | ((uint32_t)p[1] << 8)
         | ((uint32_t)p[2] << 16)
         | ((uint32_t)p[3] << 24);
}

int sa_cam_gta3_validate_pe(const uint8_t *image, size_t mapped_size)
{
    uint32_t nt_offset;
    const uint8_t *nt;
    const uint8_t *optional;
    uint16_t optional_size;
    size_t optional_offset;

    if (!image || mapped_size < 0x40u)
        return 0;
    if (read_u16(image) != PE_DOS_MAGIC)
        return 0;

    nt_offset = read_u32(image + 0x3Cu);
    if ((size_t)nt_offset > mapped_size
        || mapped_size - (size_t)nt_offset < 24u)
        return 0;

    nt = image + nt_offset;
    if (read_u32(nt) != PE_NT_MAGIC
        || read_u16(nt + 4u) != PE_MACHINE_I386
        || read_u32(nt + PE_TIMESTAMP_OFF) != SA_CAM_GTA3_PE_TIMESTAMP)
        return 0;

    optional_offset = (size_t)nt_offset + PE_OPTIONAL_OFF;
    if (optional_offset > mapped_size)
        return 0;
    optional_size = read_u16(nt + PE_OPTIONAL_SIZE_OFF);
    if (optional_size < 60u || (size_t)optional_size > mapped_size - optional_offset)
        return 0;

    optional = image + optional_offset;
    return read_u16(optional) == PE_OPTIONAL_PE32
        && read_u32(optional + PE_ENTRY_RVA_OFF) == SA_CAM_GTA3_PE_ENTRY_RVA
        && read_u32(optional + PE_IMAGE_BASE_OFF) == UINT32_C(0x00400000)
        && read_u32(optional + PE_IMAGE_SIZE_OFF) == SA_CAM_GTA3_PE_IMAGE_SIZE;
}
