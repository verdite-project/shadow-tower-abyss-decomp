#include "game/gfx.h"
#include "game/map_object_records.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/fx.h"
#include "game/math.h"
#include "game/player.h"
#include "game/map_object.h"

typedef union {
    u32 w;
    struct {
        Flags8 a, b, c, d;
    } f;
} Key;

typedef struct {
    u128 q[10];
} Big;

typedef struct {
    u8 pad0[0x18];
    u16 x18;
    u8 pad1A[6];
    u8 x20;
    s8 x21;
    s8 x22;
    u8 pad23;
    Flags8 f24;
    u8 pad25[0xB];
} A;

typedef struct {
    u8 pad0[0x40];
    s32 **x40;
    s32 **x44;
    u8 pad48[8];
    u32 a : 2;
    u32 p2 : 9;
    u32 idx : 8;
    u32 b19 : 1;
    u32 p20 : 4;
    u32 b24 : 1;
    u32 p25 : 7;
    void *x54;
    f32 x58;
    u8 pad5C[4];
    f32 x60;
    u8 pad64[0x1C];
} B;

typedef struct {
    u16 x0;
    u8 pad2[4];
    u16 x6;
    u8 pad8[0xA];
    Flags8 f12;
    u8 pad13[9];
    Key x1C;
    u8 pad20[0x20];
} C;

extern Big glow_init_bss_0030D0E0;

void Sfx_SetFlag(FxInstance *, int);
void *Mdl_GetFrameData(void *);
void Map_BuildNodeMatrix(void *, void *);
void Mdl_DrawLitWrap(s8 *, Big *, Vec *, s8 *, s32, s32);
void Mdl_DrawMeshes(s32 *, s32 *, s8 *, Key);
void Mdl_DrawMeshesB(s32 *, s32 *, s8 *, Key);

void MapObj_DrawAll(MapObjArea *o, s32 (*cb)(s32 **, Key), u32 m1, u32 m0, s16 sel) {
    s32 i;
    s32 *hh;
    s32 *s7;
    C *c;
    s8 *s3;
    s32 **h;
    s8 *s2;
    B *b;
    A *a;
    s32 k;
    Big *src;
    Key key;
    Mtx m;
    Vec v;
    Vec q;
    Vec v2;
    Big buf;

    for (i = 0; i < o->entryCount; i++) {
        a = &((A *)o->entries)[i];
        b = &((B *)o->states)[i];
        c = &((C *)o->nodes)[a->x18];
        if (b->a && c->f12.f.b3) {
            c = &((C *)o->nodes)[c->x6];
            h = b->x44;
        } else {
            h = b->x40;
        }
        hh = *h;
        key.w = c->x1C.w;
        if (b->x54 != NULL) {
            Sfx_SetFlag(b->x54, 0);
        }
        b->b24 = 0;
        if (!b->b19) {
            continue;
        }
        if (c->x0 == 0xFFFF) {
            continue;
        }
        if (sel == -1) {
            if (!(m0 & (1 << a->x20))) {
                continue;
            }
        } else if (!(m1 & (1 << a->x20))) {
            continue;
        }
        if (b->x58 < 1.0f) {
            key.f.a.f.b4 = 1;
            key.f.c.f.b4 = 1;
        }
        if (cb(h, key) != 0) {
            continue;
        }
        if (b->x54 != NULL) {
            Sfx_SetFlag(b->x54, 1);
        }
        b->b24 = 1;
        s7 = *(s32 **)*hh;
        s3 = (s8 *)Mdl_GetFrameData((void *)(h));
        if (a->f24.f.b1) {
            Map_BuildNodeMatrix((void *)(&m), (void *)(a));
            Player_GetPosB(&v);
            sceVu0AddVector(&m.m[3], &m.m[3], &v);
            m.m[3].w = 1.0f;
            sceVu0CopyMatrix(b, &m);
        }
        s2 = NULL;
        if (a->f24.f.b5) {
            s2 = Map_FindSfxEntry(o, a->x22);
        }
        if (s2 != NULL) {
            Light_CopyColor(&q, s2 + 0x20);
            Fog_SetReg(&q, s2 + 0x10);
        } else {
            Fog_ApplyDefault();
        }
        sceVu0CopyVector(&v2, s7);
        v2.w *= b->x60;
        k = a->x21;
        if (b->idx != 0xFF) {
            k = (s8)b->idx;
        }
        if ((s8)k == -1) {
            src = &glow_init_bss_0030D0E0;
        } else {
            src = &((Big *)o->x188)[(s8)k];
        }
        if (c->f12.f.b5) {
            *(Big *)(s3 + 0x10) = *src;
            if (b->x58 < 1.0f) {
                Mtx_ScaleRotation(s3 + 0x10, b->x58);
            }
            Mdl_DrawLitWrap(s3, NULL, &v2, s3 + 0x200, 0, 2);
        } else {
            if (b->x58 < 1.0f) {
                memcpy(&buf, src, 0xA0);
                Mtx_ScaleRotation(&buf, b->x58);
                src = &buf;
            }
            Mdl_DrawLitWrap(s3, src, &v2, s3 + 0x200, 0xC, 0);
        }
        if (key.f.b.f.b7) {
            Mdl_DrawMeshes(s7, hh, s3, key);
        } else {
            Mdl_DrawMeshesB(s7, hh, s3, key);
        }
        o->x8A++;
        GsPkt_CloseChain();
    }
}

u8 MapObj_IsSame(s32 arg0, s32 arg1) {
    if ((arg0 == NULL) || (arg1 == NULL)) {
        return 0;
    }
    return M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x170) + (M2C_FIELD(arg1, u16 *, 0x18) << 6)), u8 *,
                   0x13) &
           7;
}
