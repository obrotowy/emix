#include <x86/mmu.h>
#include <x86/mem.h>
#include <x86/pic.h>
#include <x86/idt.h>
#include <x86/vmem.h>
#include <kio.h>

extern void* end;

__attribute__((aligned(PGSIZE))) pde_t boot_pdir[PD_ENTRIES] = {
  [0] = (0) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
  [KERN_BASE >> 22] = (0) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
};

void kmain() {
  init_PIC();
  init_idt();
  // Not sure why end provides physical address assuming that kernel is loaded into 0x0
  // Instead of virtual and assuming that kernel is loaded at 0x100000
  kinit1(PTOV(end+EXTMEM), (void*)PTOV(4*1024*1024));
  for (int i = 0; i<10; ++i) {
    uint32_t* p = (uint32_t*) palloc();
    kprintf("Allocated new page: 0x%X\n", (unsigned) p);
    p[69] = 0xDEADBEEF;
    kprintf("0x%X: 0x%X\n", (unsigned)(p+69), p[69]);
  }
  for (;;);
}