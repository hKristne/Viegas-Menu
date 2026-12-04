#ifndef OFFSETS_H
#define OFFSETS_H

#include <stdint.h>

// Base address padrão do eboot.bin no PS4
#define EBOOT_BASE 0x00400000

// Offsets específicos para GTA V CUSA00419 - Patch 1.57
#define OFFSET_NATIVE_TABLE       0x033B4A80
#define OFFSET_GET_NATIVE_HANDLER 0x018A4C20
#define OFFSET_IS_DLC_PRESENT     0x00D84E10
#define OFFSET_WORLD_PTR          0x02F9A450

// Endereços absolutos em tempo de execução
inline uint64_t GetAbsoluteAddress(uint64_t offset) {
    return EBOOT_BASE + offset;
}

#endif
