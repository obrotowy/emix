#include "x86/vmem.h"
#include "x86/mem.h"
#include <stddef.h>
#include <stdint.h>
#include "kio.h"

extern char data[];

struct list {
  struct list* next;
};

struct list* freepages;

/*
Unused yet. Gotta be used for kvminit2, to setup new pgdir
with whole 0:PTOP mapped.

struct mmap_e kmap[] = {
  { (void*) KERN_BASE, 0, EXTMEM, PTE_WRITABLE},  // BIOS memory
  { (void*) KERN_BASE + EXTMEM, VTOP(KERN_BASE + EXTMEM), VTOP(data), 0},
  { (void*) data, VTOP(data), PTOP, PTE_WRITABLE}
};


// Returns &PTE for given vaddr
pte_t* traverse_pdir(pde_t* pdir, const void* vaddr) {
  int pdi = ((uint32_t) vaddr) >> 22;
  int pti = ((uint32_t) vaddr & 0x3FFFF) >> 12;
q
  pte_t* pt = (pte_t*) (pdir[pdi] & 0xFFFFF000);
  return &pt[pti];
}
*/

void pfree(void* vaddr) {
  struct list* l;
  if ((uint32_t) vaddr % PGSIZE != 0)
    asm("int 17"::);  // TODO: switch to panic() later

  // All freed pages content is set do 0xDEADBEEF
  // mainly for debugging purposes.
  for (uint32_t* p = vaddr; p < (uint32_t*)(vaddr + PGSIZE); p+=1)
    *p = 0xDEADBEEF;

  l = (struct list*) vaddr;
  l->next = freepages;
  freepages = l;
}

// This function is called, while boot_pdir is still in use
// And only first 4MB are mapped.
void kvminit1(void* vaddr_begin, void* vaddr_end) {
  kprintf("kinit1(0x%X, 0x%X)\n", (unsigned) vaddr_begin, (unsigned) vaddr_end);
  void* p = (void*) PAGE_CEIL((uint32_t)vaddr_begin);
  kprintf("%X\n", (unsigned)p);
  for (; p < (void*) PAGE_CEIL((uint32_t)vaddr_end-1); p+=PGSIZE) {
    pfree(p);
  }
}

void* palloc() {
  struct list* r = freepages;
  freepages = r->next;
  return (void*) r;
}
