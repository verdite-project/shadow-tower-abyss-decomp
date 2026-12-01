#ifndef SCE_LIBC_REENT_H
#define SCE_LIBC_REENT_H

#include <stdio.h>

struct __sbuf {
    unsigned char *base;
    int size;
};

struct _reent;

/* The chain of stream record blocks
 * the reentrancy record heads. */
struct _glue {
    struct _glue *next;
    int niobs;
    struct __sFILE *iobs;
};

struct __sFILE {
    unsigned char *p;
    int r;
    int w;
    short flags;
    short file;
    struct __sbuf bf;
    int lbfsize;
    void *cookie; /* the argument the four stream calls below take */
    int (*read)(void *cookie, char *buf, int n);
    int (*write)(void *cookie, const char *buf, int n);
    long (*seek)(void *cookie, long off, int whence);
    int (*close)(void *cookie);
    struct __sbuf ub;
    unsigned char *up;
    int ur;
    unsigned char ubuf[3];
    unsigned char nbuf[1];
    struct __sbuf lb;
    int blksize;
    int offset;
    struct _reent *data;
};

/* newlib's big integer (sys/reent.h): mprec's Balloc keeps a free list of
 * them per size k in the reentrancy record, dtoa caches its result string in
 * one. */
struct _Bigint {
    struct _Bigint *_next;
    int _k;
    int _maxwds;
    int _sign;
    int _wds;
    unsigned int _x[1];
};

/* newlib's struct _atexit: a block of up to 32 handlers, the lists chained */
struct _atexit {
    struct _atexit *next;
    int ind; /* handlers in use */
    void (*fns[32])(void);
};

struct _reent {
    int _errno; /* the errno this reentrancy record carries */
    FILE *in, *out, *errs; /* the standard streams, &sf[0..2] */
    int inc;
    char emergency[25];
    int current_category;
    const char *current_locale;
    int sdidinit;
    void *cleanup;
    struct _Bigint *result; /* dtoa's cached result */
    int result_k;
    struct _Bigint *p5s; /* mprec's powers of 5 */
    struct _Bigint **freelist; /* Balloc's lists by k */
    int cvtlen;
    char *cvtbuf;
    unsigned int rand_next;
    char *strtok_last;
    char pad060[0xE8];
    struct _atexit *atexit; /* exit's handler lists */
    char pad14C[0x8C];
    struct _glue glue;
    FILE sf[3];
};

extern struct _reent *_impure_ptr;

int _close_r(struct _reent *ptr, int fd);
long _read_r(struct _reent *ptr, int fd, void *buf, int cnt);
long _write_r(struct _reent *ptr, int fd, const void *buf, int cnt);
long _lseek_r(struct _reent *ptr, int fd, long pos, int whence);

struct stat;

int _fstat_r(struct _reent *ptr, int fd, struct stat *pstat);
void *_sbrk_r(struct _reent *ptr, int incr);
int _kill_r(struct _reent *ptr, int pid, int sig);
int _getpid_r(struct _reent *ptr);
#endif /* SCE_LIBC_REENT_H */
