#include "game/math.h"
#include "m2c.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/enemy.h"
#include "game/player.h"

extern Mtx matrix_from_data_001F2170;

s32 MapColl_CapsuleCast(void *, void *, void *, u16, u8, u8);

s32 MapObj_CheckFacing(MapObjArea *a, s32 idx) {
    f32 v140[4];
    f32 v130[4];
    f32 v120[4];
    MtxF m;
    Word16 res;
    Float8 ray;
    MapObjState *s5;
    MapObjNode *s4;
    u8 *s2;
    ActorCtl *p;
    f32 d;

    s5 = &a->states[idx];
    s4 = &a->nodes[*(u16 *)((u8 *)a->entries + idx * 0x30 + 0x18)];
    s2 = (u8 *)Mdl_GetFrameData((void *)(s5->model));
    p = (ActorCtl *)Player_GetBodyState();
    if (p == 0) {
        return 0;
    }
    if (!s5->b19) {
        return 0;
    }
    if (s5->status) {
        return 0;
    }
    Player_GetPos(v140);
    sceVu0SubVector(v120, v140, s2 + 0x230);
    if (!s4->unk_13.f.b3) {
        v120[1] = 0.0f;
    }
    d = sqrtf(sceVu0InnerProduct(v120, v120));
    if (!(d <= u2f(s4->unk_0E))) {
        return 0;
    }
    sceVu0CopyMatrix(&m, s2 + 0x200);
    sceVu0CopyVector(m.m[3], &zero_vec_003139A0);
    m.m[3][3] = 1.0f;
    sceVu0InversMatrix(&m, &m);
    sceVu0ApplyMatrix(v130, &m, v120);
    d = fabsf(atan2f(-v130[0], -v130[2]));
    if (!(d <= PI * u2f(s4->unk_0C) / 180.0f)) {
        return 0;
    }
    if (!s4->flags.f.b6) {
        sceVu0ScaleVector(v120, v120, -1.0f);
        d = atan2f(-v120[0], -v120[2]) - WRAP(p->body->rot.y);
        if (fabsf(WRAP(d)) <= 0.5235988f) {
            return 1;
        }
    } else {
        sceVu0RotMatrixX(&m, &matrix_from_data_001F2170, WRAP(WRAP(p->body->rot.x)));
        sceVu0RotMatrixZ(&m, &m, WRAP(WRAP(p->body->rot.z)));
        sceVu0RotMatrixY(&m, &m, WRAP(WRAP(PI + p->body->rot.y)));
        v130[0] = 0.0f;
        v130[1] = 0.0f;
        v130[2] = u2f(s4->unk_0E);
        v130[3] = 1.0f;
        sceVu0ApplyMatrix(v130, &m, v130);
        sceVu0CopyVector(ray.a, p->body);
        sceVu0AddVector(ray.b, p->body, v130);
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
