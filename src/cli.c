#include "cli.h"
#include <stdio.h>

typedef struct option {
  cstr description;
  cstr* commands;
  struct option* suboption;
} option;



static option arr[] = {
    {
        .description = "Display version information and exit.",
        .commands = (cstr[]){"-v", "--version", NULL},
    },
    {
        .description = "Display help message.",
        .commands = (cstr[]){"-h", "--help", NULL},
        .suboption = {

        }
    },
    {0},
};

static void print_help() {
  (void)arr;
  printf("Usage: syp <command> [arguments]\n\nCommands:\n");

  option* curr = &arr[0];
  while(curr->commands) {
    cstr* commands = curr->commands;
    cstr description = curr->description;

    if(commands) {
      cstr* cmd = commands;
      printf("\t");

      while(*cmd) {
        printf("%s", *cmd++);
        if(*cmd) { printf(", "); }
      }
    }

    if(description) printf("\t%s\n", description);

    curr++;
  }
}

err_t cli(i32 argc, cstr* argv, arg_t* args) {
  err_t err = err_nil;
  for(i32 i = 1; i < argc; ++i) {
    cstr arg = argv[i];
    if(cstr_equals(arg, "-v") || cstr_equals(arg, "--version")) {
      args->version = true;
      printf("syp %s (%s %s)\n", SYP_VERSION, SYP_BUILD_HASH, SYP_BUILD_DATE);
      return err_nil;
    }
    if(cstr_equals(arg, "-h") || cstr_equals(arg, "--help")) {
      args->help = true;
      print_help();
      return err_nil;
    }
  }
  return err;
}
