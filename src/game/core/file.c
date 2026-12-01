#include "m2c.h"
#include "game/core.h"
#include "game/data.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/libgraph.h"
#include "sdk/libcdvd.h"

typedef struct {
    s32 x0;
    u32 x4;
    u32 x8;
    u32 xC;
} Inf;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    Inf *pC;
    volatile u16 flags;
    u16 mode;
    s32 fd;
    u32 size;
} F;

typedef struct {
    u8 c[4];
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
} E;

typedef struct {
    s32 a, b, n, c;
    E e[1];
} T;

typedef struct {
    s32 x0;
    volatile s32 x4;
    s32 x8;
    s32 xC;
    u16 flags;
    s32 fd;
    s32 size;
} F_Arc_Mount;

extern u8 file_bss_002F20C0[0x18010];
extern s32 D_002F20C8[];

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
F_Arc_FindByHash file_bss_0030A0D0[0x10];
/* .rodata */

/* .bss */
u8 file_bss_002F20C0[0x18010];
s32 file_sbss_00201F8C;
s32 file_sbss_00201F88;
s32 cd_sbss_00201F84;
s8 *file_sbss_00201F80;

extern s32 D_002F20C4[];

F_Arc_FindByHash *Arc_FindByHash(s32 key);

void Arc_LoadFileTo(s32 arg0, u8 *arg1) {
    F *f;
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
        a = f->pC->xC;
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
        b = f->pC->x8;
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
        total = f->pC->x4;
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
    if (f->mode != 0) {
        src = arg1 + ((a - (b + 1)) & ~0xF);
    }
    File_Read(f, src, b, 1);
    Timer_GetTicks();
    for (; done < total;) {
        switch (f->mode) {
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
    f->x0 = 0;
}

void File_GetSize(s32 arg0_in, void *arg1_in) {
    void *arg0 = (void *)arg0_in;
    s32 *arg1 = (s32 *)arg1_in;

    *arg1 = M2C_FIELD(arg0, s32 *, 0xC);
}

s32 File_GetSectorOrSize(void *arg0) {
    s32 temp_3;

    temp_3 = M2C_FIELD(arg0, u16 *, 0x10) & 1;
    switch (temp_3) { /* irregular */
    case 0:
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), s32 *, 0xC);
    case 1:
        return M2C_FIELD(arg0, s32 *, 0x18);
    default:
        return 0;
    }
}

s32 File_GetOffset(s32 arg0) {
    s32 temp_3;

    temp_3 = M2C_FIELD(arg0, u16 *, 0x10) & 1;
    switch (temp_3) { /* irregular */
    case 0:
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), s32 *, 4);
    case 1:
        return M2C_FIELD(arg0, s32 *, 0x18);
    default:
        return 0;
    }
}

s32 File_WaitRead(s8 *a0, s32 a1) {
    s32 r = 1;

    if (file_sbss_00201F88) {
        if (!(*(u16 *)(a0 + 0x10) & 1)) {
            a0 = file_sbss_00201F80;
        }
        if (a1 == 0) {
            sceIoctl(*(s32 *)(a0 + 0x14), 1, &r);
            if (a0 == file_sbss_00201F80 && r == 0) {
                file_sbss_00201F8C = 0;
            }
        } else {
            do {
                sceIoctl(*(s32 *)(a0 + 0x14), 1, &r);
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

static inline void seek(F_File_Read *f) {
    switch ((s32)f->flags) {
    case 0x100:
    case 0x200:
    case 0x101:
    case 0x201:
        break;
    case 0:
        sceLseek(((F_File_Read *)file_sbss_00201F80)->fd, f->x4, 0);
        break;
    case 1:
        sceLseek(f->fd, f->x4, 0);
        break;
    }
}

static inline void seek2(F_File_Read *f) {
    switch ((s32) * (volatile u16 *)&f->flags) {
    case 0x100:
    case 0x200:
    case 0x101:
    case 0x201:
        break;
    case 0:
        sceLseek(((F_File_Read *)file_sbss_00201F80)->fd, f->x4, 0);
        break;
    case 1:
        sceLseek(f->fd, f->x4, 0);
        break;
    }
}

s32 File_Read(void *f_in, s8 *buf_in, u32 n_in, s32 mode) {
    F_File_Read *f = (F_File_Read *)f_in;
    u8 *buf = (u8 *)buf_in;
    s32 n = (s32)n_in;
    u8 sec[0x800];
    u8 sec2[0x800];
    u8 st[4];
    s32 rem;
    s32 cnt;
    s32 res;
    s32 ns;
    s32 off;

    rem = f->size - (f->x4 - f->x0);
    cnt = n;
    if (rem <= 0) {
        return 0;
    }
    if (rem < n) {
        cnt = rem;
    }
    if ((f->flags & 1) && f->fd >= 0) {
        if (mode) {
            seek(f);
            sceRead(f->fd, buf, n);
            File_WaitRead(f, mode);
            f->x4 += n;
        } else {
            seek(f);
            sceRead(f->fd, buf, (cnt + 0x7FF) & ~0x7FF);
            f->x4 += cnt;
        }
        return rem;
    }
    if (file_sbss_00201F88) {
        if (file_sbss_00201F8C) {
            return rem;
        }
        if (((F_File_Read *)file_sbss_00201F80)->fd >= 0) {
            if (mode) {
                seek2(f);
                sceRead(((F_File_Read *)file_sbss_00201F80)->fd, buf, n);
                File_WaitRead(f, mode);
                f->x4 += n;
            } else {
                seek2(f);
                file_sbss_00201F8C = 1;
                sceRead(((F_File_Read *)file_sbss_00201F80)->fd, buf, (cnt + 0x7FF) & ~0x7FF);
                f->x4 += cnt;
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
            off = f->x4 & 0x7FF;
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
                    while (sceCdRead(f->x4 >> 11, 1, sec, st) == 0) {
                    }
                    if (!File_WaitRead(f, mode)) {
                        res = sceCdGetError();
                    }
                } while (res != 0 && res != 1);
                memcpy(buf, sec + (f->x4 & 0x7FF), cnt);
                f->x4 += cnt;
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
                    while (sceCdRead(f->x4 >> 11, ns, buf, st) == 0) {
                    }
                    if (!File_WaitRead(f, mode)) {
                        res = sceCdGetError();
                    }
                } while (res != 0 && res != 1);
            }
            f->x4 += cnt;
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
                    while (sceCdRead(f->x4 >> 11, 1, sec2, st) == 0) {
                    }
                    if (!File_WaitRead(f, mode)) {
                        res = sceCdGetError();
                    }
                } while (res != 0 && res != 1);
                memcpy(buf, sec2, n);
                f->x4 += n;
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
        if (sceCdRead(f->x4 >> 11, n, buf, st) == 0) {
            goto rd;
        }
        f->x4 += cnt;
    }
out:
    return rem;
nm:
    n = ((cnt + 0x7FF) & ~0x7FF) / 0x800;
    goto rd;
}

void File_Close(F_File_Close *f) {
    if (f->fd >= 0) {
        sceClose(f->fd);
        f->fd = -1;
    }
    f->x18 = 0;
    f->x0 = 0;
}

static inline F_Arc_FindByHash *findFree_Arc_FindByHash(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (file_bss_0030A0D0[i].size == 0) {
            return &file_bss_0030A0D0[i];
        }
    }
    return NULL;
}

F_Arc_FindByHash *Arc_FindByHash(s32 key) {
    s32 n;
    E *e;
    s32 i;
    F_Arc_FindByHash *f;

    n = D_002F20C8[0];
    e = NULL;
    if (file_sdata_00201C7C == 3 && file_sbss_00201F88 == 0) {
        return NULL;
    }
    for (i = 0; i < n; i++) {
        e = &((T *)file_bss_002F20C0)->e[i];
        if (key == e->x14) {
            break;
        }
    }
    if (i == n) {
        return NULL;
    }
    f = findFree_Arc_FindByHash();
    f->x0 = ((F_Arc_FindByHash *)file_sbss_00201F80)->x0 + (e->x18 << 11);
    f->x4 = f->x0;
    f->x8 = e->x14;
    f->xC = (s32)e;
    f->flags = ((F_Arc_FindByHash *)file_sbss_00201F80)->flags;
    f->flags &= 0x300;
    f->x12 = e->c[3] - 0x30;
    f->fd = -1;
    f->size = e->x8;
    return f;
}

static inline F_Arc_Mount *findFree_Arc_Mount(void) {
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
    F_Arc_Mount *f;

    mode = arg1 & 0x300;
    file_sbss_00201F88 = mode == 0;
    file_sdata_00201C7C = arg1 & 3;
    Cd_Init(mode, 0);
    ((F_Arc_FindByHash *)file_sbss_00201F80) = findFree_Arc_Mount();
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
        ((F_Arc_FindByHash *)file_sbss_00201F80)->x0 = 0;
        ((F_Arc_FindByHash *)file_sbss_00201F80)->x4 = 0;
        ((F_Arc_FindByHash *)file_sbss_00201F80)->x8 = 0;
        ((F_Arc_FindByHash *)file_sbss_00201F80)->xC = 0;
        ((F_Arc_FindByHash *)file_sbss_00201F80)->flags = 1;
        ((F_Arc_FindByHash *)file_sbss_00201F80)->fd = sceOpen(path, 0x8001, 0x124);
        if (file_sdata_00201C7C != 0) {
            ((F_Arc_FindByHash *)file_sbss_00201F80)->size = 0x800;
        }
    } else {
        strcpy(path, "");
        strcat(path, arg0);
        strcat(path, ";1");
        memset(st, 0, 0x24);
        sceCdSearchFile(st, path);
        ((F_Arc_FindByHash *)file_sbss_00201F80)->x0 = st[0] << 11;
        ((F_Arc_FindByHash *)file_sbss_00201F80)->x4 = ((F_Arc_FindByHash *)file_sbss_00201F80)->x0;
        ((F_Arc_FindByHash *)file_sbss_00201F80)->x8 = 0;
        ((F_Arc_FindByHash *)file_sbss_00201F80)->xC = 0;
        ((F_Arc_FindByHash *)file_sbss_00201F80)->flags = mode | 1;
        ((F_Arc_FindByHash *)file_sbss_00201F80)->fd = -1;
        ((F_Arc_FindByHash *)file_sbss_00201F80)->size = 0x800;
    }
    if (arg2 == 0) {
        File_Read(((F_Arc_FindByHash *)file_sbss_00201F80), (s8 *)file_bss_002F20C0, 0x800, 1);
        f = ((F_Arc_FindByHash *)file_sbss_00201F80);
        switch (f->flags) {
        case 0x100:
        case 0x200:
            f->x4 = f->x0;
            break;
        case 0x101:
        case 0x201:
            f->x4 = f->x0;
            break;
        case 0:
            f->x4 = f->x0;
            sceLseek(((F_Arc_FindByHash *)file_sbss_00201F80)->fd, f->x4, 0);
            break;
        case 1:
            f->x4 = 0;
            sceLseek(f->fd, f->x4, 0);
            break;
        }
        arg2 = D_002F20C8[0];
        ((F_Arc_FindByHash *)file_sbss_00201F80)->size = (arg2 << 5) + 0x10;
    }
    File_Read(((F_Arc_FindByHash *)file_sbss_00201F80), (s8 *)file_bss_002F20C0, (arg2 << 5) + 0x10,
            1);
    ((F_Arc_FindByHash *)file_sbss_00201F80)->size = D_002F20C4[0];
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
            memset(file_bss_002F20C0, 0, 0x18010);
            cd_sbss_00201F84 = 1;
        }
    }
}

s32 file_sdata_00201C7C = 3;
