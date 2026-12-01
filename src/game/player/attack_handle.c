#include "m2c.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/map_object.h"

typedef Bits8 B8;

typedef struct {
    u16 x0;
    u16 x2;
    u16 x4;
    u16 x6;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    u16 x18;
    u16 x1A;
} E;

typedef struct {
    Float4 a;
    Float8a b;
    union {
        u32 w;
        u8 c[4];
        struct {
            u8 x;
            Rec1b f;
            u8 y, z;
        } s;
    } u;
    u8 pad[0xC];
} Buf;

typedef struct {
    u8 pad[4];
    u32 w;
    u8 pad2[8];
    Float4 a;
    Float8a b;
} Src;

void Attack_ApplyHit(s8 *a0, s8 *a1, s32 a2, s32 a3, s32 t0, u8 t1);
void Fx_GetWorldMatrix(FxParticle *, Mtx *);
s32 Snd_PlaySeAttached(s32, s32, s8 *);
s32 Sfx_GetState(void *, void *);
void *EnemyType_Get(s32);
void Combat_ProcessHitWrap(s32, void *, s32, s32);

void Attack_HandleSfxEvent(s8 *a0, s32 id, E *e, s8 *a3, s32 t0, s32 t1, s32 t2) {
    Vec V;
    Vec M2[4];
    s8 str[0x100];
    Vec M1[4];
    s32 i;
    E *p;
    s32 name;
    s32 mode;
    s8 *h;

    if (e->x0 == id) {
        for (i = 0, p = e; i < 4; i++, p = (E *)((s8 *)p + 4)) {
            if (p->x18 != 0) {
                if (((B8 *)(a0 + 0x114))->b5) {
                    Fx_GetWorldMatrix(a0, M1);
                    sceVu0CopyVector(&V, &M1[3]);
                } else {
                    sceVu0CopyVector(&V, a0);
                }
                *(s32 *)(a0 + 0x110) = Snd_PlaySeAttached(p->x18, p->x1A, a0 + 0x100);
            }
        }
        switch (e->x4) {
        case 0:
            break;
        case 1:
            name = e->x8;
            mode = e->xC;
            if (name != 0) {
                h = (s8 *)Sfx_Spawn(name, 0, 0, 0);
                if (h != 0) {
                    switch (mode) {
                    case 0:
                        Sfx_SetMatrixOrAim(h, a3);
                        break;
                    case 1:
                        Mtx_RotateToward(M2, *(f32 *)(a3 + 0x20), *(f32 *)(a3 + 0x28));
                        sceVu0CopyVector(&M2[3], a3 + 0x30);
                        Sfx_SetMatrixOrAim(h, M2);
                        break;
                    default:
                        sprintf(str, "abnormal sfxevent-parameter. in SFX(%d)\n", name);
                        break;
                    }
                    if (((B8 *)(*(s8 **)(a0 + 0x90) + 0x18A))->b1) {
                        Sfx_GetState((void *)(h), (void *)(Sfx_GetDataPtr(*(s8 **)(a0 + 0x90))));
                    }
                    Sfx_SetOwner((void *)(h), (void *)(Sfx_GetOwner(*(s8 **)(a0 + 0x90))));
                }
            }
            break;
        case 2:
            Attack_ApplyHit(a0, e, t0, t1, t2, 0);
            break;
        }
        if (e->x4 != 2 && 0 < e->x14) {
            Attack_ApplyHit(a0, e, t0, t1, t2, 3);
        }
    }
}

void Attack_ApplyHit(s8 *a0, s8 *a1, s32 a2, s32 a3, s32 t0, u8 t1) {
    Src *s;
    void *p;
    s8 *o;
    Buf buf;

    o = *(s8 **)(a0 + 0x90);
    if (((Rec1b *)(o + 0x18A))->b1) {
        p = o + 0xE80;
    } else {
        s = EnemyType_Get(((s32 *)(a1 + 8))[t1]);
        memset(&buf, 0, 0x40);
        p = &buf;
        buf.a = s->a;
        buf.b = s->b;
        buf.u.w = s->w;
        buf.u.s.f.b1 = 1;
    }
    if (a2 != 0) {
        Combat_ProcessHitWrap(Sfx_GetOwner(o), p, a2, t0);
    } else if (a3 != 0) {
        MapObj_Hit((void *)(p), (void *)(a3));
    }
}

/* .rodata */
