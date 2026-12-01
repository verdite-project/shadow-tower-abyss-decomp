#include "game/core.h"
#include "sdk/sifdev.h"

void Arc_LoadFile(s32 hash, MemPool *pool, void *handle_out, u32 *size_out) {
    FileHandle *h;
    u32 total;
    u32 skip;
    u32 count;
    u32 done;
    u8 **res;
    u8 *dst;
    u8 *src;
    u32 n;
    u32 adv;

    h = Arc_FindByHash(hash);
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
    res = Pool_Alloc(pool, total);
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
            n = *(u16 *)src;
            adv = *(u16 *)(src + 2);
            if (count - done < n) {
                n = count - done;
            }
            Lz_DecompressB(dst, src, adv, n);
            break;
        case 2:
            n = *(u16 *)src;
            adv = *(u16 *)(src + 2);
            if (count - done < n) {
                n = count - done;
            }
            Lz_Decompress(dst, src, adv, n);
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
    if (size_out != NULL) {
        *size_out = count;
    }
    if (handle_out != NULL) {
        *(u8 ***)handle_out = res;
    }
}
