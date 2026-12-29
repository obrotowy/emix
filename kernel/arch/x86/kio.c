#include "kio.h"
#include <stdint.h>
#include "x86/mem.h"
#include <stdarg.h>
#include <stddef.h>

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
    cur_pos_y %= VGA_HEIGH;
    return;
  }
  vga_buf[cur_pos_y * VGA_WIDTH + cur_pos_x++] = (uint16_t) c | (uint16_t) COLOR << 8;
  if (cur_pos_x >= VGA_WIDTH) {
    cur_pos_x = 0;
    ++cur_pos_y;
  }
}

void kputs(const char* s) {
  while (*s != '\0') {
    kputc(*(s++));
  }
}


void _swap(void* a, void* b) {
  unsigned char* c_a = (unsigned char*) a;
  unsigned char* c_b = (unsigned char*) b;
  unsigned char tmp = *c_a;
  *c_a = *c_b;
  *c_b = tmp;
}

void _reverse(void* arr, size_t size) {
  void* left_ptr = arr;
  void* right_ptr = arr+size-1;
  while (left_ptr < right_ptr) {
    _swap(left_ptr, right_ptr);
    ++left_ptr;
    --right_ptr;
  }
}

char* itoa(int value, char* str, const int base) {
  if (value == 0) {
    str[0] = '0';
    str[1] = '\0';
  }
  else {
    int digit = 0;
    bool is_negative = (value < 0);
    while (value != 0) {
      int current_digit = value % base;
      char current_char;
      if (current_digit < 10) {
          current_char = '0' + current_digit;
        }
        else {
          current_char = 'A' + current_digit % 10;
      }
      str[digit] = current_char;
      value /= base;
      ++digit;
    }
    if (is_negative) {
      str[digit] = '-';
      ++digit;
    }
    str[digit] = '\0';
    _reverse(str, digit);
  }
  return str;
}

char* uitoa(uint32_t value, char* str, const int base) {
  if (value == 0) {
    str[0] = '0';
    str[1] = '\0';
  }
  else {
    int digit = 0;
    while (value != 0) {
      int current_digit = value % base;
      char current_char;
      if (current_digit < 10) {
        current_char = '0' + current_digit;
      }
      else {
        current_char = 'A' + current_digit % 10;
      }
      str[digit] = current_char;
      value /= base;
      ++digit;
    }
    str[digit] = '\0';
    _reverse(str, digit);
  }
  return str;
}
int kprintf(const char* restrict format, ...) {
  int written = 0;
  size_t i = 0;
  va_list args;
  va_start(args, format);
  while (format[i] != '\0') {
    if (format[i] == '%') {
      ++i;
      switch (format[i]) {
        case '%':
          kputc('%');
          ++written;
          break;

        case 'c':
          kputc((char) va_arg(args, int));
          ++written;
          break;

        case 's':
          /*written +=*/ kputs((const char*) va_arg(args, const char*));
          break;
        case 'd':
        case 'i': {
          char digits[33];
          itoa(va_arg(args, int), digits, 10);
          /*written +=*/ kputs(digits);
          break;
        }
        case 'X': {
          char digits[9];
          uitoa(va_arg(args, uint32_t), digits, 16);
          /*written +=*/ kprintf("%s", digits);
          break;
        }
        default:
          kputc('%');
          kputc(format[i]);
          written += 2;
          break;
      }
    }
    else {
      kputc(format[i]);
      ++written;
    }
    ++i;
  }
  va_end(args);
  return written;
}

void* memset(void* ptr, uint8_t value, size_t num) {
  for (void* p = ptr; p<ptr+num; ++p)
    *(uint8_t*)p = value;
  return ptr;
}

void* memcpy(void* restrict dest, const void* restrict src, size_t size) {
  unsigned char* c_dest = (unsigned char*) dest;
  const unsigned char* c_src = (const unsigned char*) src;
  for (size_t i = 0; i<size; ++i) {
    c_dest[i] = c_src[i];
  }
  return dest;
}

int memcmp(const void* s1, const void* s2, unsigned n) {
  int result = 0;
  for (unsigned i = 0; i<n && result == 0; ++i) {
    result = ((uint8_t*)s1)[i] - ((uint8_t*)s2)[i];
  }
  return result;
}