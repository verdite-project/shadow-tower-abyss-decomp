#ifndef ERRNO_H
#define ERRNO_H

extern int errno;

int *__errno(void);

#define ERANGE 34
#endif
