#ifndef UNISTD_H
#define UNISTD_H

int close(int fd);
long lseek(int fd, long offset, int whence);
int read(int fd, void *buf, int size);
int write(int fd, const void *buf, int size);
int isatty(int fd);
int getpid(void);
void *sbrk(int incr);
void _exit(int status);
#endif
