#include "m2c.h"
#include "game/effect.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/math.h"

typedef struct {
    u8 pad[6];
    u16 m6;
    u8 pad8[0x38];
    u8 m40[1];
} Mdl;

typedef struct {
    u8 pad[0xA];
    u16 xA;
    u8 xC;
    u8 padD;
    u16 xE;
} S;

typedef struct {
    Rec14 *m;
} O;

typedef struct {
    O *o;
    u8 pad4[2];
    u16 x6;
    u8 pad8[0x38];
    s8 x40[1];
} A0;

typedef struct {
    u8 pad[0xA];
    u16 xA;
    u8 xC;
    u8 pad2;
    u16 xE;
} E;

typedef union {
    u16 h;
    Rec1e f;
} FU;

typedef struct {
    f32 m[8];
} V8;

typedef struct {
    u8 pad[4];
    u32 x4;
    f32 x8;
    f32 xC;
    Float4 v;
    V8 m;
} Src;

typedef struct {
    u8 a;
    u8 b0 : 1;
    u8 b1 : 1;
} W;

typedef union {
    u32 w;
    W f;
} WU;

typedef struct {
    Float4 v;
    V8 m;
    WU w;
    u8 pad[0xC];
} Dst;

void Snd_PlaySeAt(s32 a, s32 b, Vec *v);
s8 *Sfx_SpawnFromStam(s32, s32, void *, s32, s32, s32);
Src *EnemyType_Get(u16);
s32 Sfx_GetState(void *, void *);

void Attack_PlaySe(Mdl *m, u8 id, S *s, f32 *tbl, s32 unused) {
    Vec v;
    f32 *p;
    s8 *base;

    p = tbl + s->xE + s->xC;
    base = (s8 *)(sfx_all_sbss_00201F2C * (m->m6 * 0x140 + 0x200) + (s32)m->m40);
    sceVu0CopyVector(&v, base + (id + 1) * 0x140 + 0xF0);
    Snd_PlaySeAt(s->xA, (s32)*p, &v);
}

s8 *Attack_SpawnSfx(A0 *a0, void *a1, s32 a2, u8 a3, E *e, s32 *tbl, s32 unused) {
    FU fl;
    f32 mat[4][4];
    Dst d;
    f32 pos[4];
    f32 rot[4];
    f32 scl[4];
    s32 *base;
    f32 *s5;
    s8 *s4;
    s32 id;
    s8 *obj;
    Src *src;
    s32 k;

    s4 = (s8 *)((s32)a0 + 0x40) + sfx_all_sbss_00201F2C * (a0->x6 * 0x140 + 0x200);
    base = &tbl[e->xE];
    s5 = (f32 *)&base[e->xC];
    id = base[0];
    fl.h = base[1];
    if (id == 0) {
        return 0;
    }
    if (Sfx_IsLoaded(id)) {
        obj = (s8 *)Sfx_Spawn(id, fl.f.b0, fl.f.b1, fl.f.b2);
    } else {
        obj = Sfx_SpawnFromStam(id, a0->o->m->x10, a1, fl.f.b0, fl.f.b1, fl.f.b2);
    }
    if (obj != 0) {
        pos[0] = s5[0];
        pos[1] = s5[1];
        pos[2] = s5[2];
        rot[0] = PI * s5[3] / 180.0f;
        rot[1] = PI * s5[4] / 180.0f;
        rot[2] = PI * s5[5] / 180.0f;
        scl[0] = s5[6];
        scl[1] = s5[7];
        scl[2] = s5[8];
        Mtx_Compose(mat, pos, rot, scl);
        sceVu0MulMatrix(mat, s4 + (a3 + 1) * 0x140 + 0xC0, mat);
        Sfx_SetTransform(obj, mat);
        if ((k = e->xA) != 0) {
            src = EnemyType_Get(k);
            if (src != 0) {
                memset(&d, 0, 0x40);
                d.v = src->v;
                d.m = src->m;
                d.w.w = src->x4;
                d.w.f.b1 = 1;
                Sfx_GetState((void *)(obj), (void *)(&d));
                Sfx_AimMatrix(obj, src->x8, src->xC);
            }
        }
    }
    return obj;
}
