#include "m2c.h"
#include "game/gfx.h"
#include "game/data.h"
#include "game/gfx_types.h"
#include "sdk/libvu0.h"
#include "game/math.h"

typedef struct {
    u16 n;
    u16 idx[64];
} G;

typedef struct {
    char pad[0x50];
    unsigned char b0 : 1;
    unsigned char b1 : 1;
    char pad2[0xF];
} BF;

extern TextColourSlot text_colour_bss_0030D9A0[];
extern s8 glow_init_bss_0030D180[];

void Glow_OffsetAll(f32 *d) {
    s32 i;
    TextColourSlot *e = text_colour_bss_0030D9A0;

    for (i = 0; i < 256; i++, e++) {
        if (e->b50_0) {
            f32 s = e->x54;

            sceVu0AddVector(e->x40, e->x40, d);
            e->x4C = -1.0 / (s * s);
        }
    }
}

void Glow_Reset(void) {
    s32 i;
    s32 j;
    G *g;
    s32 k;
    s8 *e;

    for (i = 0; i < 8; i++) {
        g = (G *)(glow_init_bss_0030D180 + i * 0x82 + 0x408);
        k = 0;
        for (j = 0; j < g->n; j++) {
            u16 v = g->idx[j];

            e = ((s8 *)text_colour_bss_0030D9A0) + v * 0x60;
            if (k != j) {
                g->idx[k] = v;
            }
            if (((u64)((s64)M2C_FIELD(e, u8 *, 0x50) << 0x3E) >> 0x3F) == 0) {
                k++;
            }
        }
        g->n = k;
    }
    for (i = 0; i < 0x100; i++) {
        e = ((s8 *)text_colour_bss_0030D9A0) + i * 0x60;
        if (M2C_FIELD(e, u8 *, 0x50) & 1) {
            sceVu0CopyVector((e + (sfx_all_sbss_00201F2C << 5)), (e + 0x40));
        }
    }
}

void Glow_GetParams(s32 arg0, s32 arg1, s32 arg2, f32 *arg3, f32 *arg4) {
    u8 *temp_16;

    temp_16 = (u8 *)((s32 *)((u8 *)text_colour_bss_0030D9A0 + (arg0 * 0x60)));
    sceVu0CopyVector((void *)arg1, (temp_16 + 0x40));
    sceVu0CopyVector((void *)arg2, (temp_16 + (sfx_all_sbss_00201F2C << 5) + 0x10));
    if (arg3 != NULL) {
        *arg3 = M2C_FIELD(temp_16, f32 *, 0x54);
    }
    if (arg4 != NULL) {
        *arg4 = M2C_FIELD(temp_16, f32 *, 0x58);
    }
}

void Glow_SetParams(s32 arg0, u8 *arg1, u8 *arg2, f32 fparg0, f32 fparg1) {
    f32 var_f21;
    s32 var_20;
    u8 *temp_16;
    u8 *var_19;

    temp_16 = (u8 *)((s32 *)((u8 *)text_colour_bss_0030D9A0 + (arg0 * 0x60)));
    var_f21 = fparg1;
    if (!(M2C_FIELD(temp_16, u8 *, 0x50) & 1)) {
        var_f21 = -1.0f;
    }
    var_20 = 0;
    var_19 = (u8 *)(temp_16);
    do {
        sceVu0CopyVector(var_19, arg1);
        sceVu0CopyVector((var_19 + 0x10), arg2);
        M2C_FIELD(var_19, f32 *, 0xC) = (f32)(-1.0f / (fparg0 * fparg0));
        var_20 += 1;
        M2C_FIELD(var_19, f32 *, 0x1C) = var_f21;
        var_19 += 0x20;
    } while (var_20 < 2);
    sceVu0CopyVector((temp_16 + 0x40), temp_16);
    M2C_FIELD(temp_16, f32 *, 0x54) = fparg0;
    M2C_FIELD(temp_16, f32 *, 0x58) = var_f21;
}

s32 Glow_DrawList(s32 n, s32 *ids) {
    s32 i;
    s32 cnt;
    u8 *base;
    s32 m;
    Qword *p;
    s32 *q;
    s32 k;
    Qword t;

    i = 0;
    cnt = 0;
    if (i < n) {
        q = ids;
        m = n;
        k = 0x3C;
        do {
            base = ((u8 *)text_colour_bss_0030D9A0) + *q * 0x60;
            p = (Qword *)GsPkt_Alloc(1);
            t.q = 0;
            t.w[0] = 0x30000002;
            t.w[1] = (u32)(base + sfx_all_sbss_00201F2C * 0x20);
            t.w[3] = k | 0x6C020000;
            p->q = t.q;
            i++;
            cnt++;
            q++;
            k += 2;
        } while (i < m);
    }
    GsPkt_Commit();
    return cnt;
}

s32 Glow_FindNear(s64 arg0, s32 arg1, s32 *arg2, f32 *arg3) {
    s32 j;
    s32 i;
    s32 n;
    s32 id;
    s8 *s1;
    u16 *cnt;
    u16 *fp;
    s8 *e;
    f32 r;

    n = 0;
    s1 = glow_init_bss_0030D180;
    for (i = 0; i < 8; i++, s1 += 0x82) {
        cnt = (u16 *)(s1 + 0x408);
        if (arg0 & (1 << i)) {
            for (j = 0, fp = cnt; j < *cnt; j++, fp++) {
                id = fp[1];
                e = ((s8 *)text_colour_bss_0030D9A0) + id * 0x60;
                r = M2C_FIELD(e, f32 *, 0x54) + arg3[3];
                if (Vec_DistSq(e + (sfx_all_sbss_00201F2C << 5), arg3) < r * r) {
                    arg2[n++] = id;
                    if (n == arg1) {
                        return n;
                    }
                }
            }
        }
    }
    return n;
}

void Glow_Enable(s32 arg0) {
    BF *t = &text_colour_bss_0030D9A0[arg0];
    s32 temp_5;

    t->b1 = 1;
    t->b0 = 0;
    temp_5 = *glow_init_bss_0030D184;
    (*glow_init_bss_0030D184) += 1;
    D_0030D188[temp_5] = arg0;
    (*((s32 *)glow_init_bss_0030D180)) -= 1;
}
