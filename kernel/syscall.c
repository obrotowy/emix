#include "syscall.h"
#include <x86/trap.h>
#include "kio.h"
static void (*syscalls[])(struct trapframe* tf) = {
  [SYS_WRITE] = (void(*))&sys_write
};

void syscall(struct trapframe* tf) {
  syscalls[tf->eax]((void*) tf->esp);
}

int argint(int i, const void* sp) {
  return *(int*)(sp+i*4);
}

void* argptr(int i, const void* sp) {
  return *(void**)(sp+i*4);
}