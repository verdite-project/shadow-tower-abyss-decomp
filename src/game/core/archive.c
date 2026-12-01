#include "game/core.h"
#include "sdk/sifdev.h"

void Arc_LoadFile(s32 arg0, s8 *arg1, s8 ***arg2, u32 *arg3) {
    FileHandle *h;
    u32 total;
    u32 skip;
    u32 count;
    u32 done;
    s8 **res;
    s8 *dst;
    s8 *src;
    u32 n;
    u32 adv;

    h = Arc_FindByHash(arg0);
    switch (h->flags & 1) {
    case 0:
        total = h->entry->buf_size;
        break;
    case 1:
        total = h->size;
        break;
    default:
        total = 0;
        break;
    }
    switch (h->flags & 1) {
    case 0:
        skip = h->entry->packed_size;
        break;
    case 1:
        skip = h->size;
        break;
    default:
        skip = 0;
        break;
    }
    switch (h->flags & 1) {
    case 0:
        count = h->entry->size;
        break;
    case 1:
        count = h->size;
        break;
    default:
        count = 0;
        break;
    }
    done = 0;
    res = Pool_Alloc(arg1, total);
    dst = *res;
    src = dst;
    if (h->compression != 0) {
        src = dst + ((total - (skip + 1)) & ~0xF);
    }
    File_Read(h, src, skip, 1);
    Timer_GetTicks();
    while (done < count) {
        switch (h->compression) {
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
    if (h->fd >= 0) {
        sceClose(h->fd);
        h->fd = -1;
    }
    h->size = 0;
    h->start = 0;
    if (arg3 != NULL) {
        *arg3 = count;
    }
    if (arg2 != NULL) {
        *arg2 = res;
    }
}
