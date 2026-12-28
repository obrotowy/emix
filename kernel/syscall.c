#include "syscall.h"
#include <x86/trap.h>
#include "kio.h"
#include "process.h"

static int (*syscalls[])(struct trapframe* tf) = {
  [SYS_EXIT] = (void(*))&sys_exit,
  [SYS_FORK] = (void(*))&sys_fork,
  [SYS_READ] = (void(*))&sys_read,
  [SYS_WRITE] = (void(*))&sys_write,
  [SYS_EXECVE] = (void(*))&sys_execve
};

void syscall(struct trapframe* tf) {
  tf->eax = syscalls[tf->eax]((void*) tf->esp);
}

int argint(int i, const void* sp) {
  return *(int*)(sp+i*4);
}

void* argptr(int i, const void* sp) {
  return *(void**)(sp+i*4);
}

// write(int fd, const void* buf, size_t size)
int sys_write(const void* sp) {
  size_t size = argint(2, sp);
  const void* buf = argptr(1, sp);
  size_t i = 0;
  while (i < size) {
    kputc(*(char*)(buf+(i++)));
  }
  return i;
}

// read(int fd, void* buf, size_t size)
int sys_read(const void* sp) {
  size_t size = argint(2, sp);
  void* buf = argptr(1, sp);
  return console_read(buf, size);
}

int sys_fork(const void* sp) {
  return fork();
}

// execve(const void* bytecode, const unsigned size)
int sys_execve(const void* sp) {
  const void* bytecode = argptr(0, sp);
  const unsigned size = argint(1, sp);
  return execve(bytecode, size);
}

// exit(int code);
int sys_exit(const void* sp) {
  const int code = argint(0, sp);
  return exit(code);
}
