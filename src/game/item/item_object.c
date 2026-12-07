#include "game/item_id.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/item.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "sdk/eekernel.h"
#include "game/map.h"
#include "game/player.h"
#include "game/map_object.h"
#include "game/save.h"

static void *ItemMdl_NextRequest(void);
static void ItemMdl_Spawn(Obj3D *o, MdlRes **tex);
static s32 ItemObj_TestVisible(MapObjArea **area_ref, s16 bit);

ItemLoad item_mdl_load;
Obj3D item_objs_map[2][64];
Obj3D item_objs_dropped[2][16];
Obj3D item_mdl_objs[4];
/* volatile: retail reads it from memory each time it is named, in source order. */
volatile ItemSpawnLists item_spawn_lists;

/* The buffer size of an archive file, by name, into *out_size when out_size is not NULL. */
static inline void ItemMdl_ClearLoad(void) {
    if (item_mdl_load.buf) {
        Pool_Free(item_mem_pool, item_mdl_load.buf);
    }

    if (item_mdl_load.task) {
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

void ItemMdl_Update(void) {
    char path_copy[256];
    char path[256];
    u32 chunk;
    s32 rest;
    s32 quads;
    u8 *data;
    Obj3D *obj;
    s32 is_equip;
    s32 item_id;

    if (item_mem_pool == NULL) {
        return;
    }

    if (item_mem_pool->planned && item_mem_pool->dead_count != 0) {
        return;
    }

    if (item_mdl_cancel != 0) {
        ItemMdl_ClearLoad();

        return;
    }

    if (item_mdl_pending == 0) {
        item_mdl_pending = ItemMdl_NextRequest();
    }

    if (item_mdl_pending == 0) {
        return;
    }

    if (!item_mdl_pending->state.f.loading) {
        is_equip = item_mdl_pending->pool == ITEM_OBJ_POOL_MODEL &&
                   item_mdl_pending->item_id >= ITEM_LOW_SWORD;
        item_id = item_mdl_pending->item_id;
        if (is_equip) {
            sprintf(path, "equip/e%4.04dm.stm", item_id);
        } else {
            sprintf(path, "item/i%4.04dm.stm", item_id);
        }

        strcpy(path_copy, path);
        File_GetSizeByName(path, &item_mdl_load.size);
        item_mdl_load.buf = Pool_Alloc(item_mem_pool, item_mdl_load.size);
        item_mdl_load.tex = 0;
        item_mdl_load.copied = 0;
        item_mdl_load.task = Res_StartRead(path_copy, 0x102, load_buf);
        item_mdl_load.copied = Res_GetPackedOffset(item_mdl_load.task);
        Res_SetContinuous(item_mdl_load.task, 0);
        item_mdl_pending->state.f.loading = 1;
    }

    switch ((u8)Res_GetState(item_mdl_load.task)) {
    case RES_TASK_FREE:
        break;
    case RES_TASK_CHUNK_READY:
        chunk = item_mdl_load.size - item_mdl_load.copied;
        chunk = (chunk > 0x80000) ? 0x80000 : chunk;
        quads = (s32)chunk >> 4;
        rest = chunk - quads * 16;
        FlushCache(0);
        Dma_SprCopy((void *)(item_mdl_load.buf->addr + item_mdl_load.copied), load_buf, quads);
        if (rest > 0) {
            memcpy((void *)(item_mdl_load.buf->addr + item_mdl_load.copied + quads * 16),
                    (load_buf + quads * 16), rest);
        }

        item_mdl_load.copied += chunk;
        Res_Resume(item_mdl_load.task);
        break;
    case RES_TASK_CLOSED:
    case RES_TASK_READ_DONE:
        if (item_mdl_load.loaded != 0) {
            break;
        }

        data = item_mdl_load.buf->addr;
        if (item_mdl_load.lz_started == 0) {
            if (Res_LzInit(item_mdl_load.task, data, data, item_mdl_load.size)) {
                item_mdl_load.lz_started = 1;
            }
        }

        if (item_mdl_load.lz_started != 0 && Res_LzStep(item_mdl_load.task, 8) != 0) {
            break;
        }

        item_mdl_load.lz_started = 0;
        item_mdl_load.tex = Mdl_Load(item_mdl_pool, item_mdl_load.buf);
        obj = item_mdl_pending;
        obj->tex_anim = Mdl_FindMotionTable(*item_mdl_load.tex);
        ItemMdl_Spawn(item_mdl_pending, item_mdl_load.tex);
        item_mdl_load.buf = 0;
        item_mdl_load.loaded = 1;
        ItemMdl_ClearLoad();
        break;
    case RES_TASK_READING:
    case RES_TASK_WAITING:
    case RES_TASK_READING_B:
        game_settings.loading = 3;
        break;
    }
}

static void *ItemMdl_NextRequest(void) {
    Obj3D *o;
    s32 i;

    for (i = 0, o = item_mdl_objs; i < 4; i++, o++) {
        if (o->item_id != -1 && !o->state.f.loaded && !o->state.f.loading) {
            return o;
        }
    }

    for (i = 0, o = item_objs_dropped[0]; i < 16; i++, o++) {
        if (o->item_id != -1 && !o->state.f.loaded && !o->state.f.loading) {
            return o;
        }
    }

    for (i = 0, o = item_objs_dropped[1]; i < 16; i++, o++) {
        if (o->item_id != -1 && !o->state.f.loaded && !o->state.f.loading) {
            return o;
        }
    }

    for (i = 0, o = item_objs_map[0]; i < 64; i++, o++) {
        if (o->item_id != -1 && !o->state.f.loaded && !o->state.f.loading) {
            return o;
        }
    }

    for (i = 0, o = item_objs_map[1]; i < 64; i++, o++) {
        if (o->item_id != -1 && !o->state.f.loaded && !o->state.f.loading) {
            return o;
        }
    }

    return NULL;
}

static void ItemMdl_Spawn(Obj3D *o, MdlRes **tex) {
    s8 *fx;
    s32 piece;
    s32 side;
    ItemDefinition *def;
    s32 saved_frame;
    s32 i;

    def = Item_GetDataInline(o->item_id);
    o->mdl = Mdl_CreateInstance(item_mdl_pool, tex, -1, -1);
    (*o->mdl)->b2 = 0;
    saved_frame = gs_dbuff_index;
    for (i = 0; i < 2; i++) {
        gs_dbuff_index = i;
        Mdl_UpdateBoneMatricesCur(*o->mdl, (Mtx *)o);
    }

    gs_dbuff_index = saved_frame;
    o->state.f.loading = 0;
    o->state.f.loaded = 1;
    o->state.f.visible = 1;
    o->opts.f.skip_bones = 0;
    if (def->sfx && Sfx_IsLoaded(def->sfx)) {
        fx = (s8 *)Sfx_Spawn(def->sfx, 0, 0, 0);
        if (fx) {
            Sfx_SetTransform((FxInstance *)fx, (Mtx *)o);
        }

        o->sfx = (FxInstance *)fx;
    }

    if (def->category == ITEM_CATEGORY_WEAPON && def->weapon_ex.sfx &&
            Sfx_IsLoaded(def->weapon_ex.sfx)) {
        fx = (s8 *)Sfx_Spawn(def->weapon_ex.sfx, 1, 0, 0);
        if (fx) {
            Sfx_SetTransform((FxInstance *)fx, (Mtx *)o);
        }

        o->sfx_weapon = (FxInstance *)fx;
    }

    if (def->category == ITEM_CATEGORY_ARMOUR) {
        for (piece = 0; piece < 2; piece++) {
            if (def->armour_ex.sfx[piece]) {
                for (side = 0; side < 2; side++) {
                    if (!(def->armour_ex.sfx_mesh[piece][side] <= -1) &&
                            Sfx_IsLoaded(def->armour_ex.sfx[piece])) {
                        fx = (s8 *)Sfx_Spawn(def->armour_ex.sfx[piece], 1, 0, 0);
                        if (fx) {
                            Sfx_SetTransform((FxInstance *)fx, (Mtx *)o);
                        }

                        o->sfx_armour[piece][side] = (FxInstance *)fx;
                    }
                }
            }
        }
    }
}

static inline void ItemObj_UpdateMatrix(Obj3D *o) {
    Mtx local;
    ItemDefinition *defs = item_defs;

    if (o != NULL && o->item_id != -1) {
        if (o->opts.f.own_transform) {
            Mtx_Compose((Mtx *)o, &o->pos, &o->rot, &o->scale);
        } else {
            ItemDefinition *def = &defs[o->item_id];

            Mtx_Compose(&local, &def->model_pos, &def->model_rot, &def->model_scale);
            Mtx_Compose((Mtx *)o, &o->pos, &o->rot, &o->scale);
            sceVu0MulMatrix((Mtx *)o, (Mtx *)o, &local);
        }

        sceVu0AddVector(&o->m.m[3], &o->m.m[3], &o->offset);
    }
}

s32 ItemMdl_SetTransform(s32 area_id, u16 map_item_id_in, Vec *pos) {
    s32 j, i;
    Obj3D *o;
    Obj3D *row;
    u32 map_item_id = map_item_id_in;

    if (map_item_id == 0) {
        return 0;
    }

    for (i = 0, row = item_objs_map[0]; i < 2; i++, row += 64) {
        for (o = row, j = 0; j < 64; j++, o++) {
            if (o->pool == ITEM_OBJ_POOL_MAP && o->opts.f.spawned == 0 && o->area != NULL &&
                    *o->area != NULL && o->item_id != -1 && (*o->area)->id == area_id &&
                    o->map_item_id == map_item_id) {
                sceVu0SubVector(&o->pos, pos, &o->offset);
                ItemObj_UpdateMatrix(o);

                return 1;
            }
        }
    }

    return 0;
}

s32 ItemObj_OffsetAll(s32 area_id, u16 map_item_id, Vec *out) {
    Obj3D *o;
    s32 j;
    s32 i;
    Obj3D *row;

    sceVu0CopyVector(out, &vec_zero);
    if (map_item_id == 0) {
        return 0;
    }

    for (i = 0, row = item_objs_map[0]; i < 2; i++, row += 64) {
        for (o = row, j = 0; j < 64; j++, o++) {
            if (o->pool == ITEM_OBJ_POOL_MAP && o->opts.f.spawned == 0 && o->area != NULL &&
                    *o->area != NULL && o->item_id != -1 && (*o->area)->id == area_id &&
                    o->map_item_id == map_item_id) {
                sceVu0AddVector(out, &o->pos, &o->offset);

                return 1;
            }
        }
    }

    return 0;
}

static void ItemObj_TestPickRay(Obj3D *o, Obj3D **best, f32 *dist) {
    Vec center;
    Vec cap_a;
    Vec cap_b;
    f32 x, y, z, score;

    if (o->item_id != -1 && o->state.f.loaded && !o->state.f.first_person && o->pick_delay == 0) {
        if (o->caps != 0) {
            memcpy(&cap_a, &o->caps->capsule.p, sizeof(Vec));
            memcpy(&cap_b, &o->caps->pick_b, sizeof(Vec));
            sceVu0InterVector(&center, &cap_a, &cap_b, 0.5f);
            center.w = 1.0f;
            sceVu0ApplyMatrix(&center, (Mtx *)o, &center);
        } else {
            sceVu0CopyVector(&center, &o->m.m[3]);
        }

        sceVu0ApplyMatrix(&center, &view_matrix, &center);
        z = center.z;
        x = center.x;
        y = center.y;
        if (!(z < 0.0f) && z <= 330.0f) {
            if (!(fabsf(x) <= 150.0f) || !(fabsf(y) <= 100.0f)) {
                return;
            }

            z = 2.0f * z + 10.0f * fabsf(x);
            score = z + 10.0f * fabsf(y);
            if (score < *dist) {
                *dist = score;
                *best = o;
            }
        }
    }
}

Obj3D *ItemObj_FindPickTarget(void) {
    Obj3D *best;
    f32 dist;
    s32 i;

    best = NULL;
    dist = 1e8f;
    for (i = 0; i < 64; i++) {
        ItemObj_TestPickRay(&item_objs_map[0][i], &best, &dist);
        ItemObj_TestPickRay(&item_objs_map[1][i], &best, &dist);
    }

    for (i = 0; i < 16; i++) {
        ItemObj_TestPickRay(&item_objs_dropped[0][i], &best, &dist);
        ItemObj_TestPickRay(&item_objs_dropped[1][i], &best, &dist);
    }

    return best;
}

static inline void ItemObj_MoveBy(Obj3D *o, Vec *delta) {
    if (o->item_id != -1) {
        sceVu0AddVector(&o->offset, &o->offset, delta);
        {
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
    }
}

void ItemObj_UpdateTransforms(Vec *delta) {
    s32 i;
    Obj3D *o;

    o = item_objs_map[0];
    for (i = 0; i < 64; i++) {
        ItemObj_MoveBy(o, delta);
        ItemObj_MoveBy(o + 0x40, delta);
        o++;
    }

    {
        Obj3D *dropped = item_objs_dropped[0];

        for (i = 0; i < 16; i++) {
            ItemObj_MoveBy(dropped, delta);
            ItemObj_MoveBy(dropped + 0x10, delta);
            dropped++;
        }
    }
}

static void ItemObj_DrawAll(Obj3D *o, s32 (*filter)(MdlInst **, MdlDrawMode), s32 test_visible) {
    s32 i;
    MdlBlend *blend;
    s8 **fx;
    MapFog *fog;
    MdlInst **mdl;
    MdlRes *res;
    MdlFrame *frame;
    MdlLights *lights;
    Vec fog_range;
    MdlLights faded;
    MdlDrawMode mode;

    if (o->item_id != -1 && o->state.f.loaded) {
        if (o->sfx != NULL) {
            Sfx_SetEnabled(o->sfx, 0);
        }

        if (o->sfx_weapon != NULL) {
            Sfx_SetEnabled(o->sfx_weapon, 0);
        }

        for (i = 0; i < 4; i++) {
            if (o->sfx_armour[i / 2][i % 2] != NULL) {
                Sfx_SetEnabled(o->sfx_armour[i / 2][i % 2], 0);
            }
        }

        if (o->state.f.visible && !filter(o->mdl, o->draw_mode) &&
                (test_visible == 0 || ItemObj_TestVisible(o->area, o->visibility_bit))) {
            if (o->area != NULL && *o->area != NULL) {
                Map_ApplyCullFar(*o->area);
            }

            mode = o->draw_mode;
            blend = &mode.blend;
            blend->translucent = 0;
            if (o->alpha < 1.0f) {
                mode.depth_sort = 1;
                blend->translucent = 1;
            }

            if (o->sfx != NULL) {
                Sfx_SetEnabled(o->sfx, 1);
                if (o->state.f.first_person) {
                    Sfx_SetDrawLayer(o->sfx, 1);
                }
            }

            if (o->sfx_weapon != NULL && Player_IsAttacking()) {
                Sfx_SetEnabled(o->sfx_weapon, 1);
                Sfx_SetDrawLayer(o->sfx_weapon, 1);
            }

            for (i = 0; i < 4; i++) {
                fx = (s8 **)&o->sfx_armour[i / 2][i % 2];
                if (*fx != NULL) {
                    Sfx_SetEnabled((FxInstance *)*fx, 1);
                    if (o->state.f.first_person) {
                        Sfx_SetDrawLayer((FxInstance *)*fx, 1);
                    }
                }
            }

            if (o->state.f.first_person) {
                GsPkt_SetLayer(5, 0);
                if (o->item_id / 100 == 3) {
                    blend->no_light_tex = 1;
                }
            }

            fog = NULL;
            if (o->fog_id != -1 && o->area != NULL) {
                fog = Map_FindFog(*o->area, o->fog_id);
            }

            if (fog != NULL) {
                Fog_RangeToParams(&fog_range, &fog->range);
                Fog_SetReg(&fog_range, &fog->color);
            } else {
                Fog_ApplyDefault();
            }

            mdl = o->mdl;
            res = *(*mdl)->res;
            frame = Mdl_GetFrameData(mdl);
            if (o->state.f.first_person && o->item_id == ITEM_PLEIADES_RISE) {
                frame->bones[3].flags.hidden = 1;
                frame->bones[17].flags.hidden = 1;
            }

            if (o->state.f.first_person) {
                if (o->area != NULL && *o->area != NULL && o->light_index != -1) {
                    lights = &(*o->area)->lights[o->light_index];
                } else {
                    lights = Player_GetLights();
                }
            } else if (o->light_index == -1 || o->area == NULL) {
                lights = &default_lights;
            } else {
                lights = &(*o->area)->lights[o->light_index];
            }

            if (o->alpha < 1.0f) {
                memcpy(&faded, lights, sizeof(MdlLights));
                Mdl_ScaleLightAlpha(&faded, o->alpha);
                Mdl_UploadLights(frame, &faded, &res->center, &frame->bones[1].m, 0, 2, 1);
            } else {
                Mdl_UploadLightsCopy(frame, lights, &res->center, &frame->bones[1].m, 0, 2);
            }

            if (o->draw_mode.unk_1_7) {
                Mdl_DrawMeshes(res, *mdl, frame, mode);
            } else {
                Mdl_DrawMeshesB(res, *mdl, frame, mode);
            }

            if (o->state.f.first_person) {
                GsPkt_EndLayer();
            }
        }
    }
}

static s32 ItemObj_TestVisible(MapObjArea **area_ref, s16 bit) {
    s32 mask;
    s16 grp_override;
    u32 *grp;
    MapObjArea *player_area;
    s32 player_mask;
    s16 grp_index;
    MapObjArea *area;

    mask = 0;
    player_mask = 0;
    if (area_ref == 0 || (area = *area_ref) == 0 || !area->flags.f.active) {
        return 0;
    }

    if (bit == -1) {
        return 1;
    }

    grp = area->grp;
    grp_override = area->group_override;
    grp_index = area->group;
    if (grp_override != -2) {
        grp_index = grp_override;
    }

    if (grp_index != -1) {
        mask = grp[grp_index];
    }

    if (player_map_area && (player_area = *player_map_area) && player_area != area &&
            player_area->group != -1) {
        player_mask = player_area->grp[player_area->group + 0x20];
    }

    if (grp_index == -1) {
        if (!(player_mask & (1 << bit))) {
            return 0;
        }
    } else {
        if (!(mask & (1 << bit))) {
            return 0;
        }
    }

    return 1;
}

static void ItemObj_DrawPass(s32 (*filter)(MdlInst **, MdlDrawMode)) {
    s32 i;

    for (i = 0; i < 64; i++) {
        ItemObj_DrawAll(&item_objs_map[0][i], filter, 1);
        ItemObj_DrawAll(&item_objs_map[1][i], filter, 1);
    }

    for (i = 0; i < 16; i++) {
        ItemObj_DrawAll(&item_objs_dropped[0][i], filter, 0);
        ItemObj_DrawAll(&item_objs_dropped[1][i], filter, 0);
    }

    game_settings.antialias = 1;
    for (i = 0; i < 4; i++) {
        ItemObj_DrawAll(&item_mdl_objs[i], filter, 0);
    }

    game_settings.antialias = 0;
    GsPkt_CloseChain();
}

static s32 ItemObj_FilterOpaque(MdlInst **mdl, MdlDrawMode mode) {
    if (mode.no_pass3) {
        return 1;
    }

    Mdl_SetLayer(mdl, mode, 3);

    return 0;
}

static s32 ItemObj_FilterTranslucent(MdlInst **mdl, MdlDrawMode mode) {
    if (!mode.pass0) {
        return 1;
    }

    Mdl_SetLayer(mdl, mode, 0);

    return 0;
}

void ItemObj_Draw(void) {
    ItemObj_DrawPass(ItemObj_FilterTranslucent);
    ItemObj_DrawPass(ItemObj_FilterOpaque);
    Mdl_FlushLayer();
}

void ItemObj_SetRotation(Obj3D *o, s32 anim) {
    u8 motion;
    s32 motion_index;

    if (o != NULL && (o->state.f.loaded)) {
        if (o->tex_anim != 0) {
            motion = (u8)anim;
        } else {
            motion = ((*(*o->mdl)->res)->file->addr + o->tex_anim * 16)[anim];
        }

        motion_index = motion;
        if ((*(*o->mdl)->res)->motion_count != 0) {
            Mdl_StartMotion(*o->mdl, motion_index, 1.0f, 0.0f, 0.0f);
            o->state.f.motion_loop = 1;
            o->state.f.motion_once = 0;
            o->state.f.motion_done = 0;
        }
    }
}

static inline u8 ItemObj_GetMotion(Obj3D *o, s32 anim) {
    if (o->tex_anim != 0) {
        return anim;
    }

    return ((*(*o->mdl)->res)->file->addr + o->tex_anim * 16)[anim];
}

void ItemObj_SetAnim(Obj3D *o, s32 anim) {
    s32 motion;
    MdlInst *inst;

    if (o != NULL && o->state.f.loaded) {
        motion = ItemObj_GetMotion(o, anim);
        inst = *o->mdl;
        if ((*inst->res)->motion_count != 0) {
            Mdl_StartMotion(inst, motion, 1.0f, 0.0f, 0.0f);
            o->state.f.motion_loop = 0;
            o->state.f.motion_once = 1;
            o->state.f.motion_done = 0;
        }
    }
}

static void ItemObj_SpawnProjectile(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev, f32 t,
        MdlMotionParam *params, s32 starting) {
    Attack attack;
    s8 *fx;

    if (starting) {
        switch (ev->kind) {
        case MDL_EVENT_SOUND:
            Attack_PlaySe(inst, bone, ev, params, starting);
            break;
        case MDL_EVENT_EFFECT:
            fx = Attack_SpawnSfx(inst, NULL, motion, t, bone, ev, params, starting);
            if (fx) {
                Sfx_SetOwner(fx, player_actor);
                if (ev->id == 0xFFFF) {
                    Player_InitAttack(&attack);
                    Sfx_SetAttack((void *)(fx), &attack);
                }
            }

            break;
        }
    }
}

void ItemObj_ResetAll(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        if (item_objs_map[0][i].item_id != -1 && (item_objs_map[0][i].state.f.loaded)) {
            Mdl_CopyOtherFrame(item_objs_map[0][i].mdl);
        }

        if (item_objs_map[1][i].item_id != -1 && (item_objs_map[1][i].state.f.loaded)) {
            Mdl_CopyOtherFrame(item_objs_map[1][i].mdl);
        }
    }

    for (i = 0; i < 16; i++) {
        if (item_objs_dropped[0][i].item_id != -1 && (item_objs_dropped[0][i].state.f.loaded)) {
            Mdl_CopyOtherFrame(item_objs_dropped[0][i].mdl);
        }

        if (item_objs_dropped[1][i].item_id != -1 && (item_objs_dropped[1][i].state.f.loaded)) {
            Mdl_CopyOtherFrame(item_objs_dropped[1][i].mdl);
        }
    }

    for (i = 0; i < 4; i++) {
        if (item_mdl_objs[i].item_id != -1 && (item_mdl_objs[i].state.f.loaded)) {
            Mdl_CopyOtherFrame(item_mdl_objs[i].mdl);
        }
    }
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

static void ItemObj_Animate(Obj3D *obj, f32 dt) {
    s32 i;
    MdlInst *inst;
    Obj3D *o;
    ItemDefinition *def;
    MdlRes **res;
    s32 played;
    CollSegment line;
    Vec line_start;
    Vec line_end;
    f32 len;
    MdlFrame *frame;

    o = obj;
    played = 0;
    if (o->item_id == -1) {
        return;
    }

    if (!o->state.f.loaded) {
        return;
    }

    inst = *o->mdl;
    res = inst->res;
    if (res == NULL || *res == NULL) {
        return;
    }

    if (o->pick_delay) {
        o->pick_delay--;
    }

    def = Item_GetDataInline(o->item_id);
    if ((*res)->motion_count != 0 && (o->state.f.motion_loop || o->state.f.motion_once)) {
        len = Mdl_GetMotionLength(*res, inst->motion);
        inst->prev_frame = inst->frame;
        if (!o->state.f.motion_done) {
            inst->frame = inst->frame + dt * inst->speed;
        }

        played = 1;
        if (o->state.f.motion_loop) {
            if (inst->frame > len) {
                inst->frame = inst->frame - len;
            }
        } else {
            if (o->state.f.motion_done) {
                o->state.f.motion_once = 0;
            }

            if (inst->frame > len) {
                inst->frame = len;
                o->state.f.motion_done = 1;
            }
        }

        Mdl_AnimateAll(inst, inst->motion, inst->frame);
    }

    if (o->state.f.falling) {
        o->fall_speed += 50.0f * dt;
        o->pos.y = o->pos.y + o->fall_speed;
        if (o->pos.y > o->ground_y) {
            o->pos.y = o->ground_y - 1.0f;
            o->state.f.falling = 0;
        }

        if (o->pos.y > 29000.0f) {
            o->pos.y = 29000.0f;
            o->state.f.falling = 0;
        }

        ItemObj_UpdateMatrixB(o);
    }

    if (!o->opts.f.skip_bones) {
        Mdl_UpdateBoneMatricesCur(*o->mdl, (Mtx *)o);
    }

    if (played && o->state.f.visible) {
        item_event_obj = o;
        Mdl_RunMotionEvents(inst, inst->motion, inst->frame, inst->prev_frame,
                (MdlMotionEventFn)ItemObj_SpawnProjectile);
    }

    if (o->sfx) {
        if (o->caps) {
            sceVu0CopyVector(&line_start, &o->caps->line.p);
            sceVu0CopyVector(&line_end, &o->caps->line.d);
            Seg_Init(&line, &line_start, &line_end, line_start.w);
            Sfx_SetLine(o->sfx, &line);
        }

        Sfx_SetTransform((void *)o->sfx, (Mtx *)o);
    }

    if (o->sfx_weapon) {
        if (def->weapon_ex.sfx_mesh > -1 && def->weapon_ex.sfx_mesh < (*res)->mesh_count) {
            frame = Mdl_GetFrameData(o->mdl);
            Sfx_SetTransform((void *)o->sfx_weapon, &frame->bones[def->weapon_ex.sfx_mesh + 1].m);
        } else {
            Sfx_SetTransform((void *)o->sfx_weapon, (Mtx *)o);
        }
    }

    for (i = 0; i < 4; i++) {
        s8 *mesh;
        s32 piece = i / 2;
        s32 side = i % 2;
        sptr *fx = (sptr *)&o->sfx_armour[piece][side];

        if (*fx) {
            mesh = &def->armour_ex.sfx_mesh[piece][side];
            if (*mesh > -1 && *mesh < (*res)->mesh_count) {
                frame = Mdl_GetFrameData(o->mdl);
                Sfx_SetTransform((void *)(*fx), &frame->bones[*mesh + 1].m);
            } else {
                Sfx_SetTransform((void *)(*fx), (Mtx *)o);
            }
        }
    }
}

void ItemObj_UpdateAll(f32 dt) {
    s32 i;

    for (i = 0; i < 64; i++) {
        ItemObj_Animate(&item_objs_map[0][i], dt);
        ItemObj_Animate(&item_objs_map[1][i], dt);
    }

    for (i = 0; i < 16; i++) {
        ItemObj_Animate(&item_objs_dropped[0][i], dt);
        ItemObj_Animate(&item_objs_dropped[1][i], dt);
    }

    for (i = 0; i < 4; i++) {
        ItemObj_Animate(&item_mdl_objs[i], dt);
    }

    for (i = 0; i < 16; i++) {
        if (item_objs_dropped[0][i].item_id != -1 && !(item_objs_dropped[0][i].pos.y < 29000.0f)) {
            ItemObj_Free((void *)(&item_objs_dropped[0][i]));
            ItemObj_SaveState();
        }

        if (item_objs_dropped[1][i].item_id != -1 && !(item_objs_dropped[1][i].pos.y < 29000.0f)) {
            ItemObj_Free((void *)(&item_objs_dropped[1][i]));
            ItemObj_SaveState();
        }
    }

    ItemObj_SaveState();
}

void ItemObj_GetScale(Obj3D *o, Vec *out) {
    ItemDefinition *defs = item_defs;

    out->x = out->y = out->z = 1.0f;
    out->w = 0.0f;
    if (o != NULL && o->item_id != -1) {
        if (o->opts.f.own_transform) {
            sceVu0CopyVector(out, &o->scale);

            return;
        }

        sceVu0CopyVector(out, (&defs[o->item_id].model_scale));
        sceVu0MulVector(out, out, &o->scale);
    }
}

void ItemObj_GetMatrix(Obj3D *o, Mtx *out) {
    ItemDefinition *defs = item_defs;

    if (o != NULL && o->item_id != -1) {
        if (o->opts.f.own_transform) {
            Mtx_Compose(out, &o->pos, &o->rot, &o->scale);
        } else {
            Mtx local;
            ItemDefinition *def = &defs[o->item_id];

            Mtx_Compose(&local, &def->model_pos, &def->model_rot, &def->model_scale);
            Mtx_Compose(out, &o->pos, &o->rot, &o->scale);
            sceVu0MulMatrix(out, out, &local);
        }

        sceVu0AddVector(&out->m[3], &out->m[3], &o->offset);
    }
}

static inline void ItemObj_FindCaps(Obj3D *o) {
    StamChunk *chunk;

    if (o->item_id != -1 && o->state.f.loaded) {
        o->caps = 0;
        chunk = Stam_FindChunk((StamChunk *)(*(*o->mdl)->res)->file->addr, (s32)CHUNK_TAG("CAPS"));
        if (chunk != NULL) {
            o->caps = (Obj3DCaps *)Stam_GetChunkData(chunk);
        }
    }
}

void ItemObj_BindCaps(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        ItemObj_FindCaps(&item_objs_map[0][i]);
        ItemObj_FindCaps(&item_objs_map[1][i]);
    }

    for (i = 0; i < 16; i++) {
        ItemObj_FindCaps(&item_objs_dropped[0][i]);
        ItemObj_FindCaps(&item_objs_dropped[1][i]);
    }

    for (i = 0; i < 4; i++) {
        ItemObj_FindCaps(&item_mdl_objs[i]);
    }
}

void ItemObj_DropToGround(MapObjArea **area, Obj3D *obj, MapObjArea *unused) {
    CollHit hit;
    CollLine ray;
    s32 i;
    s32 side;

    side = 0;
    if (obj == 0) {
        return;
    }

    if (obj->item_id == -1) {
        return;
    }

    sceVu0CopyVector(&ray.start, &obj->m.m[3]);
    ray.start.w = 1.0f;
    sceVu0CopyVector(&ray.end, &obj->m.m[3]);
    ray.end.w = 1.0f;
    ray.end.y += 60000.0f;
    memset(&hit, 0, sizeof(CollHit));
    if (area == map_areas[0]) {
        side = 0;
    }

    if (area == map_areas[1]) {
        side = 1;
    }

    for (i = 0; i < 2; i++) {
        MapObjArea **p = map_areas[side];

        if (p != 0) {
            MapColl_RayVsObjects(*p, &hit, &ray, 6, 3);
            if (hit.group_counts != 0) {
                break;
            }
        }

        side = !side;
    }

    if (hit.group_counts != 0) {
        obj->ground_y = hit.contact[0].y - obj->offset.y;
    } else {
        obj->ground_y = 50000.0f;
    }

    obj->state.f.falling = 1;
}

s32 ItemObj_FindGround(MapObjArea **area, Vec *pos, f32 *out) {
    CollHit hit;
    CollLine ray;
    s32 i;
    s32 side;

    side = 0;
    sceVu0CopyVector(&ray.start, pos);
    ray.start.w = 1.0f;
    sceVu0CopyVector(&ray.end, &ray.start);
    ray.end.y += 60000.0f;
    memset(&hit, 0, sizeof(CollHit));
    if (area == map_areas[0]) {
        side = 0;
    }

    if (area == map_areas[1]) {
        side = 1;
    }

    for (i = 0; i < 2; i++) {
        MapObjArea **p = map_areas[side];

        if (p != 0) {
            MapColl_RayVsObjects(*p, &hit, &ray, 6, 3);
            if (hit.group_counts != 0) {
                *out = hit.contact[0].y;

                return 1;
            }
        }

        side = !side;
    }

    return 0;
}

Obj3D *ItemObj_AllocSlot(s16 id, u8 side) {
    s32 priority;
    ItemDefinition *defs;
    s32 i;
    s32 j;

    defs = item_defs;
    for (i = 0; i < 16; i++) {
        if (item_objs_dropped[side][i].item_id == -1) {
            return &item_objs_dropped[side][i];
        }
    }

    for (priority = 0; priority < defs[id].spawn_priority; priority++) {
        for (i = 0; i < 16; i++) {
            if (defs[item_spawn_lists.list[side][i]->item_id].spawn_priority <= priority) {
                ItemObj_Free(item_spawn_lists.list[side][i]);
                for (j = 0; j < 16; j++) {
                    if (item_objs_dropped[side][j].item_id == -1) {
                        return &item_objs_dropped[side][j];
                    }
                }
            }
        }
    }

    return 0;
}

void ItemObj_SaveState(void) {
    MapObjArea *map;
    s32 index;
    s32 bank;
    MapObjArea ***maps;

    maps = map_areas;
    for (bank = 0; bank < 2; bank++) {
        if (maps[bank] != NULL && (map = *maps[bank]) != NULL && (map->flags.f.active)) {
            MapState_ClearItems(map->id);
            for (index = 0; index < item_spawn_lists.count[bank]; index++) {
                Obj3D *item = item_spawn_lists.list[bank][index];

                if (item->item_id != -1) {
                    MapState_SetObjectPos(map->id, index, item->item_id, &item->pos, &item->rot);
                }
            }
        }
    }
}
