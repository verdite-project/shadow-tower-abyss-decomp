#include "game/map.h"

extern s32 map_sbss_00201E80;

s32 Map_RaycastNearest(Rec20E *ray, u8 a1, s32 a2, Rec40c *out) {
    s32 found[2];
    Rec40c best[2];
    Rec40c cur;
    s32 i;
    s32 j;
    s32 n;
    u8 ***pp;
    s32 *pf;
    Rec40c *pb;
    f32 min;
    Rec40c *p;

    for (i = 0, pp = (u8 ***)(&map_sbss_00201E80 + 2), pf = found, pb = best; i < 2;
            i++, pp++, pf++, pb++) {
        if (*pp == 0 || ((**pp)[0x1D8] & 1) == 0) {
            *pf = 0;
            continue;
        }
        min = 100000.0f;
        n = 0;
        for (j = 0; j < *(u16 *)(**pp + 0x6E); j++) {
            if (MapColl_RayCast(**pp, &cur, ray, j, a1, a2) != 0 && cur.f[3] < min) {
                n++;
                min = cur.f[3];
                *pb = cur;
            }
        }
        *pf = n > 0;
    }
    if (found[0] != 0 && found[1] != 0) {
        p = &best[0];
        if (best[1].f[3] < best[0].f[3]) {
            p = &best[1];
        }
        *out = *p;
    } else if (found[0] != 0) {
        *out = best[0];
    } else if (found[1] != 0) {
        *out = best[1];
    }
    return found[0] != 0 || found[1] != 0;
}
