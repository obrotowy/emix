#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "x86/mem.h"

struct process;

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
void mmap(pde_t* pd, const void* vaddr, size_t size, uint32_t paddr, uint32_t flags);
pde_t* copy_proc_mem(pde_t* pd, unsigned size);
void load_bytecode(const void* bytecode, const unsigned size, pde_t* dst);
void pfree(void* vaddr);
pte_t* traverse_pdir(pde_t* pd, const void* vaddr, bool alloc);
void free_proc_mem(struct process* p);