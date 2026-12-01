#include "m2c.h"
#include "game/effect.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "actor.h"
#include "game/enemy.h"
#include "game/math.h"

extern Mtx matrix_from_data_001F2170;
extern Vec matrix_from_data_001F2140;
extern f32 matrix_from_data_001F2160[0x4];

u16 Rand_Next(void);
u16 Enemy_GetCurrentParamIdx(Actor *);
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
    kE = 0.0125663718f * *(volatile f32 *)&o->unk_B0.z;
    kD = 18.849556f * *(volatile f32 *)&o->unk_B0.y;
    kB0 = o->unk_B0.x;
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

void FxProc_RandomSpin(FxParticle *o) {
    f32 a;
    f32 b;

    a = o->unk_50.x;
    b = o->unk_60[0];
    o->unk_B0.x = b + b * (-a + (a + a) * RND());
    a = o->unk_50.y;
    b = o->unk_60[1];
    o->unk_B0.y = b + b * (-a + (a + a) * RND());
    a = o->unk_50.z;
    b = o->unk_60[2];
    o->unk_B0.z = b + b * (-a + (a + a) * RND());
    if (o->unk_60[3] == 1.0f) {
        sceVu0RotMatrixX(&o->m, &matrix_from_data_001F2170, WRAP(TWO_PI * RND()));
        sceVu0RotMatrixY(&o->m, &o->m, WRAP(TWO_PI * RND()));
        sceVu0ScaleVector(&o->vel, &o->m.m[2], sqrtf(sceVu0InnerProduct(&o->vel, &o->vel)));
    }
}

void FxProc_FollowEnemy(FxParticle *o) {
    Vec c;
    Vec b;
    Vec a;
    Mtx m;
    s32 it;
    u16 id;
    Actor *p;

    it = 0;
    id = (u32)o->unk_60[0];
    do {
        p = ActorList_Next(&it);
    } while (p != NULL && p->id != id);
    if (p != NULL) {
        o->unk_B0.z = Enemy_GetCurrentParamIdx(p);
    } else {
        o->unk_B0.z = 0.0f;
    }
    sceVu0AddVector(&a, p != NULL ? &p->body->m.m[3] : matrix_from_data_001F2160, &o->unk_50);
    if (o->local) {
        Fx_GetWorldMatrix(o, &m);
        sceVu0CopyVector(&b, &m.m[3]);
    } else {
        sceVu0CopyVector(&b, &o->pos);
    }
    sceVu0SubVector(&c, &a, &b);
    Mtx_LookDir(&o->m, c.x, c.y, c.z);
}

void FxProc_SpawnRandomChild(FxParticle *o, f32 dt) {
    Mtx m;
    s32 spawn;
    FxEmitter *e;
    s32 id;
    s8 *p;

    spawn = 0;
    if (0.0f != o->unk_60[0] && (*(FxInstance *volatile *)&o->inst)->b2) {
        if (0.0f == o->time) {
            if (o->unk_60[1]) {
                e = o->inst->emitters[o->node];
                {
                    f32 a = o->unk_60[1] * (0.000015259022f * (f32)(u32)Rand_Next());

                    o->unk_B0.x = 0.033333335f * (a * (f32)(u32)e->period);
                }
                o->unk_B0.y = 0.0f;
            } else {
                spawn = 1;
            }
        }
        if (o->unk_60[1] && !o->unk_B0.y && o->unk_B0.x < o->time) {
            spawn = 1;
            o->unk_B0.y = 1.0f;
        }
        if (spawn != 0) {
            id = o->unk_60[2];
            if (Sfx_IsLoaded(id) != 0) {
                p = (s8 *)Sfx_Spawn(id, 0, 0, 0);
                Fx_GetWorldMatrix(o, &m);
                Sfx_SetMatrixOrAim(p, &m);
            }
        }
    }
}
