#include "x86/mem.h"
#include "x86/pic.h"
#include "x86/idt.h"
#include "x86/vmem.h"
#include "kio.h"

extern void switchpd(uint32_t);
extern char end[];

// This page directory is only used for initialization process
// After calling init_vmem, we're supposed to use new page directory
__attribute__((aligned(PAGE_SIZE))) pde_t boot_pdir[PD_ENTRIES] = {
  [0] = (0) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
  [KERN_BASE >> 22] = (0) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
};

void kmain() {
  init_PIC();
  init_idt();
  init_vmem();
  // Testing that kernel page allocation works
  uint32_t* p = (uint32_t*) palloc();
  p[69] = 0x21376969;
  kprintf("0x%X: 0x%X\n", (uint32_t)p, *p);
  kprintf("0x%X: 0x%X\n", (uint32_t)(p+1), p[1]);
  kprintf("0x%X: 0x%X\n", (uint32_t)(p+69), p[69]);

  for (;;);
}