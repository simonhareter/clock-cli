#ifndef STOPWATCH_H
#define STOPWATCH_H

#define _POSIX_C_SOURCE 200809L

#include "clock.h"
#include <stdbool.h>
#include <sys/select.h>
#include <time.h>

#define MSEC_TIMEOUT       10
#define MS_PER_SECOND      1000L
#define NS_PER_MILLISECOND 1000000L
#define MS_PER_HUNDREDTH   10L

typedef struct
{
  struct timespec start;
  struct timespec now;
  struct timespec paused;

  bool is_paused;
  bool is_running;

  long total_paused_ms;
  long paused_ms;
  long seconds;
  long hundredsth;
} Stopwatch;

typedef struct
{
  fd_set readfds;
} InputState;

void run_stopwatch(ClockConfig *config);
long calculate_ms_diff(const struct timespec *minuend, const struct timespec *subtrahend);
void update_stopwatch(Stopwatch *stopwatch);
void read_input(Stopwatch *stopwatch, InputState *input_state);
#endif
