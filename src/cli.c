#include "cli.h"

typedef enum option_type {
  OPT_NONE = 0,
  OPT_GENERAL,
  OPT_PACKAGE,
  OPT_GROUP,
  OPT_REPOSITORY,
  OPT_LOCALDB,
} option_type;

typedef struct option {
  cstr command;
  cstr description;
  cstr argument;
  option_type type;
} option;

// querying is an experimental feature with sypql
static const option options[] = {
  {
    .command = "-v, --version",
    .description = "Display version information and exit.",
    .type = OPT_GENERAL,
  },
  {
    .command = "-h, --help",
    .description = "Display help message and exit.",
    .type = OPT_GENERAL,
  },

  {
    .command = "-i, --install",
    .description = "Install package(s).",
    .argument = "<package...>",
    .type = OPT_PACKAGE,
  },
  {
    .command = "-r, --remove",
    .description = "Remove package(s).",
    .argument = "<package...>",
    .type = OPT_PACKAGE,
  },
  {
    .command = "-u, --upgrade",
    .description = "Upgrade installed package(s).",
    .argument = "[package...]",
    .type = OPT_PACKAGE,
  },
  {
    .command = "-l, --list",
    .description = "List installed packages.",
    .type = OPT_PACKAGE,
  },
  {
    .command = "-I, --info",
    .description = "Display package(s) information.",
    .argument = "<package...>",
    .type = OPT_PACKAGE,
  },

  {
    .command = "-c, --verify",
    .description = "Verify installed package(s).",
    .argument = "<package...>",
    .type = OPT_PACKAGE,
  },


  {
    .command = "-gi, --group-install",
    .description = "Install package group(s).",
    .argument = "<group...>",
    .type = OPT_GROUP,
  },
  {
    .command = "-gr, --group-remove",
    .description = "Display group(s) information.",
    .argument = "<group...>",
    .type = OPT_GROUP,
  },
  {
    .command = "-gu, --group-upgrade",
    .description = "Display group(s) information.",
    .argument = "<group...>",
    .type = OPT_GROUP,
  },
  {
    .command = "-gl, --group-list",
    .description = "Display group(s) information.",
    .argument = "<group...>",
    .type = OPT_GROUP,
  },
  {
    .command = "-gI, --group-info",
    .description = "List installed groups.",
    .type = OPT_GROUP,
  },
  {
    .command = "-gq, --group-query",
    .description = "Query installed group(s).",
    .argument = "<query>",
    .type = OPT_GROUP,
  },


  {
    .command = "-ri, --repo-install",
    .description = "Install package repository(s).",
    .argument = "<repo_id...>",
    .type = OPT_REPOSITORY,
  },
  {
    .command = "-rr, --repo-remove",
    .description = "Display group(s) information.",
    .argument = "<group...>",
    .type = OPT_REPOSITORY,
  },
  {
    .command = "-ru, --repo-upgrade",
    .description = "Display group(s) information.",
    .argument = "<group...>",
    .type = OPT_REPOSITORY,
  },
  {
    .command = "-rl, --repo-list",
    .description = "Display group(s) information.",
    .argument = "<group...>",
    .type = OPT_REPOSITORY,
  },
  {
    .command = "-rI, --repo-info",
    .description = "List installed groups.",
    .type = OPT_REPOSITORY,
  },
  {
    .command = "-rq, --repo-query",
    .description = "Query installed group(s).",
    .argument = "<query>",
    .type = OPT_REPOSITORY,
  },
  {
    .command = "-rs, --repo-sync",
    .description = "Synchronize repository metadata.",
    .argument = "<repo...>",
    .type = OPT_REPOSITORY,
  },









  {
    .command = "-dq, --db-query",
    .description = "Query local database.",
    .argument = "<query>",
    .type = OPT_LOCALDB,
  },
  {
    .command = "-dc, --db-check",
    .description = "Check database consistency.",
    .type = OPT_LOCALDB,
  },
  {
    .command = "-dr, --db-rebuild",
    .description = "Rebuild derived indexes",
    .type = OPT_LOCALDB,
  },
  {0},
};



static const char* option_type_name(option_type type) {
  switch(type) {
  case OPT_GENERAL:
    return "General";
  case OPT_PACKAGE:
    return "Packages";
  case OPT_GROUP:
    return "Groups";
  case OPT_REPOSITORY:
    return "Repositories";
  case OPT_LOCALDB:
      return "Local Database";
  case OPT_NONE:
    return "";
  }
}

static void print_help(void) {
  printf("Usage: syp <command> [arguments]\n");

  option_type current_type = OPT_NONE;

  for(const option* curr = options; curr->command; ++curr) {
    if(curr->type != current_type) {
      current_type = curr->type;

      const char* name = option_type_name(current_type);
      if(name) printf("\n%s:\n", name);
    }

    printf("  %-25s", curr->command);

    if(curr->argument) printf(" %-18s", curr->argument);
    else printf(" %-18s", "");

    if(curr->description) printf(" %s", curr->description);

    printf("\n");
  }
}

err_t cli(i32 argc, cstr* argv, arg_t* args) {
  if(argc < 2) {
    print_help();
    return err_args;
  }

  err_t err = err_nil;
  (void)err;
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

  return err_nil;
}
