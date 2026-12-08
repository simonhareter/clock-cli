#ifndef TIMER_H
#define TIMER_H

#include "clock.h"
#include "stopwatch.h"
#include <stdbool.h>
#include <time.h>

#define DECIMAL_BASE       10
#define SECONDS_PER_MINUTE 60
#define MINUTES_PER_HOUR   60
#define HOURS_PER_DAY      24
#define HOURS_MAX          99

typedef struct
{
  struct timespec start;
  struct timespec now;
  struct timespec paused;

  int initial_seconds;
  int seconds;

  long total_paused_ms;
  long paused_ms;

  bool is_running;
  bool is_paused;
} Timer;

void run_timer(char *arg, ClockConfig *config);
bool parse_input(Timer *timer, char *arg);
bool is_invalid_input(int hours, int minutes, int seconds);
void read_timer_input(Timer *timer, InputState *input_state);
void update_timer(Timer *timer);
int parse_chars_to_int(int curr_value, int digit, char chr);

#endif
