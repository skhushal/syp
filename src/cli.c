#include "cli.h"
#include "def.h"
#include "lib/str.h"

typedef enum task_t : u8 {
  task_invalid = 0,
  task_list,
  task_show,
  task_install,
  task_remove,
  task_upgrade,
  task_check,
} task_t;

typedef enum domain_t : u8 {
  domain_invalid = 0,
  domain_package,
  domain_group,
  domain_repo,
} domain_t;

typedef enum cmd_t : u8 {
  cmd_invalid = 0,

  cmd_package_list,
  cmd_package_show,
  cmd_package_install,
  cmd_package_remove,
  cmd_package_upgrade,
  cmd_package_check,

  cmd_group_list,
  cmd_group_show,
  cmd_group_install,
  cmd_group_remove,
  cmd_group_upgrade,
  cmd_group_check,

  cmd_repo_list,
  cmd_repo_show,
  cmd_repo_install,
  cmd_repo_remove,
  cmd_repo_upgrade,
  cmd_repo_check,

  cmd_db_check,
  cmd_db_rebuild,

  cmd_query,
  cmd_help,
  cmd_version
} cmd_t;

typedef enum optiontype_t : u8 {
  optiontype_invalid = 0,
  optiontype_global,
  optiontype_domain,
  optiontype_task,
  optiontype_query,
  optiontype_database,
} optiontype_t;

typedef struct option_t {
  cstr short_command;
  cstr long_command;
  cstr description;
  cstr argument;

  optiontype_t type;

  union {
    domain_t domain;
    task_t task;
    cmd_t command;
  } value;
} option_t;

static const option_t options[] = {
    // Global
    {
        .short_command = "v",
        .long_command = "version",
        .description = "Display version information and exit.",
        .type = optiontype_global,
        .value.command = cmd_version,
    },
    {
        .short_command = "h",
        .long_command = "help",
        .argument = "[context]",
        .description = "Display help message and exit.",
        .type = optiontype_global,
        .value.command = cmd_help,
    },

    // Domains
    {
        .short_command = "G",
        .long_command = "group",
        .description = "Select package group operations.",
        .type = optiontype_domain,
        .value.domain = domain_group,
    },
    {
        .short_command = "R",
        .long_command = "repo",
        .description = "Select repository operations.",
        .type = optiontype_domain,
        .value.domain = domain_repo,
    },

    // Tasks
    {
        .short_command = "l",
        .long_command = "list",
        .description = "List entries.",
        .type = optiontype_task,
        .value.task = task_list,
    },
    {
        .short_command = "s",
        .long_command = "show",
        .argument = "<name...>",
        .description = "Display entry information.",
        .type = optiontype_task,
        .value.task = task_show,
    },
    {
        .short_command = "i",
        .long_command = "install",
        .argument = "<name...>",
        .description = "Install entries.",
        .type = optiontype_task,
        .value.task = task_install,
    },
    {
        .short_command = "r",
        .long_command = "remove",
        .argument = "<name...>",
        .description = "Remove entries.",
        .type = optiontype_task,
        .value.task = task_remove,
    },
    {
        .short_command = "u",
        .long_command = "upgrade",
        .argument = "[name...]",
        .description = "Upgrade installed entries.",
        .type = optiontype_task,
        .value.task = task_upgrade,
    },
    {
        .short_command = "c",
        .long_command = "check",
        .argument = "<name...>",
        .description = "Check entries.",
        .type = optiontype_task,
        .value.task = task_check,
    },

    // Query
    {
        .short_command = "q",
        .long_command = "query",
        .argument = "<query>",
        .description = "Execute a SyQL query.",
        .type = optiontype_query,
        .value.command = cmd_query,
    },

    // Local Database
    {
        .long_command = "db-check",
        .description = "Check the local database for consistency.",
        .type = optiontype_database,
        .value.command = cmd_db_check,
    },
    {
        .long_command = "db-rebuild",
        .description = "Rebuild the local database indexes.",
        .type = optiontype_database,
        .value.command = cmd_db_rebuild,
    },
    {0},
};

static const char* optiontype_name(optiontype_t type) {
  switch(type) {
    case optiontype_global: return "General";
    case optiontype_domain: return "Domains";
    case optiontype_task: return "Operations";
    case optiontype_query: return "Query";
    case optiontype_database: return "Database";
    case optiontype_invalid: return NULL;
  }

  return NULL;
}

static void print_option(const option_t* opt) {
  char command[64];

  if(opt->short_command) {
    snprintf(command, sizeof(command), "-%s, --%s", opt->short_command, opt->long_command);
  } else {
    snprintf(command, sizeof(command), "--%s", opt->long_command);
  }

  printf("  %-28s %-18s %s\n", command, opt->argument ? opt->argument : "", opt->description);
}

static void print_version(void) { // clang-format off
  #define RESET "\033[0m"
  #define BOLD  "\033[1m"

  #ifdef DBG
    #define COLOR  "\033[33m"
    #define BUILDPREFIX  "dbg."
  #else
    #define COLOR "\033[36m"
    #define BUILDPREFIX  ""
  #endif

  #define DIM   "\033[2m"
    printf(
      BOLD COLOR
        " 0000  0   0   000    " RESET "System Packages (SyP)\n" BOLD COLOR
        "0      0   0  0   0   " RESET "\n" BOLD COLOR
        "00000   0 0   0 00    " RESET "\n" BOLD COLOR
        "    0    0    0       " RESET "Version  : %s\n" BOLD COLOR
        "0000     0    0       " RESET "Build    : " BUILDPREFIX "%s\n" BOLD COLOR
      DIM
        "ooooo    o    o       " RESET "Help     : syp -h\n"
      ,
      SYP_VERSION, cstr_starts_with(SYP_BUILD_HASH, "local") ? "local" : SYP_BUILD_HASH
    );
  #undef RESET
  #undef BOLD
  #undef COLOR
  #undef DIM
  // clang-format on
}

static void print_help(void) {
  printf("Usage: syp [domain] <operation> [arguments...]\n");
  optiontype_t current = optiontype_invalid;

  for(const option_t* opt = options; opt->long_command; ++opt) {
    if(opt->type != current) {
      current = opt->type;

      const char* name = optiontype_name(current);
      if(name) { printf("\n%s:\n", name); }
    }

    print_option(opt);
  }
}

err_t cli(i32 argc, cstr* argv, arg_t* args) {
  for(i32 i = 1; i < argc; i++) {
    cstr current = argv[i];
    if(cstr_if_any(current, (cstr[]){"-h", "--help", NULL}, cstr_equals)) {
      args->help = true;
      // puts("");
      print_help();
      puts("");
      return err_nil;
    }
    if(cstr_if_any(current, (cstr[]){"-v", "--version", NULL}, cstr_equals)) {
      args->version = true;
      puts("");
      print_version();
      puts("");
      return err_nil;
    }
  }

  return err_nil;
}
