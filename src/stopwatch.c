#define _POSIX_C_SOURCE 200809L

#include "stopwatch.h"
#include <bits/time.h>
#include <stdbool.h>
#include <stdio.h>
#include <sys/select.h>
#include <time.h>
#include <unistd.h>

#define MSEC_TIMEOUT     10
#define MS_PER_SECOND    1000L
#define NS_PER_SECOND    1000000L
#define MS_PER_HUNDREDTH 10L

void run_stopwatch()
{
  bool is_running = true;
  bool is_paused = false;

  long seconds = 0;
  long hundredsth = 0;
  long paused_ms = 0;
  long total_paused_ms = 0;

  struct timespec start, now, paused, resumed;

  clock_gettime(CLOCK_MONOTONIC, &start);

  while (is_running)
  {
    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);

    // tv_usec is in microseconds
    // we want to sleep every 10 milliseconds so 10 * 1000
    struct timeval timeout = {
        .tv_sec = 0,
        .tv_usec = MSEC_TIMEOUT * MS_PER_SECOND,
    };

    int res = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &timeout);

    switch (res)
    {
        // stdin is ready -> read input
      case 1:
        if (FD_ISSET(STDIN_FILENO, &readfds))
        {
          char c;
          read(STDIN_FILENO, &c, 1);

          switch (c)
          {
            case 'q':
              is_running = false;
              break;
            case 'p':
              if (!is_paused)
              {
                is_paused = true;
                clock_gettime(CLOCK_MONOTONIC, &paused);
              }
              break;
            case 'r':
              if (is_paused)
              {
                is_paused = false;
                clock_gettime(CLOCK_MONOTONIC, &resumed);

                paused_ms = (resumed.tv_sec - paused.tv_sec) * MS_PER_SECOND +
                            (resumed.tv_nsec - paused.tv_nsec) / NS_PER_SECOND;
                total_paused_ms += paused_ms;
              }
              break;
            default:
              break;
          }
        }
        break;
        // nothing was read -> timer ran out

      case 0:
        clock_gettime(CLOCK_MONOTONIC, &now);

        long elapsed_ms =
            (now.tv_sec - start.tv_sec) * MS_PER_SECOND + (now.tv_nsec - start.tv_nsec) / NS_PER_SECOND;

        if (is_paused)
        {
          long current_pause_ms =
              (now.tv_sec - paused.tv_sec) * MS_PER_SECOND + (now.tv_nsec - paused.tv_nsec) / NS_PER_SECOND;

          elapsed_ms = elapsed_ms - total_paused_ms - current_pause_ms;
        }
        else
        {
          elapsed_ms = elapsed_ms - total_paused_ms;
        }

        seconds = elapsed_ms / MS_PER_SECOND;
        hundredsth = (elapsed_ms % MS_PER_SECOND) / 10;

        if (!is_paused)
        {
          printf("%ld.%02ld\r", seconds, hundredsth);
        }

        fflush(stdout);
        break;

      default:
        fprintf(stderr, "An error in stopwatch has occurred\n");
    }
  }
}
