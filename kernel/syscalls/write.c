#include <stddef.h>
#include "kio.h"
#include "syscall.h"
#include "x86/trap.h"
#include "console.h"

// write(int fd, const void* buf, size_t size)
unsigned sys_write(const void* sp) {
  size_t size = argint(2, sp);
  const void* buf = argptr(1, sp);
  size_t i = 0;
  while (i < size) {
    kputc(*(char*)(buf+(i++)));
  }
  return i;
}

// read(int fd, void* buf, size_t size)
unsigned sys_read(const void* sp) {
  size_t size = argint(2, sp);
  void* buf = argptr(1, sp);
  return console_read(buf, size);
}