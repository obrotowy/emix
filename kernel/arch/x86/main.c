#include <x86/mmu.h>
#include <x86/mmap.h>

__attribute__((aligned(PGSIZE))) pde_t boot_pdir[PD_ENTRIES] = {
  [0] = (0) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
  [1] = (PGSIZE) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
  [KERN_BASE >> 22] = (0) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
  [KERN_BASE >> 22 + 1] = (PGSIZE) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
};
