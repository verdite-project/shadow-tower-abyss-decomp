#include "m2c.h"
#include "game/core.h"
#include "game/data.h"
#include "game/item.h"
#include "game/save.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/math.h"
#include "game/map.h"
#include "game/effect.h"

typedef struct {
    s8 pad[0x10];
    s32 x10;
    s8 pad14[0x6C];
    s8 x80[0x10];
} Rec90;

typedef struct {
    Vec m[4];
} Rec40;

typedef struct {
    u8 pad[0x10];
    s32 f10;
    u8 pad2[0x60 - 0x14];
    Vec a, b, c;
} Rec90b;

typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec_ItemObj_Drop;
typedef struct {
    u8 pad[0x10];
    s32 x10;
    u8 pad14[0x4C];
    Vec_ItemObj_Drop a;
    Vec_ItemObj_Drop b;
    Vec_ItemObj_Drop c;
} Ent_ItemObj_Drop;
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 4;
    u8 b6 : 1;
    u8 b7 : 1;
} BF;
typedef struct {
    Mtx m;
    Vec_ItemObj_Drop v40, v50, v60, v70;
    s32 x80;
    u8 pad84[8];
    s32 *x8C;
    u8 pad90[0xC];
    s16 idx;
    u8 pad9E[8];
    s8 xA6;
    s8 xA7;
    BF xA8;
    u8 fA9;
    s16 xAA;
    s16 xAC;
    s16 xAE;
    f32 xB0;
    f32 xB4;
} Node;
typedef struct {
    Vec_ItemObj_Drop m[3];
    Vec_ItemObj_Drop pos;
    Vec_ItemObj_Drop a, b, c;
    Vec_ItemObj_Drop d;
    s32 f80;
    s32 pad84[2];
    s32 f8C;
    s32 pad90[3];
    s16 f9C;
    s16 pad9e[4];
    s8 fA6;
    s8 fA7;
    u8 a0 : 1;
    u8 a1 : 1;
    u8 a2 : 4;
    u8 a6 : 1;
    u8 a7 : 1;
    u8 c0 : 1;
    u8 c1 : 1;
    u8 c2 : 6;
    u16 fAA;
    s16 fAC;
    s16 fAE;
    s32 padB0;
    f32 fB4;
    u8 padB8[0xD0 - 0xB8];
} Obj_ItemObj_Drop;
typedef struct {
    u8 pad[0x18];
    s32 f18;
    u16 f1C;
    u16 pad1e;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 6;
    u8 pad21;
    u16 f22;
} Src;
/* a view of Obj3D, not merged */
typedef struct O {
    u8 pad[0x84];
    s8 *m84;
    u8 pad88[0x14];
    s16 m9C;
    s16 m9E;
    u8 padA0[7];
    s8 mA7;
    union {
        u16 h;
        u8 b;
    } mA8;
    u8 padAA[4];
    s16 mAE;
    u8 padB0[4];
    f32 mB4;
    s32 mB8;
    s32 mBC;
    s32 mC0[2][2];
} O;
typedef struct {
    s16 a[2];
    s16 n[2];
    Obj3D *list[2][16];
} G_ItemObj_Free;
typedef union {
    s16 raw[0x48];
    volatile G_ItemObj_Free g;
} U_SpawnLists;
typedef struct {
    char b[0x90];
} E;
typedef struct {
    s32 a;
    u32 count;
    s32 b;
    s32 c;
} Hdr;
extern Obj3D *item_object_sbss_00202288;
extern ItemDefinition *item_object_sbss_002022B0;
extern f32 matrix_from_data_001F2170[0x10];
extern s32 map_sbss_00201E80;
extern Vec item_object_spawn_data_001F3820;
extern Vec item_object_spawn_data_001F3830;
extern s32 player_sbss_002022BC;
/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
Obj3D item_object_spawn_bss_004AC630[4];
extern s16 D_004AC5A4[];
/* Keep both banks in the same .bss block as their header when the data
 * moves into this unit. CodeWarrior emits .bss definitions in reverse. */
extern Node *D_004AC5A8[][16];
extern volatile U_SpawnLists item_object_spawn_bss_004AC5A0;
extern s32 item_object_sbss_00202290;
extern s16 D_004AC5A2[];
extern s16 D_004AC5A6[];
extern s32 *item_object_bss_004B4B80[];
void ItemObj_Free(O *o);
void ItemObj_ClearTables(void);
s32 ItemObj_FindGround(s32 *, Vec_ItemObj_Drop *, f32 *);
void Mdl_DestroyInstance(s32, s32 **);
void Pool_Free(void *, void *);
void Task_Register(void (*)());
void Arc_LoadFile(s32, s8 *, s8 ***, u32 *);
Obj3D *ItemObj_SpawnAt(s16 id, f32 *a, f32 *b) {
    Obj3D *s = 0;
    Rec90 *t = item_object_sbss_002022B0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (((Obj3D *)item_object_spawn_bss_004AC630)[i].x9C == -1) {
            s = &((Obj3D *)item_object_spawn_bss_004AC630)[i];
            break;
        }
    }
    if (s == 0) {
        return 0;
    }
    s->x9C = id;
    s->xAE = -1;
    s->xA6 = 0x19;
    s->xA7 = -1;
    s->xA8.f.b0 = 0;
    s->xA8.f.b1 = 0;
    s->xA8.f.b2 = 1;
    s->x80 = t[id].x10;
    s->xB4 = 1.0f;
    sceVu0CopyVector(&s->x40, a);
    sceVu0CopyVector(&s->x50, b);
    s->x60.z = 1.0f;
    s->x60.y = 1.0f;
    s->x60.x = 1.0f;
    s->x60.w = 0.0f;
    Mtx_Compose(s, a, b, t[id].x80);
    if (item_object_sbss_00202288 == 0) {
        item_object_sbss_00202288 = s;
    }
    return s;
}

Obj3D *ItemObj_Spawn(s16 id) {
    Obj3D *s = 0;
    Rec90 *t = item_object_sbss_002022B0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (((Obj3D *)item_object_spawn_bss_004AC630)[i].x9C == -1) {
            s = &((Obj3D *)item_object_spawn_bss_004AC630)[i];
            break;
        }
    }
    if (s == 0) {
        return 0;
    }
    s->x9C = id;
    s->xAE = -1;
    s->xA6 = -1;
    s->xA7 = -1;
    s->xA8.f.b0 = 0;
    s->xA8.f.b1 = 0;
    s->xA8.f.b2 = 1;
    s->x80 = t[id].x10;
    s->xB4 = 1.0f;
    sceVu0CopyMatrix(s, matrix_from_data_001F2170);
    if (item_object_sbss_00202288 == 0) {
        item_object_sbss_00202288 = s;
    }
    return s;
}

static inline void upd(Node *n) {
    Ent_ItemObj_Drop *tbl = item_object_sbss_002022B0;

    if (n != NULL && n->idx != -1) {
        if (((u64)((s64)n->fA9 << 0x3E) >> 0x3F) != 0) {
            Mtx_Compose(n, &n->v40, &n->v50, &n->v60);
        } else {
            Mtx tmp;
            Ent_ItemObj_Drop *e = &tbl[n->idx];

            Mtx_Compose(&tmp, &e->a, &e->b, &e->c);
            Mtx_Compose(n, &n->v40, &n->v50, &n->v60);
            sceVu0MulMatrix(n, n, &tmp);
        }
        sceVu0AddVector(&n->m.m[3], &n->m.m[3], &n->v70);
    }
}

Node *ItemObj_Drop(
        s32 *owner, s16 id, Vec_ItemObj_Drop *a, Vec_ItemObj_Drop *b, s32 ground, s32 rel) {
    Vec_ItemObj_Drop c;
    Ent_ItemObj_Drop *t;
    Node *s;
    s32 side;

    t = item_object_sbss_002022B0;
    c = (*(Vec_ItemObj_Drop *)&item_object_spawn_data_001F3830);
    side = -1;
    if (((s32 **)&map_sbss_00201E80)[2] == owner) {
        side = 0;
    }
    if (((s32 **)&map_sbss_00201E80)[3] == owner) {
        side = 1;
    }
    s = ItemObj_AllocSlot(id, side);
    if (s == 0) {
        return 0;
    }
    s->idx = id;
    s->xAA = 0;
    s->xAE = -1;
    s->xA6 = 0x19;
    s->xA7 = -1;
    s->xAC = 0;
    s->xA8.b0 = 0;
    s->xA8.b1 = 0;
    s->xA8.b6 = ground;
    s->x80 = t[id].x10;
    s->x8C = owner;
    s->xB4 = 1.0f;
    sceVu0CopyVector(&s->v40, a);
    sceVu0CopyVector(&s->v50, b);
    s->v50.v[2] = 0.0f;
    s->v50.v[0] = 0.0f;
    sceVu0CopyVector(&s->v60, &c);
    if (owner != 0) {
        Map_CopyOrigin(*owner, &s->v70);
        if (rel != 0) {
            sceVu0SubVector(&s->v40, &s->v40, &s->v70);
        }
    }
    upd(s);
    if (ground != 0) {
        if (ItemObj_FindGround(owner, &s->m.m[3], &s->xB0) == 0) {
            s->idx = -1;
            *(s16 *)&s->xA8 = 0;
            s->x80 = 0;
            s->x8C = 0;
            return 0;
        }
        s->xB0 -= s->v70.v[1];
    }
    D_004AC5A8[side][D_004AC5A4[side]++] = s;
    ItemObj_SaveState();
    if (item_object_sbss_00202288 == 0) {
        item_object_sbss_00202288 = s;
    }
    return s;
}

static inline void update_ItemObj_Drop(Obj_ItemObj_Drop *o) {
    Mtx m;
    Ent_ItemObj_Drop *e;
    Ent_ItemObj_Drop *ents = item_object_sbss_002022B0;

    if (o == NULL) {
        return;
    }
    if (o->f9C == -1) {
        return;
    }
    if (o->c1) {
        Mtx_Compose(o, &o->a, &o->b, &o->c);
    } else {
        e = &ents[o->f9C];
        Mtx_Compose(&m, &e->a, &e->b, &e->c);
        Mtx_Compose(o, &o->a, &o->b, &o->c);
        sceVu0MulMatrix(o, o, &m);
    }
    sceVu0AddVector(&o->pos, &o->pos, &o->d);
}

Obj_ItemObj_Drop *ItemObj_SpawnThrown(
        s32 arg0, s16 id, Vec_ItemObj_Drop *a, Vec_ItemObj_Drop *b, Vec_ItemObj_Drop *d) {
    Ent_ItemObj_Drop *ents;
    s32 side;
    Obj_ItemObj_Drop *o;
    s32 k;
    Vec_ItemObj_Drop c;

    ents = item_object_sbss_002022B0;
    c = (*(Vec_ItemObj_Drop *)&item_object_spawn_data_001F3820);
    side = -1;
    if ((&map_sbss_00201E80)[2] == player_sbss_002022BC) {
        side = 0;
    }
    if ((&map_sbss_00201E80)[3] == player_sbss_002022BC) {
        side = 1;
    }
    k = !side;
    o = ItemObj_AllocSlot(id, k);
    if (o == NULL) {
        return NULL;
    }
    o->f9C = id;
    o->fAA = 0;
    o->fAE = -1;
    o->fA6 = 0x19;
    o->fA7 = -1;
    o->fAC = 0;
    o->a0 = 0;
    o->a1 = 0;
    o->a6 = 0;
    o->f80 = ents[id].x10;
    o->f8C = arg0;
    o->fB4 = 1.0f;
    sceVu0CopyVector(&o->a, a);
    sceVu0CopyVector(&o->b, b);
    sceVu0CopyVector(&o->c, &c);
    sceVu0CopyVector(&o->d, d);
    update_ItemObj_Drop(o);
    D_004AC5A8[k][D_004AC5A4[k]++] = o;
    if (item_object_sbss_00202288 == NULL) {
        item_object_sbss_00202288 = o;
    }
    return o;
}

Vec D_001F3810 = { 1.0f, 1.0f, 1.0f, 1.0f };

static inline void update_ItemObj_SpawnFromMap(Obj_ItemObj_SpawnFromMap *o) {
    Rec40 m;
    Rec90b *e;
    Rec90b *ents = item_object_sbss_002022B0;

    if (o == NULL) {
        return;
    }
    if (o->f9C == -1) {
        return;
    }
    if (o->c1) {
        Mtx_Compose(o, &o->a, &o->b, &o->c);
    } else {
        e = &ents[o->f9C];
        Mtx_Compose(&m, &e->a, &e->b, &e->c);
        Mtx_Compose(o, &o->a, &o->b, &o->c);
        sceVu0MulMatrix(o, o, &m);
    }
    sceVu0AddVector(&o->pos, &o->pos, &o->d);
}

Obj_ItemObj_SpawnFromMap *ItemObj_SpawnFromMap(s32 *arg0, s16 id, Vec *a, Vec *b, s16 arg4) {
    Rec90b *ents;
    s32 side;
    Obj_ItemObj_SpawnFromMap *o;
    s16 *cnt;
    Vec c;

    ents = item_object_sbss_002022B0;
    c = D_001F3810;
    side = -1;
    if ((&map_sbss_00201E80)[2] == (s32)arg0) {
        side = 0;
    }
    if ((&map_sbss_00201E80)[3] == (s32)arg0) {
        side = 1;
    }
    cnt = (s16 *)&item_object_spawn_bss_004AC5A0.raw[side];
    if (!(*(volatile s16 *)cnt < 0x40)) {
        return NULL;
    }
    o = &item_object_bss_004AE370[side][*(volatile s16 *)cnt];
    if (o->f9C != -1) {
        ItemObj_Free(o);
    }
    o->f9C = id;
    o->fAA = 0;
    o->fAE = -1;
    o->fA6 = 0x19;
    o->fA7 = -1;
    o->fAC = arg4;
    o->a0 = 0;
    o->a1 = 0;
    o->c2 = 1;
    o->f80 = ents[id].f10;
    o->f8C = (s32)arg0;
    o->fB4 = 1.0f;
    o->fA4 = 0x2D;
    sceVu0CopyVector(&o->a, a);
    sceVu0CopyVector(&o->b, b);
    o->b.z = 0.0f;
    o->b.x = 0.0f;
    sceVu0CopyVector(&o->c, &c);
    if (arg0 != NULL) {
        Map_CopyOrigin(*arg0, &o->d);
    }
    update_ItemObj_SpawnFromMap(o);
    (*cnt)++;
    if (item_object_sbss_00202288 == NULL) {
        item_object_sbss_00202288 = o;
    }
    return o;
}

static inline void update_ItemObj_SpawnFromSource(Obj_ItemObj_SpawnFromSource *o) {
    Rec40 m;
    Rec90b *e;
    Rec90b *ents = item_object_sbss_002022B0;

    if (o == NULL) {
        return;
    }
    if (o->f9C == -1) {
        return;
    }
    if (o->c1) {
        Mtx_Compose(o, &o->a, &o->b, &o->c);
    } else {
        e = &ents[o->f9C];
        Mtx_Compose(&m, &e->a, &e->b, &e->c);
        Mtx_Compose(o, &o->a, &o->b, &o->c);
        sceVu0MulMatrix(o, o, &m);
    }
    sceVu0AddVector(&o->pos, &o->pos, &o->d);
}

Obj_ItemObj_SpawnFromSource *ItemObj_SpawnFromSource(s32 arg0, Src *arg1, u16 arg2, Vec *arg3) {
    Rec90b *ents;
    s32 side;
    s32 k;
    Obj_ItemObj_SpawnFromSource *o;

    ents = item_object_sbss_002022B0;
    side = -1;
    if ((&map_sbss_00201E80)[2] == player_sbss_002022BC) {
        side = 0;
    }
    if ((&map_sbss_00201E80)[3] == player_sbss_002022BC) {
        side = 1;
    }
    k = !side;
    if (arg2 >= 0x40) {
        return NULL;
    }
    if (arg2 >= item_object_spawn_bss_004AC5A0.raw[k]) {
        item_object_spawn_bss_004AC5A0.raw[k] = arg2 + 1;
    }
    o = &item_object_bss_004AE370[k][arg2];
    if (o->f9C != -1) {
        ItemObj_Free(o);
    }
    o->f9C = arg1->f18;
    o->fAA = arg1->f1C;
    o->fAE = arg1->f22;
    o->fA6 = 0x19;
    o->fA7 = -1;
    o->fAC = arg2;
    o->a0 = 0;
    o->a1 = 0;
    o->c1 = arg1->b1;
    o->f80 = ents[arg1->f18].f10;
    o->f8C = arg0;
    o->fB4 = 1.0f;
    Map_DecodeTransform(arg1, &o->a, &o->b, &o->c);
    sceVu0CopyVector(&o->d, arg3);
    update_ItemObj_SpawnFromSource(o);
    if (item_object_sbss_00202288 == NULL) {
        item_object_sbss_00202288 = o;
    }
    return o;
}

void ItemObj_PickUp(Obj3D *o) {
    if (o->x9E == 0) {
        s32 *p = *o->x8C;

        if (o->xA9.f.b2) {
            MapState_SetField(*p, o->xAC, MapState_GetField(*p, o->xAC) | 2);
        } else {
            MapState_SetBit(*p, o->xAC);
        }
    }
    ItemObj_Free(o);
    if (o->x9E == 1) {
        ItemObj_SaveState();
    }
}

void ItemObj_Free(O *o) {
    s32 t;
    s32 k;

    if (o == 0) {
        return;
    }
    if (o->m9C == -1) {
        return;
    }
    if (o == item_object_sbss_00202288) {
        item_object_spawn_sbss_0020228C = 1;
    }
    if (o->mA8.b & 1) {
        if (o->mB8 != 0) {
            Sfx_Release(o->mB8);
        }
        if (o->mBC != 0) {
            Sfx_Release(o->mBC);
        }
        for (k = 0; k < 4; k++) {
            if (o->mC0[k / 2][k % 2] != 0) {
                Sfx_Release(o->mC0[k / 2][k % 2]);
            }
        }
        Mdl_DestroyInstance(item_object_sbss_002022A0, o->m84);
        o->m84 = 0;
    }
    o->m9C = -1;
    o->mA8.h = 0;
    switch (o->m9E) {
    case 0:
        memset(o, 0, 0xD0);
        o->m9C = -1;
        o->m9E = 0;
        break;
    case 1:
        memset(o, 0, 0xD0);
        o->m9C = -1;
        o->m9E = 1;
        for (t = 0; t < 2; t++) {
            for (k = 0; k < item_object_spawn_bss_004AC5A0.g.n[t]; k++) {
                if (item_object_spawn_bss_004AC5A0.g.list[t][k] == o) {
                    break;
                }
            }
            if (k >= item_object_spawn_bss_004AC5A0.g.n[t]) {
                continue;
            }
            goto cond;
body:
            item_object_spawn_bss_004AC5A0.g.list[t][k] =
                    item_object_spawn_bss_004AC5A0.g.list[t][k + 1];
            k++;
cond:
            if (k < item_object_spawn_bss_004AC5A0.g.n[t] - 1) {
                goto body;
            }
            item_object_spawn_bss_004AC5A0.g.n[t]--;
            break;
        }
        break;
    case 2:
        memset(o, 0, 0xD0);
        o->m9C = -1;
        o->m9E = 2;
        break;
    }
    o->mB4 = 1.0f;
    o->mAE = -1;
    o->mA7 = -1;
}

void ItemObj_FreeOwned(s32 *a0) {
    s32 k;
    s32 i;
    Obj3D *o;

    k = -1;
    if (((s32 **)&map_sbss_00201E80)[2] == a0) {
        k = 0;
    }
    if (((s32 **)&map_sbss_00201E80)[3] == a0) {
        k = 1;
    }
    for (i = 0, o = item_object_bss_004AE370[k]; i < 64; i++, o++) {
        ItemObj_Free(o);
    }
    for (i = 0, o = item_object_bss_004AC970[k]; i < 16; i++, o++) {
        ItemObj_Free(o);
    }
    item_object_spawn_bss_004AC5A0.raw[k] = 0;
    D_004AC5A4[k] = 0;
}

void ItemObj_FreeAll(void) {
    u8 *var_17_3;
    u8 *var_17_2;
    s32 var_17;
    u8 *var_16;
    s32 var_16_3;
    s32 var_16_2;

    if ((*item_object_bss_004B4B80) != 0) {
        Pool_Free((void *)(item_object_sbss_00202290), (void *)((*item_object_bss_004B4B80)));
    }
    if ((*item_object_bss_004B4B74) != 0) {
        Task_RunWrap((*item_object_bss_004B4B74));
        (*item_object_bss_004B4B74) = 0;
    }
    (*item_object_bss_004B4B80) = 0;
    var_17 = 0;
    (*item_object_bss_004B4B74) = 0;
    var_16 = (u8 *)(item_object_bss_004AE370);
    item_object_sbss_00202288 = 0;
    (*item_object_bss_004B4B70) = 0;
    item_object_spawn_sbss_0020228C = 0;
    (*item_object_bss_004B4B88) = 0;
    do {
        ItemObj_Free(var_16);
        ItemObj_Free(var_16 + 0x3400);
        var_17 += 1;
        var_16 += 0xD0;
    } while (var_17 < 0x40);
    var_16_2 = 0;
    var_17_2 = (u8 *)(item_object_bss_004AC970);
    do {
        ItemObj_Free(var_17_2);
        ItemObj_Free(var_17_2 + 0xD00);
        var_16_2 += 1;
        var_17_2 += 0xD0;
    } while (var_16_2 < 0x10);
    var_16_3 = 0;
    var_17_3 = (u8 *)(item_object_spawn_bss_004AC630);
    do {
        ItemObj_Free(var_17_3);
        var_16_3 += 1;
        var_17_3 += 0xD0;
    } while (var_16_3 < 4);
    item_object_spawn_bss_004AC5A0.raw[0] = 0;
    (*D_004AC5A2) = 0;
    (*D_004AC5A4) = 0;
    (*D_004AC5A6) = 0;
}

void ItemObj_SetPools(void *arg0_in, s32 arg1) {
    s32 arg0 = (s32)arg0_in;

    item_object_sbss_00202290 = arg0;
    item_object_sbss_002022A0 = arg1;
    ItemObj_ClearTables();
}

void ItemObj_Init(void) {
    ItemObj_ClearTables();
    memset(item_object_bss_004B4B70, 0, 0x1C);
    Task_Register(ItemMdl_Update);
    if ((*item_object_bss_004B4B80) != 0) {
        Pool_Free((void *)(item_object_sbss_00202290), (void *)((*item_object_bss_004B4B80)));
    }
    if ((*item_object_bss_004B4B74) != 0) {
        Task_RunWrap((*item_object_bss_004B4B74));
        (*item_object_bss_004B4B74) = 0;
    }
    (*item_object_bss_004B4B80) = 0;
    item_object_sbss_00202288 = 0;
    (*item_object_bss_004B4B74) = 0;
    item_object_spawn_sbss_0020228C = 0;
    (*item_object_bss_004B4B70) = 0;
    (*item_object_bss_004B4B88) = 0;
}

static inline void init(Obj3D *e, s16 t) {
    e->x9C = -1;
    e->x9E = t;
    e->xB4 = 1.0f;
    e->xAE = -1;
    e->xA7 = -1;
}

void ItemObj_ClearTables(void) {
    u32 i;

    memset((void *)&item_object_spawn_bss_004AC5A0, 0, 0x88);
    memset(item_object_bss_004AE370, 0, 0x6800);
    memset(item_object_bss_004AC970, 0, 0x1A00);
    memset(item_object_spawn_bss_004AC630, 0, 0x340);
    for (i = 0; i < 64; i++) {
        init(&item_object_bss_004AE370[0][i], 0);
        init(&item_object_bss_004AE370[1][i], 0);
    }
    for (i = 0; i < 16; i++) {
        init(&item_object_bss_004AC970[0][i], 1);
        init(&item_object_bss_004AC970[1][i], 1);
    }
    init(&item_object_spawn_bss_004AC630[0], 2);
    init(&item_object_spawn_bss_004AC630[1], 2);
    init(&item_object_spawn_bss_004AC630[2], 2);
    init(&item_object_spawn_bss_004AC630[3], 2);
}

s32 Item_GetCategory(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < 0x64)) {
        return 0;
    }
    if ((arg0 >= 0x64) && (arg0 < 0x320)) {
        return 1;
    }
    if ((arg0 >= 0x320) && (arg0 < 0x400)) {
        return 2;
    }
    return -1;
}

E *Item_GetData(s16 i) {
    if (item_object_sbss_002022B0 && i > 0 && i <= 0x3FF) {
        return &item_object_sbss_002022B0[i];
    }
    return NULL;
}

ItemDefinition *Item_GetTable(void) {
    return (ItemDefinition *)(*(s32 *)&item_object_sbss_002022B0);
}

#define B(d, s) M2C_FIELD(p, u8 *, d) = M2C_FIELD(e, u8 *, s)
#define H(d, s) M2C_FIELD(p, u16 *, d) = M2C_FIELD(e, u16 *, s)

static inline u8 *lookup(s16 id) {
    if (((u8 *)item_object_sbss_002022B0) != NULL && id > 0 && id < 0x400) {
        return ((u8 *)item_object_sbss_002022B0) + id * 0x90;
    }
    return NULL;
}

void Item_LoadTables(s8 *arg0) {
    u32 sz;
    Hdr **hdr;
    Hdr *t0;
    s8 *e;
    u32 i;
    u8 *p;
    s16 id;

    sz = 0;
    Arc_LoadFile(0x0DBC359C, arg0, &hdr, &sz);
    t0 = *hdr;
    e = (s8 *)(t0 + 1);
    for (i = 0; i < t0->count; i++, e += 0x40) {
        p = lookup(M2C_FIELD(e, s16 *, 0));
        if (p != NULL) {
            switch (M2C_FIELD(p, u16 *, 0xA)) {
            case 0:
                break;
            case 1:
                H(4, 2);
                B(6, 8);
                B(7, 0x3D);
                B(0x22, 4);
                B(0x23, 5);
                B(0x24, 6);
                B(0x25, 7);
                B(0x26, 0x10);
                B(0x27, 0x11);
                B(0x28, 0x12);
                B(0x29, 0x13);
                B(0x2A, 0x14);
                B(0x2B, 0x15);
                H(0x2C, 0x18);
                H(0x2E, 0x1A);
                H(0x30, 0x1C);
                H(0x32, 0x1E);
                H(0x34, 0x20);
                H(0x36, 0x22);
                H(0x38, 0x24);
                H(0x3A, 0x26);
                B(0x3C, 9);
                B(0x3D, 0xC);
                B(0x3E, 0xA);
                B(0x3F, 0xB);
                B(0x44, 0x28);
                B(0x45, 0x29);
                B(0x46, 0x2A);
                B(0x47, 0x2B);
                B(0x48, 0x2C);
                B(0x49, 0x2D);
                H(0x4A, 0x30);
                H(0x4C, 0x32);
                H(0x4E, 0x34);
                H(0x50, 0x36);
                H(0x52, 0x38);
                H(0x54, 0x3A);
                B(0x56, 0xD);
                H(0x42, 0xE);
                B(0x57, 0x3C);
                if (p[0x57] == 0) {
                    p[0x57] = 1;
                }
                break;
            case 2:
                H(4, 2);
                B(6, 8);
                B(7, 0x3D);
                B(0x22, 4);
                B(0x23, 5);
                B(0x24, 6);
                B(0x25, 7);
                H(0x26, 0x18);
                H(0x28, 0x1A);
                B(0x2A, 0x10);
                B(0x2B, 0x11);
                B(0x2C, 0x12);
                B(0x2D, 0x13);
                B(0x2E, 0x14);
                B(0x2F, 0x15);
                H(0x30, 0x1C);
                H(0x32, 0x1E);
                H(0x34, 0x20);
                H(0x36, 0x22);
                H(0x38, 0x24);
                H(0x3A, 0x26);
                B(0x3C, 9);
                B(0x3D, 0xC);
                B(0x3E, 0xA);
                B(0x3F, 0xB);
                break;
            }
        }
    }
}

s32 Item_LoadTableB(s8 *a) {
    s32 sz;
    u32 **h;
    u32 *p;
    s32 q;

    Arc_LoadFile(0x48F91304, a, &h, &sz);
    p = *h;
    switch (p[0]) {
    case 0x4D505449:
        q = (s32)p + 0x10;
        item_object_sbss_002022B0 = (u8 *)(q + 0x10 + ((*(u32 *)(q + 0xC) + 0xF) & ~0xF));
        break;
    }
    return 0;
}

/* .data */
Vec item_object_spawn_data_001F3820 = { 1.0f, 1.0f, 1.0f, 1.0f };
Vec item_object_spawn_data_001F3830 = { 1.0f, 1.0f, 1.0f, 1.0f };
/* .bss */
volatile U_SpawnLists item_object_spawn_bss_004AC5A0;
