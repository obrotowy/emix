#include <x86/drivers/kbd.h>
#include "kio.h"
#include "process.h"

struct input{
  char buf[128];
  unsigned read_idx;
  unsigned write_idx;
  unsigned edit_idx;
} input;

void console_interrupt() {
  char c = kbd_getc();
  if (c != NO) {
    input.buf[input.edit_idx++] = c;
    kputc(c);
  }
  if (c == '\n') {
    input.write_idx = input.edit_idx;
    wakeup(&input);
  }
}

int console_read(char* buf, int size) {
  sleep(&input);
  int n_size = input.write_idx - input.read_idx;
  memcpy(buf, input.buf+input.read_idx, n_size);
  input.read_idx = input.write_idx;
  return n_size;
}