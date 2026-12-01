#include "game/data.h"
#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "sdk/sifrpc.h"

typedef struct {
    u8 pad[0xC];
    u32 n;
    u8 pad1[4];
    u8 v;
    s8 pan;
    u8 pad2[0xA];
    s32 off[1];
} Tbl_Bgm_Play;

typedef struct {
    u32 n;
    u8 pad[4];
    u8 v;
    s8 pan;
    u8 pad2[6];
    s32 off[1];
} Ent_Bgm_Play;

typedef struct {
    s32 off;
    u8 v;
    s8 pan;
    u8 pad[2];
    s32 len;
} Rec_Bgm_Play;

typedef struct {
    u8 pad[0x28];
    s32 off;
} Hdr_Bgm_Play;

typedef struct {
    u8 pad[0xC];
    s16 r;
    s16 l;
} Out;

typedef struct {
    u8 pad[0xC];
    u32 n;
    s32 off[1];
} Tbl_Bgm_FindTrack;

typedef struct {
    u32 n;
    s32 off[1];
} Ent_Bgm_FindTrack;

typedef struct {
    u8 pad[5];
    u8 lo;
    u8 hi;
} Rec_Bgm_FindTrack;

typedef struct {
    u8 pad[8];
    u16 k;
    u8 pad2[0x32 - 10];
} Elm;

typedef struct {
    s32 x0;
    u16 x4;
} Snd;

typedef struct {
    u8 pad[0x20];
    s32 off2;
} Sub;

typedef struct {
    u8 pad[0x10];
    Sub h;
    s32 off1;
} Hdr_Bgm_FindTrack;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 xC;
    u8 xD;
    u8 xE;
} S_Bgm_Update;

typedef struct {
    s32 a;
    s32 b;
    s32 x8;
    s32 xC;
    s32 x10;
    u16 x14;
    u16 x16;
    u8 x18;
    u8 pad[7];
} E;

typedef struct {
    u32 data, addr, size, mode;
} Dma;

extern u8 bgm_bss_004B9FAC[];

typedef struct {
    u16 a;
    u16 b;
    char pad[12];
} View_bgm;

typedef union {
    View_bgm a;
    u8 b[1];
} U_gBgmBss_004B9FA8;

extern U_gBgmBss_004B9FA8 bgm_bss_004B9FA8;

typedef union {
    S_Bgm_Update a;
    u8 b[1];
} U_gBgmBss_004B9FA0;

extern U_gBgmBss_004B9FA0 bgm_bss_004B9FA0;
extern E bgm_bss_004B9F20[4];
extern s32 D_004B9F24[];
extern s32 D_004B9F44[];
extern s32 D_004B9F64[];
extern s32 D_004B9F84[];
extern s16 D_004B9FAA[];
extern s32 bgm_bss_004B9FA4[];
extern u8 bgm_bss_004B9FC0[0x40];
extern s32 bgm_sbss_0020231C;

s32 Bgm_FindTrack(Hdr_Bgm_FindTrack *a, s32 base, s32 end, u32 i, u32 j, u32 k, s32 *out);
void Bgm_Tick(void);
s32 *Bgm_RpcCallback(u32 cmd, s32 *p, s32 unused, s32 *size);
void SndDrv_SetCallback(s32, void (*)(void));

/* .bss */
u8 bgm_bss_004BA000[0x40];
u8 bgm_bss_004B9FC0[0x40];
s32 bgm_bss_004B9FB0[0x4];
U_gBgmBss_004B9FA0 bgm_bss_004B9FA0;
E bgm_bss_004B9F20[4];
s32 bgm_sbss_0020231C;
s32 sound_driver_flush_sbss_00202318;
s32 bgm_sbss_00202314;
s32 bgm_sbss_00202310;

s32 Bgm_DrvGetStatus(void) {
    SndDrv_Call(3, 1, 0x02070000);
}

s32 Bgm_GetState(void) {
    return (*bgm_bss_004B9FAC);
}

s32 Bgm_Play(s32 a0, s32 a1, s32 a2, s32 a3, u32 i, u32 j, Out *out) {
    s32 ch = -1;
    s32 b1 = -1;
    s32 b2 = -1;
    Tbl_Bgm_Play *t;
    Ent_Bgm_Play *e;
    Rec_Bgm_Play *r;
    u8 *p;
    s32 len;
    u8 *start;
    u8 c;
    s32 R, L, R2, L2, L3, R3;
    s32 fl, fr, lr, rr;
    s32 v;
    s8 pan;

    if (isZero(a2 & (a0 & a1))) {
        return 0;
    }
    t = (Tbl_Bgm_Play *)(a0 + ((Hdr_Bgm_Play *)a0)->off);
    if (t->n < i) {
        return 0;
    }
    e = (Ent_Bgm_Play *)((u8 *)t + t->off[i]);
    if (e->n < j) {
        return 0;
    }
    r = (Rec_Bgm_Play *)((u8 *)t + e->off[j]);
    p = (u8 *)r + r->off;
    len = r->len;
    start = p;
    if (0 < len) {
        do {
            while (*p++ & 0x80) {
            }
            c = *p;
            if (c == 0xFF) {
                break;
            }
            if ((c & 0xF0) == 0x80 || (c & 0xF0) == 0x90) {
                b1 = p[1];
                b2 = p[2];
                ch = c & 0xF;
                p += 4;
            } else {
                p += 3;
                switch (*p) {
                case 7:
                case 12:
                case 13:
                    while (*p++ & 0x80) {
                    }
                    p += 1;
                    break;
                case 14:
                case 15:
                    while (*p++ & 0x80) {
                    }
                    p += 2;
                    break;
                case 16:
                case 17:
                    p += 2;
                    break;
                case 18:
                case 34:
                    while (*p++ & 0x80) {
                    }
                    break;
                case 32:
                case 33:
                    p += 1;
                    break;
                default:
                    return 0;
                }
            }
        } while (p - start < len);
    }
    if (ch == -1) {
        return 0;
    }
    v = t->v;
    pan = t->pan;
    L = v * 0x3FFF / 127;
    R = L;
    if (pan >= 0) {
        if (pan < 0x41) {
            L = L * pan >> 6;
        } else {
            R = L * (0x7F - pan) >> 6;
        }
    } else {
        if (pan >= -0x40) {
            L = L * pan >> 6;
        } else {
            R = L * (-0x7F - pan) >> 6;
        }
    }
    L2 = e->v;
    pan = e->pan;
    R2 = L2;
    if (pan >= 0) {
        if (pan < 0x41) {
            L2 = L2 * pan >> 6;
        } else {
            R2 = L2 * (0x7F - pan) >> 6;
        }
    } else {
        if (pan >= -0x40) {
            L2 = L2 * pan >> 6;
        } else {
            R2 = L2 * (-0x7F - pan) >> 6;
        }
    }
    L3 = r->v;
    pan = r->pan;
    R3 = L3;
    if (pan >= 0) {
        if (pan < 0x41) {
            L3 = L3 * pan >> 6;
        } else {
            R3 = L3 * (0x7F - pan) >> 6;
        }
    } else {
        if (pan >= -0x40) {
            L3 = L3 * pan >> 6;
        } else {
            R3 = L3 * (-0x7F - pan) >> 6;
        }
    }
    lr = L * L2;
    rr = R * R2;
    fr = R3 * rr / 16129;
    fl = L3 * lr / 16129;
    out->r = fr < 0 ? ((-fr & 0x3FFF) | 0x4000) : (fr & 0x3FFF);
    out->l = fl < 0 ? ((-fl & 0x3FFF) | 0x4000) : (fl & 0x3FFF);
    return Bgm_FindTrack((void *)a1, a2, a3, ch, b1, b2, (void *)out);
}

s32 Bgm_FindTrack(Hdr_Bgm_FindTrack *a, s32 base, s32 end, u32 i, u32 j, u32 k, s32 *out) {
    Sub *h;
    Tbl_Bgm_FindTrack *t;
    Ent_Bgm_FindTrack *e;
    Rec_Bgm_FindTrack *r;
    u16 *kp;
    Tbl_Bgm_FindTrack *t2;
    Snd *s;

    if (isZero((s32)a & base)) {
        return 0;
    }
    t = (Tbl_Bgm_FindTrack *)((u8 *)a + a->off1);
    h = &a->h;
    if (t->n < i) {
        return 0;
    }
    e = (Ent_Bgm_FindTrack *)((u8 *)t + t->off[i]);
    if (e->n < j) {
        return 0;
    }
    r = (Rec_Bgm_FindTrack *)((u8 *)t + e->off[j]);
    if (r->lo > k || k > r->hi) {
        return 0;
    }
    kp = &((Elm *)r + (k - r->lo))->k;
    t2 = (Tbl_Bgm_FindTrack *)((u8 *)a + h->off2);
    if (t2->n < *kp) {
        return 0;
    }
    s = (Snd *)((u8 *)t2 + t2->off[*kp]);
    out[0] = base + s->x0;
    out[1] = s->x4;
    if (t2->n >= *kp + 1) {
        out[2] = *(s32 *)((u8 *)t2 + t2->off[*kp + 1]) - s->x0;
    } else {
        out[2] = end - s->x0;
    }
    return 1;
}

s32 Bgm_Poll(void) {
    u8 r;

    if (*bgm_bss_004B9FAC == 0) {
        return 0;
    }
    r = SndDrv_Call(3, 1, 0x02070000);
    switch (r) {
    case 0:
    case 8:
        return 0;
    }
    return 1;
}

void Bgm_SetVolume(u16 a, u16 b) {
    bgm_bss_004B9FA8.a.a = a;
    bgm_bss_004B9FA8.a.b = b;
    SndDrv_CallArgs(3, 0, 0x2080000, bgm_bss_004B9FA8.a.a, bgm_bss_004B9FA8.a.b);
}

s32 Bgm_Update(void) {
    S_Bgm_Update *s = &bgm_bss_004B9FA0.a;

    if (s->xC == 0) {
        return -1;
    }
    SndDrv_Call(3, 0, 0x020E0000);
    if (s->x4 != 0) {
        if (sceSifDmaStat(s->x4) >= 0) {
            return 0;
        }
        s->x4 = 0;
    }
    s->xC = 0;
    s->xE = 0;
    return 1;
}

s32 Bgm_Stop(void) {
    BgmState *s = (BgmState *)bgm_bss_004B9FA0.b;

    if (((BgmState *)bgm_bss_004B9FA0.b)->xC == 0) {
        return -1;
    }
    SndDrv_Call(3, 0, 0x02060000);
    if (s->x4 != 0) {
        if (sceSifDmaStat(s->x4) >= 0) {
            return 0;
        }
        s->x4 = 0;
    }
    s->xC = 0;
    s->xE = 0;
    return 1;
}

s32 Bgm_Resume(void) {
    BgmState *s = ((BgmState *)bgm_bss_004B9FA0.b);

    if (bgm_bss_004B9FAC[0] == 7) {
        SndDrv_Call(3, 0, 0x02010000);
        s->xE = 1;
        s->xC = 2;
    } else if (s->xC == 6) {
        s->xC = 1;
    } else {
        return 0;
    }
    return 1;
}

s32 Bgm_ApplyVolume(u16 a, u16 b) {
    BgmState *s = (BgmState *)bgm_bss_004B9FA0.b;

    if (bgm_sbss_00202310 == 0) {
        return 0;
    }
    switch (s->xC) {
    case 1:
    case 2:
    case 3:
    case 6:
        return 0;
    }
    SndDrv_CallArgs(3, 0, 0x020A0000, s->x14, s->x10, a, b);
    s->xC = 6;
    s->xE = 0;
    return 1;
}

s32 Bgm_SetTrackParam(s32 i, void *p1_in, s32 p2, s32 p3, u16 p4, u16 p5) {
    s32 p1 = (s32)p1_in;
    E *e;

    if (i < 0 || i >= 4) {
        return 0;
    }
    e = &bgm_bss_004B9F20[i];
    if (e->a == 0) {
        return 0;
    }
    e->x8 = p1;
    e->x10 = p2;
    e->xC = p3;
    e->x14 = p4;
    e->x16 = p5;
    SndDrv_CallArgs(3, 0, 0x20B0000, i, e->a, p2, p3, e->b, (u16)p4, (u16)p5);
    e->x18 = 1;
    return 1;
}

void Bgm_UpdateWrap(void) {
    Bgm_Tick();
}

s32 Bgm_Init(void) {
    SndDrv_SetCallback(3, (void *)Bgm_RpcCallback);
    if (SndDrv_Call(3, 1, 0x10000) == 0) {
        return 0;
    }
    SndDrv_StartThread();
    memset((s32 *)bgm_bss_004B9FA0.b, 0, 0x20);
    memset(bgm_bss_004B9F20, 0, 0x20);
    ((s32 *)bgm_bss_004B9FA0.b)[0] = 0x40000;
    bgm_bss_004B9FB0[0] = 0x8000;
    D_004B9FB4[0] = 0x2000;
    sound_driver_flush_sbss_00202318 = 0;
    ((s16 *)bgm_bss_004B9FA8.b)[0] = 0x3FFF;
    bgm_sbss_00202310 = 0;
    D_004B9FAA[0] = 0x3FFF;
    bgm_sbss_00202314 = 0;
    D_004B9F84[0] = 0x40000;
    D_004B9F64[0] = 0x40000;
    D_004B9F44[0] = 0x40000;
    D_004B9F24[0] = 0x40000;
    return 1;
}

static inline s32 stop_9710(void) {
    BgmState *s = (BgmState *)bgm_bss_004B9FA0.b;

    if (((BgmState *)bgm_bss_004B9FA0.b)->xC == 0) {
        return -1;
    }
    SndDrv_Call(3, 0, 0x02060000);
    if (s->x4 != 0) {
        if (sceSifDmaStat(s->x4) >= 0) {
            return 0;
        }
        s->x4 = 0;
    }
    s->xC = 0;
    s->xE = 0;
    return 1;
}

void Bgm_Tick(void) {
    BgmState *s = (BgmState *)bgm_bss_004B9FA0.b;
    s32 r = SndDrv_Call(3, 1, 0x02070000);

    switch (((BgmState *)bgm_bss_004B9FA0.b)->xC) {
    case 1:
        if (r == 3) {
            SndDrv_Call(3, 0, 0x02010000);
            s->xE = 1;
            s->xC = 2;
        }
        break;
    case 2:
        if (r == 8) {
            stop_9710();
        }
        break;
    case 6:
        if (r == 3) {
            s->xC = 7;
        }
        break;
    }
    if (s->x4 != 0 && sceSifDmaStat(s->x4) < 0) {
        if (s->xC != 0) {
            SndDrv_Call(3, 0, 0x02050000);
        }
        s->x4 = 0;
    }
}

s32 Bgm_DmaChunk(s32 src, s32 n, s32 dst, s32 idx) {
    Dma *d = (Dma *)bgm_bss_004B9FC0;
    BgmState *s = (BgmState *)bgm_bss_004B9FA0.b;
    u32 i;
    u32 id;

    if (bgm_bss_004B9FA4[0] != 0) {
        return 0;
    }
    if ((u32)n > bgm_sbss_00202314) {
        return 0;
    }
    for (i = 0; i < (u32)n; i++) {
        (*(u8 **)&bgm_sbss_00202310)[i] = ((u8 *)src + bgm_bss_004B9F20[idx].x8)[i];
    }
    d->data = (u32)((u8 *)bgm_sbss_00202310);
    d->addr = dst;
    d->size = n;
    d->mode = 0;
    FlushCache(0);
    id = sceSifSetDma(d, 1);
    s->x4 = id;
    return id != 0;
}

s32 *Bgm_RpcCallback(u32 cmd, s32 *p, s32 unused, s32 *size) {
    switch (cmd & 0xFFF0000) {
    case 0x2040000:
        bgm_sbss_0020231C = Bgm_DmaChunk(p[0], p[1], p[2], p[3]);
        break;
    }
    *size = 4;
    return &bgm_sbss_0020231C;
}
