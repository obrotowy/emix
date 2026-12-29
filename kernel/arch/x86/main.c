#include "x86/mem.h"
#include "x86/pic.h"
#include "x86/idt.h"
#include "x86/vmem.h"
#include "x86/drivers/kbd.h"
#include "process.h"
#include "kio.h"
#include "panic.h"
#include "x86/multiboot2.h"

extern void switchpd(uint32_t);
extern char end[];

// This page directory is only used for initialization process
// After calling init_vmem, we're supposed to use new page directory
__attribute__((aligned(PAGE_SIZE))) pde_t boot_pdir[PD_ENTRIES] = {
  [0] = (0) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
  [KERN_BASE >> 22] = (0) | PDE_PRESENT | PDE_WRITABLE | PDE_PS,
};

void kmain(const uint32_t magic, const void* mbi) {
  if (magic != 0x36d76289)
    panic("Multiboot magic mismatch. Use supported bootloader");
#ifdef DEBUG
  kprintf("MBI Address: 0x%X\n", (uint32_t) mbi);
#endif
  init_PIC();
  init_idt();
  
  size_t multiboot_size = *((uint32_t*)mbi);
  
  init_vmem();
  kbd_init();
  
  struct multiboot_tag_module* mod = NULL;
  const void* ptr = mbi + 8;
  while (ptr < mbi + multiboot_size) {
    struct multiboot_tag* tag = (struct multiboot_tag*) ptr;
#ifdef DEBUG
    kprintf("Tag at 0x%X: {Type: 0x%X, Size: 0x%X}\n", tag, tag->type, tag->size);
#endif
    if (tag->type == MULTIBOOT_TAG_TYPE_MODULE) {
      mod = (struct multiboot_tag_module*)tag;
      kprintf("Kernel module %s found: 0x%X - 0x%X; size=%d\n", mod->cmdline, mod->mod_start, mod->mod_end, mod->size);
      break;
    }
    ptr = (void*) MULTIBOOT_CEIL((uint32_t)ptr + tag->size);
  }
  if (!mod)
    panic("initproc not found.");
  init_proc_elf((void*) PTOV(mod->mod_start), mod->mod_end - mod->mod_start);
  scheduler();
  for (;;);
}