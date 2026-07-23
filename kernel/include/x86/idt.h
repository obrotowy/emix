#ifndef ASM_FILE
#include <stdint.h>
typedef uint64_t gate_desc_t;

#define GATE(offset, seg, type, dpl) \
  (   ((uint64_t)((offset) & 0xFFFF))          \
    | ((uint64_t)(seg)    << 16)               \
    | ((uint64_t)(type)   << 40)               \
    | ((uint64_t)(dpl)    << 45)               \
    | ((uint64_t)1        << 47)               \
    | (((uint64_t)(offset) >> 16) << 48)       \
  )

#endif