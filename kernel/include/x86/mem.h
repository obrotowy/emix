#pragma once
#define EXTMEM 0x100000
#define PTOP 0xE0000000
#define KERN_BASE 0x80000000

#ifdef ASM_FILE
#define VTOP(vaddr) (vaddr - KERN_BASE)
#else
#define VTOP(vaddr) ((uint32_t) vaddr - KERN_BASE)
#endif
#define PTOV(paddr) (paddr + KERN_BASE)
