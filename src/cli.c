#include "cli.h"
#include "lib/str.h"

typedef enum option_type {
  OPT_NONE = 0,
  OPT_GENERAL,
  OPT_QUERY,
  OPT_PACKAGE,
  OPT_GROUP,
  OPT_REPOSITORY,
  OPT_LOCALDB,
} option_type;

typedef struct option {
  cstr short_command;
  cstr long_command;
  cstr description;
  cstr argument;
  option_type type;
} option;

static const option options[] = {
  // -------------------------------
  // version
  {
    .short_command = "v",
    .long_command = "version",
    .description = "Display version information and exit.",
    .type = OPT_GENERAL,
  },
  // help
  {
    .short_command = "h",
    .long_command = "help",
    .argument = "[context]",
    .description = "Display help message and exit.",
    .type = OPT_GENERAL,
  },
  // -------------------------------
  // list
  {
    .short_command = "l",
    .long_command = "list",
    .description = "List installed packages.",
    .type = OPT_PACKAGE,
  },
  // info
  {
    .short_command = "I",
    .long_command = "info",
    .description = "Display package information.",
    .argument = "<package...>",
    .type = OPT_PACKAGE,
  },
  // install
  {
    .short_command = "i",
    .long_command = "install",
    .description = "Install packages.",
    .argument = "<package...>",
    .type = OPT_PACKAGE,
  },
  // remove
  {
    .short_command = "r",
    .long_command = "remove",
    .description = "Remove packages.",
    .argument = "<package...>",
    .type = OPT_PACKAGE,
  },
  // upgrade
  {
    .short_command = "u",
    .long_command = "upgrade",
    .description = "Upgrade installed packages.",
    .argument = "[package...]",
    .type = OPT_PACKAGE,
  },
  // -------------------------------
  // group list
  {
    .short_command = "gl",
    .long_command = "group-list",
    .description = "List installed groups.",
    .type = OPT_GROUP,
  },
  // group info
  {
    .short_command = "gI",
    .long_command = "group-info",
    .description = "Display group information.",
    .argument = "<group...>",
    .type = OPT_GROUP,
  },
  // group install
  {
    .short_command = "gi",
    .long_command = "group-install",
    .description = "Install groups of packages.",
    .argument = "<group...>",
    .type = OPT_GROUP,
  },
  // group remove
  {
    .short_command = "gr",
    .long_command = "group-remove",
    .description = "Remove package groups.",
    .argument = "<group...>",
    .type = OPT_GROUP,
  },
  // group upgrade
  {
    .short_command = "gu",
    .long_command = "group-upgrade",
    .description = "Upgrade installed groups.",
    .argument = "[group...]",
    .type = OPT_GROUP,
  },
  // -------------------------------
  // repo list
  {
    .short_command = "rl",
    .long_command = "repo-list",
    .description = "List configured repositories.",
    .type = OPT_REPOSITORY,
  },
  // repo info
  {
    .short_command = "rI",
    .long_command = "repo-info",
    .description = "Display repository information.",
    .argument = "<repo...>",
    .type = OPT_REPOSITORY,
  },
  // repo add
  {
    .short_command = "ri",
    .long_command = "repo-add",
    .description = "Add repositories.",
    .argument = "<repo...>",
    .type = OPT_REPOSITORY,
  },
  // repo remove
  {
    .short_command = "rr",
    .long_command = "repo-remove",
    .description = "Remove configured repositories.",
    .argument = "<repo...>",
    .type = OPT_REPOSITORY,
  },
  // repo update
  {
    .short_command = "ru",
    .long_command = "repo-sync",
    .description = "Synchronize repository metadata.",
    .argument = "[repo...]",
    .type = OPT_REPOSITORY,
  },
  // -------------------------------
  // db check
  {
    .short_command = "dc",
    .long_command = "db-check",
    .description = "Check local database consistency.",
    .type = OPT_LOCALDB,
  },
  // db rebuild
  {
    .short_command = "dr",
    .long_command = "db-rebuild",
    .description = "Rebuild local database indexes.",
    .type = OPT_LOCALDB,
  },
  // -------------------------------
  // query
  {
    .short_command = "q",
    .long_command = "query",
    .description = "Execute a syql query.",
    .argument = "<query>",
    .type = OPT_QUERY,
  },
  // query group
  {
    .short_command = "qg",
    .long_command = "query-group",
    .description = "Query package groups.",
    .argument = "<query>",
    .type = OPT_QUERY,
  },
  // query repo
  {
    .short_command = "qr",
    .long_command = "query-repo",
    .description = "Query repositories.",
    .argument = "<query>",
    .type = OPT_QUERY,
  },
  // query db
  {
    .short_command = "qd",
    .long_command = "query-db",
    .description = "Query the local database.",
    .argument = "<query>",
    .type = OPT_QUERY,
  },
  // -------------------------------
  // sentinel
  {0},
  // -------------------------------
};

static const char* opt_type_name(option_type type) {
  switch(type) {
  case OPT_NONE:
    return "";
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
  case OPT_QUERY:
    return "Query";
  }
  return "";
}

static void print_option(const option* opt) {
  char command[64];

  snprintf(command, sizeof(command),
    "-%s, --%s",
    opt->short_command,
    opt->long_command);

  printf("  %-28s %-18s %s\n",
    command,
    opt->argument ? opt->argument : "",
    opt->description);
}

static void print_help(void) {
  printf("Usage: syp <command> [argument...]\n");

  option_type current_type = OPT_NONE;

  for(const option* curr = options; curr->short_command; ++curr) {
    if(curr->type != current_type) {
      current_type = curr->type;

      const char* name = opt_type_name(current_type);
      if(name) printf("\n%s:\n", name);
    }
    print_option(curr);
  }
  puts("");
}

err_t cli(i32 argc, cstr* argv, arg_t* args) {
  if(argc < 2) {
    print_help();
    return err_args;
  }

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
    if(cstr_equals(arg, "-l") || cstr_equals(arg, "--list")) {
      args->list = true;
      print_help();
      return err_nil;
    }
  }

  return err_nil;
}
