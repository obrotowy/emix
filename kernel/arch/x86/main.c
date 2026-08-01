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
  char a[] = "kielnia\n";
  asm(
    "push 8;"
    "push %0;"
    "push 0;"
    "mov eax, 0x2;"
    "int 0x80;"
    :
    : "r"(&a)
  );
  kputs("Returned from syscall :)");
  for (;;);
}