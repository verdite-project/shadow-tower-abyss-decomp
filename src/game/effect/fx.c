#include "game/texture.h"
#include "common.h"
#include "m2c.h"
#include "game/effect.h"
#include "game/fx.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "game/gfx.h"

typedef struct {
    s32 x0;
    s32 id;
    f32 c[4];
    u8 pad18[0x50 - 0x18];
    u64 d50;
    u8 pad58[0x4C0 - 0x58];
    u64 d4C0;
    u8 pad4C8[0x4E0 - 0x4C8];
} Entry;

typedef struct {
    u8 pad[0x10];
    u8 s[0x4D0];
} Raw;

typedef union {
    struct {
        u32 n[4];
        Entry e[2][64];
    } a;
    Raw r[2][64];
} Tbl;

extern s32 sfx_system_sbss_00201FC0;
extern Tbl vibration_bss_003174F0;
extern Entry *fx_sbss_00201F94;

void Fx_GetWorldPos(FxParticle *o, Vec *out);
void Mtx_AxisAngle(f32, Mtx *, Vec *);
void Lightning_BuildStrip(void *, void *, void *, void *, void *);

Tbl vibration_bss_003174F0;
void *fx_sbss_00201FA0;
s32 fx_sbss_00201F9C;
s32 fx_sbss_00201F98;
Entry *fx_sbss_00201F94;

s32 Fx_GetParentIdx(void *arg0) {
    u16 temp_4;

    temp_4 = ((FxParticle *)arg0)->parent;
    if (temp_4 == 0xFFFF) {
        return 0;
    }
    return sfx_system_sbss_00201FC0 + temp_4 * (s32)sizeof(FxParticle);
}

static inline FxParticle *get(u16 id) {
    if (id == 0xFFFF) {
        return 0;
    }
    return &((FxParticle *)sfx_system_sbss_00201FC0)[id];
}

void Fx_GetWorldMatrix(FxParticle *o, Mtx *out) {
    Vec v;
    Mtx r;
    Mtx p;
    FxParticle *q;

    sceVu0CopyMatrix(out, &o->m);
    sceVu0CopyVector(&out->m[3], &o->pos);
    out->m[3].w = 1.0f;
    if (o->angle != 0.0f) {
        sceVu0CopyVector(&v, &o->v30);
        v.w = 0.0f;
        Mtx_AxisAngle(o->angle, &r, &v);
        sceVu0MulMatrix(out, out, &r);
    }
    if (o->local) {
        q = get(o->parent);
        if (q != 0) {
            Fx_GetWorldMatrix(q, &p);
        } else {
            sceVu0CopyMatrix(&p, &o->inst->m);
        }
        sceVu0MulMatrix(out, &p, out);
    }
}

static inline FxParticle *parent(FxParticle *o) {
    u16 i = o->parent;

    if (i == 0xFFFF) {
        return 0;
    }
    return &((FxParticle *)sfx_system_sbss_00201FC0)[i];
}

static inline void G(FxParticle *o, Vec *out) {
    FxParticle *p;
    Vec v;
    Mtx m4;

    p = (FxParticle *)Fx_GetParentIdx(o);
    if (o->local && p) {
        Fx_GetWorldMatrix(p, &m4);
        Fx_GetWorldPos(p, &v);
        sceVu0ApplyMatrix(out, &m4, &o->vel);
        sceVu0AddVector(out, out, &v);
    } else {
        sceVu0CopyVector(out, &o->vel);
    }
}

void Fx_GetWorldPos(FxParticle *o, Vec *out) {
    FxParticle *p3;
    FxParticle *p1;
    FxParticle *p2;
    Vec w;
    Mtx m1;
    Vec u;
    Mtx m2;
    Vec t;
    Mtx m3;

    p1 = parent(o);
    if (o->local && p1) {
        Fx_GetWorldMatrix(p1, &m1);
        p2 = parent(p1);
        if (p1->local && p2) {
            Fx_GetWorldMatrix(p2, &m2);
            p3 = parent(p2);
            if (p2->local && p3) {
                Fx_GetWorldMatrix(p3, &m3);
                G(p3, &t);
                sceVu0ApplyMatrix(&u, &m3, &p2->vel);
                sceVu0AddVector(&u, &u, &t);
            } else {
                sceVu0CopyVector(&u, &p2->vel);
            }
            sceVu0ApplyMatrix(&w, &m2, &p1->vel);
            sceVu0AddVector(&w, &w, &u);
        } else {
            sceVu0CopyVector(&w, &p1->vel);
        }
        sceVu0ApplyMatrix(out, &m1, &o->vel);
        sceVu0AddVector(out, out, &w);
    } else {
        sceVu0CopyVector(out, &o->vel);
    }
}

static inline Entry *find(s32 id) {
    u32 i;

    for (i = 0; i < vibration_bss_003174F0.a.n[sfx_all_sbss_00201F2C]; i++) {
        if (vibration_bss_003174F0.a.e[sfx_all_sbss_00201F2C][i].id == id) {
            return &vibration_bss_003174F0.a.e[sfx_all_sbss_00201F2C][i];
        }
    }
    return 0;
}

s32 Fx_DrawSprites(u32 a0, s32 a1_in, Vec *a2_in) {
    u8 *a1 = (u8 *)a1_in;
    s32 a2 = (s32)a2_in;
    s32 id;
    Entry *e;
    Qword *p;

    id = (s32)Fx_HashKey(a0, a1, a2);
    e = find(id);
    if (e) {
        if (fx_sbss_00201F94 != e) {
            Qword q;

            p = (Qword *)GsPkt_Alloc(1);
            q.q = 0;
            q.w[0] = 0x50000000;
            q.w[1] = (u32)((u8 *)e + 0x20);
            *p = q;
            fx_sbss_00201F9C++;
        }
    } else {
        Qword q;
        union {
            u32 w;
            u8 b[4];
        } col;
        Raw *r;

        col.w = a0;
        r = &vibration_bss_003174F0
                     .r[sfx_all_sbss_00201F2C][vibration_bss_003174F0.a.n[sfx_all_sbss_00201F2C]];
        e = (Entry *)r->s;
        ((Entry *)r->s)->d50 = ((u64)fx_sbss_00201F98 << 32) | ((u64)1 << 48);
        ((Entry *)r->s)->d4C0 = (s64)fx_sbss_00201F98 | (0x10004000 | ((u64)5 << 32));
        e->c[0] = col.b[0] / 9.0f;
        e->c[1] = col.b[1] / 9.0f;
        e->c[2] = col.b[2] / 9.0f;
        e->c[3] = col.b[3] / 9.0f;
        Lightning_BuildStrip((void *)(e), (void *)((u8 *)e + 0xA0), (void *)(a1 + 0x10),
                (void *)(a1 + 0x50), (void *)(a2));
        vibration_bss_003174F0.a.n[sfx_all_sbss_00201F2C]++;
        e->id = id;
        p = (Qword *)GsPkt_Alloc(1);
        q.q = 0;
        q.w[0] = 0x50000000;
        q.w[1] = (u32)((u8 *)e + 0x20);
        *p = q;
        fx_sbss_00201F9C++;
    }
    fx_sbss_00201F94 = e;
    return 1;
}

void Fx_ResetSpriteCount(void) {
    fx_sbss_00201F94 = 0;
}

void Fx_FreeSpriteBuffer(s32 arg0, s32 arg1) {
    Tex_Release(fx_sbss_00201FA0, (s16 *)arg1);
    fx_sbss_00201FA0 = NULL;
}

void Fx_BeginFrame(void) {
    ((s32 *)&vibration_bss_003174F0)[sfx_all_sbss_00201F2C] = 0;
    fx_sbss_00201F94 = 0;
    fx_sbss_00201F9C = 0;
    ((ResidentTexture *)fx_sbss_00201FA0) = Tex_Resident(4, 0, 0);
    fx_sbss_00201F98 = ((ResidentTexture *)fx_sbss_00201FA0)->vramBase;
}
