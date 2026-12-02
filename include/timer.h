#ifndef TIMER_H
#define TIMER_H

#include "stopwatch.h"
#include <stdbool.h>
#include <time.h>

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

void run_timer(char *arg);
bool parse_input(Timer *timer, char *arg);
bool is_invalid_input(int hours, int minutes, int seconds);
void read_timer_input(Timer *timer, InputState *input_state);
void update_timer(Timer *timer);
int parse_chars_to_int(int curr_value, int digit, char chr);

#endif
