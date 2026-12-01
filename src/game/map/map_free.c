#include "m2c.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/map.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "game/model.h"
#include "game/math.h"

typedef struct {
    u8 pad[0x10];
    s32 x10;
    u8 pad14[0x28];
    Rec1d f3C;
} M_Map_FreeArea;

typedef struct {
    M_Map_FreeArea *m;
} O_Map_FreeArea;

typedef struct {
    u8 pad[0x40];
    s32 x40;
    s32 x44;
    u8 pad48[0xC];
    s32 x54;
    u8 pad58[0x28];
} E_Map_FreeArea;

typedef struct {
    s32 p;
    s32 pad;
} P8_Map_FreeArea;

/* a view of MapObjArea, not merged */
typedef struct {
    s32 pad0;
    O_Map_FreeArea *o;
    s32 x8;
    s32 xC;
    u8 pad10[0x14];
    s32 x24;
    u8 pad28[0x46];
    u16 n6E;
    u16 n70;
    u8 pad72[4];
    u16 n76;
    u16 n78;
    u8 pad7A[8];
    u16 n82;
    u8 pad84[0x30];
    u8 xB4[0xC4];
    s32 *x178;
    P8_Map_FreeArea *x17C;
    E_Map_FreeArea *x180;
    u8 pad184[8];
    s32 *x18C;
    P8_Map_FreeArea *x190;
    u8 pad194[4];
    s32 x198[16];
    u8 f1D8;
} S_Map_FreeArea;

typedef struct {
    f32 v[4];
    s32 x10;
    u8 b14;
    char p15[3];
    s32 x18;
} Out;

typedef struct {
    Rec14 *m;
} O_Map_SpawnSfx;

typedef struct {
    f32 x, y, z;
    s16 rx, ry, rz;
    u16 sx, sy, sz;
    u16 id;
    u8 pad1A[0x10];
    Rec1e f;
    u8 pad2B;
} E_Map_SpawnSfx;

typedef struct {
    s8 *obj;
    Rec1e f;
} P8_Map_SpawnSfx;

typedef struct {
    u8 pad[0x18];
    s16 x18;
    u8 pad1A[6];
    u8 x20;
    u8 pad21[7];
} E28;

typedef struct {
    s32 v;
    s32 x;
} E_Map_InitObjects;

/* a view of MapObjArea, not merged */
typedef struct {
    char pad[0x70];
    u16 n;
    char p72[0x1E];
    s32 a[7];
    char pac[0xD0];
    E_Map_InitObjects *e;
} Obj;

extern MapObjArea **player_sbss_002022BC;
extern s32 D_002022C4;
extern s32 map_sbss_00201E88;
extern MapObjArea **map_sbss_00201E8C;
extern u32 sound_sbss_002022B8;

void Pool_Free(void *, void *);
void Enemy_Destroy(s32);
void ItemObj_FreeOwned(s32 *);
void Mdl_DestroyInstance(s32, s32 **);
s32 Map_StreamGetResult(Out *o);
s8 *Sfx_SpawnFromStam(s32, s32, void *, s32, s32, s32);
void *ItemObj_SpawnThrown(s32, s16, void *, void *, void *);
void *ItemObj_SpawnFromSource(s32, void *, u16, void *);
s32 Inventory_CountItem(s16, s32);
s32 Save_GetByte2E(void);

MapObjArea **player_sbss_002022BC;
u32 sound_sbss_002022B8;

void Map_FreeArea(S_Map_FreeArea **a0) {
    S_Map_FreeArea *s;
    O_Map_FreeArea *o;
    s32 i;
    E_Map_FreeArea *e;

    if (a0 == NULL || (s = *a0) == NULL) {
        return;
    }
    o = s->o;
    if (player_sbss_002022BC == a0) {
        player_sbss_002022BC = NULL;
    }
    if (s->f1D8 & 1) {
        Map_ResetArea(*a0);
        for (i = 0; i < s->n6E; i++) {
            e = &s->x180[i];
            if (e->x54) {
                Sfx_Release(e->x54);
            }
            Mdl_DestroyInstance(map_area_load_sbss_002022D0, (s32 **)(e->x40));
            if (e->x44) {
                Mdl_DestroyInstance(map_area_load_sbss_002022D0, (s32 **)(e->x44));
            }
        }
        for (i = 0; i < s->n82; i++) {
            Enemy_Destroy(s->x198[i]);
        }
        for (i = 0; i < s->n70; i++) {
            if (s->x17C[i].p) {
                Enemy_Destroy(s->x17C[i].p);
            }
        }
        ItemObj_FreeOwned(a0);
        for (i = 0; i < s->n78; i++) {
            if (s->x190[i].p) {
                Sfx_Release(s->x190[i].p);
            }
        }
        Sfx_RegisterList(s->xB4, 0x20);
        for (i = 0; i < s->n76; i++) {
            Glow_Enable(s->x18C[i]);
        }
        Mdl_ReleaseTexAnims(o);
        if (o->m->f3C.b4) {
            Tex_ReleaseList(o->m->x10);
        }
        Mdl_DestroyInstance(map_area_load_sbss_002022D0, (s32 **)(*s->x178));
        if (s->xC) {
            Pool_Free((void *)(D_002022C4), (void *)((void *)s->xC));
        }
        Pool_Free((void *)(D_002022C4), (void *)((void *)s->x8));
    } else if (o) {
        Mdl_ReleaseTexAnims(o);
        if (o->m->f3C.b4) {
            Tex_ReleaseList(o->m->x10);
        }
        Mdl_Free((s32 *)(map_area_load_sbss_002022D0), (MdlRes **)(o));
    } else if (s->x24) {
        Pool_Free((void *)(D_002022C4), (void *)((void *)s->x24));
    }
    Pool_Free((void *)(D_002022C4), (void *)(a0));
}

void Map_FreeAll(void) {
    Out t;

    Map_StreamGetResult(&t);
    if (t.x18) {
        Map_FreeArea((void *)t.x18);
    }
    Map_StreamFlush();
    if (map_sbss_00201E88) {
        PointLightGroup_Clear(0);
        LightGroup_Clear(0);
        Map_FreeArea((void *)map_sbss_00201E88);
        map_sbss_00201E88 = 0;
    }
    if (map_sbss_00201E8C) {
        PointLightGroup_Clear(1);
        LightGroup_Clear(1);
        Map_FreeArea((void *)map_sbss_00201E8C);
        map_sbss_00201E8C = 0;
    }
    SndEmit_KillAll();
    sound_sbss_002022B8 = 0;
    MapSe_Flush();
}

void Map_DecodeTransform(s8 *arg0, s8 *arg1, s8 *arg2, s8 *arg3) {
    M2C_FIELD(arg1, f32 *, 0) = M2C_FIELD(arg0, f32 *, 0);
    M2C_FIELD(arg2, f32 *, 0) = 0.00024414062f * M2C_FIELD(arg0, s16 *, 0xC);
    M2C_FIELD(arg3, f32 *, 0) = 0.00024414062f * (u32)M2C_FIELD(arg0, u16 *, 0x12);
    M2C_FIELD(arg1, f32 *, 4) = M2C_FIELD(arg0, f32 *, 4);
    M2C_FIELD(arg2, f32 *, 4) = 0.00024414062f * M2C_FIELD(arg0, s16 *, 0xE);
    M2C_FIELD(arg3, f32 *, 4) = 0.00024414062f * (u32)M2C_FIELD(arg0, u16 *, 0x14);
    M2C_FIELD(arg1, f32 *, 8) = M2C_FIELD(arg0, f32 *, 8);
    M2C_FIELD(arg2, f32 *, 8) = 0.00024414062f * M2C_FIELD(arg0, s16 *, 0x10);
    M2C_FIELD(arg3, f32 *, 8) = 0.00024414062f * (u32)M2C_FIELD(arg0, u16 *, 0x16);
    M2C_FIELD(arg1, f32 *, 0xC) = 1.0f;
    M2C_FIELD(arg2, f32 *, 0xC) = 0.0f;
    M2C_FIELD(arg3, f32 *, 0xC) = 1.0f;
}

void Map_BuildNodeMatrix(void *o, E_Map_BuildNodeMatrix *e) {
    f32 pos[4];
    f32 rot[4];
    f32 scl[4];
    s32 k;

    for (k = 0; k < 3; k++) {
        pos[k] = (&e->x)[k];
        rot[k] = 0.00024414062f * (&e->rx)[k];
        scl[k] = 0.00024414062f * u2f((&e->sx)[k]);
    }
    pos[3] = 1.0f;
    rot[3] = 0.0f;
    scl[3] = 1.0f;
    Mtx_Compose(o, pos, rot, scl);
}

void Map_SpawnSfx(MapObjArea *s) {
    f32 v[4];
    f32 mat[4][4];
    f32 pos[4];
    f32 rot[4];
    f32 scl[4];
    u32 i;
    s32 k;
    E_Map_SpawnSfx *e;
    P8_Map_SpawnSfx *p;

    sceVu0CopyVector(v, &s->offset);
    for (i = 0; i < s->x78; i++) {
        e = &((E_Map_SpawnSfx *)s->x150)[i];
        p = &((P8_Map_SpawnSfx *)s->x190)[i];
        if (Sfx_IsLoaded(e->id)) {
            p->obj = (s8 *)Sfx_Spawn(e->id, e->f.b0, e->f.b1, e->f.b2);
            p->f.b0 = 1;
        } else {
            p->obj = Sfx_SpawnFromStam(
                    e->id, ((O_Map_SpawnSfx *)s->res)->m->x10, s->xB4, e->f.b0, e->f.b1, e->f.b2);
            p->f.b0 = 0;
        }
        if (e->f.b0) {
            p->f.b1 = 1;
        }
        if (p->obj) {
            for (k = 0; k < 3; k++) {
                pos[k] = (&e->x)[k];
                rot[k] = 0.00024414062f * (&e->rx)[k];
                scl[k] = 0.00024414062f * u2f((&e->sx)[k]);
            }
            pos[3] = 1.0f;
            rot[3] = 0.0f;
            scl[3] = 1.0f;
            Mtx_Compose(mat, pos, rot, scl);
            sceVu0AddVector(mat[3], mat[3], v);
            Sfx_SetMatrixOrAim(p->obj, mat);
        }
    }
}

void Map_SpawnItems(s8 *arg0, s32 arg1) {
    f32 b0[4];
    f32 a0[4];
    f32 v90[4];
    u32 i;
    Word2B *f;
    s32 off1;
    s32 off2;
    E28 *e;
    s32 id;
    s16 r;

    sceVu0CopyVector(b0, arg0 + 0x10);
    i = 0;
    if (i < *(u16 *)(arg0 + 0x72)) {
        off1 = 0;
        off2 = 0;
        do {
            e = (E28 *)(*(s8 **)(arg0 + 0x140) + off1);
            f = (Word2B *)(*(s8 **)(arg0 + 0x184) + off2);
            id = e->x18;
            if ((!(e->x20 & 1) || Save_GetByte2E() != 0) &&
                    MapState_TestBit(*(s32 *)arg0, i) == 0 && Inventory_CountItem(id, 0) != 0) {
                f->b = Frame_IncCounter();
                f->a = (s32)ItemObj_SpawnFromSource(arg1, (void *)(e), i, (void *)(b0));
            }
            i++;
            off1 += 0x28;
            off2 += 8;
        } while (i < *(u16 *)(arg0 + 0x72));
    }
    for (i = 0; i < 0x10; i++) {
        r = MapState_GetObjectPos(*(s32 *)arg0, i, a0, v90);
        if (r > 0 && Inventory_CountItem(r, 0) != 0) {
            ItemObj_SpawnThrown(arg1, r, (void *)(a0), (void *)(v90), (void *)(b0));
        }
    }
}

void Map_InitObjects(MapObjArea *o_in) {
    Obj *o = (Obj *)o_in;
    u32 i;

    o->a[0] = 0;
    o->a[1] = 0;
    o->a[2] = 0;
    o->a[3] = 0;
    o->a[4] = 0;
    o->a[5] = 0;
    o->a[6] = 0;
    for (i = 0; i < o->n; i++) {
        o->e[i].v = 0;
    }
}
