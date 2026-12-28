#pragma once

// Memory layout
#define EXTMEM 0x100000
#define PTOP 0x8000000
#define KERN_BASE 0x80000000
#define KERN_LINK 0x80100000


// Physical <-> Virtual address translation
#ifdef ASM_FILE
#define VTOP(vaddr) ((vaddr) - KERN_BASE)
#else
#define VTOP(vaddr) ((uint32_t)(vaddr) - KERN_BASE)
#endif
#define PTOV(paddr) ((uint32_t)(paddr) + KERN_BASE)

// Paging related staff
#define PAGE_SIZE 4096
#define PD_ENTRIES 1024
#define PT_ENTRIES 1024

#define PDE_PRESENT   0x1
#define PDE_WRITABLE  0x2
#define PDE_USER      0x4
#define PDE_PWT       0x8
#define PDE_PCD       0x10
#define PDE_AVAILABLE 0x20
#define PDE_PS        0x80

#define PTE_PRESENT   0x1
#define PTE_WRITABLE  0x2
#define PTE_USER      0x4
#define PTE_PWT       0x8
#define PTE_PCD       0x10
#define PTE_AVAILABLE 0x20
#define PTE_DIRTY     0x40
#define PTE_GLOBAL    0x100

#define CR4_PSE       0x10
#define CR0_PG        0x80000000
#define CR0_PE        0x1

#ifndef ASM_FILE
#include <stdint.h>
typedef uint32_t pde_t;
typedef uint32_t pte_t;
#endif

// Round vaddr to page boundry
#define PAGE_CEIL(vaddr) ((vaddr+PAGE_SIZE-1) & ~(PAGE_SIZE-1))
#define PAGE_FLOOR(vaddr) (vaddr & ~(PAGE_SIZE-1))
