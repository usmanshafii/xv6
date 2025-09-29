#ifndef XV6_PRINTF_H
#define XV6_PRINTF_H

#include "types.h"

// kernel console printing
int printf(char *fmt, ...) __attribute__((format (printf, 1, 2)));
void panic(char *s) __attribute__((noreturn));

// only available in kernel
void cprintf(char *fmt, ...);
void printfinit(void);

#endif