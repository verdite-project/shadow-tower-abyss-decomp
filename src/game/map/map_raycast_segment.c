#include "game/vu0.h"
#include "sdk/libvu0.h"

typedef struct {
    Vec a;
    Vec b;
} Ray;

typedef struct {
    u8 pad[0x6E];
    u16 n;
    u8 pad70[0x168];
    u8 f1D8;
} Obj;

s32 MapColl_CapsuleCast(void *, void *, void *, u16, u8, u8);

extern s32 map_sbss_00201E80;

static inline void vdist(Vec *out, Vec *a, Vec *b) {
    VU0_DIST(out, a, b);
}

s32 Map_RaycastSegment(Vec *a_, Vec *b, u8 m, s32 n, Quad4 *out_) {
    f32 best[2];
    s32 ok[2];
    Quad4 hit[2];
    Ray ray;
    Quad4 res;
    Vec dv;
    Quad4 *out;
    s32 i;
    Vec *a;
    s32 j;
    s32 cnt;
    Obj ***q;
    s32 *okp;
    Quad4 *hp;
    f32 *bp;
    f32 min;
    Quad4 *p;
    Obj *o;
    s32 o0;
    s32 r;

    out = out_;
    a = a_;
    sceVu0CopyVector(&ray.a, a);
    sceVu0CopyVector(&ray.b, b);
    i = 0;
    q = (Obj ***)(&map_sbss_00201E80 + 2);
    okp = ok;
    hp = hit;
    bp = best;
    do {
        if (*q == 0 || !((o = **q)->f1D8 & 1)) {
            *okp = 0;
        } else {
            min = 100000.0f;
            cnt = 0;
            j = 0;
            if (0 < o->n) {
                do {
                    if (MapColl_CapsuleCast((void *)(o), (void *)(&res), (void *)(&ray), j, m, n)) {
                        vdist(&dv, a, (Vec *)&res);
                        if (dv.x < min) {
                            min = dv.x;
                            cnt++;
                            *hp = res;
                        }
                    }
                    j++;
                } while (j < (o = **q)->n);
            }
            *okp = cnt > 0;
            *bp = min;
        }
        i++;
        q++;
        okp++;
        hp++;
        bp++;
    } while (i < 2);
    o0 = ok[0];
    if (o0 && ok[1]) {
        p = hit;
        p = (best[1] < best[0]) ? &hit[1] : p;
        *out = *p;
    } else if (o0) {
        *out = hit[0];
    } else if (ok[1]) {
        *out = hit[1];
    }
    return o0 != 0 || ok[1] != 0;
}
