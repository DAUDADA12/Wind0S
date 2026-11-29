#ifndef TERMINAL_H
#define TERMINAL_H
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void terminal_init(void);
void terminal_run(void);
void terminal_print(const char* s);
void terminal_println(const char* s);

#ifdef __cplusplus
}
#endif

#endif
