#include "syscall.h"
#include <x86/trap.h>
#include "kio.h"
static void (*syscalls[])(struct trapframe* tf) = {
  [SYS_WRITE] = (void(*))&sys_write
};

void syscall(struct trapframe* tf) {
  syscalls[tf->eax]((void*) (tf->oesp)+24);
}

int argint(int i, const void* sp) {
  return *(int*)(sp+4+i*4);
}

void* argptr(int i, const void* sp) {
  return *(void**)(sp+4+i*4);
}