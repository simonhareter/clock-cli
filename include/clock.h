#ifndef CLOCK_H
#define CLOCK_H

#include <signal.h>
#include <stdbool.h>

typedef struct
{
  bool is_debug;
  volatile sig_atomic_t interrupted;
} ClockConfig;

#endif
