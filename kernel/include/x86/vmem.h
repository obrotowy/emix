#include <stdint.h>
#include "x86/mem.h"

struct mmap_e {
  void* vaddr;
  uint32_t paddr_begin;
  uint32_t paddr_end;
  uint32_t flags;
};

void switchpd(uint32_t paddr);
void init_vmem();
void freerange(void* vaddr_begin, void* vaddr_end);
void* palloc();
pde_t* setkpd();