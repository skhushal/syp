#ifndef SYP_CLI_H
#define SYP_CLI_H

#include "../lib/str.h"
#include "config.h"
#include "io.h"

typedef struct arg_t {
  bool version;
  bool help;

  bool list;
  bool show;
  bool install;
  bool remove;
  bool upgrade;
  bool check;

  bool group_list;
  bool group_show;
  bool group_install;
  bool group_remove;
  bool group_upgrade;
  bool group_check;

  bool repo_list;
  bool repo_show;
  bool repo_install;
  bool repo_remove;
  bool repo_upgrade;
  bool repo_check;

  bool query;

  bool db_check;
  bool db_rebuild;
} arg_t;

err_t cli(i32 argc, const char** argv, arg_t* arg);

#endif
