#include "query.h"

err_t query(const char* qs) {
  if(!qs) return err_args;
  printf("q: \"%s\"\n", qs);
  return err_nil;
}
