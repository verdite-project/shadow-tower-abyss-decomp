#include "game/data.h"
#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "sdk/sifdev.h"
#include "sdk/sifrpc.h"

typedef struct {
    s32 data;
    s32 addr;
    u32 size;
    s32 mode;
} Dma;

extern s32 D_004BA4F8[];
extern s32 se_bss_004BAA28[];
extern Dma se_dma_bss_004BAA60;
extern s32 se_bss_004BA2F8[];
extern u32 se_bss_004BA2E4[];
extern u32 se_bss_004BA2E8[];
extern s32 se_bss_004BA2EC[];
extern u32 se_bss_004BA2F4[];
extern s32 se_bss_004BA2F0[0x4];

void Se_CalcVoiceParam(s32 *x, s32 *y, s32 k, s32 a, s32 lim);

/* .bss from 0x004BA300, defined from the top down (CodeWarrior writes
   uninitialised objects in reverse order) */
/* .bss */
SeState se_state_004BA500;
s16 D_004BA300[0x100];
/* .bss */
s32 se_bss_004BA2F0[0x4];
s32 se_bss_004BA2E0[0x4];
s32 se_sbss_00202324;
s32 se_sbss_00202320;

/* .bss, from the top down (CodeWarrior writes it in reverse) */

void Se_SendVoiceParams(s32 n0, SeVoiceParam *r0) {
    SeVoiceParam *r;
    s32 n;
    s32 cnt;
    SeVoice *c;
    SeVoice *cb;
    s16 *p;

    r = r0;
    n = n0;
    if (n0 > 0) {
        cb = se_state_004BA500.voices - 0xA0;
        do {
            cnt = 0;
            memset(D_004BA300, 0, 0x1FC);
            p = D_004BA300;
            while (cnt < 63 && n > 0) {
                c = cb + 0xA0;
                if (c->state == 1) {
                    Se_CalcVoiceParam(
                            &se_sbss_00202320, &se_sbss_00202324, r->volume, -r->pan, 0x7FF);
                    cnt++;
                    p[0] = se_sbss_00202320;
                    p[63] = se_sbss_00202324;
                    p[126] = ((u16)c->bit << 8) | (u16)se_state_004BA500.ports[c->port].channel;
                    p[189] = r->pitch;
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
        return ~se_state_004BA500.voices[arg0].state != 0;
    }
    return -1;
}

s32 Se_StopVoice(s32 i) {
    SeVoice *c;

    if (D_004BAA36[0] == 0) {
        return -1;
    }
    if (i < 0 || i >= 64) {
        return -1;
    }
    c = &se_state_004BA500.voices[i];
    if (c->state != -1 && !(0 > c->port) && c->port < 8 && c->bit >= 0) {
        Se_QueueCommand(2, 2, c->bit, se_state_004BA500.ports[c->port].channel);
        c->state = -1;
        se_state_004BA500.voice_map[c->port][c->bit] = -1;
    }
    return 0;
}

s32 Se_SetVoiceParams(s32 i, s32 j, u8 x, u8 y, u8 z) {
    SeVoice *c;
    SePort *b;

    if (D_004BAA36[0] == 0) {
        return -1;
    }
    if (!(0 > i) && i < 0x40 && !(0 > j) && j < 8) {
        c = &se_state_004BA500.voices[i];
        b = &se_state_004BA500.ports[j];
        if (b->iop_addr == 0) {
            return -1;
        }
        Se_QueueCommand(1, 5, i, j, x, y, (z << 4) | ((u8)b->channel & 0xF));
        c->bit = -1;
        c->port = j;
        c->state = 0;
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
    se_state_004BA500.sfx[4] = se_state_004BA500.sfx[i];
    return SndDrv_CallWithData(4, 1, 0x20, 4, 0x400800, &se_state_004BA500.sfx[4]);
}

s32 Se_RegisterBank(s32 i) {
    SeSfx *e;

    if (i < 0 || i > 4) {
        return -1;
    }
    e = &se_state_004BA500.sfx[i];
    if (e->id == -1) {
        return -1;
    }
    e->id = -1;
    FlushCache(0);
    return 0;
}

s32 Se_RegisterSfx(s32 a0, s16 a1, s16 a2, s16 a3, s16 t0, s32 t1) {
    SeSfx *m = se_state_004BA500.sfx;
    s32 i;
    s32 r;

    for (i = 0; i < 4; i++, m++) {
        if (m->id == -1) {
            r = i;
            break;
        }
    }
    if (i >= 4) {
        return -2;
    }
    m->id = t1;
    m->unk_04 = a0 | 0x100;
    m->unk_08 = a1;
    m->unk_0A = a2;
    m->unk_0C = a3;
    m->unk_10 = t0;
    m->unk_14 = a1;
    m->unk_16 = a2;
    FlushCache(0);
    return r;
}

void Se_SetPortParam(s32 i, s16 b) {
    SndDrv_CallArgs(4, 0, 0x20A00, se_state_004BA500.ports[i].channel, b);
}

s32 Se_FreeBank(s32 i) {
    SePort *e = &se_state_004BA500.ports[i];

    if (e->iop_addr != 0) {
        if (sceSifFreeSysMemory(e->iop_addr) != 0) {
            return -1;
        }
        e->iop_addr = 0;
        e->size = 0;
    } else {
        return -1;
    }
    FlushCache(0);
    return 0;
}

s32 Se_BindBank(s32 j, s32 i) {
    SeBank *a;
    SePort *b;

    if (i < 0 || i >= 16) {
        return -1;
    }
    if (j < 0 || j >= 8) {
        return -1;
    }
    a = &se_state_004BA500.banks[i];
    if (a->unk_14 < 0 || a->unk_14 >= 8) {
        return -1;
    }
    b = &se_state_004BA500.ports[j];
    b->bank = i;
    b->channel = a->unk_14;
    return -(SndDrv_CallArgs(4, 1, 0x20000, b->channel, b->iop_addr) != 0);
}

s32 Se_PollTransfer(void) {
    if (Se_DmaStep() != 0) {
        se_sbss_0020232C = 0;
        return 0;
    }
    return 1;
}

s32 Se_UploadBank(s32 i, s32 b, u32 sz) {
    SePort *e;
    s32 r;

    r = -1;
    if (i < 0 || i >= 8) {
        return -1;
    }
    e = &se_state_004BA500.ports[i];
    switch (se_sbss_0020232C) {
    case 0:
        sz = (sz + 15) & ~15;
        if (e->iop_addr == 0) {
            e->iop_addr = sceSifAllocIopHeap(sz);
            if (e->iop_addr == 0) {
                break;
            }
            if (e->iop_addr + sz > 0x1FFFFF) {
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
        if (Se_DmaBegin(e->iop_addr, b, e->size) < 0) {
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
    SePort *p = se_state_004BA500.ports;
    s32 r = -1;
    s32 i;

    for (i = 0; i < 8; i++, p++) {
        if (p->iop_addr == 0) {
            r = i;
            break;
        }
    }
    return r;
}

s32 Se_SetBankSlot(s32 i, s32 v) {
    SeBank *e;

    if (i < 0 || i >= 16) {
        return -1;
    }
    e = &se_state_004BA500.banks[i];
    e->spu_addr = v;
    return 0;
}

s32 Se_UnloadBank(s32 arg0) {
    u32 t;
    s8 k;
    s32 n;
    SeVoice *g;
    SeBank *e;
    s32 i;

    if (arg0 < 0 || arg0 >= 16) {
        return -1;
    }
    g = se_state_004BA500.voices;
    n = 0x40;
    while (n--) {
        if (g->state != -1) {
            k = g->port;
            if (0 > k) {
            } else if (k < 8 && se_state_004BA500.ports[k].bank == arg0) {
                se_state_004BA500.voice_map[k][g->bit] = -1;
                g->state = -1;
                g->port = -1;
                g->bit = -1;
            }
        }
        g++;
    }
    n = 8;
    while (n--) {
        if (se_state_004BA500.ports[n].bank == arg0) {
            se_state_004BA500.ports[n].bank = -1;
        }
    }
    e = &se_state_004BA500.banks[arg0];
    SndDrv_Call1(4, 1, 0x10300, e->unk_14);
    SndDrv_CallArgs(4, 0, 0x10A00, e->unk_14, 0);
    if (*se_bss_004BAA28 == e->spu_addr + e->spu_size) {
        *se_bss_004BAA28 = e->spu_addr;
    }
    e->spu_addr = 0;
    e->spu_size = 0;
    if (e->unk_04 != 0) {
        if (sceSifFreeSysMemory(e->unk_04) != 0) {
            return -1;
        }
        e->unk_04 = 0;
    }
    if (e->iop_addr != 0) {
        if (sceSifFreeSysMemory(e->iop_addr) != 0) {
            return -1;
        }
        e->iop_addr = 0;
    }
    *se_bss_004BAA28 = 0x5010;
    e = se_state_004BA500.banks;
    i = 0;
    do {
        t = e->spu_addr;
        if (*se_bss_004BAA28 <= t) {
            *se_bss_004BAA28 = t + e->spu_size;
        }
        i++;
        e++;
    } while (i < 16);
    FlushCache(0);
    return 0;
}

s32 Se_SetChannel(s32 v, s32 i, s32 c) {
    SeBank *e;

    if (v < 0 || v >= 16) {
        return -1;
    }
    if (i < 0 || i >= 16) {
        return -1;
    }
    e = &se_state_004BA500.banks[i];
    e->unk_14 = v;
    return -(SndDrv_CallArgs(4, 1, 0x10100, e->unk_14, e->spu_addr, e->iop_addr, c) != 0);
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
    SeBank *p;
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
    p = &se_state_004BA500.banks[arg0];
    switch (se_bss_004BA2E0[0]) {
    case 0:
        arg2 = (arg2 + 0xF) & ~0xF;
        se_bss_004BA2E4[0] = arg2;
        p->spu_size += arg2;
        if (p->spu_addr == 0) {
            p->spu_addr = ((s32 *)se_bss_004BAA28)[0];
        }
        x = p->spu_addr;
        y = *((s32 *)se_bss_004BAA28);
        if ((u32)y <= x) {
            *((s32 *)se_bss_004BAA28) = x;
            *((s32 *)se_bss_004BAA28) += arg2;
        } else if (y < x + arg2) {
            *((s32 *)se_bss_004BAA28) = x + arg2;
        }
        se_bss_004BA2E8[0] = p->spu_addr;
        if (0x1F8800 - p->spu_addr >= (u32)arg2) {
            se_dma_bss_004BAA60.data = arg1;
            se_dma_bss_004BAA60.mode = 0;
            se_bss_004BA2E0[0] = 1;
            ret = 0;
        }
        break;
    case 1:
        se_dma_bss_004BAA60.size =
                (se_bss_004BA2E4[0] > se_bss_004BA2F4[0]) ? se_bss_004BA2F4[0] : se_bss_004BA2E4[0];
        se_dma_bss_004BAA60.addr = se_bss_004BA2EC[p->unk_16];
        se_bss_004BA2E0[0] = 2;
    case 2:
        switch (SndDrv_CallArgs(4, 1, 0x800, p->unk_16, 0)) {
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
        r = SndDrv_CallArgs(
                4, 1, 0x900, p->unk_16, 0, se_bss_004BA2EC[p->unk_16], se_bss_004BA2E8[0], n);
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
        switch (SndDrv_CallArgs(4, 1, 0x800, p->unk_16, 0)) {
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
