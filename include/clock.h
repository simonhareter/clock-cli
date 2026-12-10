#ifndef CLOCK_H
#define CLOCK_H

#include <signal.h>
#include <stdbool.h>

typedef struct
{
  bool is_debug;
  bool run_alarm_flag;
  bool run_timer_flag;
  bool run_stopwatch_flag;

  volatile sig_atomic_t interrupted;
} ClockConfig;

#endif
