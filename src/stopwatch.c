#define _POSIX_C_SOURCE 200809L

#include "stopwatch.h"
#include "clock.h"
#include <bits/time.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/select.h>
#include <time.h>
#include <unistd.h>

void run_stopwatch(ClockConfig *config)
{
  bool is_running = true;
  bool is_paused = false;

  long seconds = 0;
  long hundredsth = 0;
  long total_paused_ms = 0;

  struct timespec start;
  struct timespec now;
  struct timespec paused;

  clock_gettime(CLOCK_MONOTONIC, &start);

  Stopwatch stopwatch = {
      start, now, paused, is_paused, is_running, total_paused_ms, seconds, hundredsth,
  };

  while (stopwatch.is_running)
  {
    fd_set readfds;
    InputState input_state = {readfds};
    FD_ZERO(&input_state.readfds);
    FD_SET(STDIN_FILENO, &input_state.readfds);

    // tv_usec is in microseconds
    // we want to sleep every 10 milliseconds so 10 * 1000
    struct timeval timeout = {
        .tv_sec = 0,
        .tv_usec = MSEC_TIMEOUT * MS_PER_SECOND,
    };

    int res = select(STDIN_FILENO + 1, &input_state.readfds, NULL, NULL, &timeout);

    switch (res)
    {
      // stdin is ready -> read input
      case 1:
        read_input(&stopwatch, &input_state);
        break;

      default:
        break;
    }

    if (stopwatch.is_running && !stopwatch.is_paused)
    {
      update_stopwatch(&stopwatch);
    }
  }
}

void read_input(Stopwatch *stopwatch, InputState *input_state)
{
  struct timespec resumed;

  if (FD_ISSET(STDIN_FILENO, &input_state->readfds))
  {
    char chr;
    ssize_t bytes_read = read(STDIN_FILENO, &chr, 1);

    if (bytes_read == -1)
    {
      perror("error during stopwatch reading input");
      stopwatch->is_running = false;
      return;
    }

    if (bytes_read == 0)
    {
      stopwatch->is_running = false;
      return;
    }

    switch (chr)
    {
      case 'q':
        stopwatch->is_running = false;
        break;
      case 'p':
        if (!stopwatch->is_paused)
        {
          stopwatch->is_paused = true;
          clock_gettime(CLOCK_MONOTONIC, &stopwatch->paused);
        }
        break;
      case 'r':
        if (stopwatch->is_paused)
        {
          stopwatch->is_paused = false;
          clock_gettime(CLOCK_MONOTONIC, &resumed);

          long paused_ms = calculate_ms_diff(&resumed, &stopwatch->paused);
          stopwatch->total_paused_ms += paused_ms;
        }
        break;
      default:
        break;
    }
  }
}

long calculate_ms_diff(const struct timespec *minuend, const struct timespec *subtrahend)
{
  return ((minuend->tv_sec - subtrahend->tv_sec) * MS_PER_SECOND) +
         ((minuend->tv_nsec - subtrahend->tv_nsec) / NS_PER_MILLISECOND);
}

void update_stopwatch(Stopwatch *stopwatch)
{
  clock_gettime(CLOCK_MONOTONIC, &stopwatch->now);

  long elapsed_ms = calculate_ms_diff(&stopwatch->now, &stopwatch->start);

  if (stopwatch->is_paused)
  {
    long current_pause_ms = calculate_ms_diff(&stopwatch->now, &stopwatch->paused);
    elapsed_ms = elapsed_ms - stopwatch->total_paused_ms - current_pause_ms;
  }
  else
  {
    elapsed_ms = elapsed_ms - stopwatch->total_paused_ms;
  }

  stopwatch->seconds = elapsed_ms / MS_PER_SECOND;
  stopwatch->hundredsth = (elapsed_ms % MS_PER_SECOND) / MS_PER_HUNDREDTH;

  if (!stopwatch->is_paused)
  {
    printf("%ld.%02ld\r", stopwatch->seconds, stopwatch->hundredsth);
  }

  fflush(stdout);
}
