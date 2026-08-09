#include "x86/mem.h"
#include "x86/pic.h"
#include "x86/idt.h"
#include "x86/vmem.h"
#include "kio.h"

extern void switchpd(uint32_t);
extern char end[];

// This page directory is only used for initialization process
// After calling kvminit2, we're supposed to use new page directory
__attribute__((aligned(PGSIZE))) pde_t boot_pdir[PD_ENTRIES] = {
  [0] = (0) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
  [KERN_BASE >> 22] = (0) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
};

void kmain() {
  init_PIC();
  init_idt();
  // Not sure why end provides physical address assuming that kernel is loaded into 0x0
  // Instead of virtual and assuming that kernel is loaded at 0x100000
  kvminit1(end, (void*)PTOV(4*1024*1024));
  pde_t* pd = setupkvm();
  kprintf("pd = 0x%X\n", (uint32_t)pd);
  switchpd(VTOP(pd));
  kprintf("pd switched.\n");
  kvminit1((void*) PTOV(4*1024*1024), (void*) PTOV(PTOP));
  // Testing that kernel page allocation works
  uint32_t* p = (uint32_t*) palloc();
  p[69] = 0x21376969;
  kprintf("0x%X: 0x%X\n", (uint32_t)p, *p);
  kprintf("0x%X: 0x%X\n", (uint32_t)(p+1), p[1]);
  kprintf("0x%X: 0x%X\n", (uint32_t)(p+69), p[69]);

  for (;;);
}