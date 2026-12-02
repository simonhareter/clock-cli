#define _POSIX_C_SOURCE 200809L

#include "timer.h"
#include "stopwatch.h"
#include <bits/time.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/select.h>
#include <time.h>
#include <unistd.h>

#define DECIMAL_BASE       10
#define SECONDS_PER_MINUTE 60
#define MINUTES_PER_HOUR   60
#define HOURS_PER_DAY      24
#define HOURS_MAX          99

void run_timer(char *arg)
{
  Timer timer = {
      .initial_seconds = 0,
      .seconds = 0,
      .total_paused_ms = 0,
      .paused_ms = 0,
      .is_running = true,
      .is_paused = false,
  };

  if (!parse_input(&timer, arg))
  {
    fprintf(stderr, "the timer format is invalid\n\r");
    return;
  }

  timer.initial_seconds = timer.seconds;
  clock_gettime(CLOCK_MONOTONIC, &timer.start);

  update_timer(&timer);

  while (timer.is_running)
  {
    fd_set readfds;
    InputState input_state = {readfds};
    FD_ZERO(&input_state.readfds);
    FD_SET(STDIN_FILENO, &input_state.readfds);

    struct timeval timeout = {
        .tv_sec = 0,
        .tv_usec = MSEC_TIMEOUT,
    };

    int res = select(STDIN_FILENO + 1, &input_state.readfds, NULL, NULL, &timeout);

    switch (res)
    {
      case 1:
        read_timer_input(&timer, &input_state);
        break;
      default:
        break;
    }

    if (timer.is_running && !timer.is_paused)
    {
      update_timer(&timer);
    }
  }
}

void read_timer_input(Timer *timer, InputState *input_state)
{

  if (FD_ISSET(STDIN_FILENO, &input_state->readfds))
  {
    char chr;

    ssize_t bytes_read = read(STDIN_FILENO, &chr, 1);

    if (bytes_read == -1)
    {
      perror("error during timer reading input");
      timer->is_running = false;
      return;
    }

    if (bytes_read == 0)
    {
      timer->is_running = false;
      return;
    }

    switch (chr)
    {
      case 'q':
        timer->is_running = false;
        break;
      case 'p':
        if (timer->is_running && !timer->is_paused)
        {
          clock_gettime(CLOCK_MONOTONIC, &timer->paused);

          timer->is_paused = true;
        }
        break;
      case 'r':
      {
        if (timer->is_paused)
        {
          struct timespec resumed;
          clock_gettime(CLOCK_MONOTONIC, &resumed);

          long paused_ms = calculate_ms_diff(&resumed, &timer->paused);
          timer->total_paused_ms += paused_ms;

          timer->is_paused = false;
        }
        break;
      }
      default:
        break;
    }
  }
}

void update_timer(Timer *timer)
{
  clock_gettime(CLOCK_MONOTONIC, &timer->now);

  long elapsed_ms = calculate_ms_diff(&timer->now, &timer->start);

  long remaining_ms = (timer->initial_seconds * MS_PER_SECOND) - elapsed_ms + timer->total_paused_ms;

  timer->seconds = (int)((remaining_ms + MS_PER_SECOND - 1) / MS_PER_SECOND);

  if (timer->seconds <= 0)
  {
    timer->seconds = 0;
    timer->is_running = false;
  }

  int hours = timer->seconds / MINUTES_PER_HOUR / SECONDS_PER_MINUTE;
  int minutes = (timer->seconds % (MINUTES_PER_HOUR * SECONDS_PER_MINUTE)) / SECONDS_PER_MINUTE;
  int seconds = timer->seconds % SECONDS_PER_MINUTE;

  if (timer->seconds >= 0)
  {
    printf("%02d:%02d:%02d\r", hours, minutes, seconds);
  }

  fflush(stdout);
}

int parse_chars_to_int(int curr_value, int digit, char chr)
{
  return (curr_value * (digit * DECIMAL_BASE)) + (chr - '0');
}

bool parse_input(Timer *timer, char *arg)
{
  int digit = 0;
  int hours = 0;
  int minutes = 0;
  int seconds = 0;

  // 0 = h, 1 = m, 2 = s
  int pos = 0;

  while (*arg)
  {
    if (*arg == ' ')
    {
      arg++;
      continue;
    }

    if (*arg == 'h' || *arg == 'm' || *arg == 's')
    {
      pos++;
      digit = 0;
      arg++;
      continue;
    }

    if (*arg < '0' || *arg > '9')
    {
      return false;
    }

    switch (pos)
    {
      case 0:
      {
        hours = parse_chars_to_int(hours, digit, *arg);
        break;
      }
      case 1:
      {
        minutes = parse_chars_to_int(minutes, digit, *arg);
        break;
      }
      case 2:
      {
        seconds = parse_chars_to_int(seconds, digit, *arg);
        break;
      }
      default:
        break;
    }
    digit++;
    arg++;
  }

  if (is_invalid_input(hours, minutes, seconds))
  {
    return false;
  }

  int hours_in_seconds = hours * MINUTES_PER_HOUR * SECONDS_PER_MINUTE;
  int minutes_in_seconds = minutes * SECONDS_PER_MINUTE;
  timer->seconds = hours_in_seconds + minutes_in_seconds + seconds;

  return true;
}

bool is_invalid_input(int hours, int minutes, int seconds)
{
  return (bool)((hours > HOURS_MAX || hours < 0) || (minutes > MINUTES_PER_HOUR || minutes < 0) ||
                (seconds > SECONDS_PER_MINUTE || seconds < 0));
}
