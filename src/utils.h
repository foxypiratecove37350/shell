#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>


char *read_input();
int color_print(const char *format, ...);
void display_welcome_message(void);
const char *find_changelog(const char *version);
void throw_error(const char *message);

extern bool NO_COLOR;


#endif
