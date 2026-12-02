#include "stopwatch.h"
#include "terminal.h"
#include "timer.h"
#include <bits/getopt_core.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

struct termios original_attributes;

void cleanup()
{
  disable_raw_mode(&original_attributes);
  show_cursor();
}

int main(int argc, char *argv[])
{
  atexit(cleanup);

  enable_raw_mode(&original_attributes);
  hide_cursor();
  fflush(stdout);

  int chr;
  opterr = 0;

  while ((chr = getopt(argc, argv, "a:hst:v")) != -1)
  {
    switch (chr)
    {
      case 'v':
        printf("clock 0.0.1\n");
        return EXIT_SUCCESS;
      case 'h':
        printf("For help you are at the right place!\n");
        return EXIT_SUCCESS;
      case 'a':
        break;
      case 's':
        run_stopwatch();
        break;
      case 't':
      {
        run_timer(optarg);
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
  }

  disable_raw_mode(&original_attributes);
  return EXIT_SUCCESS;
}
