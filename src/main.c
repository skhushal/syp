#include "cli.h"

i32 main(i32 argc, const char** argv) {
  arg_t args = {0};
  err_t err = cli(argc, argv, &args);

  if(err != err_nil) {
    DBGPRINT();
    return err;
  }

  return err;
}
