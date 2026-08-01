#include <stddef.h>
#include "kio.h"
#include "syscall.h"
#include "x86/trap.h"

// write(int fd, const void* buf, size_t size)
size_t sys_write(const void* sp) {
  size_t size = argint(2, sp);
  const void* buf = argptr(1, sp);
  size_t i = 0;
  while (i < size) {
    kputc(*(char*)(buf+(i++)));
  }
  return i;
}