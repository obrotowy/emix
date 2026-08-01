#include <x86/mmu.h>
#include <x86/mem.h>
#include <x86/pic.h>
#include <x86/idt.h>
#include <kio.h>

__attribute__((aligned(PGSIZE))) pde_t boot_pdir[PD_ENTRIES] = {
  [0] = (0) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
  [1] = (PGSIZE) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
  [2] = (PGSIZE << 1) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
  [KERN_BASE >> 22] = (0) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
  [(KERN_BASE >> 22) + 1] = (PGSIZE) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
  [(KERN_BASE >> 22) + 2] = (PGSIZE << 1) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,

};

void kmain() {
  init_PIC();
  init_idt();
  
  asm volatile (
    "xor edx, edx\n\t"
    "mov eax, 10\n\t"
    "xor ecx, ecx\n\t"
    "div ecx\n\t"
    :
    :
    : "eax", "ecx", "edx", "cc"
  );

  kputs("kielnia");
  for (;;);
}