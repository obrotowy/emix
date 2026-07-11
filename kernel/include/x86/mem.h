#pragma once
#define KERN_BASE 0x80000000

#define VTOP(vaddr) (vaddr - KERN_BASE)
#define PTOV(paddr) (paddr + KERN_BASE)