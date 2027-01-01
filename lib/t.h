#ifndef LIB_SYP_TYPES_H
#define LIB_SYP_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef int8_t i8;
typedef uint8_t u8;
typedef int16_t i16;
typedef uint16_t u16;
typedef int32_t i32;
typedef uint32_t u32;
typedef int64_t i64;
typedef uint64_t u64;
typedef ptrdiff_t isize;
typedef size_t usize;

// str_t { data: *u8, len: usize, cap: usize }
typedef struct str_t {
  u8* data;
  usize len;
  usize cap;
} str_t;

// strv_t { data: const *u8, len: usize }
typedef struct strv_t {
  const u8* data;
  usize len;
} strv_t;

// cmp<lt=-1, eq, gt>
typedef enum cmp_t {
  cmp_lt = -1,
  cmp_eq = 0,
  cmp_gt = 1,
} cmp_t;

#endif
