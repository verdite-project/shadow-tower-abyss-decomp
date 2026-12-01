#ifndef STDIO_H
#define STDIO_H

typedef struct __sFILE FILE;

int printf(const char *fmt, ...);
int sprintf(char *str, const char *fmt, ...);
int vsnprintf(char *str, unsigned int size, const char *fmt, char *ap);
int fflush(FILE *fp);
#endif
