#include "process.h"
#include "panic.h"
#include "x86/gdt.h"
#include "x86/vmem.h"
#include "x86/mem.h"
#include "x86/io.h"
#include "kio.h"
#include <elf.h>

static struct process ptable[NPROC];
static struct cpu cpu;
static int nextpid = 0;

extern void ctx_sw(struct ctx** old, struct ctx* new);

void scheduler() {
  while (1) {
    for (struct process* p = ptable; p < ptable+NPROC; ++p) {
      cli();
      switch (p->state) {
        case RUNNABLE:
          cpu.proc = p;
          p->state = RUNNING;
          switch_proc_vmem(p);
          ctx_sw(&(cpu.scheduler), p->ctx);

          // CPU continues execution here after process exit()
          // and we don't want to set ZOMBIE process back to RUNNABLE
          if (p->state == RUNNING)
            p->state = RUNNABLE;
          cpu.proc = NULL;
          break;
        case ZOMBIE:
          free_proc_mem(p);
          p->state = UNUSED;
          break;
        default:
          break;
      }
      sti();
    }
  }
}

void yield() {
  if (cpu.proc)
    ctx_sw(&(cpu.proc->ctx), cpu.scheduler);
}

void sleep(void* chan) {
  cpu.proc->chan = chan;
  cpu.proc->state = SLEEPING;
  yield();
}

void wakeup(const void* chan) {
  for (struct process* p = ptable; p < ptable+NPROC; ++p) {
    if (p->state == SLEEPING && p->chan == chan) {
      p->state = RUNNABLE;
      p->chan = NULL;
    }
  }
}

void switch_proc_vmem(struct process* p) {
  cpu.tss.ss0 = SEG_KDATA << 3;
  cpu.tss.esp0 = p->kstack + PAGE_SIZE;
  cpu.tss.iopb = (uint16_t) 0xFFFF;
  GDT[SEG_TSS] = SEG((uint32_t)&cpu.tss, sizeof(cpu.tss), 0x40, 0x89);
  ltr(SEG_TSS << 3);
  switchpd(VTOP(p->pd));
}

struct process* allocproc() {
  struct process* p = ptable;
  for (; p < &ptable[NPROC]; ++p) {
    if (p->state == UNUSED) {
      p->state = EMBRYO;
      p->kstack = palloc();
      p->pid = nextpid++;
      void* sp = p->kstack + PAGE_SIZE;
      sp -= sizeof(*p->tf);
      p->tf = (struct trapframe*) sp;
      sp -= sizeof(*p->ctx);
      p->ctx = (struct ctx*) sp;
      memset(p->ctx, 0, sizeof(*p->ctx));
      p->ctx->eip = (uint32_t) trap_ret;
      return p;
    }
  }
  panic("No UNUSED entry in ptable");
  return NULL;
}

void init_proc_vmem(pde_t* pd, const char* bytecode, size_t size) {
  char* mem = palloc();
  memset(mem, 0, PAGE_SIZE);
  mmap(pd, (void*)0, PAGE_SIZE, VTOP(mem), PTE_WRITABLE | PTE_USER);
  memcpy(mem, bytecode, size);
}

void init_proc(const void* bytecode, const size_t size) {
  struct process* p = allocproc();
  p->pd = setkpd();
  init_proc_vmem(p->pd, bytecode, size);
  p->size = size;
  p->tf->cs = (SEG_UCODE << 3) | DPL_USER;
  p->tf->ds = (SEG_UDATA << 3) | DPL_USER;
  p->tf->es = p->tf->ds;
  p->tf->ss = p->tf->ds;
  p->tf->eflags = 0x200;
  p->tf->esp = PAGE_SIZE;
  p->tf->eip = 0;
  p->state = RUNNABLE;
}

void init_proc_elf(const void* elfFile, const size_t fsize) {
  Elf32_Ehdr* elfHeader = (Elf32_Ehdr*) elfFile;
  Elf32_Phdr* programHeader = (Elf32_Phdr*) (elfFile+elfHeader->e_phoff);
  void* bytecode = elfFile + programHeader->p_offset;
  size_t size = programHeader->p_filesz;

  struct process* p = allocproc();
  p->pd = setkpd();
  init_proc_vmem(p->pd, bytecode, size);
  p->size = size;
  p->tf->cs = (SEG_UCODE << 3) | DPL_USER;
  p->tf->ds = (SEG_UDATA << 3) | DPL_USER;
  p->tf->es = p->tf->ds;
  p->tf->ss = p->tf->ds;
  p->tf->eflags = 0x200;
  p->tf->esp = PAGE_SIZE;
  p->tf->eip = elfHeader->e_entry;
  p->state = RUNNABLE;
}

int fork() {
  struct process* p = allocproc();
  if (p == NULL)
    return -1;
  p->pd = copy_proc_mem(cpu.proc->pd, cpu.proc->size);
  *p->tf = *cpu.proc->tf;
  p->parent = cpu.proc;
  p->tf->eax = 0;
  p->state = RUNNABLE;
  return p->pid;
}

// TODO: this should receive executable path, not buffer with bytecode
int execve(const void* buf, unsigned size) {
  struct process* p = cpu.proc;
  load_bytecode(buf, size, p->pd);
  p->tf->esp = PAGE_SIZE;
  p->tf->eip = 0;
  return 0;
}

int exit(int code) {
  struct process* p = cpu.proc;
  // TODO: free process memory
  p->state = ZOMBIE;
  cpu.proc = NULL;
  ctx_sw(&p->ctx, cpu.scheduler);
  return code;
}