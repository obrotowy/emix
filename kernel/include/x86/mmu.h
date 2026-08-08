#pragma once


#define PGSIZE 4096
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

#define PGROUNDUP(vaddr) ((vaddr+PGSIZE-1) & ~(PGSIZE-1))

#ifndef ASM_FILE
#include <stdint.h>
typedef uint32_t pde_t;
typedef uint32_t pte_t;
#endif