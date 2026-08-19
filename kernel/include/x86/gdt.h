#pragma once

#define SEG_NULL  0
#define SEG_KCODE 1
#define SEG_KDATA 2
#define SEG_UCODE 3
#define SEG_UDATA 4
#define SEG_TSS   5
#define DPL_USER  0x3
#define DPL_KERN  0x0

#ifndef ASM_FILE
#include <stdint.h>

typedef unsigned int uint;
typedef uint64_t seg_desc_t;


#define SEG(base, limit, flags, acc) \
  ( ((uint64_t)(limit) & 0xFFFFull) | ((((uint64_t)(limit) >> 16) & 0xFull) << 48) \
  | (((uint64_t)(base)  & 0xFFFFull) << 16) | ((((uint64_t)(base) >> 16) & 0xFFull) << 32) | ((((uint64_t)(base) >> 24) & 0xFFull) << 56) \
  | (((uint64_t)(acc)   & 0xFFull) << 40) \
  | (((uint64_t)(flags) & 0xFull) << 52) \
  )

extern seg_desc_t GDT[6];
#else
extern GDT
#endif