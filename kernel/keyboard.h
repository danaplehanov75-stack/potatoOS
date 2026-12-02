
#ifndef POTATO_KEYBOARD_H
#define POTATO_KEYBOARD_H

#include <stdint.h>

void keyboard_init(void);
char keyboard_getchar(void);
int keyboard_has_input(void);

#endif
