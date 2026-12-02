#include "terminal.h"
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

void die(const char *message)
{
  perror(message);
  exit(1);
}

void disable_raw_mode(struct termios *original_attributes)
{
  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, original_attributes) == -1)
  {
    die("tcsetattr during disable returned -1");
  }
}

void enable_raw_mode(struct termios *original_attributes)
{
  if (tcgetattr(STDIN_FILENO, original_attributes) == -1)
  {
    die("tcgetattr returned -1");
  }

  // %07o prints in octal, padded with leading zeros to 7 digits
  // printf("Before: %07o\n\r", original_attributes->c_lflag);

  struct termios raw_attributes = *original_attributes;

  raw_attributes.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
  raw_attributes.c_oflag &= ~(OPOST);
  raw_attributes.c_cflag |= (CS8);
  raw_attributes.c_lflag &= ~(ECHO | ICANON | IEXTEN);
  raw_attributes.c_cc[VMIN] = 0;
  raw_attributes.c_cc[VTIME] = 1;

  if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_attributes) == -1)
  {
    die("tcsetattr during enable returned -1");
  }

  // printf("After: %07o\n", raw_attributes.c_lflag);
}

void hide_cursor()
{
  printf("\033[?25l");
}

void show_cursor()
{
  printf("\033[?25h");
}

void erase_in_line()
{
  printf("\033[K");
}
