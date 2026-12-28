#include "process.h"
#include "x86/vmem.h"
#include "x86/mem.h"
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "panic.h"
#include "kio.h"
#include "x86/io.h"


// Symbols provided by linker
extern char data[]; // Points to begining of .data segment
extern char end[];  // Points to end of kernel binary

// Kernel Memory Map
#define KMAP_ENTRIES 3
struct mmap_e kmap[] = {
  { (void*) KERN_BASE, 0, EXTMEM, PTE_WRITABLE},  // BIOS memory
  { (void*) KERN_BASE + EXTMEM, VTOP(KERN_BASE + EXTMEM), VTOP(data), 0},
  { (void*) data, VTOP(data), PTOP, PTE_WRITABLE}
};

struct list {
  struct list* next;
};

struct list* freepages;

static pde_t* kpdir;


// Returns &PTE for given vaddr
pte_t* traverse_pdir(pde_t* pd, const void* vaddr, bool alloc) {
  int pdi = ((uint32_t) vaddr) >> 22;
  int pti = ((uint32_t) vaddr & 0x3FFFFF) >> 12;
  //kprintf("VA: 0x%X, PTI: %d\n", vaddr, pti);
  pde_t* pde = &pd[pdi];
  pde_t* pt;
  // Page is present, just return the &PTE
  if (*pde & PDE_PRESENT) {
    pt = (pte_t*) PTOV(((*pde) & 0xFFFFF000));
  }
  else if (alloc) {
    pt = (pte_t*)palloc();    // Allocate a page to store Page Table in it
    memset(pt, 0, PAGE_SIZE);
    *pde = VTOP(pt) | PDE_PRESENT | PDE_WRITABLE | PDE_USER; // TODO: we don't necessarily need PDE_USER here
  }
  else {return NULL;}

  return &pt[pti];
}

void pfree(void* vaddr) {
  struct list* l;
  if ((uint32_t) vaddr % PAGE_SIZE != 0)
    panic("pfree(): vaddr not aligned to page size.");

  // All freed pages content is set do 0xDEADBEEF
  // mainly for debugging purposes.
  //for (uint32_t* p = vaddr; p < (uint32_t*)(vaddr + PAGE_SIZE); p+=1)
  //  *p = 0xDEADBEEF;
  
  l = (struct list*) vaddr;
  l->next = freepages;
  freepages = l;
}

void init_vmem() {
  kprintf("vmem: assuming %d MB of memory.\n", (PTOP / 1024 / 1024));
  freerange((void*) PTOV(3*1024*1024), (void*) PTOV(4*1024*1024));
  kpdir = setkpd();
  switchpd(VTOP(kpdir));
  freerange((void*) PTOV(4*1024*1024), (void*) PTOV(PTOP));
}

void freerange(void* vaddr_begin, void* vaddr_end) {
  void* p = (void*) PAGE_CEIL((uint32_t) vaddr_begin);
  for (; p < (void*) PAGE_CEIL((uint32_t) vaddr_end - 1); p += PAGE_SIZE) {
    pfree(p);
  }
}

void* palloc() {
  // TODO: Add some error handling
  struct list* r = freepages;
  freepages = r->next;
  return (void*) r;
}

void mmap(pde_t* pd, const void* vaddr, size_t size, uint32_t paddr, uint32_t flags) {
  void* begin = (void*) PAGE_CEIL((uint32_t) vaddr);
  if (vaddr < begin)
    panic("mmap: begin vaddr is not aligned.\n");
  void* end = (void*) PAGE_CEIL((uint32_t)begin + size);
  for (uint32_t i = 0; begin+i<end; i += PAGE_SIZE) {
    pte_t* pte = traverse_pdir(pd, begin+i, true);
    if (*pte & PTE_PRESENT)
      panic("Tried to map virtual address which is already mapped\n");
    *pte = (paddr + i) | PTE_PRESENT | flags;
  }
}

pde_t* setkpd() {
  pde_t* pd = palloc();
  memset(pd, 0, PAGE_SIZE);
  struct mmap_e* k = kmap;
  for (; k < kmap + KMAP_ENTRIES; ++k) {
    mmap(pd, k->vaddr, (k->paddr_end - k->paddr_begin), k->paddr_begin, k->flags);
  }
  return pd;
}

pde_t* copy_proc_mem(const pde_t* src, unsigned size) {
  pde_t* d;
  pte_t* pte;
  uint32_t paddr, flags;
  char* mem;

  if ((d = setkpd()) == NULL)
    return NULL;
  for (int i = 0; i < size; i += PAGE_SIZE) {
    if ((pte = traverse_pdir(src, (void*) i, false)) == 0)
      panic("copyuvm: pte should exist.");
    if (!(*pte & PTE_PRESENT))
      panic("copyuvm: page not present");
    paddr = *pte & 0xFFFFF000;
    flags = *pte & 0xFFF;
    if ((mem = palloc()) == NULL)
      panic("copyuvm: page allocation failed");
    memcpy(mem, (char*)PTOV(paddr), PAGE_SIZE);
    mmap(d, (void*)i, PAGE_SIZE, VTOP(mem), flags);
  }

  return d;
}

void load_bytecode(const void* bytecode, const unsigned size, pde_t* dst) {
  pte_t* pte;
  // TODO: This will crash if bytecode is longer than single page
  for (unsigned i = 0; i<size; i += PAGE_SIZE) {
    if ((pte = traverse_pdir(dst, (void*)i, false)) == NULL)
      panic("load_bytecode: page should exist");
    unsigned paddr = *pte & 0xFFFFF000;
    memcpy((void*)PTOV(paddr), bytecode+i, size);
  }
}

void free_proc_mem(struct process* p) {
  if (get_cr3() != VTOP(p->pd))
    switchpd(VTOP(kpdir));
    
  for (unsigned pde_i = 0; pde_i < PD_ENTRIES; ++pde_i) {
    pde_t* pde = &p->pd[pde_i];
    if (*pde & PDE_PRESENT) {
      pte_t* pt = (pte_t*)PTOV(*pde & 0xFFFFF000);
      for (unsigned pte_i = 0; pte_i < PT_ENTRIES; ++pte_i) {
        pte_t* pte = &pt[pte_i];
        if (*pte & PTE_PRESENT && *pte & PTE_USER)
          pfree((void*)PTOV(*pte & 0xFFFFF000));
      }
      pfree((void*)PTOV(*pde & 0xFFFFF000));
    }
  }
  pfree(p->kstack);
  pfree(p->pd);
}