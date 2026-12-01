#include <eekernel.h>
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>

/* the bitstream reader state: the 64 bit accumulator this file shifts bits out
 * of, the ring of bytes the IPU feeds it from, and the bit position */
typedef struct {
    long long buf;
    unsigned char *base;
    unsigned char *p;
    unsigned int cnt;
    long long pos;
    unsigned char *wrap;
    unsigned char *end;
    int size;
} SysBit;

void _sysbitFlush(SysBit *bs, int n);

void _sysbitInit(int *bs, int base, int wrap, int size) {
    bs[2] = base;
    bs[3] = base;
    *(long long *)bs = 0;
    bs[4] = 0;
    *(long long *)(bs + 6) = 0;
    bs[8] = wrap;
    bs[9] = wrap + size;
    bs[0xA] = size;
    _sysbitFlush((SysBit *)bs, 0);
}

int _sysbitNext(void *bs, int n) {
    return *(unsigned long long *)bs >> (64 - n);
}

void _sysbitFlush(SysBit *bs, int n) {
    bs->buf <<= n;
    bs->cnt -= n;
    while (bs->cnt < 57) {
        bs->buf |= (long long)*bs->p++ << (56 - bs->cnt);
        if (bs->p >= bs->end) {
            bs->p = bs->wrap;
        }
        bs->cnt += 8;
    }
    bs->pos += n;
}

int _sysbitGet(int *self, int n) {
    int ret = _sysbitNext(self, n);

    _sysbitFlush((SysBit *)self, n);
    return ret;
}

int _sysbitMarker(int *self) {
    int ret = _sysbitNext(self, 1);

    _sysbitFlush((SysBit *)self, 1);
    return ret;
}

void _sysbitJump(int *bs, int bytes) {
    long long x = *(long long *)(bs + 6) + (bytes << 3);
    int v;

    *(long long *)bs = 0;
    bs[4] = 0;
    *(long long *)(bs + 6) = x;
    v = bs[2] + (int)(x >> 3);
    bs[3] = v;
    if ((unsigned int)v >= (unsigned int)bs[9]) {
        bs[3] = v - bs[10];
    }
    _sysbitFlush((SysBit *)bs, 0);
}

int _sysbitPtr(int *bs, int bits) {
    int v = bs[2] + (bits >> 3);

    if ((unsigned int)v >= (unsigned int)bs[9]) {
        v -= bs[10];
    }
    return v;
}
