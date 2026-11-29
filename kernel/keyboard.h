#ifndef KEYBOARD_H
#define KEYBOARD_H
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

char keyboard_getchar(void);
int keyboard_has_char(void);
char keyboard_poll(void);

#ifdef __cplusplus
}
#endif

#endif
