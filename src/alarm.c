#include "alarm.h"
#include "clock.h"
#include "notification.h"
#include "terminal.h"
#include "timer.h"
#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void run_alarm(char *arg, ClockConfig *config)
{
  Alarm alarm = {
      .hours = 0,
      .minutes = 0,
  };

  if (!validate_input(arg, config))
  {
    fprintf(stderr, "Invalid alarm format. Expected \"HH:MM\"\r\n");
    return;
  }

  extract_values(arg, &alarm);

  time_t last_check = time(NULL);

  struct tm *local_tm = localtime(&last_check);

  struct tm alarm_tm = *local_tm;

  alarm_tm.tm_hour = alarm.hours;
  alarm_tm.tm_min = alarm.minutes;
  alarm_tm.tm_sec = 0;

  if (is_tomorrow(&alarm))
  {
    alarm_tm.tm_mday++;
  }

  time_t alarm_time = mktime(&alarm_tm);

  bool is_running = true;

  char alarm_str[ALARM_STRING_SIZE];

  while (is_running && !config->interrupted)
  {
    time_t now = time(NULL);
    char now_str[ALARM_STRING_SIZE];

    struct tm *now_tm = localtime(&now);

    strftime(alarm_str, sizeof(alarm_str), "%H:%M", &alarm_tm);
    strftime(now_str, sizeof(now_str), "%H:%M:%S", now_tm);

    printf("Current time: %s | Alarm set for: %s\r", now_str, alarm_str);

    if (difftime(now, last_check) >= 1)
    {
      if (now_tm->tm_hour == alarm_tm.tm_hour && now_tm->tm_min == alarm_tm.tm_min &&
          now_tm->tm_sec == alarm_tm.tm_sec)
      {
        is_running = false;
      }

      last_check = now;

      printf("Current time: %s | Alarm set for: %s\r", now_str, alarm_str);
      fflush(stdout);
    }
  }

  if (!config->interrupted)
  {
    erase_in_line();
    send_notification("Your alarm is ringing!");
  }
}

bool is_tomorrow(Alarm *alarm)
{
  time_t now = time(NULL);

  struct tm *local_now = localtime(&now);

  int local_now_hour = local_now->tm_hour;

  return local_now_hour > alarm->hours;
}

bool validate_input(char *arg, ClockConfig *config)
{
  size_t str_len = strlen(arg);

  if (str_len != EXPECTED_STR_LEN)
  {
    return false;
  }

  return use_regex(arg, config);
}

void extract_values(char *arg, Alarm *alarm)
{
  int digit = 0;

  bool is_hours = true;

  while (*arg)
  {
    if (*arg == ':')
    {
      is_hours = false;
      arg++;
      digit = 0;
      continue;
    }

    if (is_hours)
    {
      alarm->hours = (alarm->hours * (digit * DECIMAL_BASE)) + *arg - ASCII_TO_INT;
    }
    else
    {
      alarm->minutes = (alarm->minutes * (digit * DECIMAL_BASE)) + *arg - ASCII_TO_INT;
    }

    arg++;
    digit++;
  }
}

bool use_regex(const char *arg, ClockConfig *config)
{
  regex_t compiledRegex;
  int return_code;
  char messageBuffer[MESSAGE_BUFFER_SIZE];

  const char *valid_time = "^(0?[0-9]|1[0-9]|2[0-3]):([0-5]?[0-9])$";

  /* Compile regular expression */
  return_code = regcomp(&compiledRegex, valid_time, REG_EXTENDED | REG_ICASE);

  // regcomp returns non zero code (truthy) on failure.
  if (return_code)
  {
    if (config->is_debug)
    {
      regerror(return_code, &compiledRegex, messageBuffer, sizeof(messageBuffer));
      fprintf(stderr, "Regex compilation failed: %s\n", messageBuffer);
    }
    return false;
  }

  /* Execute compiled regular expression */
  return_code = regexec(&compiledRegex, arg, 0, NULL, 0);

  if (return_code != 0 && return_code != REG_NOMATCH && config->is_debug)
  {
    regerror(return_code, &compiledRegex, messageBuffer, sizeof(messageBuffer));
    fprintf(stderr, "Regex match failed: %s\n\r", messageBuffer);
  }

  /* Free memory allocated to the pattern buffer by regcomp() */
  regfree(&compiledRegex);

  // regcomp returns 0 on success
  return return_code == 0;
}
