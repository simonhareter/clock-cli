#ifndef TERMINAL_H
#define TERMINAL_H

#include <termios.h>

void enable_raw_mode(struct termios *original_attributes);
void disable_raw_mode(struct termios *original_attributes);
void die(const char *message);
void hide_cursor();
void show_cursor();
void erase_in_line();
#endif
