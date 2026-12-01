#include "m2c.h"
#include "game/core.h"
#include "game/data.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/libgraph.h"
#include "sdk/libcdvd.h"

extern ArcDir file_bss_002F20C0;

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
FileHandle file_bss_0030A0D0[0x10];
/* .rodata */

/* .bss */
ArcDir file_bss_002F20C0;
s32 file_sbss_00201F8C;
s32 file_sbss_00201F88;
s32 cd_sbss_00201F84;
FileHandle *file_sbss_00201F80;

void Arc_LoadFileTo(s32 arg0, u8 *arg1) {
    FileHandle *f;
    u32 a;
    u32 b;
    u32 total;
    u32 done;
    u8 *src;
    u32 n;
    u32 step;

    f = Arc_FindByHash(arg0);
    switch (f->flags & 1) {
    case 0:
        a = f->entry->buf_size;
        break;
    case 1:
        a = f->size;
        break;
    default:
        a = 0;
        break;
    }
    switch (f->flags & 1) {
    case 0:
        b = f->entry->packed_size;
        break;
    case 1:
        b = f->size;
        break;
    default:
        b = 0;
        break;
    }
    switch (f->flags & 1) {
    case 0:
        total = f->entry->size;
        break;
    case 1:
        total = f->size;
        break;
    default:
        total = 0;
        break;
    }
    done = 0;
    src = arg1;
    if (f->compression != 0) {
        src = arg1 + ((a - (b + 1)) & ~0xF);
    }
    File_Read(f, src, b, 1);
    Timer_GetTicks();
    for (; done < total;) {
        switch (f->compression) {
        case 0:
            n = 0x4000;
            step = n;
            break;
        case 1:
            n = *(u16 *)src;
            step = *(u16 *)(src + 2);
            if (total - done < n) {
                n = total - done;
            }
            Lz_DecompressB((u8 *)(arg1), (u8 *)(src), step, n);
            break;
        case 2:
            n = *(u16 *)src;
            step = *(u16 *)(src + 2);
            if (total - done < n) {
                n = total - done;
            }
            Lz_Decompress((u8 *)(arg1), (u8 *)(src), step, n);
            break;
        default:
            n = 0;
            step = 0;
            break;
        }
        done += n;
        src += step;
        arg1 += n;
    }
    if (f->fd >= 0) {
        sceClose(f->fd);
        f->fd = -1;
    }
    f->size = 0;
    f->start = 0;
}

void File_GetSize(FileHandle *f, ArcEntry **out) {
    *out = f->entry;
}

s32 File_GetSectorOrSize(FileHandle *f) {
    s32 temp_3;

    temp_3 = f->flags & 1;
    switch (temp_3) { /* irregular */
    case 0:
        return f->entry->buf_size;
    case 1:
        return f->size;
    default:
        return 0;
    }
}

s32 File_GetOffset(FileHandle *f) {
    s32 temp_3;

    temp_3 = f->flags & 1;
    switch (temp_3) { /* irregular */
    case 0:
        return f->entry->size;
    case 1:
        return f->size;
    default:
        return 0;
    }
}

s32 File_WaitRead(FileHandle *a0, s32 a1) {
    s32 r = 1;

    if (file_sbss_00201F88) {
        if (!(a0->flags & 1)) {
            a0 = file_sbss_00201F80;
        }
        if (a1 == 0) {
            sceIoctl(a0->fd, 1, &r);
            if (a0 == file_sbss_00201F80 && r == 0) {
                file_sbss_00201F8C = 0;
            }
        } else {
            do {
                sceIoctl(a0->fd, 1, &r);
                sceGsSyncV(0);
            } while (r);
            if (a0 == file_sbss_00201F80) {
                file_sbss_00201F8C = 0;
            }
        }
    } else {
        r = sceCdSync(a1 != 1);
    }
    return r;
}

static inline void seek(FileHandle *f) {
    switch ((s32) * (u16 *)&f->flags) {
    case 0x100:
    case 0x200:
    case 0x101:
    case 0x201:
        break;
    case 0:
        sceLseek(file_sbss_00201F80->fd, f->pos, 0);
        break;
    case 1:
        sceLseek(f->fd, f->pos, 0);
        break;
    }
}

static inline void seek2(FileHandle *f) {
    switch ((s32)f->flags) {
    case 0x100:
    case 0x200:
    case 0x101:
    case 0x201:
        break;
    case 0:
        sceLseek(file_sbss_00201F80->fd, f->pos, 0);
        break;
    case 1:
        sceLseek(f->fd, f->pos, 0);
        break;
    }
}

s32 File_Read(FileHandle *f, void *buf_in, u32 n_in, s32 mode) {
    u8 *buf = buf_in;
    s32 n = n_in;
    u8 sec[0x800];
    u8 sec2[0x800];
    u8 st[4];
    s32 rem;
    s32 cnt;
    s32 res;
    s32 ns;
    s32 off;

    rem = f->size - (f->pos - f->start);
    cnt = n;
    if (rem <= 0) {
        return 0;
    }
    if (rem < n) {
        cnt = rem;
    }
    if ((*(u16 *)&f->flags & 1) && f->fd >= 0) {
        if (mode) {
            seek(f);
            sceRead(f->fd, buf, n);
            File_WaitRead(f, mode);
            f->pos += n;
        } else {
            seek(f);
            sceRead(f->fd, buf, (cnt + 0x7FF) & ~0x7FF);
            f->pos += cnt;
        }
        return rem;
    }
    if (file_sbss_00201F88) {
        if (file_sbss_00201F8C) {
            return rem;
        }
        if (file_sbss_00201F80->fd >= 0) {
            if (mode) {
                seek2(f);
                sceRead(file_sbss_00201F80->fd, buf, n);
                File_WaitRead(f, mode);
                f->pos += n;
            } else {
                seek2(f);
                file_sbss_00201F8C = 1;
                sceRead(file_sbss_00201F80->fd, buf, (cnt + 0x7FF) & ~0x7FF);
                f->pos += cnt;
            }
        }
    } else {
        memset(st, 0, 4);
        st[0] = 0;
        st[1] = 1;
        st[2] = 0;
        st[3] = 0;
        if (!mode) {
            goto nm;
        }
        {
            res = 0;
            off = f->pos & 0x7FF;
            if (off) {
                cnt = 0x800 - off;
                if (rem < cnt) {
                    cnt = rem;
                }
                if (n < cnt) {
                    cnt = n;
                }
                memset(st, 0, 4);
                st[0] = 0;
                st[1] = 1;
                st[2] = 0;
                st[3] = 0;
                do {
                    while (sceCdRead(f->pos >> 11, 1, sec, st) == 0) {
                    }
                    if (!File_WaitRead(f, mode)) {
                        res = sceCdGetError();
                    }
                } while (res != 0 && res != 1);
                memcpy(buf, sec + (f->pos & 0x7FF), cnt);
                f->pos += cnt;
                rem -= cnt;
                buf += cnt;
                n -= cnt;
                if (rem == 0) {
                    return 0;
                }
                if (n == 0) {
                    return rem;
                }
            }
            cnt = (n / 0x800) << 11;
            if (rem < cnt) {
                cnt = rem;
            }
            if (n < cnt) {
                cnt = n;
            }
            if (cnt) {
                ns = cnt / 0x800;
                do {
                    while (sceCdRead(f->pos >> 11, ns, buf, st) == 0) {
                    }
                    if (!File_WaitRead(f, mode)) {
                        res = sceCdGetError();
                    }
                } while (res != 0 && res != 1);
            }
            f->pos += cnt;
            rem -= cnt;
            buf += cnt;
            n -= cnt;
            if (rem == 0) {
                return 0;
            }
            if (n == 0) {
                return rem;
            }
            if (n) {
                memset(st, 0, 4);
                st[0] = 0;
                st[1] = 1;
                st[2] = 0;
                st[3] = 0;
                do {
                    while (sceCdRead(f->pos >> 11, 1, sec2, st) == 0) {
                    }
                    if (!File_WaitRead(f, mode)) {
                        res = sceCdGetError();
                    }
                } while (res != 0 && res != 1);
                memcpy(buf, sec2, n);
                f->pos += n;
                rem -= n;
                if (rem == 0) {
                    return 0;
                }
                return rem;
            }
            rem = 0;
            goto out;
        }
rd:
        if (sceCdRead(f->pos >> 11, n, buf, st) == 0) {
            goto rd;
        }
        f->pos += cnt;
    }
out:
    return rem;
nm:
    n = ((cnt + 0x7FF) & ~0x7FF) / 0x800;
    goto rd;
}

void File_Close(FileHandle *f) {
    if (f->fd >= 0) {
        sceClose(f->fd);
        f->fd = -1;
    }
    f->size = 0;
    f->start = 0;
}

static inline FileHandle *findFree_Arc_FindByHash(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (file_bss_0030A0D0[i].size == 0) {
            return &file_bss_0030A0D0[i];
        }
    }
    return NULL;
}

FileHandle *Arc_FindByHash(s32 key) {
    s32 n;
    ArcEntry *e;
    s32 i;
    FileHandle *f;

    n = file_bss_002F20C0.count;
    e = NULL;
    if (file_sdata_00201C7C == 3 && file_sbss_00201F88 == 0) {
        return NULL;
    }
    for (i = 0; i < n; i++) {
        e = &file_bss_002F20C0.entries[i];
        if (key == e->hash) {
            break;
        }
    }
    if (i == n) {
        return NULL;
    }
    f = findFree_Arc_FindByHash();
    f->start = file_sbss_00201F80->start + (e->sector << 11);
    f->pos = f->start;
    f->hash = e->hash;
    f->entry = e;
    f->flags = file_sbss_00201F80->flags;
    f->flags &= 0x300;
    f->compression = e->tag[3] - 0x30;
    f->fd = -1;
    f->size = e->packed_size;
    return f;
}

static inline FileHandle *findFree_Arc_Mount(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (file_bss_0030A0D0[i].size == 0) {
            return &file_bss_0030A0D0[i];
        }
    }
    return NULL;
}

void Arc_Mount(s8 *arg0, s32 arg1, s32 arg2) {
    s8 path[0x100];
    s8 name[0x100];
    s32 st[12];
    s32 mode;
    s8 *p;
    s8 c;
    FileHandle *f;

    mode = arg1 & 0x300;
    file_sbss_00201F88 = mode == 0;
    file_sdata_00201C7C = arg1 & 3;
    Cd_Init(mode, 0);
    file_sbss_00201F80 = findFree_Arc_Mount();
    if (file_sbss_00201F88 != 0) {
        strcpy(name, arg0);
        c = name[0];
        p = name;
        if (c != 0) {
            do {
                if (c == 0x5C) {
                    *p = 0x2F;
                }
                p++;
                c = *p;
            } while (c != 0);
        }
        sprintf(path, "%s%s%s", "host0:", "S:/STA/", name + 1);
        file_sbss_00201F80->start = 0;
        file_sbss_00201F80->pos = 0;
        file_sbss_00201F80->hash = 0;
        file_sbss_00201F80->entry = NULL;
        file_sbss_00201F80->flags = 1;
        file_sbss_00201F80->fd = sceOpen(path, 0x8001, 0x124);
        if (file_sdata_00201C7C != 0) {
            file_sbss_00201F80->size = 0x800;
        }
    } else {
        strcpy(path, "");
        strcat(path, arg0);
        strcat(path, ";1");
        memset(st, 0, 0x24);
        sceCdSearchFile(st, path);
        file_sbss_00201F80->start = st[0] << 11;
        file_sbss_00201F80->pos = file_sbss_00201F80->start;
        file_sbss_00201F80->hash = 0;
        file_sbss_00201F80->entry = NULL;
        file_sbss_00201F80->flags = mode | 1;
        file_sbss_00201F80->fd = -1;
        file_sbss_00201F80->size = 0x800;
    }
    if (arg2 == 0) {
        File_Read(file_sbss_00201F80, &file_bss_002F20C0, 0x800, 1);
        f = file_sbss_00201F80;
        switch (f->flags) {
        case 0x100:
        case 0x200:
            f->pos = f->start;
            break;
        case 0x101:
        case 0x201:
            f->pos = f->start;
            break;
        case 0:
            f->pos = f->start;
            sceLseek(file_sbss_00201F80->fd, f->pos, 0);
            break;
        case 1:
            f->pos = 0;
            sceLseek(f->fd, f->pos, 0);
            break;
        }
        arg2 = file_bss_002F20C0.count;
        file_sbss_00201F80->size = (arg2 << 5) + 0x10;
    }
    File_Read(file_sbss_00201F80, &file_bss_002F20C0, (arg2 << 5) + 0x10, 1);
    file_sbss_00201F80->size = file_bss_002F20C0.size;
}

void Cd_Init(s32 arg0, s32 arg1) {
    if ((cd_sbss_00201F84 == 0) || (arg1 != 0)) {
        if (arg0 != 0) {
            do {
            } while (sceCdInit(0) == 0);
            if (arg0 == 0x100) {
                sceCdMmode(1);
            } else if (arg0 == 0x200) {
                sceCdMmode(2);
            }
        }
        if (cd_sbss_00201F84 == 0) {
            memset(file_bss_0030A0D0, 0, 0x1C0);
            memset(&file_bss_002F20C0, 0, sizeof(file_bss_002F20C0));
            cd_sbss_00201F84 = 1;
        }
    }
}

s32 file_sdata_00201C7C = 3;
