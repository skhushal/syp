#ifndef SYP_IO_H
#define SYP_IO_H

#include "def.h"
#include <stdio.h>

#ifdef DBG
#define DBGPRINT(...)                                                                                                  \
  do {                                                                                                                 \
    printf("[%s:%d:%s] ", __FILE__, __LINE__, __func__);                                                               \
    printf("" __VA_ARGS__);                                                                                            \
  } while(0)
#else
#define DBGPRINT(...) ((void)0)
#endif

#endif
