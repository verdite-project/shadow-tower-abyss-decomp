#include "game/item.h"
#include "game/save.h"
#include "sdk/string.h"
#include "game/map.h"
#include "game/effect.h"
#include "game/file_hash.h"
#include "game/item_id.h"

/* The item overlay file Item_LoadTables reads: a header, then count ItemOverlay records. */
typedef struct {
    s32 unk_00;
    u32 count;
    s32 unk_08;
    s32 unk_0C;
} ItemOverlayFile;

ItemDefinition *item_defs;
s32 item_object_unused_e;
s32 item_object_unused_d;
Obj3D *item_event_obj;
MdlPool *item_mdl_pool;
s32 item_object_unused_c;
s32 item_object_unused_b;
s32 item_object_unused_a;
MemPool *item_mem_pool;
s32 item_mdl_cancel;
Obj3D *item_mdl_pending;
Vec item_spawn_from_map_ones = { 1.0f, 1.0f, 1.0f, 1.0f };
Vec item_thrown_scale = { 1.0f, 1.0f, 1.0f, 1.0f };
Vec item_drop_scale = { 1.0f, 1.0f, 1.0f, 1.0f };

static void ItemObj_ClearTables(void);

Obj3D *ItemObj_SpawnAt(s16 id, Vec *pos, Vec *rot) {
    Obj3D *o = 0;
    ItemDefinition *defs = item_defs;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (item_mdl_objs[i].item_id == -1) {
            o = &item_mdl_objs[i];
            break;
        }
    }

    if (o == 0) {
        return 0;
    }

    o->item_id = id;
    o->visibility_bit = -1;
    o->light_index = 0x19;
    o->fog_id = -1;
    o->state.f.loaded = 0;
    o->state.f.loading = 0;
    o->state.f.first_person = 1;
    o->draw_mode.w = defs[id].draw_mode.w;
    o->alpha = 1.0f;
    sceVu0CopyVector(&o->pos, pos);
    sceVu0CopyVector(&o->rot, rot);
    o->scale.z = 1.0f;
    o->scale.y = 1.0f;
    o->scale.x = 1.0f;
    o->scale.w = 0.0f;
    Mtx_Compose((Mtx *)o, pos, rot, &defs[id].model_scale);
    if (item_mdl_pending == 0) {
        item_mdl_pending = o;
    }

    return o;
}

Obj3D *ItemObj_Spawn(s16 id) {
    Obj3D *o = 0;
    ItemDefinition *defs = item_defs;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (item_mdl_objs[i].item_id == -1) {
            o = &item_mdl_objs[i];
            break;
        }
    }

    if (o == 0) {
        return 0;
    }

    o->item_id = id;
    o->visibility_bit = -1;
    o->light_index = -1;
    o->fog_id = -1;
    o->state.f.loaded = 0;
    o->state.f.loading = 0;
    o->state.f.first_person = 1;
    o->draw_mode.w = defs[id].draw_mode.w;
    o->alpha = 1.0f;
    sceVu0CopyMatrix((Mtx *)o, &mtx_identity);
    if (item_mdl_pending == 0) {
        item_mdl_pending = o;
    }

    return o;
}

static inline void ItemObj_UpdateMatrixB(Obj3D *o) {
    ItemDefinition *defs = item_defs;

    if (o != NULL && o->item_id != -1) {
        if (o->opts.f.own_transform) {
            Mtx_Compose((Mtx *)o, &o->pos, &o->rot, &o->scale);
        } else {
            Mtx local;
            ItemDefinition *def = &defs[o->item_id];

            Mtx_Compose(&local, &def->model_pos, &def->model_rot, &def->model_scale);
            Mtx_Compose((Mtx *)o, &o->pos, &o->rot, &o->scale);
            sceVu0MulMatrix((Mtx *)o, (Mtx *)o, &local);
        }

        sceVu0AddVector(&o->m.m[3], &o->m.m[3], &o->offset);
    }
}

Obj3D *ItemObj_Drop(MapObjArea **owner, s16 id, Vec *pos, Vec *rot, s32 ground, s32 rel) {
    Vec scale;
    ItemDefinition *defs;
    Obj3D *o;
    s32 side;

    defs = item_defs;
    scale = item_drop_scale;
    side = -1;
    if (map_areas[0] == owner) {
        side = 0;
    }

    if (map_areas[1] == owner) {
        side = 1;
    }

    o = ItemObj_AllocSlot(id, side);
    if (o == 0) {
        return 0;
    }

    o->item_id = id;
    o->map_item_id = 0;
    o->visibility_bit = -1;
    o->light_index = 0x19;
    o->fog_id = -1;
    o->slot = 0;
    o->state.f.loaded = 0;
    o->state.f.loading = 0;
    o->state.f.falling = ground;
    o->draw_mode.w = defs[id].draw_mode.w;
    o->area = owner;
    o->alpha = 1.0f;
    sceVu0CopyVector(&o->pos, pos);
    sceVu0CopyVector(&o->rot, rot);
    o->rot.z = 0.0f;
    o->rot.x = 0.0f;
    sceVu0CopyVector(&o->scale, &scale);
    if (owner != 0) {
        Map_CopyOrigin(*owner, &o->offset);
        if (rel != 0) {
            sceVu0SubVector(&o->pos, &o->pos, &o->offset);
        }
    }

    ItemObj_UpdateMatrixB(o);
    if (ground != 0) {
        if (ItemObj_FindGround(owner, &o->m.m[3], &o->ground_y) == 0) {
            o->item_id = -1;
            *(s16 *)&o->state = 0;
            o->draw_mode.w = 0;
            o->area = 0;

            return 0;
        }

        o->ground_y -= o->offset.y;
    }

    item_spawn_lists.list[side][item_spawn_lists.count[side]++] = o;
    ItemObj_SaveState();
    if (item_mdl_pending == 0) {
        item_mdl_pending = o;
    }

    return o;
}

static inline void ItemObj_UpdateMatrix(Obj3D *o) {
    Mtx local;
    ItemDefinition *def;
    ItemDefinition *defs = item_defs;

    if (o == NULL) {
        return;
    }

    if (o->item_id == -1) {
        return;
    }

    if (o->opts.f.own_transform) {
        Mtx_Compose((Mtx *)o, &o->pos, &o->rot, &o->scale);
    } else {
        def = &defs[o->item_id];
        Mtx_Compose(&local, &def->model_pos, &def->model_rot, &def->model_scale);
        Mtx_Compose((Mtx *)o, &o->pos, &o->rot, &o->scale);
        sceVu0MulMatrix((Mtx *)o, (Mtx *)o, &local);
    }

    sceVu0AddVector(&o->m.m[3], &o->m.m[3], &o->offset);
}

Obj3D *ItemObj_SpawnThrown(MapObjArea **area, s16 id, Vec *pos, Vec *rot, Vec *offset) {
    ItemDefinition *defs;
    s32 side;
    Obj3D *o;
    s32 bank;
    Vec scale;

    defs = item_defs;
    scale = item_thrown_scale;
    side = -1;
    if (map_areas[0] == player_map_area) {
        side = 0;
    }

    if (map_areas[1] == player_map_area) {
        side = 1;
    }

    bank = !side;
    o = ItemObj_AllocSlot(id, bank);
    if (o == NULL) {
        return NULL;
    }

    o->item_id = id;
    o->map_item_id = 0;
    o->visibility_bit = -1;
    o->light_index = 0x19;
    o->fog_id = -1;
    o->slot = 0;
    o->state.f.loaded = 0;
    o->state.f.loading = 0;
    o->state.f.falling = 0;
    o->draw_mode.w = defs[id].draw_mode.w;
    o->area = area;
    o->alpha = 1.0f;
    sceVu0CopyVector(&o->pos, pos);
    sceVu0CopyVector(&o->rot, rot);
    sceVu0CopyVector(&o->scale, &scale);
    sceVu0CopyVector(&o->offset, offset);
    ItemObj_UpdateMatrix(o);
    item_spawn_lists.list[bank][item_spawn_lists.count[bank]++] = o;
    if (item_mdl_pending == NULL) {
        item_mdl_pending = o;
    }

    return o;
}

Obj3D *ItemObj_SpawnFromMap(MapObjArea **area, s16 id, Vec *pos, Vec *rot, s16 slot) {
    ItemDefinition *defs;
    s32 side;
    Obj3D *o;
    /* volatile: retail reloads every member read through this pointer. */
    volatile s16 *used;
    Vec scale;

    defs = item_defs;
    scale = item_spawn_from_map_ones;
    side = -1;
    if (map_areas[0] == area) {
        side = 0;
    }

    if (map_areas[1] == area) {
        side = 1;
    }

    used = &item_spawn_lists.pool_used[side];
    if (!(*used < 0x40)) {
        return NULL;
    }

    o = &item_objs_map[side][*used];
    if (o->item_id != -1) {
        ItemObj_Free(o);
    }

    o->item_id = id;
    o->map_item_id = 0;
    o->visibility_bit = -1;
    o->light_index = 0x19;
    o->fog_id = -1;
    o->slot = slot;
    o->state.f.loaded = 0;
    o->state.f.loading = 0;
    o->opts.f.spawned = 1;
    o->draw_mode.w = defs[id].draw_mode.w;
    o->area = area;
    o->alpha = 1.0f;
    o->pick_delay = 0x2D;
    sceVu0CopyVector(&o->pos, pos);
    sceVu0CopyVector(&o->rot, rot);
    o->rot.z = 0.0f;
    o->rot.x = 0.0f;
    sceVu0CopyVector(&o->scale, &scale);
    if (area != NULL) {
        Map_CopyOrigin(*area, &o->offset);
    }

    ItemObj_UpdateMatrix(o);
    (*used)++;
    if (item_mdl_pending == NULL) {
        item_mdl_pending = o;
    }

    return o;
}

Obj3D *ItemObj_SpawnFromSource(MapObjArea **area, MapItem *item, u16 slot, Vec *offset) {
    ItemDefinition *defs;
    s32 side;
    s32 bank;
    Obj3D *o;

    defs = item_defs;
    side = -1;
    if (map_areas[0] == player_map_area) {
        side = 0;
    }

    if (map_areas[1] == player_map_area) {
        side = 1;
    }

    bank = !side;
    if (slot >= 64) {
        return NULL;
    }

    if (slot >= item_spawn_lists.pool_used[bank]) {
        item_spawn_lists.pool_used[bank] = slot + 1;
    }

    o = &item_objs_map[bank][slot];
    if (o->item_id != -1) {
        ItemObj_Free(o);
    }

    o->item_id = item->item_id;
    o->map_item_id = item->id;
    o->visibility_bit = item->visibility_bit;
    o->light_index = 0x19;
    o->fog_id = -1;
    o->slot = slot;
    o->state.f.loaded = 0;
    o->state.f.loading = 0;
    o->opts.f.own_transform = item->own_transform;
    o->draw_mode.w = defs[item->item_id].draw_mode.w;
    o->area = area;
    o->alpha = 1.0f;
    Map_DecodeTransform((MapTransform *)item, &o->pos, &o->rot, &o->scale);
    sceVu0CopyVector(&o->offset, offset);
    ItemObj_UpdateMatrix(o);
    if (item_mdl_pending == NULL) {
        item_mdl_pending = o;
    }

    return o;
}

void ItemObj_PickUp(Obj3D *o) {
    if (o->pool == ITEM_OBJ_POOL_MAP) {
        s32 *area = (s32 *)*o->area;

        if (o->opts.f.spawned) {
            MapState_SetField(*area, o->slot, MapState_GetField(*area, o->slot) | 2);
        } else {
            MapState_SetBit(*area, o->slot);
        }
    }

    ItemObj_Free(o);
    if (o->pool == ITEM_OBJ_POOL_DROPPED) {
        ItemObj_SaveState();
    }
}

void ItemObj_Free(Obj3D *o) {
    s32 bank;
    s32 k;

    if (o == 0) {
        return;
    }

    if (o->item_id == -1) {
        return;
    }

    if (o == item_mdl_pending) {
        item_mdl_cancel = 1;
    }

    if (o->state.f.loaded) {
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

        Mdl_DestroyInstance(item_mdl_pool, o->mdl);
        o->mdl = 0;
    }

    o->item_id = -1;
    o->flags = 0;
    switch (o->pool) {
    case ITEM_OBJ_POOL_MAP:
        memset(o, 0, sizeof(Obj3D));
        o->item_id = -1;
        o->pool = ITEM_OBJ_POOL_MAP;
        break;
    case ITEM_OBJ_POOL_DROPPED:
        memset(o, 0, sizeof(Obj3D));
        o->item_id = -1;
        o->pool = ITEM_OBJ_POOL_DROPPED;
        for (bank = 0; bank < 2; bank++) {
            for (k = 0; k < item_spawn_lists.count[bank]; k++) {
                if (item_spawn_lists.list[bank][k] == o) {
                    break;
                }
            }

            if (k >= item_spawn_lists.count[bank]) {
                continue;
            }

            goto cond;
body:
            item_spawn_lists.list[bank][k] = item_spawn_lists.list[bank][k + 1];
            k++;
cond:
            if (k < item_spawn_lists.count[bank] - 1) {
                goto body;
            }

            item_spawn_lists.count[bank]--;
            break;
        }

        break;
    case ITEM_OBJ_POOL_MODEL:
        memset(o, 0, sizeof(Obj3D));
        o->item_id = -1;
        o->pool = ITEM_OBJ_POOL_MODEL;
        break;
    }

    o->alpha = 1.0f;
    o->visibility_bit = -1;
    o->fog_id = -1;
}

void ItemObj_FreeOwned(MapObjArea **area) {
    s32 bank;
    s32 i;
    Obj3D *o;

    bank = -1;
    if (map_areas[0] == area) {
        bank = 0;
    }

    if (map_areas[1] == area) {
        bank = 1;
    }

    for (i = 0, o = item_objs_map[bank]; i < 64; i++, o++) {
        ItemObj_Free(o);
    }

    for (i = 0, o = item_objs_dropped[bank]; i < 16; i++, o++) {
        ItemObj_Free(o);
    }

    item_spawn_lists.pool_used[bank] = 0;
    item_spawn_lists.count[bank] = 0;
}

void ItemObj_FreeAll(void) {
    s32 i;

    if (item_mdl_load.buf != 0) {
        Pool_Free(item_mem_pool, item_mdl_load.buf);
    }

    if (item_mdl_load.task != 0) {
        Res_Free(item_mdl_load.task);
        item_mdl_load.task = 0;
    }

    item_mdl_load.buf = 0;
    item_mdl_load.task = 0;
    item_mdl_pending = 0;
    item_mdl_load.loaded = 0;
    item_mdl_cancel = 0;
    item_mdl_load.lz_started = 0;
    for (i = 0; i < 64; i++) {
        ItemObj_Free(&item_objs_map[0][i]);
        ItemObj_Free(&item_objs_map[1][i]);
    }

    for (i = 0; i < 16; i++) {
        ItemObj_Free(&item_objs_dropped[0][i]);
        ItemObj_Free(&item_objs_dropped[1][i]);
    }

    for (i = 0; i < 4; i++) {
        ItemObj_Free(&item_mdl_objs[i]);
    }

    item_spawn_lists.pool_used[0] = 0;
    item_spawn_lists.pool_used[1] = 0;
    item_spawn_lists.count[0] = 0;
    item_spawn_lists.count[1] = 0;
}

void ItemObj_SetPools(MemPool *pool, MdlPool *models) {
    item_mem_pool = pool;
    item_mdl_pool = models;
    ItemObj_ClearTables();
}

void ItemObj_Init(void) {
    ItemObj_ClearTables();
    memset(&item_mdl_load, 0, 0x1C);
    Res_RegisterPoller((void (*)(s32))ItemMdl_Update);
    if (item_mdl_load.buf != 0) {
        Pool_Free(item_mem_pool, item_mdl_load.buf);
    }

    if (item_mdl_load.task != 0) {
        Res_Free(item_mdl_load.task);
        item_mdl_load.task = 0;
    }

    item_mdl_load.buf = 0;
    item_mdl_pending = 0;
    item_mdl_load.task = 0;
    item_mdl_cancel = 0;
    item_mdl_load.loaded = 0;
    item_mdl_load.lz_started = 0;
}

static inline void ItemObj_InitSlot(Obj3D *o, s16 pool) {
    o->item_id = -1;
    o->pool = pool;
    o->alpha = 1.0f;
    o->visibility_bit = -1;
    o->fog_id = -1;
}

static void ItemObj_ClearTables(void) {
    u32 i;

    memset((void *)&item_spawn_lists, 0, sizeof(ItemSpawnLists));
    memset(item_objs_map, 0, sizeof(item_objs_map));
    memset(item_objs_dropped, 0, sizeof(item_objs_dropped));
    memset(item_mdl_objs, 0, sizeof(item_mdl_objs));
    for (i = 0; i < 64; i++) {
        ItemObj_InitSlot(&item_objs_map[0][i], ITEM_OBJ_POOL_MAP);
        ItemObj_InitSlot(&item_objs_map[1][i], ITEM_OBJ_POOL_MAP);
    }

    for (i = 0; i < 16; i++) {
        ItemObj_InitSlot(&item_objs_dropped[0][i], ITEM_OBJ_POOL_DROPPED);
        ItemObj_InitSlot(&item_objs_dropped[1][i], ITEM_OBJ_POOL_DROPPED);
    }

    ItemObj_InitSlot(&item_mdl_objs[0], ITEM_OBJ_POOL_MODEL);
    ItemObj_InitSlot(&item_mdl_objs[1], ITEM_OBJ_POOL_MODEL);
    ItemObj_InitSlot(&item_mdl_objs[2], ITEM_OBJ_POOL_MODEL);
    ItemObj_InitSlot(&item_mdl_objs[3], ITEM_OBJ_POOL_MODEL);
}

s32 Item_GetCategory(s32 item_id) {
    if ((item_id >= 0) && (item_id < ITEM_ARMOUR_FIRST)) {
        return ITEM_CATEGORY_CONSUMABLE;
    }

    if ((item_id >= ITEM_ARMOUR_FIRST) && (item_id < ITEM_LOW_SWORD)) {
        return ITEM_CATEGORY_ARMOUR;
    }

    if ((item_id >= ITEM_LOW_SWORD) && (item_id < ITEM_MAX)) {
        return ITEM_CATEGORY_WEAPON;
    }

    return ITEM_CATEGORY_NONE;
}

ItemDefinition *Item_GetData(s16 item_id) {
    if (item_defs && item_id > 0 && item_id < ITEM_MAX) {
        return &item_defs[item_id];
    }

    return NULL;
}

ItemDefinition *Item_GetTable(void) {
    return item_defs;
}

void Item_LoadTables(MemPool *pool) {
    u32 size;
    ItemOverlayFile **hdr;
    ItemOverlayFile *file;
    ItemOverlay *rec;
    u32 i;
    ItemDefinition *def;
    s16 unused_id;

    size = 0;
    Arc_LoadFile(FILE_ITEM_OVERLAY, pool, &hdr, &size);
    file = *hdr;
    rec = (ItemOverlay *)(file + 1);
    for (i = 0; i < file->count; i++, rec++) {
        def = Item_GetDataInline(rec->id);
        if (def != NULL) {
            switch (def->category) {
            case ITEM_CATEGORY_CONSUMABLE:
                break;
            case ITEM_CATEGORY_ARMOUR:
                def->weight = rec->weight;
                def->price = rec->price;
                def->sell_price = rec->sell_price;
                def->effect_id[0] = rec->effect_id[0];
                def->effect_id[1] = rec->effect_id[1];
                def->effect_value[0] = rec->effect_value[0];
                def->effect_value[1] = rec->effect_value[1];
                def->armour.resist[ITEM_STATUS_POISON] = rec->status[ITEM_STATUS_POISON];
                def->armour.resist[ITEM_STATUS_PARALYZE] = rec->status[ITEM_STATUS_PARALYZE];
                def->armour.resist[ITEM_STATUS_DARK] = rec->status[ITEM_STATUS_DARK];
                def->armour.resist[ITEM_STATUS_CURSE] = rec->status[ITEM_STATUS_CURSE];
                def->armour.resist[ITEM_STATUS_GRAVITY] = rec->status[ITEM_STATUS_GRAVITY];
                def->armour.resist[ITEM_STATUS_SEAL] = rec->status[ITEM_STATUS_SEAL];
                def->armour.stat_bonus[STAT_STAMINA] = rec->stats[STAT_STAMINA];
                def->armour.stat_bonus[STAT_VITALITY] = rec->stats[STAT_VITALITY];
                def->armour.stat_bonus[STAT_STRENGTH] = rec->stats[STAT_STRENGTH];
                def->armour.stat_bonus[STAT_DEXTERITY] = rec->stats[STAT_DEXTERITY];
                def->armour.stat_bonus[STAT_MAGIC] = rec->stats[STAT_MAGIC];
                def->armour.stat_bonus[STAT_CONCENTRATION] = rec->stats[STAT_CONCENTRATION];
                def->armour.stat_bonus[STAT_MENTALITY] = rec->stats[STAT_MENTALITY];
                def->armour.stat_bonus[STAT_MIND] = rec->stats[STAT_MIND];
                def->max_durability = rec->max_durability;
                def->repair_cost = rec->repair_cost;
                def->wear_divisor = rec->wear_divisor;
                def->magazine_size = rec->magazine_size;
                def->armour_ex.spell_inflict[ITEM_STATUS_POISON] =
                        rec->spell_inflict[ITEM_STATUS_POISON];
                def->armour_ex.spell_inflict[ITEM_STATUS_PARALYZE] =
                        rec->spell_inflict[ITEM_STATUS_PARALYZE];
                def->armour_ex.spell_inflict[ITEM_STATUS_DARK] =
                        rec->spell_inflict[ITEM_STATUS_DARK];
                def->armour_ex.spell_inflict[ITEM_STATUS_CURSE] =
                        rec->spell_inflict[ITEM_STATUS_CURSE];
                def->armour_ex.spell_inflict[ITEM_STATUS_GRAVITY] =
                        rec->spell_inflict[ITEM_STATUS_GRAVITY];
                def->armour_ex.spell_inflict[ITEM_STATUS_SEAL] =
                        rec->spell_inflict[ITEM_STATUS_SEAL];
                def->armour_ex.defense[ATTACK_DAMAGE_SLASH] = rec->defense[ATTACK_DAMAGE_SLASH];
                def->armour_ex.defense[ATTACK_DAMAGE_BREAK] = rec->defense[ATTACK_DAMAGE_BREAK];
                def->armour_ex.defense[ATTACK_DAMAGE_PIERCE] = rec->defense[ATTACK_DAMAGE_PIERCE];
                def->armour_ex.defense[ATTACK_DAMAGE_ELEMENT] = rec->defense[ATTACK_DAMAGE_ELEMENT];
                def->armour_ex.defense[ATTACK_DAMAGE_SOLVENT] = rec->defense[ATTACK_DAMAGE_SOLVENT];
                def->armour_ex.defense[ATTACK_DAMAGE_SPIRIT] = rec->defense[ATTACK_DAMAGE_SPIRIT];
                def->armour_ex.cast_delay = rec->cast_delay;
                def->armour_ex.mp_cost = rec->mp_cost;
                def->armour_ex.spell_damage_div = rec->spell_damage_div;
                if (def->armour_ex.spell_damage_div == 0) {
                    def->armour_ex.spell_damage_div = 1;
                }

                break;
            case ITEM_CATEGORY_WEAPON:
                def->weight = rec->weight;
                def->price = rec->price;
                def->sell_price = rec->sell_price;
                def->effect_id[0] = rec->effect_id[0];
                def->effect_id[1] = rec->effect_id[1];
                def->effect_value[0] = rec->effect_value[0];
                def->effect_value[1] = rec->effect_value[1];
                def->weapon.unk_26 = rec->stats[0];
                def->weapon.unk_28 = rec->stats[1];
                def->weapon.inflict[ITEM_STATUS_POISON] = rec->status[ITEM_STATUS_POISON];
                def->weapon.inflict[ITEM_STATUS_PARALYZE] = rec->status[ITEM_STATUS_PARALYZE];
                def->weapon.inflict[ITEM_STATUS_DARK] = rec->status[ITEM_STATUS_DARK];
                def->weapon.inflict[ITEM_STATUS_CURSE] = rec->status[ITEM_STATUS_CURSE];
                def->weapon.inflict[ITEM_STATUS_GRAVITY] = rec->status[ITEM_STATUS_GRAVITY];
                def->weapon.inflict[ITEM_STATUS_SEAL] = rec->status[ITEM_STATUS_SEAL];
                /* The overlay's weapon values carry the six attacks after two unread words. */
                def->weapon.attack[ATTACK_DAMAGE_SLASH] = rec->stats[2];
                def->weapon.attack[ATTACK_DAMAGE_BREAK] = rec->stats[3];
                def->weapon.attack[ATTACK_DAMAGE_PIERCE] = rec->stats[4];
                def->weapon.attack[ATTACK_DAMAGE_ELEMENT] = rec->stats[5];
                def->weapon.attack[ATTACK_DAMAGE_SOLVENT] = rec->stats[6];
                def->weapon.attack[ATTACK_DAMAGE_SPIRIT] = rec->stats[7];
                def->max_durability = rec->max_durability;
                def->repair_cost = rec->repair_cost;
                def->wear_divisor = rec->wear_divisor;
                def->magazine_size = rec->magazine_size;
                break;
            }
        }
    }
}

s32 Item_LoadTableB(MemPool *pool) {
    u32 size;
    u32 **hdr;
    u32 *file;
    sptr body;

    Arc_LoadFile(FILE_ITEM_TABLE, pool, &hdr, &size);
    file = *hdr;
    switch (file[0]) {
    case TAG_ITPM:
        body = (sptr)file + 0x10;
        item_defs = (ItemDefinition *)(body + 0x10 + ((*(u32 *)(body + 0xC) + 0xF) & ~0xF));
        break;
    }

    return 0;
}
