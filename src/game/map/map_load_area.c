#include "game/data.h"
#include "sdk/libvu0.h"
#include "game/gfx.h"
#include "game/map.h"

typedef struct {
    Vec a;
    Vec b;
    Vec c;
    f32 x30;
    f32 x34;
    u8 x38;
    u8 pad[7];
} EA;

/* a view of MapObjArea, not merged */
typedef struct {
    s32 id;
    u8 pad4[0xC];
    Vec pos;
    u8 pad20[0x5C];
    u16 x7C;
    u16 x7E;
    u8 pad80[0xE8];
    EA *x168;
    Rec30 *x16C;
    u8 pad170[0x68];
    Flags8 x1D8;
} S;

typedef struct {
    u8 pad0[0x10];
    s32 x10;
    u8 pad14[4];
    S **x18;
    u8 pad1C[4];
} Info;

typedef struct {
    u16 key;
    s16 x;
    s16 y;
    s16 z;
} K;

extern s32 map_sbss_00201E80;

#define PP(i) (((S ***)(&map_sbss_00201E80 + 2))[i])

extern Vec gfx_build_view_matrices_bss_004B4BD0;

s32 Map_StreamGetResult(void *);
void Map_FreeArea(void *);

/* o, i and e each have one live range: the already-loaded branch reads the
 * area through *PP(n) instead of reusing o. Reusing o there turns the
 * loader's o into a late temporary and rotates the saved registers.
 * cur is declared last. */
void Map_LoadArea(S *a0, K *k, s32 a2) {
    Info info;
    Vec v;
    Vec b0;
    Vec t;
    Vec b1;
    Vec t2;
    s16 side;
    S *o2;
    s32 j;
    Rec30 *e2;
    S *o;
    s32 i;
    EA *e;
    s32 r;
    s16 n;
    Flags8 *f;
    s32 cur;

    side = -1;
    if (a0->id == k->key) {
        return;
    }
    if (((S **)(&map_sbss_00201E80)[2]) && *((S **)(&map_sbss_00201E80)[2]) == a0) {
        side = 0;
    }
    if (((S **)(&map_sbss_00201E80)[3]) && *((S **)(&map_sbss_00201E80)[3]) == a0) {
        side = 1;
    }
    n = !side;
    if ((&map_sbss_00201E80)[1] != n && PP(side)) {
        sceVu0CopyVector(&v, &(*PP(side))->pos);
        if (v.x != 0.0f || v.y != 0.0f || v.z != 0.0f) {
            gfx_build_view_matrices_sbss_002022C0 = 1;
            v.w = 0.0f;
            sceVu0CopyVector(&gfx_build_view_matrices_bss_004B4BD0, &v);
        }
    }
    if (((S **)(&map_sbss_00201E80)[2])) {
        sceVu0CopyVector(&v, &(*((S **)(&map_sbss_00201E80)[2]))->pos);
    }
    if (((S **)(&map_sbss_00201E80)[3])) {
        sceVu0CopyVector(&v, &(*((S **)(&map_sbss_00201E80)[3]))->pos);
    }
    cur = n;
    (&map_sbss_00201E80)[1] = cur;
    v.x = -1.0f * k->x;
    v.y = -1.0f * k->y;
    v.z = -1.0f * k->z;
    v.w = 0.0f;
    if (PP(n)) {
        if (k->key == (*PP(n))->id) {
            return;
        }
        f = &(*PP(n))->x1D8;
        if (!f->f.b3) {
            f->f.b3 = 1;
            return;
        }
        LightGroup_Clear(cur);
        PointLightGroup_Clear(cur);
        Map_FreeArea((void *)(PP(n)));
        PP(n) = 0;
        return;
    }
    r = Map_StreamGetResult((void *)(&info));
    if (info.x10 != -1) {
        if (info.x10 == k->key) {
            if (a2 != 0 && (u8)r != 0 && (u8)r != 2) {
                Map_StreamStart();
                PP(n) = info.x18;
                o = *PP(n);
                sceVu0CopyVector(&b0, &o->pos);
                LightGroup_Clear(cur);
                for (i = 0; i < o->x7C; i++) {
                    e = &o->x168[i];
                    if (e->x38 == 0) {
                        sceVu0CopyVector(&t, &e->a);
                        sceVu0AddVector(&t, &t, &b0);
                        t.w = e->a.w;
                        Light_Add(cur, &t, &e->b, &e->c, t.w, e->b.w, e->x30, e->x34);
                    }
                }
                o2 = *PP(n);
                sceVu0CopyVector(&b1, &o2->pos);
                PointLightGroup_Clear(cur);
                for (j = 0; j < o2->x7E; j++) {
                    e2 = &o2->x16C[j];
                    sceVu0CopyVector(&t2, &e2->a);
                    sceVu0AddVector(&t2, &t2, &b1);
                    t2.w = e2->a.w;
                    PointLight_Add(cur, &t2, t2.w, e2->x18, e2->x10, e2->x14, e2->b1C, e2->b1D,
                            e2->b1E, e2->b1F, e2->h20, e2->b22);
                }
            }
        } else {
            Map_FreeArea((void *)(info.x18));
            info.x18 = 0;
            Map_StreamFlush();
        }
    } else {
        Map_RequestArea(k->key, (f32 *)(&v), (s32)(0));
    }
}
