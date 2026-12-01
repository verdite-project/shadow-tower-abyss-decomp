#include "m2c.h"
#include "sdk/string.h"
#include "game/item.h"
#include "game/player.h"

typedef struct {
    u8 pad[0x20];
    u16 type;
    u8 pad22[8];
    u8 b[6];
    u16 v[6];
    f32 f[0x15];
} E_Stats_CalcAttack;

typedef struct {
    u8 pad[0x4A];
    u16 v[6];
} E2;

typedef struct {
    u16 v[6];
    f32 f;
} R;

typedef struct {
    u8 pad[0x20];
    u16 type;
    u8 pad22[8];
    u8 b[6];
    u16 v[6];
} E_Stats_CalcDefense;

typedef struct {
    u16 v[6];
} A;

typedef struct {
    u8 pad[0x26];
    u8 b[6];
    u16 h[8];
    u8 pad3C[0x54];
} E_Stats_CalcBase;

typedef struct {
    u8 v;
    u8 pad[3];
} B4;

typedef struct {
    char pad[8];
    u16 a, b, c, d;
} S_Stats_CalcMaxMp;

typedef struct {
    u16 a, b, c, d;
} S_Stats_CalcMaxHp;

typedef struct {
    u8 pad[2];
    u8 x2;
    u8 pad3;
} C;

typedef struct {
    u8 pad[0xA0];
    C c[1024];
} S_Stats_CalcWeight;

typedef union {
    u8 raw[0x90];
    E_Stats_CalcAttack atk;
    E_Stats_CalcDefense def;
    E_Stats_CalcBase base;
} U_StatBlock;

extern U_StatBlock stats_bss_004B5DD0[];

void Stats_AddWeighted(A *a, Half8 *b);
void *PlayerData_Get(void);
ItemDefinition *Item_GetTable(void);

static inline s32 isType_Stats_CalcAttack(u16 t) {
    switch (t) {
    case 2:
    case 4:
    case 6:
    case 9:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
        return 1;
    }
    return 0;
}

static inline void addv(R *a0, E_Stats_CalcAttack *e, f32 k) {
    a0->v[0] = a0->v[0] + (s32)(u32)(k * u2f(e->v[0]));
    a0->v[1] = a0->v[1] + (s32)(u32)(k * u2f(e->v[1]));
    a0->v[2] = a0->v[2] + (s32)(u32)(k * u2f(e->v[2]));
    a0->v[3] = a0->v[3] + (s32)(u32)(k * u2f(e->v[3]));
    a0->v[4] = a0->v[4] + (s32)(u32)(k * u2f(e->v[4]));
    a0->v[5] = a0->v[5] + (s32)(u32)(k * u2f(e->v[5]));
}

void Stats_CalcAttack(R *a0, s32 *a1, s32 a2, s16 *a3, u8 *t0, s32 sel, s32 k) {
    E_Stats_CalcAttack *e;
    s32 t;

    memset(a0, 0, 0x10);
    memset(a1, 0, 0x20);
    Item_GetStatBlock(&stats_bss_004B5DD0[0].atk, a3[0], t0[0]);
    Item_GetStatBlock(&stats_bss_004B5DD0[1].atk, a3[1], t0[4]);
    Item_GetStatBlock((E2 *)&stats_bss_004B5DD0[6], a3[6], t0[0x18]);
    a0->f = stats_bss_004B5DD0[sel].atk.f[k];
    addv(a0, &stats_bss_004B5DD0[sel].atk, 1.0f);
    a1[0] += stats_bss_004B5DD0[sel].atk.b[0];
    a1[1] += stats_bss_004B5DD0[sel].atk.b[1];
    a1[2] += stats_bss_004B5DD0[sel].atk.b[2];
    a1[3] += stats_bss_004B5DD0[sel].atk.b[4];
    a1[4] += stats_bss_004B5DD0[sel].atk.b[3];
    a1[5] += stats_bss_004B5DD0[sel].atk.b[5];
    if (!isType_Stats_CalcAttack(stats_bss_004B5DD0[sel].atk.type)) {
        sel = !sel;
        addv(a0, &stats_bss_004B5DD0[sel].atk, 0.1f);
    }
    if (a3[6] != -1) {
        t = ((E2 *)&stats_bss_004B5DD0[6])->v[0];
        a0->v[0] += t;
        t = ((E2 *)&stats_bss_004B5DD0[6])->v[1];
        a0->v[1] += t;
        t = ((E2 *)&stats_bss_004B5DD0[6])->v[2];
        a0->v[2] += t;
        t = ((E2 *)&stats_bss_004B5DD0[6])->v[3];
        a0->v[3] += t;
        t = ((E2 *)&stats_bss_004B5DD0[6])->v[4];
        a0->v[4] += t;
        t = ((E2 *)&stats_bss_004B5DD0[6])->v[5];
        a0->v[5] += t;
    }
    Stats_AddWeighted(a0, (void *)a2);
    if ((s16)a1[0] < 0) {
        a1[0] = 0;
    }
    if ((s16)a1[0] > 100) {
        a1[0] = 100;
    }
    if ((s16)a1[1] < 0) {
        a1[1] = 0;
    }
    if ((s16)a1[1] > 100) {
        a1[1] = 100;
    }
    if ((s16)a1[2] < 0) {
        a1[2] = 0;
    }
    if ((s16)a1[2] > 100) {
        a1[2] = 100;
    }
    if ((s16)a1[3] < 0) {
        a1[3] = 0;
    }
    if ((s16)a1[3] > 100) {
        a1[3] = 100;
    }
    if ((s16)a1[4] < 0) {
        a1[4] = 0;
    }
    if ((s16)a1[4] > 100) {
        a1[4] = 100;
    }
    if ((s16)a1[5] < 0) {
        a1[5] = 0;
    }
    if ((s16)a1[5] > 100) {
        a1[5] = 100;
    }
}

static inline s32 isType_Stats_CalcDefense(u16 t) {
    switch (t) {
    case 2:
    case 4:
    case 6:
    case 9:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
        return 1;
    }
    return 0;
}

void Stats_CalcDefense(u16 *a0, s32 *a1, void *a2, s16 *a3, u8 *t0, u32 f) {
    s32 f1;
    s32 f2;
    s32 t;

    memset(a0, 0, 0x10);
    Item_GetStatBlock(&stats_bss_004B5DD0[0].def, a3[0], t0[0]);
    Item_GetStatBlock((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1], a3[1], t0[4]);
    Item_GetStatBlock((E2 *)&stats_bss_004B5DD0[6], a3[6], t0[0x18]);
    f1 = f & 1;
    if (f1) {
        t = stats_bss_004B5DD0[0].def.v[0];
        a0[0] += t;
        t = stats_bss_004B5DD0[0].def.v[1];
        a0[1] += t;
        t = stats_bss_004B5DD0[0].def.v[2];
        a0[2] += t;
        t = stats_bss_004B5DD0[0].def.v[3];
        a0[3] += t;
        t = stats_bss_004B5DD0[0].def.v[4];
        a0[4] += t;
        t = stats_bss_004B5DD0[0].def.v[5];
        a0[5] += t;
    }
    f2 = f & 2;
    if (f2) {
        t = ((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1])->v[0];
        a0[0] += t;
        t = ((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1])->v[1];
        a0[1] += t;
        t = ((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1])->v[2];
        a0[2] += t;
        t = ((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1])->v[3];
        a0[3] += t;
        t = ((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1])->v[4];
        a0[4] += t;
        t = ((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1])->v[5];
        a0[5] += t;
    }
    if (isType_Stats_CalcDefense(stats_bss_004B5DD0[0].def.type)) {
        a0[0] = stats_bss_004B5DD0[0].def.v[0];
        a0[1] = stats_bss_004B5DD0[0].def.v[1];
        a0[2] = stats_bss_004B5DD0[0].def.v[2];
        a0[3] = stats_bss_004B5DD0[0].def.v[3];
        a0[4] = stats_bss_004B5DD0[0].def.v[4];
        a0[5] = stats_bss_004B5DD0[0].def.v[5];
    }
    if (a3[6] != -1) {
        t = ((E2 *)&stats_bss_004B5DD0[6])->v[0];
        a0[0] += t;
        t = ((E2 *)&stats_bss_004B5DD0[6])->v[1];
        a0[1] += t;
        t = ((E2 *)&stats_bss_004B5DD0[6])->v[2];
        a0[2] += t;
        t = ((E2 *)&stats_bss_004B5DD0[6])->v[3];
        a0[3] += t;
        t = ((E2 *)&stats_bss_004B5DD0[6])->v[4];
        a0[4] += t;
        t = ((E2 *)&stats_bss_004B5DD0[6])->v[5];
        a0[5] += t;
    }
    Stats_AddWeighted(a0, (void *)a2);
    if (a1 != NULL) {
        memset(a1, 0, 0x20);
        if (f1) {
            a1[0] += stats_bss_004B5DD0[0].def.b[0];
            a1[1] += stats_bss_004B5DD0[0].def.b[1];
            a1[2] += stats_bss_004B5DD0[0].def.b[2];
            a1[3] += stats_bss_004B5DD0[0].def.b[4];
            a1[4] += stats_bss_004B5DD0[0].def.b[3];
            a1[5] += stats_bss_004B5DD0[0].def.b[5];
        }
        if (f2) {
            a1[0] += ((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1])->b[0];
            a1[1] += ((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1])->b[1];
            a1[2] += ((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1])->b[2];
            a1[3] += ((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1])->b[4];
            a1[4] += ((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1])->b[3];
            a1[5] += ((E_Stats_CalcDefense *)&stats_bss_004B5DD0[1])->b[5];
        }
        if (isType_Stats_CalcDefense(stats_bss_004B5DD0[0].def.type)) {
            a1[0] = stats_bss_004B5DD0[0].def.b[0];
            a1[1] = stats_bss_004B5DD0[0].def.b[1];
            a1[2] = stats_bss_004B5DD0[0].def.b[2];
            a1[3] = stats_bss_004B5DD0[0].def.b[4];
            a1[4] = stats_bss_004B5DD0[0].def.b[3];
            a1[5] = stats_bss_004B5DD0[0].def.b[5];
        }
        if ((s16)a1[0] < 0) {
            a1[0] = 0;
        }
        if ((s16)a1[0] > 100) {
            a1[0] = 100;
        }
        if ((s16)a1[1] < 0) {
            a1[1] = 0;
        }
        if ((s16)a1[1] > 100) {
            a1[1] = 100;
        }
        if ((s16)a1[2] < 0) {
            a1[2] = 0;
        }
        if ((s16)a1[2] > 100) {
            a1[2] = 100;
        }
        if ((s16)a1[3] < 0) {
            a1[3] = 0;
        }
        if ((s16)a1[3] > 100) {
            a1[3] = 100;
        }
        if ((s16)a1[4] < 0) {
            a1[4] = 0;
        }
        if ((s16)a1[4] > 100) {
            a1[4] = 100;
        }
        if ((s16)a1[5] < 0) {
            a1[5] = 0;
        }
        if ((s16)a1[5] > 100) {
            a1[5] = 100;
        }
    }
}

void Stats_AddWeighted(A *a, Half8 *b) {
    a->v[0] += (b->v[0] + b->v[3] + ((b->v[1] + b->v[2]) >> 1)) / 15;
    a->v[1] += ((b->v[1] >> 1) + ((b->v[0] >> 1) + b->v[2] * 2)) / 15;
    a->v[2] += ((b->v[1] >> 1) + ((b->v[0] >> 1) + b->v[3] * 2)) / 15;
    a->v[3] += (b->v[4] + b->v[5] + ((b->v[6] + b->v[7]) >> 1)) / 15;
    a->v[4] += ((b->v[7] >> 1) + ((b->v[4] >> 1) + b->v[6] * 2)) / 15;
    a->v[5] += ((b->v[7] >> 1) + ((b->v[4] >> 1) + b->v[5] * 2)) / 15;
    if ((s16)a->v[0] < 0) {
        a->v[0] = 0;
    }
    if ((s16)a->v[0] > 999) {
        a->v[0] = 999;
    }
    if ((s16)a->v[1] < 0) {
        a->v[1] = 0;
    }
    if ((s16)a->v[1] > 999) {
        a->v[1] = 999;
    }
    if ((s16)a->v[2] < 0) {
        a->v[2] = 0;
    }
    if ((s16)a->v[2] > 999) {
        a->v[2] = 999;
    }
    if ((s16)a->v[3] < 0) {
        a->v[3] = 0;
    }
    if ((s16)a->v[3] > 999) {
        a->v[3] = 999;
    }
    if ((s16)a->v[4] < 0) {
        a->v[4] = 0;
    }
    if ((s16)a->v[4] > 999) {
        a->v[4] = 999;
    }
    if ((s16)a->v[5] < 0) {
        a->v[5] = 0;
    }
    if ((s16)a->v[5] > 999) {
        a->v[5] = 999;
    }
}

#define SH(i)                                                                         \
    out[i] = base[i] + (((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[0].h[i] +        \
                               ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[1].h[i] + \
                               ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[2].h[i] + \
                               ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[3].h[i] + \
                               ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[4].h[i] + \
                               ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[5].h[i] + \
                               ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[6].h[i])
#define SB(i, k)                                                   \
    st[i] = ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[0].b[k] + \
            ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[1].b[k] + \
            ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[2].b[k] + \
            ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[3].b[k] + \
            ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[4].b[k] + \
            ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[5].b[k] + \
            ((E_Stats_CalcBase *)&stats_bss_004B5DD0[2])[6].b[k]
#define CH(i)         \
    if (out[i] < 0)   \
        out[i] = 0;   \
    if (out[i] > 999) \
    out[i] = 999
#define CB(i)                 \
    if (*(s16 *)&st[i] < 0)   \
        st[i] = 0;            \
    if (*(s16 *)&st[i] > 100) \
    st[i] = 100

void Stats_CalcBase(void *out_in, void *st_in, void *a_in, void *b_in) {
    s16 *out = (s16 *)out_in;
    s32 *st = (s32 *)st_in;
    s16 *a = (s16 *)a_in;
    B4 *b = (B4 *)b_in;
    u16 *base;
    s32 i;

    base = (u16 *)((u8 *)PlayerData_Get() + 0x20);
    memset(out, 0, 0x10);
    for (i = 2; i < 9; i++) {
        Item_GetStatBlock(&stats_bss_004B5DD0[i].base, a[i], b[i].v);
    }
    SH(0);
    SH(1);
    SH(2);
    SH(3);
    SH(4);
    SH(5);
    SH(6);
    SH(7);
    CH(0);
    CH(1);
    CH(2);
    CH(3);
    CH(4);
    CH(5);
    CH(6);
    CH(7);
    if (st != 0) {
        memset(st, 0, 0x20);
        SB(0, 0);
        SB(1, 1);
        SB(2, 2);
        SB(3, 4);
        SB(4, 3);
        SB(5, 5);
        CB(0);
        CB(1);
        CB(2);
        CB(3);
        CB(4);
        CB(5);
    }
}

u16 Stats_CalcMaxMp(s32 s_in) {
    S_Stats_CalcMaxMp *s = (S_Stats_CalcMaxMp *)s_in;
    u16 v = s->a * 4 + 500 + (s->d + (s->b + s->c)) * 2;

    if ((s16)v < 0) {
        v = 0;
    }
    if ((s16)v > 9999) {
        v = 9999;
    }
    return v;
}

u16 Stats_CalcMaxHp(s32 s_in) {
    S_Stats_CalcMaxHp *s = (S_Stats_CalcMaxHp *)s_in;
    u16 v = s->a * 4 + 500 + (s->d + (s->b + s->c)) * 2;

    if ((s16)v < 0) {
        v = 0;
    }
    if ((s16)v > 9999) {
        v = 9999;
    }
    return v;
}

s32 Stats_CalcWeight(void) {
    S_Stats_CalcWeight *s;
    ItemDefinition *e;
    u32 i;
    s32 sum;

    s = (u8 *)PlayerData_Get();
    e = Item_GetTable();
    sum = 0;
    for (i = 0; i < 1024; i++) {
        sum += s->c[i].x2 * e[i].x4;
    }
    return sum;
}

/* .bss */
u8 stats_bss_004B62E0[0xa0];
U_StatBlock stats_bss_004B5DD0[9];
