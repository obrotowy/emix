#include "x86/gdt.h"

seg_desc_t GDT[] = {
  SEG(0,0,0,0), // SEG_NULL
  SEG(0, 0xFFFFF, 0xC, 0x9A), // SEG_KCODE
  SEG(0, 0xFFFFF, 0xC, 0x92), // SEG_KDATA
  SEG(0, 0xFFFFF, 0xC, 0xFA), // SEG_UCODE
  SEG(0, 0xFFFFF, 0xC, 0xF2),  // SEG_UDATA
  SEG(0,0,0,0)                // SEG_TSS will be initialized later
};

