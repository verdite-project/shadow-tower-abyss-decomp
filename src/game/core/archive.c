#include "game/core.h"
#include "sdk/sifdev.h"

typedef struct {
    s32 p0;
    u32 count;
    u32 skip;
    u32 total;
} Sub;

typedef struct {
    s32 f0;
    s32 p4;
    s32 p8;
    Sub *sub;
    volatile u16 flags;
    u16 mode;
    s32 f14;
    u32 f18;
} H;

F_Arc_FindByHash *Arc_FindByHash(s32);
void *Pool_Alloc(void *, s32);

void Arc_LoadFile(s32 arg0, s8 *arg1, s8 ***arg2, u32 *arg3) {
    H *h;
    u32 total;
    u32 skip;
    u32 count;
    u32 done;
    s8 **res;
    s8 *dst;
    s8 *src;
    u32 n;
    u32 adv;

    h = (H *)Arc_FindByHash(arg0);
    switch (h->flags & 1) {
    case 0:
        total = h->sub->total;
        break;
    case 1:
        total = h->f18;
        break;
    default:
        total = 0;
        break;
    }
    switch (h->flags & 1) {
    case 0:
        skip = h->sub->skip;
        break;
    case 1:
        skip = h->f18;
        break;
    default:
        skip = 0;
        break;
    }
    switch (h->flags & 1) {
    case 0:
        count = h->sub->count;
        break;
    case 1:
        count = h->f18;
        break;
    default:
        count = 0;
        break;
    }
    done = 0;
    res = (s8 **)Pool_Alloc((void *)(arg1), total);
    dst = *res;
    src = dst;
    if (h->mode != 0) {
        src = dst + ((total - (skip + 1)) & ~0xF);
    }
    File_Read(h, src, skip, 1);
    Timer_GetTicks();
    while (done < count) {
        switch (h->mode) {
        case 0:
            n = 0x4000;
            adv = 0x4000;
            break;
        case 1:
            n = M2C_FIELD(src, u16 *, 0);
            adv = M2C_FIELD(src, u16 *, 2);
            if (count - done < n) {
                n = count - done;
            }
            Lz_DecompressB((u8 *)(dst), (u8 *)(src), adv, n);
            break;
        case 2:
            n = M2C_FIELD(src, u16 *, 0);
            adv = M2C_FIELD(src, u16 *, 2);
            if (count - done < n) {
                n = count - done;
            }
            Lz_Decompress((u8 *)(dst), (u8 *)(src), adv, n);
            break;
        default:
            n = 0;
            adv = 0;
            break;
        }
        done += n;
        src += adv;
        dst += n;
    }
    if (h->f14 >= 0) {
        sceClose(h->f14);
        h->f14 = -1;
    }
    h->f18 = 0;
    h->f0 = 0;
    if (arg3 != NULL) {
        *arg3 = count;
    }
    if (arg2 != NULL) {
        *arg2 = res;
    }
}
