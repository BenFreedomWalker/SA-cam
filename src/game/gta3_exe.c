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

int sa_cam_gta3_validate_sha256(const uint8_t digest[32])
{
    static const uint8_t expected[32] = {
        0xB8, 0xDF, 0x59, 0xD7, 0x57, 0x0C, 0xC6, 0x0A,
        0x39, 0x1A, 0xD1, 0x1A, 0x33, 0x87, 0x89, 0xCF,
        0x4C, 0x25, 0x70, 0x46, 0x0D, 0xF7, 0x14, 0xB1,
        0x47, 0x73, 0x4E, 0x09, 0xE0, 0xBF, 0xA7, 0x44
    };
    unsigned int i;
    uint8_t difference = 0;

    if (!digest)
        return 0;
    for (i = 0; i < sizeof(expected); ++i)
        difference |= (uint8_t)(digest[i] ^ expected[i]);
    return difference == 0;
}
