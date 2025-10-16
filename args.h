#ifndef FT_LS_ARG_H
#define FT_LS_ARG_H
#include <stddef.h>
#include <stdio.h>

typedef enum
{
  OPT_LMIN = 1 << 0,
  OPT_RMAJ = 1 << 1,
  OPT_AMIN = 1 << 2,
  OPT_RMIN = 1 << 3,
  OPT_TMIN = 1 << 4,
} flags_t;

typedef struct
{
  int flags;
  char **pathnames;
  size_t path_count;
} args_t;

int retrieve_args(args_t *args, char **argv, int argc);
#endif
