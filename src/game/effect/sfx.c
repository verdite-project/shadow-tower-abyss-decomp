#include "m2c.h"
#include "actor.h"
#include "game/data.h"
#include "game/effect.h"
#include "sdk/math.h"
/* FxInstance, xE80 copied as one struct */
typedef struct {
    char pad[0x18A];
    unsigned char : 1;
    unsigned char f : 1;
    char p[0xCF5];
    Q_Sfx_GetState q;
} Obj_Sfx_GetState;

/* FxInstance, x150 copied as one struct */
typedef struct {
    char pad[0x150];
    Rec20B q;
    char p170[0x19];
    unsigned char : 7;
    unsigned char f : 1;
} Obj_Sfx_SetColor;

typedef struct {
    char p[0x20];
    f32 x20;
    f32 x24;
    f32 x28;
    char p2[4];
    Vec t;
} M;

typedef struct {
    f32 pad[8];
    f32 x;
    f32 p1;
    f32 z;
    f32 p2;
    f32 v[4];
} S;

typedef struct {
    f32 x, y, z;
    u8 pad[0x30 - 12];
} C;

typedef struct {
    C c[2];
} CC;

extern FxInstance sfx_system_bss_003407E0[];
extern s8 matrix_from_data_001F2160[];
extern f32 matrix_from_data_001F2170[0x10];
extern FxParticle *sfx_system_sbss_00201FC0;
extern CC *sfx_all_sbss_00201FD0;
extern u8 sfx_bss_003406D0[0x10];

s16 Tex_Release(void *);
void Vec_GetYawPitchBetween(Vec *, Vec *, Vec *, f32 *, f32 *);
void sceVu0RotMatrixX(f32 (*)[4], f32 *, f32);
void sceVu0RotMatrixY(f32 (*)[4], f32 (*)[4], f32);
void sceVu0CopyMatrix(f32 (*)[4], f32 *);
void sceVu0CopyVector(f32 *, f32 *);
void sceVu0MulMatrix(f32 (*)[4], f32 (*)[4], f32 (*)[4]);
s32 ActorList_FromHandle(u16 *p);
void Mtx_RotateToward(void *, f32, f32);
void Mtx_FromTransform(void *);
void sceVu0AddVector(void *, void *, f32 *);

/* .bss, from the top down (CodeWarrior writes it in reverse) */
char D_0042C910[0xed0];

s32 Sfx_Release(s32 p_in) {
    char *p = (char *)p_in;
    FxInstance *o = (FxInstance *)p;

    if (p < sfx_system_bss_003407E0 || p > D_0042C910) {
        return 0;
    }
    Sfx_Free(o);
    o->active = 1;
    o->b4 = 1;
    o->stop = 1;
    return 1;
}

void Sfx_Free(FxInstance *o) {
    u32 n;
    u32 i;
    FxNode *s;

    if (o->active) {
        if (!o->b4) {
            n = o->nodeCount;
            for (i = 1; i < n; i++) {
                s = &o->nodes[i];
                switch (o->emitters[i]->type) {
                case 1:
                    if (s->x10) {
                        Tex_Release((void *)(s->x10));
                        s->x10 = 0;
                    }
                    break;
                case 2:
                    break;
                }
            }
        }
        o->active = 0;
        o->visible = 0;
        o->stop = 0;
        o->b4 = 0;
        o->b16 = 0;
    }
}

/* Bitfield setter on an object's flag byte at 0x188. */

void Sfx_RequestStop(s32 o_in) {
    FxInstance *o = (FxInstance *)o_in;

    o->stop = 1;
}

f32 Sfx_GetParam180(s32 arg0) {
    return M2C_FIELD(arg0, f32 *, 0x180);
}

void Sfx_SetParam180(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0x180) = fparg0;
}

f32 Sfx_GetParam17C(s32 arg0) {
    return M2C_FIELD(arg0, f32 *, 0x17C);
}

void Sfx_SetParam17C(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0x17C) = fparg0;
}

s32 Sfx_GetDataPtr(s8 *arg0_in) {
    s32 arg0 = (s32)arg0_in;

    return arg0 + 0xE80;
}

s32 Sfx_GetState(Obj_Sfx_GetState *o, Q_Sfx_GetState *q) {
    if (!o) {
        return 0;
    }
    o->q = *q;
    o->f = 1;
    return 1;
}

inline s32 has(void) {
    s32 r = 0;

    if (player_sbss_002022E4 != NULL && player_sbss_002022E4->unk518 != NULL) {
        r = 1;
    }
    return r;
}

inline s32 sgn(f32 v) {
    s32 s = 1;

    if (v < 0.0f) {
        s = -1;
    }
    return s;
}

void Sfx_AimMatrix(s8 *m0, f32 mx, f32 my) {
    f32 *m;
    f32 a;
    f32 b;
    f32 t[4][4];
    f32 r[4][4];
    f32 x;
    f32 y;
    s32 s;

    if (m0 != NULL) {
        m = m0;
        Vec_GetYawPitchBetween(m + 12, m + 8,
                has() ? &player_sbss_002022E4->body->ctl.pos : matrix_from_data_001F2160, &a, &b);
        x = a;
        x = fabsf(x) < mx ? x : mx * (f32)(x < 0.0f ? -1 : 1);
        y = b;
        y = fabsf(y) < my ? y : my * (f32)(y < 0.0f ? -1 : 1);
        sceVu0RotMatrixX(r, matrix_from_data_001F2170, WRAP(y));
        sceVu0RotMatrixY(r, r, WRAP(x));
        sceVu0CopyMatrix(t, m);
        sceVu0CopyVector(t[3], (f32 *)matrix_from_data_001F2160);
        sceVu0MulMatrix(t, t, r);
        sceVu0CopyVector(m, t[0]);
        sceVu0CopyVector(m + 4, t[1]);
        sceVu0CopyVector(m + 8, t[2]);
    }
}

void Sfx_ReleaseOwned(Actor *p) {
    s32 id = ActorList_FromHandle(p);
    s32 i = 0;
    FxInstance *e = sfx_system_bss_003407E0;

    do {
        if ((s32)e->owner == (s32)id) {
            e->owner = 0;
        }
        i++;
        e++;
    } while (i < 0x100);
}

s32 Sfx_GetOwner(void *arg0) {
    s32 *temp_2;

    if (arg0 == NULL) {
        return 0;
    }
    temp_2 = M2C_FIELD(arg0, s32 **, 0x170);
    if (temp_2 != NULL) {
        return *temp_2;
    }
    return 0;
}

void Sfx_SetOwner(void *a, void *p) {
    FxInstance *o = a;

    if (a && p) {
        o->owner = (s32 *)ActorList_FromHandle(p);
    }
}

void Sfx_SetFlag(FxInstance *o, int v) {
    if (o) {
        o->b2 = v;
    }
}

void Sfx_SetColor(s32 o_in, Rec20C *q_in) {
    Obj_Sfx_SetColor *o = (Obj_Sfx_SetColor *)o_in;
    Rec20B *q = (Rec20B *)q_in;

    if (o) {
        if (q) {
            o->q = *q;
            o->f = 1;
            return;
        }
        {
            int v = 0;

            o->f = v;
        }
    }
}

void Sfx_GetMatrix(void *src, f32 (*dst)[4]) {
    f32(*m)[4] = src;

    if (src) {
        sceVu0CopyMatrix(dst, m);
    }
}

void Sfx_SetPosition(s8 *arg0, void *arg1) {
    if (arg0 != 0) {
        sceVu0CopyVector((f32 *)(arg0 + 0x30), arg1);
    }
}

void Sfx_SetMatrixOrAim(s8 *a, void *b) {
    M *arg1 = b;
    FxInstance *arg0 = a;

    if (a != NULL) {
        if (arg0->header->aim) {
            Mtx_RotateToward(arg0, arg1->x20, arg1->x28);
            sceVu0CopyVector(&arg0->m.m[3], &arg1->t);
            return;
        }
        sceVu0CopyMatrix(arg0, arg1);
    }
}

void Sfx_SetTransform(s8 *arg0, s8 *unused) {
    S s;

    if (arg0 != NULL) {
        Mtx_FromTransform(&s);
        if (arg0 != NULL) {
            if (((Rec1a *)(*(s8 **)(arg0 + 0x210) + 0x94))->v) {
                Mtx_RotateToward(arg0, s.x, s.z);
                sceVu0CopyVector(arg0 + 0x30, s.v);
                return;
            }
            sceVu0CopyMatrix(arg0, &s);
        }
    }
}

void Sfx_OffsetAll(f32 *arg0) {
    s32 i;
    FxInstance *a;

    a = sfx_system_bss_003407E0;
    for (i = 0; i < 0x100; i++, a++) {
        if (a->x188 & 1) {
            sceVu0AddVector(&a->m.m[3], &a->m.m[3], arg0);
            a->m.m[3].w = 1.0f;
        }
    }
    sceVu0CopyVector(sfx_bss_003406D0, arg0);
    for (i = 0; i < sfx_system_sbss_00201FAC; i++) {
        if (sfx_system_sbss_00201FC0[i].active && !sfx_system_sbss_00201FC0[i].local) {
            sceVu0AddVector(&sfx_system_sbss_00201FC0[i], &sfx_system_sbss_00201FC0[i], arg0);
            sceVu0AddVector(
                    &sfx_system_sbss_00201FC0[i].x100, &sfx_system_sbss_00201FC0[i].x100, arg0);
            sfx_all_sbss_00201FD0[i].c[sfx_all_sbss_00201F2C].x += arg0[0];
            sfx_all_sbss_00201FD0[i].c[sfx_all_sbss_00201F2C].y += arg0[1];
            sfx_all_sbss_00201FD0[i].c[sfx_all_sbss_00201F2C].z += arg0[2];
        }
    }
}
