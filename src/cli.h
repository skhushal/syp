#ifndef SYP_CLI_H
#define SYP_CLI_H

#include "config.h"
#include "io.h"
#include "lib/str.h"

typedef struct arg_t {
  bool version;
  bool help;

  bool list;
  bool info;
  bool install;
  bool remove;
  bool upgrade;

  bool group_list;
  bool group_info;
  bool group_install;
  bool group_remove;
  bool group_upgrade;

  bool repo_list;
  bool repo_info;
  bool repo_add;
  bool repo_remove;
  bool repo_sync;

  bool db_check;
  bool db_rebuild;

  bool query;
  bool query_group;
  bool query_crepo;
  bool query_db;
} arg_t;

err_t cli(i32 argc, cstr* argv, arg_t* arg);

#endif
