#include "kio.h"

static void panic(const char* msg) {
  kprintf("panic: %s", msg);
  for (;;);
}