#include "game/data.h"
#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

typedef struct {
    s8 x0;
    s8 x1;
    s8 x2;
    s8 x3;
} C_Se_SendVoiceParams;

typedef struct {
    s32 v;
    char pad[12];
} E_Se_StopVoice;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 xC;
    u8 p[3];
} B_Se_SetVoiceParams;

typedef struct {
    s8 a;
    s8 b;
    s8 c;
    s8 d;
} C_Se_SetVoiceParams;

typedef struct {
    s32 v;
    char pad[0x1C];
} E_Se_RegisterBank;

typedef struct {
    s32 x0;
    s32 x4;
    s16 x8;
    s16 xA;
    s32 xC;
    s32 x10;
    s16 x14;
    s16 x16;
    u8 p[8];
} M_Se_RegisterSfx;

typedef struct {
    s32 a;
    s32 b;
    s32 c[2];
} E_Se_FreeBank;

typedef struct {
    char pad[0x200];
    E_Se_FreeBank e[1];
} T_Se_FreeBank;

typedef struct {
    char p[0x14];
    s16 x14;
    char r[0xA];
} A;

typedef struct {
    s32 x200;
    s32 x204;
    s32 x208;
    s32 x20C;
} B_Se_BindBank;

typedef struct {
    u32 addr;
    u32 size;
    s32 pad[2];
} E_Se_UploadBank;

typedef struct {
    char pad[8];
    s32 v;
    char rest[0x14];
} E_Se_SetBankSlot;

typedef struct {
    s32 x0;
    s32 x4;
    u32 x8;
    s32 xC;
    s32 x10;
    s16 x14;
    char rest[0xA];
} E_Se_UnloadBank;

typedef struct {
    E_Se_UnloadBank e[16];
    Rec10D f[8];
    char pad[0x420 - 0x280];
    s8 g[8][0x20];
} T_Se_UnloadBank;

typedef struct {
    s8 a, b, c, d;
} G;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s16 x14;
    char rest[0xA];
} E_Se_SetChannel;

typedef struct {
    u8 pad0[8];
    u32 x8;
    u8 padC[4];
    s32 x10;
    u8 pad14[2];
    s16 x16;
    u8 pad18[8];
} Ent;

typedef struct {
    s32 data;
    s32 addr;
    u32 size;
    s32 mode;
} Dma;

extern s32 D_004BA4F8[];
extern s8 D_004BA782[][4];
extern E_Se_StopVoice D_004BA70C[];
extern s32 se_bss_004BAA28[];
extern Dma se_dma_bss_004BAA60;
extern s32 se_bss_004BA2F8[];
extern u32 se_bss_004BA2E4[];
extern u32 se_bss_004BA2E8[];
extern s32 se_bss_004BA2EC[];
extern u32 se_bss_004BA2F4[];
extern s32 se_bss_004BA2F0[0x4];

typedef struct {
    char pad[0x200];
    Rec10b b[8];
    C_Se_SendVoiceParams c[64];
} View_Se_SendVoiceParams;

typedef struct {
    char pad[0x280];
    C_Se_SendVoiceParams c[64];
} View_Se_StopVoice;

typedef struct {
    char pad[0x200];
    B_Se_SetVoiceParams b[8];
    C_Se_SetVoiceParams c[64];
} View_Se_SetVoiceParams;

typedef struct {
    char pad[0x380];
    E_Se_RegisterBank e[5];
} View_Se_RegisterBank;

typedef struct {
    A a[16];
    B_Se_BindBank b[8];
} View_Se_BindBank;

typedef struct {
    char pad[0x200];
    E_Se_UploadBank e[8];
} View_Se_UploadBank;

void Se_CalcVoiceParam(s32 *x, s32 *y, s32 k, s32 a, s32 lim);
s32 sceSifFreeSysMemory(s32);
s32 sceSifAllocIopHeap(u32);
s32 sceSifDmaStat(u32 id);
u32 sceSifSetDma(void *, s32);

/* .bss from 0x004BA300, defined from the top down (CodeWarrior writes
   uninitialised objects in reverse order) */
/* Se_UpdateStatus and Se_ParseVoiceMap address the 8 by 32 voice map
 * at offset 0x420 from D_004BA500. */
/* .bss */
s8 se_bss_004BA920[0x100 / sizeof(s8[32])][32];
Float8a D_004BA900;
Float8a D_004BA880[0x4];
G D_004BA780[0x40];
s32 D_004BA700[0x20];
u8 D_004BA500[0x200];
s16 D_004BA300[0x100];

/* .bss, from the top down (CodeWarrior writes it in reverse) */

void Se_SendVoiceParams(s32 n0, s32 *r0_in) {
    Word4B *r0 = (Word4B *)r0_in;
    Word4B *r;
    s32 n;
    s32 cnt;
    C_Se_SendVoiceParams *c;
    C_Se_SendVoiceParams *cb;
    s16 *p;

    r = r0;
    n = n0;
    if (n0 > 0) {
        cb = ((View_Se_SendVoiceParams *)D_004BA500)->c - 0xA0;
        do {
            cnt = 0;
            memset(D_004BA300, 0, 0x1FC);
            p = D_004BA300;
            while (cnt < 63 && n > 0) {
                c = cb + 0xA0;
                if (c->x2 == 1) {
                    Se_CalcVoiceParam(&se_sbss_00202320, &se_sbss_00202324, r->x0, -r->x4, 0x7FF);
                    cnt++;
                    p[0] = se_sbss_00202320;
                    p[63] = se_sbss_00202324;
                    p[126] = ((u16)c->x0 << 8) |
                             ((View_Se_SendVoiceParams *)D_004BA500)->b[c->x1].xC;
                    p[189] = r->xC;
                    D_004BA4F8[0] = cnt;
                    p++;
                }
                r++;
                cb++;
                n--;
            }
            if (cnt > 0) {
                SndDrv_CallWithData(4, 0, 0x1FC, 0, 0x411C00, D_004BA300);
            }
        } while (n > 0);
    }
}

void Se_CalcVoiceParam(s32 *x, s32 *y, s32 k, s32 a, s32 lim) {
    s16 (*fs)(s32);
    s16 (*fc)(s32);

    if (k > 127) {
        k = 127;
    }
    if (k < 0) {
        k = 0;
    }
    if (a > lim) {
        a = lim;
    }
    if (a < -lim) {
        a = -lim;
    }
    fc = Se_VolumeCurveB;
    fs = Se_VolumeCurveA;
    if (a >= 0) {
        *x = k * fs(a) / 127;
        *y = k * fc(a) / 127;
    } else {
        a = -a;
        *x = k * fs(a) / 127;
        *y = -k * fc(a) / 127;
    }
}

s32 Se_IsVoiceActive(s32 arg0) {
    if (!(0 > arg0) && arg0 < 0x40) {
        return ~D_004BA782[arg0][0] != 0;
    }
    return -1;
}

s32 Se_StopVoice(s32 i) {
    C_Se_SendVoiceParams *c;

    if (D_004BAA36[0] == 0) {
        return -1;
    }
    if (i < 0 || i >= 64) {
        return -1;
    }
    c = &((View_Se_StopVoice *)D_004BA500)->c[i];
    if (c->x2 != -1 && !(0 > c->x1) && c->x1 < 8 && c->x0 >= 0) {
        Se_QueueCommand(2, 2, c->x0, D_004BA70C[c->x1].v);
        c->x2 = -1;
        se_bss_004BA920[c->x1][c->x0] = -1;
    }
    return 0;
}

s32 Se_SetVoiceParams(s32 i, s32 j, u8 x, u8 y, u8 z) {
    C_Se_SetVoiceParams *c;
    B_Se_SetVoiceParams *b;

    if (D_004BAA36[0] == 0) {
        return -1;
    }
    if (!(0 > i) && i < 0x40 && !(0 > j) && j < 8) {
        c = &((View_Se_SetVoiceParams *)D_004BA500)->c[i];
        b = &((View_Se_SetVoiceParams *)D_004BA500)->b[j];
        if (b->x0 == 0) {
            return -1;
        }
        Se_QueueCommand(1, 5, i, j, x, y, (z << 4) | (b->xC & 0xF));
        c->a = -1;
        c->b = j;
        c->c = 0;
    } else {
        return -1;
    }
    return i;
}

/* .bss, from the top down (CodeWarrior writes it in reverse) */

s32 Se_SetPortVolume(s32 i) {
    if (i < 0 || i > 4) {
        return 0;
    }
    D_004BA900 = D_004BA880[i];
    return SndDrv_CallWithData(4, 1, 0x20, 4, 0x400800, &D_004BA900);
}

s32 Se_RegisterBank(s32 i) {
    E_Se_RegisterBank *e;

    if (i < 0 || i > 4) {
        return -1;
    }
    e = &((View_Se_RegisterBank *)D_004BA500)->e[i];
    if (e->v == -1) {
        return -1;
    }
    e->v = -1;
    FlushCache(0);
    return 0;
}

s32 Se_RegisterSfx(s32 a0, s16 a1, s16 a2, s16 a3, s16 t0, s32 t1) {
    M_Se_RegisterSfx *m = ((M_Se_RegisterSfx *)D_004BA880);
    s32 i;
    s32 r;

    for (i = 0; i < 4; i++, m++) {
        if (m->x0 == -1) {
            r = i;
            break;
        }
    }
    if (i >= 4) {
        return -2;
    }
    m->x0 = t1;
    m->x4 = a0 | 0x100;
    m->x8 = a1;
    m->xA = a2;
    m->xC = a3;
    m->x10 = t0;
    m->x14 = a1;
    m->x16 = a2;
    FlushCache(0);
    return r;
}

void Se_SetPortParam(s32 i, s16 b) {
    SndDrv_CallArgs(4, 0, 0x20A00, D_004BA70C[i].v, b);
}

s32 Se_FreeBank(s32 i) {
    E_Se_FreeBank *e = &((T_Se_FreeBank *)D_004BA500)->e[i];

    if (e->a != 0) {
        if (sceSifFreeSysMemory(e->a) != 0) {
            return -1;
        }
        e->a = 0;
        e->b = 0;
    } else {
        return -1;
    }
    FlushCache(0);
    return 0;
}

s32 Se_BindBank(s32 j, s32 i) {
    A *a;
    B_Se_BindBank *b;

    if (i < 0 || i >= 16) {
        return -1;
    }
    if (j < 0 || j >= 8) {
        return -1;
    }
    a = &((View_Se_BindBank *)D_004BA500)->a[i];
    if (a->x14 < 0 || a->x14 >= 8) {
        return -1;
    }
    b = &((View_Se_BindBank *)D_004BA500)->b[j];
    b->x208 = i;
    b->x20C = a->x14;
    return -(SndDrv_CallArgs(4, 1, 0x20000, b->x20C, b->x200) != 0);
}

s32 Se_PollTransfer(void) {
    if (Se_DmaStep() != 0) {
        se_sbss_0020232C = 0;
        return 0;
    }
    return 1;
}

s32 Se_UploadBank(s32 i, s32 b, u32 sz) {
    E_Se_UploadBank *e;
    s32 r;

    r = -1;
    if (i < 0 || i >= 8) {
        return -1;
    }
    e = &((View_Se_UploadBank *)D_004BA500)->e[i];
    switch (se_sbss_0020232C) {
    case 0:
        sz = (sz + 15) & ~15;
        if (e->addr == 0) {
            e->addr = sceSifAllocIopHeap(sz);
            if (e->addr == 0) {
                break;
            }
            if (e->addr + sz > 0x1FFFFF) {
                break;
            }
        } else if (e->size != sz) {
            break;
        }
        e->size = sz;
        se_sbss_0020232C = 1;
    case 1:
        if (Se_DmaStep() != 0) {
            se_sbss_0020232C = 2;
        } else {
            r = 0;
            break;
        }
    case 2:
        if (Se_DmaBegin(e->addr, b, e->size) < 0) {
            se_sbss_0020232C = 0;
            break;
        }
        se_sbss_0020232C = 3;
    case 3:
        if (Se_DmaStep() != 0) {
            se_sbss_0020232C = 0;
            r = 1;
        } else {
            r = 0;
        }
    }
    FlushCache(0);
    return r;
}

s32 Se_FindFreeBank(void) {
    s32 *p = D_004BA700;
    s32 r = -1;
    s32 i;

    for (i = 0; i < 8; i++, p += 4) {
        if (*p == 0) {
            r = i;
            break;
        }
    }
    return r;
}

s32 Se_SetBankSlot(s32 i, s32 v) {
    E_Se_SetBankSlot *e;

    if (i < 0 || i >= 16) {
        return -1;
    }
    e = &((E_Se_SetBankSlot *)D_004BA500)[i];
    e->v = v;
    return 0;
}

s32 Se_UnloadBank(s32 arg0) {
    u32 t;
    s8 k;
    s32 n;
    G *g;
    E_Se_UnloadBank *e;
    s32 i;

    if (arg0 < 0 || arg0 >= 16) {
        return -1;
    }
    g = D_004BA780;
    n = 0x40;
    while (n--) {
        if (g->c != -1) {
            k = g->b;
            if (0 > k) {
            } else if (k < 8 && ((T_Se_UnloadBank *)D_004BA500)->f[k].c == arg0) {
                ((T_Se_UnloadBank *)D_004BA500)->g[k][g->a] = -1;
                g->c = -1;
                g->b = -1;
                g->a = -1;
            }
        }
        g++;
    }
    n = 8;
    while (n--) {
        if (((T_Se_UnloadBank *)D_004BA500)->f[n].c == arg0) {
            ((T_Se_UnloadBank *)D_004BA500)->f[n].c = -1;
        }
    }
    e = &((T_Se_UnloadBank *)D_004BA500)->e[arg0];
    SndDrv_Call1(4, 1, 0x10300, e->x14);
    SndDrv_CallArgs(4, 0, 0x10A00, e->x14, 0);
    if (*se_bss_004BAA28 == e->x8 + e->x10) {
        *se_bss_004BAA28 = e->x8;
    }
    e->x8 = 0;
    e->x10 = 0;
    if (e->x4 != 0) {
        if (sceSifFreeSysMemory(e->x4) != 0) {
            return -1;
        }
        e->x4 = 0;
    }
    if (e->x0 != 0) {
        if (sceSifFreeSysMemory(e->x0) != 0) {
            return -1;
        }
        e->x0 = 0;
    }
    *se_bss_004BAA28 = 0x5010;
    e = ((T_Se_UnloadBank *)D_004BA500)->e;
    i = 0;
    do {
        t = e->x8;
        if (*se_bss_004BAA28 <= t) {
            *se_bss_004BAA28 = t + e->x10;
        }
        i++;
        e++;
    } while (i < 16);
    FlushCache(0);
    return 0;
}

s32 Se_SetChannel(s32 v, s32 i, s32 c) {
    E_Se_SetChannel *e;

    if (v < 0 || v >= 16) {
        return -1;
    }
    if (i < 0 || i >= 16) {
        return -1;
    }
    e = &((E_Se_SetChannel *)D_004BA500)[i];
    e->x14 = v;
    return -(SndDrv_CallArgs(4, 1, 0x10100, e->x14, e->x8, e->x0, c) != 0);
}

s32 Se_WaitDma(void) {
    if (sceSifDmaStat(se_bss_004BA2F8[0]) >= 0) {
        return 1;
    }
    if (!SndDrv_CallArgs(4, 1, 0x800, 0, 0)) {
        return 1;
    }
    if (!SndDrv_CallArgs(4, 1, 0x800, 1, 0)) {
        return 1;
    }
    se_bss_004BA2E0[0] = 0;
    return 0;
}

/* MATCH: extern s32 se_bss_004BAA28[] (read into u32 y) + `y <= x` compare: sltu $at, x in v0 */

s32 Se_TransferBank(s32 arg0, s32 arg1, s32 arg2) {
    u32 n;
    Ent *p;
    s32 ret;
    u32 x;
    u32 y;
    s32 r;

    ret = -1;
    if (se_bss_004BA2EC[0] == 0) {
        return ret;
    }
    if (arg0 < 0 || arg0 >= 0x10) {
        return -1;
    }
    p = &((Ent *)D_004BA500)[arg0];
    switch (se_bss_004BA2E0[0]) {
    case 0:
        arg2 = (arg2 + 0xF) & ~0xF;
        se_bss_004BA2E4[0] = arg2;
        p->x10 += arg2;
        if (p->x8 == 0) {
            p->x8 = ((s32 *)se_bss_004BAA28)[0];
        }
        x = p->x8;
        y = *((s32 *)se_bss_004BAA28);
        if ((u32)y <= x) {
            *((s32 *)se_bss_004BAA28) = x;
            *((s32 *)se_bss_004BAA28) += arg2;
        } else if (y < x + arg2) {
            *((s32 *)se_bss_004BAA28) = x + arg2;
        }
        se_bss_004BA2E8[0] = p->x8;
        if (0x1F8800 - p->x8 >= (u32)arg2) {
            se_dma_bss_004BAA60.data = arg1;
            se_dma_bss_004BAA60.mode = 0;
            se_bss_004BA2E0[0] = 1;
            ret = 0;
        }
        break;
    case 1:
        se_dma_bss_004BAA60.size =
                (se_bss_004BA2E4[0] > se_bss_004BA2F4[0]) ? se_bss_004BA2F4[0] : se_bss_004BA2E4[0];
        se_dma_bss_004BAA60.addr = se_bss_004BA2EC[p->x16];
        se_bss_004BA2E0[0] = 2;
    case 2:
        switch (SndDrv_CallArgs(4, 1, 0x800, p->x16, 0)) {
        case 1:
            se_bss_004BA2E0[0] = 3;
            break;
        case 0:
            return 0;
        }
    case 3:
        se_bss_004BA2F8[0] = sceSifSetDma(&se_dma_bss_004BAA60, 1);
        if (se_bss_004BA2F8[0] == 0) {
            se_bss_004BA2E0[0] = 0;
            break;
        }
        se_bss_004BA2E0[0] = 4;
    case 4:
        if (sceSifDmaStat(se_bss_004BA2F8[0]) >= 0) {
            ret = 0;
            break;
        }
        se_bss_004BA2E0[0] = 5;
    case 5:
        n = se_dma_bss_004BAA60.size;
        r = SndDrv_CallArgs(4, 1, 0x900, p->x16, 0, se_bss_004BA2EC[p->x16], se_bss_004BA2E8[0], n);
        if (-(r != ((n + 0x3F) & ~0x3F)) < 0) {
            se_bss_004BA2E0[0] = 0;
            break;
        }
        se_dma_bss_004BAA60.data = se_dma_bss_004BAA60.data + se_dma_bss_004BAA60.size;
        se_bss_004BA2E8[0] += se_dma_bss_004BAA60.size;
        se_bss_004BA2E4[0] -= se_dma_bss_004BAA60.size;
        if ((s32)se_bss_004BA2E4[0] > 0) {
            ret = 0;
            se_bss_004BA2E0[0] = 1;
            break;
        }
        se_bss_004BA2E0[0] = 6;
    case 6:
        switch (SndDrv_CallArgs(4, 1, 0x800, p->x16, 0)) {
        case 1:
            se_bss_004BA2E0[0] = 7;
            break;
        case 0:
            return 0;
        }
    case 7:
    case 8:
        se_bss_004BA2E0[0] = 0;
        ret = 1;
        break;
    }
    FlushCache(0);
    return ret;
}

s32 Se_AllocIopHeap(void) {
    if ((*se_bss_004BA2EC) != 0) {
        return -1;
    }
    (*se_bss_004BA2F4) = 0x80000;
loop_3:
    (*se_bss_004BA2F4) = (u32)(*se_bss_004BA2F4) >> 1;
    (*se_bss_004BA2EC) = sceSifAllocIopHeap((*se_bss_004BA2F4));
    if (((*se_bss_004BA2EC) == 0) && ((u32)(*se_bss_004BA2F4) < 0x4000U)) {
        return -1;
    }
    if ((*se_bss_004BA2EC) != 0) {
        (*se_bss_004BA2F0) = 0;
        (*se_bss_004BA2F8) = -1;
        (*se_bss_004BA2E0) = 0;
        (*se_bss_004BA2E8) = 0;
        return 0;
    }
    goto loop_3;
}

s32 Se_PollTransferB(void) {
    if (Se_DmaStep() != 0) {
        se_dma_sbss_00202330 = 0;
        return 0;
    }
    return 1;
}

/* .bss */
s32 se_bss_004BA2F0[0x4];
s32 se_bss_004BA2E0[0x4];
