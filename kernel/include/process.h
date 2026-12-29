#pragma once
#include "x86/mem.h"
#include <stdint.h>
#include <stddef.h>
#include "x86/trap.h"
#define NPROC 32

#ifndef ASM_FILE

enum pstate {
  UNUSED,
  EMBRYO,
  SLEEPING,
  RUNNABLE,
  RUNNING, 
  ZOMBIE
};


struct tss {
  uint16_t link;
  uint16_t rsv0;
  void* esp0;
  uint16_t ss0;
  uint16_t rsv1;
  void* esp1;
  uint16_t ss1;
  uint16_t rsv2;
  void* esp2;
  uint16_t ss2;
  uint16_t rsv3;
  uint32_t cr3;
  void* eip;
  uint32_t eflags;
  uint32_t eax;
  uint32_t ecx;
  uint32_t edx;
  uint32_t ebx;
  void* esp;
  void* ebp;
  uint32_t esi;
  uint32_t edi;
  uint16_t es;
  uint16_t rsv4;
  uint16_t cs;
  uint16_t rsv5;
  uint16_t ss;
  uint16_t rsv6;
  uint16_t ds;
  uint16_t rsv7;
  uint16_t fs;
  uint16_t rsv8;
  uint16_t ldtr;
  uint32_t rsv9;
  uint16_t iopb;
  uint32_t ssp; 
} __attribute__((packed));

struct ctx {
  uint32_t edi;
  uint32_t esi;
  uint32_t ebx;
  uint32_t ebp;
  uint32_t eip;
};

struct process {
  unsigned size;
  pde_t* pd;
  void* kstack;
  enum pstate state;
  unsigned pid;
  struct process* parent;
  struct trapframe* tf;
  struct ctx* ctx;
  void* chan;
  char name[16];
};

struct cpu {
  struct process* proc;
  struct ctx* scheduler;
  struct tss tss;
};

static inline void ltr(uint16_t desc) {
  asm volatile (
    "ltr %0"
    :
    : "r"(desc)
  );
}

void init_proc(const void* bytecode, const size_t size);
void init_proc_elf(const void* elfFile, const size_t fsize);
void scheduler();
void switch_proc_vmem(struct process* p);
void yield();
void sleep(void* chan);
void wakeup(const void* chan);
int fork();
int execve(const void* bytecode, const unsigned size);
int exit(int code);
void freeproc(struct process* p);
#endif