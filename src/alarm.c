#include "alarm.h"
#include "clock.h"
#include "timer.h"
#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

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
  printf("hours: %d minutes: %d\r\n", alarm.hours, alarm.minutes);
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
