#include "game/core.h"
#include "sdk/sifdev.h"
#include "sdk/ctype.h"
#include "sdk/string.h"

u32 File_HashName(const char *s) {
    char buf[256];
    u32 h = 0;
    s32 n;
    char *p;

    strcpy(buf, s);
    n = strlen(buf);
    if (n != 0) {
        p = buf + n;
        do {
            p--;
            n--;
            if (*p == 0x5C || *p == 0x2F) {
                s = buf + n + 1;
                break;
            }
        } while (n != 0);
    }

    while (*s) {
        h = (h >> 26) | (h << 6);
        h ^= toupper(*(u8 *)s);
        s++;
    }

    return h;
}

void Arc_LoadFile(s32 hash, MemPool *pool, void *handle_out, u32 *size_out) {
    FileHandle *file;
    u32 buf_size;
    u32 packed_size;
    u32 size;
    u32 done;
    u8 **handle;
    u8 *dst;
    u8 *src;
    u32 len;
    u32 step;

    file = Arc_FindByHash(hash);
    switch (file->flags & FILE_HANDLE_ARCHIVE) {
    case FILE_HANDLE_ENTRY:
        buf_size = file->entry->buf_size;
        break;
    case FILE_HANDLE_ARCHIVE:
        buf_size = file->size;
        break;
    default:
        buf_size = 0;
        break;
    }

    switch (file->flags & FILE_HANDLE_ARCHIVE) {
    case FILE_HANDLE_ENTRY:
        packed_size = file->entry->packed_size;
        break;
    case FILE_HANDLE_ARCHIVE:
        packed_size = file->size;
        break;
    default:
        packed_size = 0;
        break;
    }

    switch (file->flags & FILE_HANDLE_ARCHIVE) {
    case FILE_HANDLE_ENTRY:
        size = file->entry->size;
        break;
    case FILE_HANDLE_ARCHIVE:
        size = file->size;
        break;
    default:
        size = 0;
        break;
    }

    done = 0;
    handle = Pool_Alloc(pool, buf_size);
    dst = *handle;
    src = dst;
    if (file->compression != COMPRESSION_NONE) {
        src = dst + ((buf_size - (packed_size + 1)) & ~0xF);
    }

    File_Read(file, src, packed_size, 1);
    Timer_GetTicks();
    while (done < size) {
        switch (file->compression) {
        case COMPRESSION_NONE:
            len = 0x4000;
            step = 0x4000;
            break;
        case COMPRESSION_LZ_B:
            len = *(u16 *)src;
            step = *(u16 *)(src + 2);
            if (size - done < len) {
                len = size - done;
            }

            Lz_DecompressB(dst, src, step, len);
            break;
        case COMPRESSION_LZ:
            len = *(u16 *)src;
            step = *(u16 *)(src + 2);
            if (size - done < len) {
                len = size - done;
            }

            Lz_Decompress(dst, src, step, len);
            break;
        default:
            len = 0;
            step = 0;
            break;
        }

        done += len;
        src += step;
        dst += len;
    }

    if (file->fd >= 0) {
        sceClose(file->fd);
        file->fd = -1;
    }

    file->size = 0;
    file->start = 0;
    if (size_out != NULL) {
        *size_out = size;
    }

    if (handle_out != NULL) {
        *(u8 ***)handle_out = handle;
    }
}
