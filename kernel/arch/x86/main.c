#include "x86/mem.h"
#include "x86/pic.h"
#include "x86/idt.h"
#include "x86/vmem.h"
#include "x86/drivers/kbd.h"
#include "process.h"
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
  kbd_init();
  init_idt();
  init_vmem();

  init_proc();
  scheduler();
  for (;;);
}