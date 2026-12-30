#ifndef SYP_DEF_H
#define SYP_DEF_H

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

typedef const char* cstr;

// str{ data: *u8, len: usize, cap: usize }
typedef struct str {
  u8* data;
  usize len;
  usize cap;
} str;

// strv{ data: const *u8, len: usize }
typedef struct strv {
  const u8* data;
  usize len;
} strv;

// cmp<lt=-1, eq, gt>
typedef enum cmp_t {
  cmp_lt = -1,
  cmp_eq = 0,
  cmp_gt = 1,
} cmp_t;

// err_t<...>
typedef enum err_t : i32 {
  err_nil = 0,
  err_alloc,
  err_realloc,
} err_t;

#define STR(X) #X

#endif
