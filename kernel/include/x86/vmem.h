#include <stdint.h>
#include <x86/mmu.h>

struct mmap_e {
  void* vaddr;
  uint32_t paddr_begin;
  uint32_t paddr_end;
  uint32_t flags;
};

void kinit1(void* vaddr_begin, void* vaddr_end);
void* palloc();