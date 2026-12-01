#include "game/math.h"
#include "m2c.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/enemy.h"
#include "game/player.h"

typedef struct {
    u8 pad[0xC];
    u16 xC;
    u16 xE;
    u8 pad10[2];
    Flags8 f12;
    Flags8 f13;
    u8 pad14[0x2C];
} E40;

typedef struct {
    u8 pad[0x40];
    s32 x40;
    u8 pad44[0xC];
    u8 x50;
    u8 pad51;
    Flags8 f52;
    u8 pad53[0x2D];
} E80;

typedef struct {
    u8 pad[0x138];
    Rec30b *x138;
    u8 pad13C[0x34];
    E40 *x170;
    u8 pad174[0xC];
    E80 *x180;
} S;

typedef struct {
    u8 pad[0x18];
    Vec *o;
} P;

extern Mtx matrix_from_data_001F2170;

void *Mdl_GetFrameData(void *);
s32 MapColl_CapsuleCast(void *, void *, void *, u16, u8, u8);

s32 MapObj_CheckFacing(S *a, s32 idx) {
    f32 v140[4];
    f32 v130[4];
    f32 v120[4];
    MtxF m;
    Word16 res;
    Float8 ray;
    E80 *s5;
    E40 *s4;
    u8 *s2;
    P *p;
    f32 d;

    s5 = &a->x180[idx];
    s4 = &a->x170[*(u16 *)((u8 *)a->x138 + idx * 0x30 + 0x18)];
    s2 = (u8 *)Mdl_GetFrameData((void *)(s5->x40));
    p = (P *)Player_GetBodyState();
    if (p == 0) {
        return 0;
    }
    if (!s5->f52.f.b3) {
        return 0;
    }
    if (s5->x50 & 3) {
        return 0;
    }
    Player_GetPos(v140);
    sceVu0SubVector(v120, v140, s2 + 0x230);
    if (!s4->f13.f.b3) {
        v120[1] = 0.0f;
    }
    d = sqrtf(sceVu0InnerProduct(v120, v120));
    if (!(d <= u2f(s4->xE))) {
        return 0;
    }
    sceVu0CopyMatrix(&m, s2 + 0x200);
    sceVu0CopyVector(m.m[3], &zero_vec_003139A0);
    m.m[3][3] = 1.0f;
    sceVu0InversMatrix(&m, &m);
    sceVu0ApplyMatrix(v130, &m, v120);
    d = fabsf(atan2f(-v130[0], -v130[2]));
    if (!(d <= PI * u2f(s4->xC) / 180.0f)) {
        return 0;
    }
    if (!s4->f12.f.b6) {
        sceVu0ScaleVector(v120, v120, -1.0f);
        d = atan2f(-v120[0], -v120[2]) - WRAP(p->o[2].y);
        if (fabsf(WRAP(d)) <= 0.5235988f) {
            return 1;
        }
    } else {
        sceVu0RotMatrixX(&m, &matrix_from_data_001F2170, WRAP(WRAP(p->o[2].x)));
        sceVu0RotMatrixZ(&m, &m, WRAP(WRAP(p->o[2].z)));
        sceVu0RotMatrixY(&m, &m, WRAP(WRAP(PI + p->o[2].y)));
        v130[0] = 0.0f;
        v130[1] = 0.0f;
        v130[2] = u2f(s4->xE);
        v130[3] = 1.0f;
        sceVu0ApplyMatrix(v130, &m, v130);
        sceVu0CopyVector(ray.a, p->o);
        sceVu0AddVector(ray.b, p->o, v130);
        memset(&res, 0, 0x40);
        if (MapColl_CapsuleCast((void *)(a), (void *)(&res), (void *)(&ray), idx, 6, 1)) {
            return 1;
        }
    }
    return 0;
}

s32 MapObj_IsActorNear(s32 arg0, s32 arg1, f32 r) {
    f32 sp40[4];
    u16 *p;

    r = r * r;
    Player_GetPos(sp40);
    if (arg1 != 0) {
        if (Vec_DistSq((Vec *)(sp40), (Vec *)(arg0)) <= r) {
            return 1;
        }
    } else {
        if (Vec_DistSqXZ((Vec *)(sp40), (Vec *)(arg0)) <= r) {
            return 1;
        }
    }
    p = ActorList_NextB();
    if (p != NULL) {
        do {
            if (*p != 0) {
                Enemy_CopyPosition(p, sp40);
                if (arg1 != 0) {
                    if (Vec_DistSq((Vec *)(sp40), (Vec *)(arg0)) <= r) {
                        return 1;
                    }
                } else {
                    if (Vec_DistSqXZ((Vec *)(sp40), (Vec *)(arg0)) <= r) {
                        return 1;
                    }
                }
            }
            p = ActorList_NextTargetable();
        } while (p != NULL);
    }
    return 0;
}
