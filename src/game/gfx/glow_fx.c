#include "game/gfx.h"
#include "game/data.h"
#include "game/gfx_types.h"
#include "sdk/libvu0.h"

typedef struct {
    s32 h;
    f32 x4;
    f32 x8;
    char p[0x34];
} E_GlowFx_Stop;

typedef struct {
    s32 h;
    s32 pad[3];
    f32 a[4];
    f32 b[4];
    f32 x;
    f32 y;
    s32 pad2[2];
} E_GlowFx_SetParams;

/* a view of GlowFxSlot, not merged */
typedef struct {
    s32 h;
    s32 x4, x8, xC;
    char p[0x20];
    f32 x30, x34;
    char q[8];
} E_GlowFx_Start;

typedef union {
    E_GlowFx_Stop a;
    E_GlowFx_Start b;
} U_gGlowFxSlots_004BAC50;

extern U_gGlowFxSlots_004BAC50 glow_fx_slots_004BAC50[16];
extern Vec matrix_from_data_001F2160;

void Glow_SetParams(s32, u8 *, u8 *, f32, f32);

void GlowFx_Update(f32 dt) {
    s32 i;
    GlowFxSlot *e = ((GlowFxSlot *)glow_fx_slots_004BAC50);

    for (i = 0; i < 16; i++, e++) {
        if (e->x0 != -1 && e->x8f != 0.0f) {
            f32 t = e->x4f - dt;

            e->x4f = t;
            if (t < 0.0f) {
                s32 ok;

                if (i < 0 || i >= 16) {
                    ok = 0;
                } else if (e->x0 == -1) {
                    ok = 0;
                } else {
                    ok = 1;
                }
                if (ok) {
                    Glow_Enable(e->x0);
                    e->x0 = -1;
                    glow_fx_sbss_002023AC--;
                }
            } else {
                f32 r = t / e->x8f;

                Glow_SetParams(e->x0, (u8 *)(e->x10b), (u8 *)(e->x20), r * e->x30, r * e->x34);
            }
        }
    }
}

static inline s32 valid_GlowFx_Stop(s32 i) {
    s32 ok;

    if (i < 0 || i >= 16) {
        ok = 0;
    } else if (glow_fx_slots_004BAC50[i].a.h == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    return ok;
}

static inline s32 release(s32 i) {
    s32 ok;

    if (i < 0 || i >= 16) {
        ok = 0;
    } else if (glow_fx_slots_004BAC50[i].a.h == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (!ok) {
        return 0;
    }
    Glow_Enable(glow_fx_slots_004BAC50[i].a.h);
    glow_fx_slots_004BAC50[i].a.h = -1;
    glow_fx_sbss_002023AC--;
    return 1;
}

s32 GlowFx_Stop(s32 i, s32 unused, f32 t) {
    if (!valid_GlowFx_Stop(i)) {
        return 0;
    }
    if (t == 0.0f) {
        return release(i);
    }
    glow_fx_slots_004BAC50[i].a.x4 = t;
    glow_fx_slots_004BAC50[i].a.x8 = t;
    return 1;
}

s32 GlowFx_StopAll(void) {
    s32 i;
    GlowFxSlot *e = ((GlowFxSlot *)glow_fx_slots_004BAC50);

    for (i = 0; i < 16; i++, e++) {
        s32 ok;

        if (i < 0 || i >= 16) {
            ok = 0;
        } else if (e->x0 == -1) {
            ok = 0;
        } else {
            ok = 1;
        }
        if (ok) {
            Glow_Enable(e->x0);
            e->x0 = -1;
            glow_fx_sbss_002023AC--;
        }
    }
    return 1;
}

s32 GlowFx_SetParams(s32 i, s32 p, s32 q, f32 x, f32 y) {
    s32 ok;
    s32 off;
    E_GlowFx_SetParams *e;

    if (i < 0 || i >= 16) {
        ok = 0;
    } else if (((GlowFxSlot *)glow_fx_slots_004BAC50)[i].x0 == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (!ok) {
        return 0;
    }
    off = i << 6;
    e = (E_GlowFx_SetParams *)((u8 *)((GlowFxSlot *)glow_fx_slots_004BAC50) + off);
    sceVu0CopyVector(e->a, (void *)p);
    sceVu0CopyVector(e->b, (void *)q);
    *(f32 *)((u8 *)&((GlowFxSlot *)glow_fx_slots_004BAC50)[0].x30 + off) = x;
    *(f32 *)((u8 *)&((GlowFxSlot *)glow_fx_slots_004BAC50)[0].x34 + off) = y;
    Glow_SetParams(e->h, (u8 *)((void *)p), (u8 *)((void *)q), x, y);
    return 1;
}

static inline s32 find(void) {
    s32 i;
    GlowFxSlot *e;

    if (glow_fx_sbss_002023AC == 16) {
        return -1;
    }
    for (i = 0, e = (GlowFxSlot *)glow_fx_slots_004BAC50; i < 16; i++, e++) {
        if (e->x0 == -1) {
            return i;
        }
    }
    return -1;
}

static inline s32 valid_GlowFx_Start(s32 i) {
    s32 ok;

    if (i < 0 || i >= 16) {
        ok = 0;
    } else if (glow_fx_slots_004BAC50[i].b.h == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    return ok;
}

static inline void setup(s32 i) {
    s32 ok;
    E_GlowFx_Start *f;

    if (i < 0 || i >= 16) {
        ok = 0;
    } else if (glow_fx_slots_004BAC50[i].b.h == -1) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok) {
        f = (E_GlowFx_Start *)((s32)(E_GlowFx_Start *)glow_fx_slots_004BAC50 + (i << 6));
        sceVu0CopyVector(f->p, (void *)((s32)&matrix_from_data_001F2160));
        sceVu0CopyVector(f->p + 0x10, (void *)((s32)&zero_vec_003139A0));
        glow_fx_slots_004BAC50[i].b.x30 = 0.0f;
        glow_fx_slots_004BAC50[i].b.x34 = 0.0f;
        Glow_SetParams(f->h, (u8 *)(&matrix_from_data_001F2160), (u8 *)(&zero_vec_003139A0),
                (f32)(0.0f), (f32)(0.0f));
    }
}

s32 GlowFx_Start(void) {
    s32 i = find();

    if (i != -1) {
        s32 h = Glow_Add((s32)(0), (f32 *)(&matrix_from_data_001F2160), (f32 *)(&zero_vec_003139A0),
                (f32)(0.0f), (f32)(0.0f));
        E_GlowFx_Start *e = &glow_fx_slots_004BAC50[i].b;

        e->h = h;
        glow_fx_slots_004BAC50[i].b.x4 = 0;
        glow_fx_slots_004BAC50[i].b.x8 = 0;
        setup(i);
        glow_fx_sbss_002023AC++;
    }
    return i;
}

void GlowFx_Init(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        ((GlowFxSlot *)glow_fx_slots_004BAC50)[i].x0 = -1;
    }
}

u8 glow_fx_sbss_002023AC;
