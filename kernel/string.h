#ifndef STRING_H
#define STRING_H
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

int strlen(const char* s);
int strcmp(const char* a, const char* b);
char* strcpy(char* d, const char* s);
char* strncpy(char* d, const char* s, int n);
void memset(void* p, uint8_t v, uint32_t n);
void memcpy(void* d, const void* s, uint32_t n);
int tokenize(char* line, char** argv, int maxargs);

#ifdef __cplusplus
}
#endif

#endif
