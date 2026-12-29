#pragma once
#ifndef ASM_FILE
#include <stdint.h>
#include <stddef.h>

void kputc(const char c);
void kputs(const char* s);
int kprintf(const char* format, ...);
void* memset(void* ptr, uint8_t value, size_t num);
void* memcpy(void* dest, const void* src, size_t count);
int memcmp(const void* s1, const void* s2, unsigned n);
#endif