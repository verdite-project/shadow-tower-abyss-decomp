#include "m2c.h"
#include "game/effect.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "actor.h"
#include "game/math.h"
/* FxParticle, its vectors indexed as arrays */
typedef struct {
    u8 p : 5;
    u8 v : 1;
} BF_FxProc_FollowEnemy;

typedef struct {
    u8 a : 2;
    u8 f : 1;
    u8 r : 5;
} BF_FxProc_SpawnRandomChild;

typedef struct {
    u8 pad0[0x60];
    f32 f60, f64, f68;
    u8 pad6c[0x8C - 0x6C];
    f32 f8c;
    s8 *volatile p90;
    u16 i94;
    u8 pad96[0xB0 - 0x96];
    f32 fb0, fb4;
} Obj;

extern Mtx matrix_from_data_001F2170;
extern Vec matrix_from_data_001F2140;
extern f32 matrix_from_data_001F2160[0x4];

u16 Rand_Next(void);
Actor *ActorList_Next(s32 *);
u16 Enemy_GetCurrentParamIdx(s8 *);
void Fx_GetWorldMatrix(FxParticle *, Mtx *);

Vec D_001F2000 = { 0.0f, 980.0f };

void FxProc_OrientToVelocity(FxParticle *o, f32 dt) {
    Vec A;
    Vec D;
    Vec C;
    Vec B;
    Vec E;
    Mtx M;
    f32 spd;
    f32 rx;
    f32 d;
    f32 l;
    f32 s;
    f32 ry;
    f32 kB0;
    f32 rz;
    f32 a;
    f32 t;
    f32 y;
    f32 kE;
    f32 kD;

    spd = sqrtf(sceVu0InnerProduct(&o->vel, &o->vel));
    kE = 0.0125663718f * *(volatile f32 *)&o->xB8;
    kD = 18.849556f * *(volatile f32 *)&o->xB4;
    kB0 = o->xB0;
    sceVu0Normalize(&A, &o->vel);
    B = D_001F2000;
    sceVu0ScaleVector(&C, &B, dt);
    l = spd + sqrtf(sceVu0InnerProduct(&C, &C));
    d = sceVu0InnerProduct(&A, &o->m.m[1]);
    s = (0.0f < d) ? 1.0f : -1.0f;
    sceVu0ScaleVector(&D, &o->m.m[1], -1.0f * s * (kB0 * (l * fabsf(d))));
    l = spd + sqrtf(sceVu0InnerProduct(&C, &C));
    d = sceVu0InnerProduct(&A, &o->m.m[2]);
    s = (0.0f < d) ? 1.0f : -1.0f;
    ry = s * (l * kE);
    d = sceVu0InnerProduct(&matrix_from_data_001F2140, &o->m.m[1]);
    s = (0.0f < d) ? -1.0f : 1.0f;
    rz = s * (kD * fabsf(d));
    sceVu0AddVector(&o->vel, &o->vel, &C);
    sceVu0AddVector(&o->vel, &o->vel, &D);
    sceVu0ScaleVector(&E, &o->vel, dt);
    sceVu0AddVector(&o->pos, &E, &o->pos);
    rx = 0.0f;
    a = rx * dt;
    sceVu0RotMatrixY(&M, &matrix_from_data_001F2170, WRAP(a));
    sceVu0MulMatrix(&o->m, &o->m, &M);
    y = ry + rz;
    sceVu0RotMatrixX(&M, &matrix_from_data_001F2170, WRAP(y * dt));
    sceVu0MulMatrix(&o->m, &o->m, &M);
    sceVu0RotMatrixZ(&M, &matrix_from_data_001F2170, WRAP(a));
    sceVu0MulMatrix(&o->m, &o->m, &M);
}

#define RND() (0.000015259022f * (f32)(u32)(Rand_Next)())

void FxProc_RandomSpin(O_FxProc_RandomSpin *o) {
    f32 a;
    f32 b;

    a = o->x50[0];
    b = o->x60[0];
    o->xB0[0] = b + b * (-a + (a + a) * RND());
    a = o->x50[1];
    b = o->x60[1];
    o->xB0[1] = b + b * (-a + (a + a) * RND());
    a = o->x50[2];
    b = o->x60[2];
    o->xB0[2] = b + b * (-a + (a + a) * RND());
    if (o->x6C == 1.0f) {
        sceVu0RotMatrixX(o->xC0, &matrix_from_data_001F2170, WRAP(TWO_PI * RND()));
        sceVu0RotMatrixY(o->xC0, o->xC0, WRAP(TWO_PI * RND()));
        sceVu0ScaleVector(&o->v, &o->xE0, sqrtf(sceVu0InnerProduct(&o->v, &o->v)));
    }
}

void FxProc_FollowEnemy(s8 *a0) {
    f32 c[4];
    f32 b[4];
    f32 a[4];
    f32 m[16];
    s32 it;
    u16 id;
    s8 *p;

    it = 0;
    id = (u32) * (f32 *)(a0 + 0x60);
    do {
        p = ActorList_Next(&it);
    } while (p != NULL && *(u16 *)p != id);
    if (p != NULL) {
        *(f32 *)(a0 + 0xB8) = Enemy_GetCurrentParamIdx(p);
    } else {
        *(f32 *)(a0 + 0xB8) = 0.0f;
    }
    sceVu0AddVector(a, p != NULL ? (f32 *)(*(s32 *)(p + 0x518) + 0x90) : matrix_from_data_001F2160,
            (f32 *)(a0 + 0x50));
    if (((BF_FxProc_FollowEnemy *)(a0 + 0x114))->v) {
        Fx_GetWorldMatrix(a0, m);
        sceVu0CopyVector(b, m + 12);
    } else {
        sceVu0CopyVector(b, (f32 *)a0);
    }
    sceVu0SubVector(c, a, b);
    Mtx_LookDir(a0 + 0xC0, c[0], c[1], c[2]);
}

void FxProc_SpawnRandomChild(Obj *arg0) {
    u8 sp40[0x40];
    s32 var_s0;
    u16 *temp_s2;
    s32 id;
    s8 *p;

    var_s0 = 0;
    if (0.0f != arg0->f60 && ((BF_FxProc_SpawnRandomChild *)(arg0->p90 + 0x188))->f) {
        if (0.0f == arg0->f8c) {
            if (arg0->f64) {
                temp_s2 = ((u16 **)(arg0->p90 + 0x210))[arg0->i94];
                {
                    f32 a = arg0->f64 * (0.000015259022f * (f32)(u32)Rand_Next());

                    arg0->fb0 = 0.033333335f * (a * (f32)(u32)*temp_s2);
                }
                arg0->fb4 = 0.0f;
            } else {
                var_s0 = 1;
            }
        }
        if (arg0->f64 && !arg0->fb4 && arg0->fb0 < arg0->f8c) {
            var_s0 = 1;
            arg0->fb4 = 1.0f;
        }
        if (var_s0 != 0) {
            id = arg0->f68;
            if (Sfx_IsLoaded(id) != 0) {
                p = (s8 *)Sfx_Spawn(id, 0, 0, 0);
                Fx_GetWorldMatrix(arg0, sp40);
                Sfx_SetMatrixOrAim(p, sp40);
            }
        }
    }
}
