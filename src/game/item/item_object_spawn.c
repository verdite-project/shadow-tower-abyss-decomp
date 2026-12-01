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
    Vec m[4];
} Rec40;

typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec_ItemObj_Drop;
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 4;
    u8 b6 : 1;
    u8 b7 : 1;
} BF;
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
    s32 a;
    u32 count;
    s32 b;
    s32 c;
} Hdr;
extern Obj3D *item_object_sbss_00202288;
extern f32 matrix_from_data_001F2170[0x10];
extern s32 map_sbss_00201E80;
extern Vec item_object_spawn_data_001F3820;
extern Vec item_object_spawn_data_001F3830;
/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
Obj3D item_object_spawn_bss_004AC630[4];
/* .bss */
volatile U_SpawnLists item_object_spawn_bss_004AC5A0;
s32 item_object_spawn_sbss_0020228C;
Obj3D *item_object_sbss_00202288;
extern s16 D_004AC5A4[];
/* Keep both banks in the same .bss block as their header when the data
 * moves into this unit. CodeWarrior emits .bss definitions in reverse. */
extern Obj3D *D_004AC5A8[][16];
extern volatile U_SpawnLists item_object_spawn_bss_004AC5A0;
extern s32 item_object_sbss_00202290;
extern s16 D_004AC5A2[];
extern s16 D_004AC5A6[];
extern s32 *item_object_bss_004B4B80[];
void ItemObj_ClearTables(void);
s32 ItemObj_FindGround(s32 *, Vec_ItemObj_Drop *, f32 *);
void Mdl_DestroyInstance(s32, s32 **);
void Pool_Free(void *, void *);
void Task_Register(void (*)());
void Arc_LoadFile(s32, s8 *, s8 ***, u32 *);
Obj3D *ItemObj_SpawnAt(s16 id, f32 *a, f32 *b) {
    Obj3D *s = 0;
    ItemDefinition *t = item_object_sbss_002022B0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (item_object_spawn_bss_004AC630[i].item_id == -1) {
            s = &item_object_spawn_bss_004AC630[i];
            break;
        }
    }
    if (s == 0) {
        return 0;
    }
    s->item_id = id;
    s->unk_AE = -1;
    s->unk_A6 = 0x19;
    s->unk_A7 = -1;
    s->unk_A8.f.b0 = 0;
    s->unk_A8.f.b1 = 0;
    s->unk_A8.f.b2 = 1;
    s->draw_mode.w = t[id].unk_10;
    s->alpha = 1.0f;
    sceVu0CopyVector(&s->pos, a);
    sceVu0CopyVector(&s->rot, b);
    s->scale.z = 1.0f;
    s->scale.y = 1.0f;
    s->scale.x = 1.0f;
    s->scale.w = 0.0f;
    Mtx_Compose(s, a, b, &t[id].model_scale);
    if (item_object_sbss_00202288 == 0) {
        item_object_sbss_00202288 = s;
    }
    return s;
}

Obj3D *ItemObj_Spawn(s16 id) {
    Obj3D *s = 0;
    ItemDefinition *t = item_object_sbss_002022B0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (item_object_spawn_bss_004AC630[i].item_id == -1) {
            s = &item_object_spawn_bss_004AC630[i];
            break;
        }
    }
    if (s == 0) {
        return 0;
    }
    s->item_id = id;
    s->unk_AE = -1;
    s->unk_A6 = -1;
    s->unk_A7 = -1;
    s->unk_A8.f.b0 = 0;
    s->unk_A8.f.b1 = 0;
    s->unk_A8.f.b2 = 1;
    s->draw_mode.w = t[id].unk_10;
    s->alpha = 1.0f;
    sceVu0CopyMatrix(s, matrix_from_data_001F2170);
    if (item_object_sbss_00202288 == 0) {
        item_object_sbss_00202288 = s;
    }
    return s;
}

static inline void upd(Obj3D *n) {
    ItemDefinition *tbl = item_object_sbss_002022B0;

    if (n != NULL && n->item_id != -1) {
        if (((u64)((s64)n->unk_A9.b << 0x3E) >> 0x3F) != 0) {
            Mtx_Compose(n, &n->pos, &n->rot, &n->scale);
        } else {
            Mtx tmp;
            ItemDefinition *e = &tbl[n->item_id];

            Mtx_Compose(&tmp, &e->model_pos, &e->model_rot, &e->model_scale);
            Mtx_Compose(n, &n->pos, &n->rot, &n->scale);
            sceVu0MulMatrix(n, n, &tmp);
        }
        sceVu0AddVector(&n->m.m[3], &n->m.m[3], &n->offset);
    }
}

Obj3D *ItemObj_Drop(
        MapObjArea **owner, s16 id, Vec_ItemObj_Drop *a, Vec_ItemObj_Drop *b, s32 ground, s32 rel) {
    Vec_ItemObj_Drop c;
    ItemDefinition *t;
    Obj3D *s;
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
    s->item_id = id;
    s->unk_AA = 0;
    s->unk_AE = -1;
    s->unk_A6 = 0x19;
    s->unk_A7 = -1;
    s->unk_AC = 0;
    s->unk_A8.f.b0 = 0;
    s->unk_A8.f.b1 = 0;
    s->unk_A8.f.b6 = ground;
    s->draw_mode.w = t[id].unk_10;
    s->area = owner;
    s->alpha = 1.0f;
    sceVu0CopyVector(&s->pos, a);
    sceVu0CopyVector(&s->rot, b);
    s->rot.z = 0.0f;
    s->rot.x = 0.0f;
    sceVu0CopyVector(&s->scale, &c);
    if (owner != 0) {
        Map_CopyOrigin(*owner, &s->offset);
        if (rel != 0) {
            sceVu0SubVector(&s->pos, &s->pos, &s->offset);
        }
    }
    upd(s);
    if (ground != 0) {
        if (ItemObj_FindGround(owner, &s->m.m[3], &s->unk_B0) == 0) {
            s->item_id = -1;
            *(s16 *)&s->unk_A8 = 0;
            s->draw_mode.w = 0;
            s->area = 0;
            return 0;
        }
        s->unk_B0 -= s->offset.y;
    }
    D_004AC5A8[side][D_004AC5A4[side]++] = s;
    ItemObj_SaveState();
    if (item_object_sbss_00202288 == 0) {
        item_object_sbss_00202288 = s;
    }
    return s;
}

static inline void update_ItemObj_Drop(Obj3D *o) {
    Mtx m;
    ItemDefinition *e;
    ItemDefinition *ents = item_object_sbss_002022B0;

    if (o == NULL) {
        return;
    }
    if (o->item_id == -1) {
        return;
    }
    if (o->unk_A9.f.b1) {
        Mtx_Compose(o, &o->pos, &o->rot, &o->scale);
    } else {
        e = &ents[o->item_id];
        Mtx_Compose(&m, &e->model_pos, &e->model_rot, &e->model_scale);
        Mtx_Compose(o, &o->pos, &o->rot, &o->scale);
        sceVu0MulMatrix(o, o, &m);
    }
    sceVu0AddVector(&o->m.m[3], &o->m.m[3], &o->offset);
}

Obj3D *ItemObj_SpawnThrown(
        MapObjArea **arg0, s16 id, Vec_ItemObj_Drop *a, Vec_ItemObj_Drop *b, Vec_ItemObj_Drop *d) {
    ItemDefinition *ents;
    s32 side;
    Obj3D *o;
    s32 k;
    Vec_ItemObj_Drop c;

    ents = item_object_sbss_002022B0;
    c = (*(Vec_ItemObj_Drop *)&item_object_spawn_data_001F3820);
    side = -1;
    if ((MapObjArea **)(&map_sbss_00201E80)[2] == player_sbss_002022BC) {
        side = 0;
    }
    if ((MapObjArea **)(&map_sbss_00201E80)[3] == player_sbss_002022BC) {
        side = 1;
    }
    k = !side;
    o = ItemObj_AllocSlot(id, k);
    if (o == NULL) {
        return NULL;
    }
    o->item_id = id;
    o->unk_AA = 0;
    o->unk_AE = -1;
    o->unk_A6 = 0x19;
    o->unk_A7 = -1;
    o->unk_AC = 0;
    o->unk_A8.f.b0 = 0;
    o->unk_A8.f.b1 = 0;
    o->unk_A8.f.b6 = 0;
    o->draw_mode.w = ents[id].unk_10;
    o->area = arg0;
    o->alpha = 1.0f;
    sceVu0CopyVector(&o->pos, a);
    sceVu0CopyVector(&o->rot, b);
    sceVu0CopyVector(&o->scale, &c);
    sceVu0CopyVector(&o->offset, d);
    update_ItemObj_Drop(o);
    D_004AC5A8[k][D_004AC5A4[k]++] = o;
    if (item_object_sbss_00202288 == NULL) {
        item_object_sbss_00202288 = o;
    }
    return o;
}

Vec D_001F3810 = { 1.0f, 1.0f, 1.0f, 1.0f };

static inline void update_ItemObj_SpawnFromMap(Obj3D *o) {
    Rec40 m;
    ItemDefinition *e;
    ItemDefinition *ents = item_object_sbss_002022B0;

    if (o == NULL) {
        return;
    }
    if (o->item_id == -1) {
        return;
    }
    if (o->unk_A9.f.b1) {
        Mtx_Compose(o, &o->pos, &o->rot, &o->scale);
    } else {
        e = &ents[o->item_id];
        Mtx_Compose(&m, &e->model_pos, &e->model_rot, &e->model_scale);
        Mtx_Compose(o, &o->pos, &o->rot, &o->scale);
        sceVu0MulMatrix(o, o, &m);
    }
    sceVu0AddVector(&o->m.m[3], &o->m.m[3], &o->offset);
}

Obj3D *ItemObj_SpawnFromMap(MapObjArea **arg0, s16 id, Vec *a, Vec *b, s16 arg4) {
    ItemDefinition *ents;
    s32 side;
    Obj3D *o;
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
    if (o->item_id != -1) {
        ItemObj_Free(o);
    }
    o->item_id = id;
    o->unk_AA = 0;
    o->unk_AE = -1;
    o->unk_A6 = 0x19;
    o->unk_A7 = -1;
    o->unk_AC = arg4;
    o->unk_A8.f.b0 = 0;
    o->unk_A8.f.b1 = 0;
    o->unk_A9.f.b2 = 1;
    o->draw_mode.w = ents[id].unk_10;
    o->area = arg0;
    o->alpha = 1.0f;
    o->unk_A4 = 0x2D;
    sceVu0CopyVector(&o->pos, a);
    sceVu0CopyVector(&o->rot, b);
    o->rot.z = 0.0f;
    o->rot.x = 0.0f;
    sceVu0CopyVector(&o->scale, &c);
    if (arg0 != NULL) {
        Map_CopyOrigin(*arg0, &o->offset);
    }
    update_ItemObj_SpawnFromMap(o);
    (*cnt)++;
    if (item_object_sbss_00202288 == NULL) {
        item_object_sbss_00202288 = o;
    }
    return o;
}

static inline void update_ItemObj_SpawnFromSource(Obj3D *o) {
    Rec40 m;
    ItemDefinition *e;
    ItemDefinition *ents = item_object_sbss_002022B0;

    if (o == NULL) {
        return;
    }
    if (o->item_id == -1) {
        return;
    }
    if (o->unk_A9.f.b1) {
        Mtx_Compose(o, &o->pos, &o->rot, &o->scale);
    } else {
        e = &ents[o->item_id];
        Mtx_Compose(&m, &e->model_pos, &e->model_rot, &e->model_scale);
        Mtx_Compose(o, &o->pos, &o->rot, &o->scale);
        sceVu0MulMatrix(o, o, &m);
    }
    sceVu0AddVector(&o->m.m[3], &o->m.m[3], &o->offset);
}

Obj3D *ItemObj_SpawnFromSource(MapObjArea **arg0, Src *arg1, u16 arg2, Vec *arg3) {
    ItemDefinition *ents;
    s32 side;
    s32 k;
    Obj3D *o;

    ents = item_object_sbss_002022B0;
    side = -1;
    if ((MapObjArea **)(&map_sbss_00201E80)[2] == player_sbss_002022BC) {
        side = 0;
    }
    if ((MapObjArea **)(&map_sbss_00201E80)[3] == player_sbss_002022BC) {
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
    if (o->item_id != -1) {
        ItemObj_Free(o);
    }
    o->item_id = arg1->f18;
    o->unk_AA = arg1->f1C;
    o->unk_AE = arg1->f22;
    o->unk_A6 = 0x19;
    o->unk_A7 = -1;
    o->unk_AC = arg2;
    o->unk_A8.f.b0 = 0;
    o->unk_A8.f.b1 = 0;
    o->unk_A9.f.b1 = arg1->b1;
    o->draw_mode.w = ents[arg1->f18].unk_10;
    o->area = arg0;
    o->alpha = 1.0f;
    Map_DecodeTransform(arg1, &o->pos, &o->rot, &o->scale);
    sceVu0CopyVector(&o->offset, arg3);
    update_ItemObj_SpawnFromSource(o);
    if (item_object_sbss_00202288 == NULL) {
        item_object_sbss_00202288 = o;
    }
    return o;
}

void ItemObj_PickUp(Obj3D *o) {
    if (o->pool == 0) {
        s32 *p = *o->area;

        if (o->unk_A9.f.b2) {
            MapState_SetField(*p, o->unk_AC, MapState_GetField(*p, o->unk_AC) | 2);
        } else {
            MapState_SetBit(*p, o->unk_AC);
        }
    }
    ItemObj_Free(o);
    if (o->pool == 1) {
        ItemObj_SaveState();
    }
}

void ItemObj_Free(Obj3D *o) {
    s32 t;
    s32 k;

    if (o == 0) {
        return;
    }
    if (o->item_id == -1) {
        return;
    }
    if (o == item_object_sbss_00202288) {
        item_object_spawn_sbss_0020228C = 1;
    }
    if (o->unk_A8.b & 1) {
        if (o->sfx != 0) {
            Sfx_Release(o->sfx);
        }
        if (o->sfx_weapon != 0) {
            Sfx_Release(o->sfx_weapon);
        }
        for (k = 0; k < 4; k++) {
            if (o->sfx_armour[k / 2][k % 2] != 0) {
                Sfx_Release(o->sfx_armour[k / 2][k % 2]);
            }
        }
        Mdl_DestroyInstance(item_object_sbss_002022A0, o->mdl);
        o->mdl = 0;
    }
    o->item_id = -1;
    o->flags = 0;
    switch (o->pool) {
    case 0:
        memset(o, 0, sizeof(Obj3D));
        o->item_id = -1;
        o->pool = 0;
        break;
    case 1:
        memset(o, 0, sizeof(Obj3D));
        o->item_id = -1;
        o->pool = 1;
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
        memset(o, 0, sizeof(Obj3D));
        o->item_id = -1;
        o->pool = 2;
        break;
    }
    o->alpha = 1.0f;
    o->unk_AE = -1;
    o->unk_A7 = -1;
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
    s32 i;

    if (*item_object_bss_004B4B80 != 0) {
        Pool_Free((void *)item_object_sbss_00202290, (void *)*item_object_bss_004B4B80);
    }
    if (*item_object_bss_004B4B74 != 0) {
        Task_RunWrap(*item_object_bss_004B4B74);
        *item_object_bss_004B4B74 = 0;
    }
    *item_object_bss_004B4B80 = 0;
    *item_object_bss_004B4B74 = 0;
    item_object_sbss_00202288 = 0;
    *item_object_bss_004B4B70 = 0;
    item_object_spawn_sbss_0020228C = 0;
    *item_object_bss_004B4B88 = 0;
    for (i = 0; i < 64; i++) {
        ItemObj_Free(&item_object_bss_004AE370[0][i]);
        ItemObj_Free(&item_object_bss_004AE370[1][i]);
    }
    for (i = 0; i < 16; i++) {
        ItemObj_Free(&item_object_bss_004AC970[0][i]);
        ItemObj_Free(&item_object_bss_004AC970[1][i]);
    }
    for (i = 0; i < 4; i++) {
        ItemObj_Free(&item_object_spawn_bss_004AC630[i]);
    }
    item_object_spawn_bss_004AC5A0.raw[0] = 0;
    *D_004AC5A2 = 0;
    *D_004AC5A4 = 0;
    *D_004AC5A6 = 0;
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
    e->item_id = -1;
    e->pool = t;
    e->alpha = 1.0f;
    e->unk_AE = -1;
    e->unk_A7 = -1;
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

ItemDefinition *Item_GetData(s16 i) {
    if (item_object_sbss_002022B0 && i > 0 && i <= 0x3FF) {
        return &item_object_sbss_002022B0[i];
    }
    return NULL;
}

ItemDefinition *Item_GetTable(void) {
    return item_object_sbss_002022B0;
}

static inline ItemDefinition *lookup(s16 id) {
    if (item_object_sbss_002022B0 != NULL && id > 0 && id < 0x400) {
        return &item_object_sbss_002022B0[id];
    }
    return NULL;
}

void Item_LoadTables(s8 *arg0) {
    u32 sz;
    Hdr **hdr;
    Hdr *t0;
    ItemOverlay *e;
    u32 i;
    ItemDefinition *p;
    s16 id;

    sz = 0;
    Arc_LoadFile(0x0DBC359C, arg0, &hdr, &sz);
    t0 = *hdr;
    e = (ItemOverlay *)(t0 + 1);
    for (i = 0; i < t0->count; i++, e++) {
        p = lookup(e->id);
        if (p != NULL) {
            switch (p->category) {
            case 0:
                break;
            case 1:
                p->weight = e->weight;
                p->unk_06 = e->unk_08;
                p->unk_07 = e->unk_3D;
                p->effect_id[0] = e->effect_id[0];
                p->effect_id[1] = e->effect_id[1];
                p->effect_value[0] = e->effect_value[0];
                p->effect_value[1] = e->effect_value[1];
                p->armour.resist[0] = e->status[0];
                p->armour.resist[1] = e->status[1];
                p->armour.resist[2] = e->status[2];
                p->armour.resist[3] = e->status[3];
                p->armour.resist[4] = e->status[4];
                p->armour.resist[5] = e->status[5];
                p->armour.stat_bonus[0] = e->unk_18[0];
                p->armour.stat_bonus[1] = e->unk_18[1];
                p->armour.stat_bonus[2] = e->unk_18[2];
                p->armour.stat_bonus[3] = e->unk_18[3];
                p->armour.stat_bonus[4] = e->unk_18[4];
                p->armour.stat_bonus[5] = e->unk_18[5];
                p->armour.stat_bonus[6] = e->unk_18[6];
                p->armour.stat_bonus[7] = e->unk_18[7];
                p->max_durability = e->max_durability;
                p->unk_3D = e->unk_0C;
                p->wear_divisor = e->wear_divisor;
                p->magazine_size = e->magazine_size;
                p->armour_ex.spell_inflict[0] = e->spell_inflict[0];
                p->armour_ex.spell_inflict[1] = e->spell_inflict[1];
                p->armour_ex.spell_inflict[2] = e->spell_inflict[2];
                p->armour_ex.spell_inflict[3] = e->spell_inflict[3];
                p->armour_ex.spell_inflict[4] = e->spell_inflict[4];
                p->armour_ex.spell_inflict[5] = e->spell_inflict[5];
                p->armour_ex.defense[0] = e->defense[0];
                p->armour_ex.defense[1] = e->defense[1];
                p->armour_ex.defense[2] = e->defense[2];
                p->armour_ex.defense[3] = e->defense[3];
                p->armour_ex.defense[4] = e->defense[4];
                p->armour_ex.defense[5] = e->defense[5];
                p->armour_ex.cast_delay = e->cast_delay;
                p->armour_ex.mp_cost = e->mp_cost;
                p->armour_ex.unk_57 = e->unk_3C;
                if (p->armour_ex.unk_57 == 0) {
                    p->armour_ex.unk_57 = 1;
                }
                break;
            case 2:
                p->weight = e->weight;
                p->unk_06 = e->unk_08;
                p->unk_07 = e->unk_3D;
                p->effect_id[0] = e->effect_id[0];
                p->effect_id[1] = e->effect_id[1];
                p->effect_value[0] = e->effect_value[0];
                p->effect_value[1] = e->effect_value[1];
                p->weapon.unk_26 = e->unk_18[0];
                p->weapon.unk_28 = e->unk_18[1];
                p->weapon.inflict[0] = e->status[0];
                p->weapon.inflict[1] = e->status[1];
                p->weapon.inflict[2] = e->status[2];
                p->weapon.inflict[3] = e->status[3];
                p->weapon.inflict[4] = e->status[4];
                p->weapon.inflict[5] = e->status[5];
                p->weapon.attack[0] = e->unk_18[2];
                p->weapon.attack[1] = e->unk_18[3];
                p->weapon.attack[2] = e->unk_18[4];
                p->weapon.attack[3] = e->unk_18[5];
                p->weapon.attack[4] = e->unk_18[6];
                p->weapon.attack[5] = e->unk_18[7];
                p->max_durability = e->max_durability;
                p->unk_3D = e->unk_0C;
                p->wear_divisor = e->wear_divisor;
                p->magazine_size = e->magazine_size;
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
        item_object_sbss_002022B0 =
                (ItemDefinition *)(q + 0x10 + ((*(u32 *)(q + 0xC) + 0xF) & ~0xF));
        break;
    }
    return 0;
}

/* .data */
Vec item_object_spawn_data_001F3820 = { 1.0f, 1.0f, 1.0f, 1.0f };
Vec item_object_spawn_data_001F3830 = { 1.0f, 1.0f, 1.0f, 1.0f };
