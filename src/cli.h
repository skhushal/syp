#ifndef SYP_CLI_H
#define SYP_CLI_H

#include "config.h"
#include "io.h"
#include "lib/str.h"

typedef struct arg_t {
  bool version;
  bool help;
  bool install;
  bool remove;
  bool upgrade;
  bool search;
  bool info;
  bool list;
} arg_t;

err_t cli(i32 argc, cstr* argv, arg_t* arg);

#endif
