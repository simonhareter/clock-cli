#include "alarm.h"
#include "clock.h"
#include "stopwatch.h"
#include "terminal.h"
#include "timer.h"
#include <bits/getopt_core.h>
#include <getopt.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

struct termios original_attributes;

ClockConfig *config;

void handle_sigint(int signal)
{
  (void)signal;
  config->interrupted = 1;
}

void cleanup()
{
  disable_raw_mode(&original_attributes);
  show_cursor();
}

int main(int argc, char *argv[])
{
  ClockConfig clock_config = {
      .is_debug = false,
      .run_alarm_flag = false,
      .run_stopwatch_flag = false,
      .run_timer_flag = false,
      .interrupted = 0,
  };

  config = &clock_config;

  signal(SIGINT, handle_sigint);
  atexit(cleanup);

  enable_raw_mode(&original_attributes);
  hide_cursor();
  fflush(stdout);

  int chr;
  opterr = 0;

  while ((chr = getopt(argc, argv, "a:dhst:v")) != -1)
  {
    switch (chr)
    {

      case 'd':
        config->is_debug = true;
        break;
      case 'v':
        printf("clock 0.0.1\n");
        return EXIT_SUCCESS;
      case 'h':
        printf("For help you are at the right place!\n");
        return EXIT_SUCCESS;
      case 'a':
        config->run_alarm_flag = true;
        break;
      case 's':
        config->run_stopwatch_flag = true;
        break;
      case 't':
      {
        config->run_timer_flag = true;
        break;
      }
      case '?':
        if (optopt == 'a')
        {
          fprintf(stderr, "Option -%c requires an argument for the alarm.\n", optopt);
        }
        else if (optopt == 't')
        {
          fprintf(stderr, "Option -%c requires an argument for the timer.\n", optopt);
        }
        else
        {
          fprintf(stderr, "Unknown option character `\\x%x'.\n", optopt);
        }
        return EXIT_FAILURE;
      default:
        // getopt must have returned something i didnt anticipate;
        abort();
        break;
    }

    if (config->run_alarm_flag)
    {
      run_alarm(optarg, config);
    }
    else if (config->run_stopwatch_flag)
    {
      run_stopwatch(config);
    }
    else if (config->run_timer_flag)
    {
      run_timer(optarg, config);
    }
  }

  disable_raw_mode(&original_attributes);
  return EXIT_SUCCESS;
}
