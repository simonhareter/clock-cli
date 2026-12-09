#ifndef ALARM_H
#define ALARM_H

#define _POSIX_C_SOURCE 200809L

#include "clock.h"
#include <stdbool.h>
#include <time.h>

#define EXPECTED_STR_LEN    5
#define LAST_HOUR           23
#define LAST_MINUTE         59
#define ASCII_TO_INT        48
#define MESSAGE_BUFFER_SIZE 100
#define ALARM_STRING_SIZE   9

typedef struct
{
  struct timespec now;

  int hours;
  int minutes;
} Alarm;

void run_alarm(char *arg, ClockConfig *config);
bool validate_input(char *arg, ClockConfig *config);
void extract_values(char *arg, Alarm *alarm);
bool is_tomorrow(Alarm *alarm);
bool use_regex(const char *arg, ClockConfig *config);
#endif
