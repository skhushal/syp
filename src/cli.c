#include "cli.h"
#include "def.h"
#include "query.h"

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
  const char* short_name;
  const char* long_name;
  const char* description;
  const char* argument;

  u8 type;
  u8 value;
} option_t;

static const option_t options[] = {
    {"v", "version", "Display version information and exit.", NULL, optiontype_global, cmd_version},
    {"h", "help", "Display help message and exit.", "[context]", optiontype_global, cmd_help},
    {"G", "group", "Select package group operations.", NULL, optiontype_domain, domain_group},
    {"R", "repo", "Select repository operations.", NULL, optiontype_domain, domain_repo},
    {"l", "list", "List entries.", NULL, optiontype_task, task_list},
    {"s", "show", "Display entry information.", "<name...>", optiontype_task, task_show},
    {"i", "install", "Install entries.", "<name...>", optiontype_task, task_install},
    {"r", "remove", "Remove entries.", "<name...>", optiontype_task, task_remove},
    {"u", "upgrade", "Upgrade installed entries.", "[name...]", optiontype_task, task_upgrade},
    {"c", "check", "Check entries.", "<name...>", optiontype_task, task_check},
    {"q", "query", "Execute a SyQL query.", "<query>", optiontype_query, cmd_query},
    {NULL, "db-check", "Check the local database for consistency.", NULL, optiontype_database, cmd_db_check},
    {NULL, "db-rebuild", "Rebuild the local database indexes.", NULL, optiontype_database, cmd_db_rebuild},
    {0}};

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

static void print_option(const option_t* opt) { // clang-format off
  if(opt->short_name) {
    printf("  -%s, --%-24s %-18s %s\n",
      opt->short_name,
      opt->long_name,
      opt->argument ? opt->argument : "",
      opt->description
    );
  } else {
    printf("      --%-24s %-18s %s\n",
      opt->long_name,
      opt->argument ? opt->argument : "",
      opt->description
    );
  }
  // clang-format on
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

  const option_t* opt = options;

  while(opt->long_name) {    if(opt->type != current) {
      current = opt->type;
      const char* name = optiontype_name(current);
      if(name) printf("\n%s:\n", name);
    }

    print_option(opt);
    ++opt;
  }
}
static bool handle_global(
    const char* current,
    i32* index,
    i32 argc,
    const char** argv,
    arg_t* args,
    err_t* result
) {
    if(current[0] == '-') {
        ++current;
        if(*current == '-') ++current;
    }

    if(cstr_equals(current, "version") ||
       cstr_equals(current, "v")) {
        args->version = true;
        print_version();
        *result = err_nil;
        return true;
    }

    if(cstr_equals(current, "help") ||
       cstr_equals(current, "h")) {
        args->help = true;
        print_help();
        *result = err_nil;
        return true;
    }

    if(cstr_equals(current, "query") ||
       cstr_equals(current, "q")) {
        args->query = true;

        if(++(*index) >= argc) {
            *result = err_args;
            return true;
        }

        *result = query(argv[*index]);
        return true;
    }

    return false;
}

err_t cli(i32 argc, const char** argv, arg_t* args) {
    err_t result;

    for(i32 i = 1; i < argc; ++i) {
        if(handle_global(argv[i], &i, argc, argv, args, &result)) {
            return result;
        }
    }

    return err_nil;
}
