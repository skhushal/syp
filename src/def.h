#ifndef SYP_DEF_H
#define SYP_DEF_H

#include "../lib/t.h"

// err_t<...>
typedef enum err_t : i32 {
  err_nil = 0,
  err_args,
  err_alloc,
} err_t;

#define STR(X) #X

#endif
