#include <kio.h>
#include <stdint.h>
#include <x86/mem.h>

#define VGA_WIDTH 80
#define VGA_HEIGH 25
#define COLOR 0x07

static unsigned cur_pos_x = 0;
static unsigned cur_pos_y = 0;
static uint16_t* vga_buf = (uint16_t*) PTOV(0xB8000);

void kputc(const char c) {
  if (c == '\n') {
    cur_pos_x = 0;
    ++cur_pos_y;
    return;
  }
  vga_buf[cur_pos_y * VGA_WIDTH + cur_pos_x++] = (uint16_t) c | (uint16_t) COLOR << 8;
  if (cur_pos_x >= VGA_WIDTH) {
    cur_pos_x = 0;
    ++cur_pos_y;
  }
}

void kputs(const char* s) {
  char* p = s;
  while (*p != '\0') {
    kputc(*(p++));
  }
}