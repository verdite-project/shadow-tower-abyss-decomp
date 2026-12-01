#include "sdk/libvu0.h"
#include "game/map.h"

extern s32 map_sbss_00201E80;

s32 MapColl_CapsuleCastAll(MapObjArea *, Rec40c *, Vec *, s32, u8);

s32 Map_RaycastCapsule(Vec *a0, Vec *a1, s32 a2, s32 a3, Rec40c *out) {
    s32 res[2];
    Rec40c m[2];
    Vec seg[2];
    s32 i;
    Rec40c *p;

    if ((u8)a2 == 0) {
        return 0;
    }
    sceVu0CopyVector(&seg[0], a0);
    sceVu0CopyVector(&seg[1], a1);
    for (i = 0; i < 2; i++) {
        MapObjArea **q = ((MapObjArea ***)((s8 *)&map_sbss_00201E80 + 8))[i];

        if (q == 0 || !(((*q)->flags.b) & 1)) {
            res[i] = 0;
        } else {
            res[i] = MapColl_CapsuleCastAll(*q, &m[i], seg, a2, a3);
        }
    }
    if (res[0] && res[1]) {
        p = &m[0];
        if (m[1].f[3] < m[0].f[3]) {
            p = &m[1];
        }
        *out = *p;
    } else if (res[0]) {
        *out = m[0];
    } else if (res[1]) {
        *out = m[1];
    }
    return res[0] || res[1];
}
