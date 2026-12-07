#include "game/effect.h"
#include "game/enemy.h"
#include "game/gfx.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/map.h"
#include "game/item.h"
#include "game/entity.h"
#include "game/player.h"
#include "game/item_id.h"

const f32 status_tint_colors[][4] = { { 128.0f, 0.0f, 128.0f, 100.0f },
    { 0.0f, 0.0f, 0.0f, 100.0f }, { 128.0f, 128.0f, 128.0f, 100.0f },
    { 128.0f, 128.0f, 0.0f, 100.0f } };

const f32 status_tint_fog[] = { 0.3f, 0.4f, 0.3f, 0.3f };
ActorProc actor_spawn_procs[256] = { Player_InitActor };
Vec flash_color = { 128.0f, 128.0f, 128.0f, 1.0f };
s32 enemy_data_loading = -1;
f32 flash_level = 1.0f;

static void Enemy_InitBody(Actor *actor);
static void Enemy_SetVisible(Actor *actor, s32 visible, s32 show_hidden);

ActorList actor_list;
MdlPool *enemy_mdl_pool;
s32 enemy_list_unused;
MemPool *enemy_pool;
s32 actor_list_cursor;

void EnemyMgr_Init(void) {
    s32 i;

    if (enemy_data_loading != -1 && enemy_data_table.entries[enemy_data_loading].task != 0) {
        Res_Free(enemy_data_table.entries[enemy_data_loading].task);
        enemy_data_table.entries[enemy_data_loading].task = 0;
    }

    enemy_data_loading = -1;
    Res_RegisterPoller((void (*)(s32))EnemyMgr_Update);
    memset((void *)&enemy_data_table, 0, sizeof(EnemyDataTable));
    for (i = 10; i >= 0; i--) {
        enemy_data_table.entries[i].key = -1;
    }

    enemy_data_loading = -1;
}

Actor *ActorList_GetCurrent(void) {
    return actor_list.current;
}

Actor *ActorList_SetCurrent(Actor *actor) {
    Actor *prev;

    prev = actor_list.current;
    actor_list.current = actor;

    return prev;
}

Actor *ActorList_Next(s32 *it) {
    Actor *actor;
    s32 i;
    Actor **handle;

    i = *it;
    actor = 0;
    while (i < ACTOR_MAX) {
        handle = actor_list.handles[0x80 - i];
        i++;
        if (handle != 0 && (*handle)->spawned && (*handle)->active &&
                (u8)Enemy_IsRemoved(*handle) == 0) {
            actor = *handle;
            break;
        }
    }

    *it = i;

    return actor;
}

Actor **ActorList_NextAllocated(void) {
    s32 i;
    Actor ***slot;

    i = actor_list_cursor;
    if (i >= ACTOR_MAX) {
        return NULL;
    }

    goto setup;
body:
    if (*slot != NULL && ((**slot)->spawned || (**slot)->awaiting_data)) {
        actor_list_cursor = i + 1;

        return actor_list.handles[i];
    }

    slot++;
    i++;
cond:
    if (i < ACTOR_MAX) {
        goto body;
    }

    return NULL;
setup:
    slot = &actor_list.handles[i];
    goto cond;
}

Actor **ActorList_FirstAllocated(void) {
    s32 i;
    Actor ***slot;

    actor_list_cursor = 0;
    for (i = 0, slot = actor_list.handles; i < ACTOR_MAX; i++, slot++) {
        if (*slot && (((**slot)->spawned) || (**slot)->awaiting_data)) {
            actor_list_cursor = i + 1;

            return actor_list.handles[i];
        }
    }

    return NULL;
}

Actor *ActorList_NextActive(void) {
    s32 i = actor_list_cursor;
    Actor ***slot;

    if (!(i < ACTOR_MAX)) {
        return NULL;
    }

    goto setup;
body:
    if (*slot && ((**slot)->spawned) && (**slot)->active) {
        actor_list_cursor = i + 1;

        return *actor_list.handles[i];
    }

    slot++;
    i++;
cond:
    if (!(i < ACTOR_MAX)) {
        return NULL;
    }

    goto body;
setup:
    slot = &actor_list.handles[i];
    goto cond;
}

Actor *ActorList_FirstActive(void) {
    s32 i;
    Actor ***slot;

    actor_list_cursor = 0;
    for (i = 0, slot = actor_list.handles; i < ACTOR_MAX; i++, slot++) {
        if (*slot && ((**slot)->spawned) && (**slot)->active) {
            actor_list_cursor = i + 1;

            return *actor_list.handles[i];
        }
    }

    return NULL;
}

void Actor_TransformRay(Vec *out_start, Vec *out_dir, Mtx *m, Vec *start, Vec *dir) {
    Vec start_m;
    Vec dir_m;
    f32 *start_w;
    f32 *dir_w;
    f32 len;

    sceVu0CopyVector(&start_m, start);
    start_w = &start_m.w;
    *start_w = 1.0f;
    sceVu0CopyVector(&dir_m, dir);
    dir_w = &dir_m.w;
    *dir_w = 0.0f;
    sceVu0ApplyMatrix(&start_m, m, &start_m);
    sceVu0ApplyMatrix(&dir_m, m, &dir_m);
    len = sqrtf(sceVu0InnerProduct(&dir_m, &dir_m));
    sceVu0Normalize(&dir_m, &dir_m);
    *start_w = start->w * len;
    *dir_w = dir->w * len;
    sceVu0CopyVector(out_start, &start_m);
    sceVu0CopyVector(out_dir, &dir_m);
}

void Actor_SegmentToRay(Vec *from, Vec *to, Vec *out_start, Vec *out_dir, f32 radius) {
    Vec start;
    Vec end;
    Vec dir;
    f32 len;

    start.x = from->x;
    start.y = from->y;
    start.z = from->z;
    start.w = 0.0f;
    end.x = to->x;
    end.y = to->y;
    end.z = to->z;
    end.w = 0.0f;
    sceVu0SubVector(&dir, &end, &start);
    len = sqrtf(sceVu0InnerProduct(&dir, &dir));
    sceVu0CopyVector(out_start, &start);
    sceVu0Normalize(out_dir, &dir);
    out_dir->w = len;
    out_start->w = radius;
}

Actor **Actor_GetHandle(Actor *actor) {
    return actor_list.handles[actor->slot];
}

void Enemy_DropItems(Actor *actor) {
    ActorReward *reward = &actor->def->reward;
    s32 i;
    s32 item_id;
    u16 chance;
    Vec pos;
    Vec rot;

    for (i = 0; i < 4; i++) {
        item_id = reward->drop_item[i];
        chance = reward->drop_chance[i];
        if (item_id < ITEM_MAX && chance != 0 && Inventory_CanObtain(item_id, 1) &&
                (u32)Rand_Next() % 100 < chance) {
            sceVu0CopyVector(&pos, &actor->body->pos);
            sceVu0CopyVector(&rot, &actor->body->rot);
            pos.y -= 100.0f;
            ItemObj_Drop(actor->area, item_id, &pos, &rot, 1, 1);

            return;
        }
    }
}

u8 Enemy_GetAttachMatrix(Actor *actor, ActorCtl *ctl, Mtx *out) {
    sceVu0FMATRIX prev_m;
    sceVu0FMATRIX cur_m;
    Mtx inv_prev;
    MdlFrame *frame;
    u8 i;
    u8 j;
    u8 changed = 0;

    sceVu0CopyMatrix(out, &mtx_identity);
    if (ctl->base->floor_entry != NULL) {
        frame = Mdl_GetFrameData(ctl->base->floor_state->model);
        sceVu0CopyMatrix((Mtx *)prev_m, &ctl->base->floor_matrix);
        sceVu0CopyMatrix((Mtx *)cur_m, &frame->bones[1].m);
        sceVu0CopyMatrix(&ctl->base->floor_matrix, (Mtx *)cur_m);
        if (ctl->base->floor_stamp == ctl->base->prev_floor_stamp) {
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 4; j++) {
                    if (prev_m[i][j] != cur_m[i][j]) {
                        changed = 1;
                    }
                }
            }

            if (changed) {
                sceVu0CopyMatrix(&inv_prev, &mtx_identity);
                inv_prev.m[0].x = prev_m[0][0];
                inv_prev.m[0].y = prev_m[1][0];
                inv_prev.m[0].z = prev_m[2][0];
                inv_prev.m[0].w = 0.0f;
                inv_prev.m[1].x = prev_m[0][1];
                inv_prev.m[1].y = prev_m[1][1];
                inv_prev.m[1].z = prev_m[2][1];
                inv_prev.m[1].w = 0.0f;
                inv_prev.m[2].x = prev_m[0][2];
                inv_prev.m[2].y = prev_m[1][2];
                inv_prev.m[2].z = prev_m[2][2];
                inv_prev.m[2].w = 0.0f;
                inv_prev.m[3].w = 0.0f;
                sceVu0MulMatrix(out, (Mtx *)cur_m, &inv_prev);
                out->m[3].x = cur_m[3][0] - prev_m[3][0];
                out->m[3].y = cur_m[3][1] - prev_m[3][1];
                out->m[3].z = cur_m[3][2] - prev_m[3][2];
                out->m[3].w = 1.0f;
            }
        }

        if (actor->id == 0) {
            MapObj_CheckActivate(ctl->base->area, ctl->base->floor_entry - ctl->base->area->entries,
                    TRIGGER_STEP);
        }
    }

    return changed;
}

void ActorList_TranslateAll(Vec *delta) {
    s32 i;
    Actor **handle;
    Actor ***slot;
    Actor *actor;
    ActorBody *body;
    Vec *vec;

    slot = actor_list.handles;
    for (i = 0; i < ACTOR_MAX; i++) {
        handle = *slot;
        if (handle != NULL) {
            actor = *handle;
            if ((actor->spawned) && actor->active) {
                body = actor->body;
                sceVu0AddVector(&body->pos, &body->pos, delta);
                vec = &(*handle)->body->prev_pos;
                sceVu0AddVector(vec, vec, delta);
                vec = &(*handle)->body->ctl.pos;
                sceVu0AddVector(vec, vec, delta);
                vec = &body->ctl.base->floor_matrix.m[3];
                sceVu0AddVector(vec, vec, delta);
                vec = &(*handle)->body->m.m[3];
                sceVu0AddVector(vec, vec, delta);
                Actor_Translate(*handle, delta);
            }
        }

        slot++;
    }
}

static inline f32 lp(f32 a, f32 b, f32 f, f32 u) {
    return f * a + b * u;
}

void Enemy_Draw(Actor *actor) {
    MdlDrawMode mode;
    MdlDrawMode overlay_mode;
    MdlDrawMode part_mode;
    u32 saved_flag;
    u8 depth_sort;
    MdlRes *res;
    s32 i;
    ActorPartDef *part_def;
    u8 layer0_pass;
    MdlInst **inst;
    MdlFrame *frame;
    ActorPart *part;
    ActorCtl *ctl;
    MapObjArea *area;
    ActorBody *body;
    MapPart *floor_part;
    MapObjEntry *floor_entry;
    MapObjArea **player_area_ref;
    MapObjArea *player_area;
    u32 *group_masks;
    s32 group_mask;
    s32 player_group_mask;
    s16 group;
    s16 light_idx;
    u8 part_idx;
    f32 level;
    f32 inv_level;
    Vec fog_color;
    Vec fog_range;
    Vec fog_range0;
    Vec flash_rgb;
    CollSegment seg;
    Vec light_pos;

    depth_sort = 0;
    layer0_pass = 0;
    saved_flag = game_settings.no_frustum_cull;
    if (actor == NULL) {
        return;
    }

    inst = actor->body->inst;
    res = *(*inst)->res;
    frame = Mdl_GetFrameData(inst);
    ctl = &actor->body->ctl;
    if (!(*inst)->visible) {
        return;
    }

    area = NULL;
    light_idx = -1;
    if (actor->area != NULL) {
        area = *actor->area;
        player_group_mask = 0;
        body = ctl->base;
        floor_part = body->floor_part;
        floor_entry = body->floor_entry;
        group_mask = 0;
        if (map_areas[0] != NULL && *map_areas[0] != NULL && *map_areas[0] == body->area) {
            area = body->area;
        }

        if (map_areas[1] != NULL && *map_areas[1] != NULL && *map_areas[1] == body->area) {
            area = body->area;
        }

        group_masks = area->grp;
        group = area->group;
        if (area->group_override != -2) {
            group = area->group_override;
        }

        if (group != -1) {
            group_mask = group_masks[group];
        }

        if ((player_area_ref = player_map_area) != NULL &&
                (player_area = *player_area_ref) != NULL && player_area != area &&
                player_area->group != -1) {
            player_group_mask = player_area->grp[player_area->group + 0x20];
        }

        if (group == -1) {
            if (floor_part != NULL) {
                if (!floor_part->draw_mode.ungrouped) {
                    return;
                }

                if (floor_part->only_in_area != 0 && player_area_id != floor_part->only_in_area) {
                    return;
                }

                if (!(player_group_mask & (1 << floor_part->group))) {
                    return;
                }
            }

            if (floor_entry != NULL && !(player_group_mask & (1 << floor_entry->group))) {
                return;
            }
        } else {
            if (floor_part != NULL && !(group_mask & (1 << floor_part->group))) {
                return;
            }

            if (floor_entry != NULL && !(group_mask & (1 << floor_entry->group))) {
                return;
            }
        }

        light_idx = actor->light_index;
        if (light_idx == -1) {
            if (floor_part != NULL) {
                light_idx = floor_part->light_index;
            }

            if (floor_entry != NULL) {
                light_idx = floor_entry->light_index;
            }
        }

        if (area != NULL) {
            layer0_pass = area->sys->flags & 1;
        }
    }

    if (light_idx == -1 || area == NULL) {
        frame->lights = default_lights;
    } else {
        frame->lights = area->lights[light_idx];
    }

    Enemy_SetVisible(actor, 1, 0);
    actor->drawn = 1;
    if (layer0_pass) {
        Mdl_SetLayer(inst, actor->def->draw_mode, 0);
        Mdl_UploadLightsCopy(frame, NULL, &res->center, &frame->bones[1].base, 0, 2);
        Fog_RangeToParams(&fog_range0, &actor->fog_range);
        Fog_SetReg(&fog_range0, &actor->fog_color);
        for (i = 0; i < actor->mesh_count; i++) {
            part_idx = actor->bone_draw_parts[i];
            if (part_idx == 0xFF) {
                mode = actor->def->draw_mode;
            } else {
                mode = actor->part_defs[part_idx]->draw_mode;
            }

            if (Mdl_SetLayer(inst, mode, 0)) {
                Mdl_UploadLightsCopy(frame, NULL, &res->center, &frame->bones[1].base, 0, 2);
            }

            if (mode.pass0) {
                Mdl_DrawMesh(*(*inst)->res, *inst, frame, i, mode, 0);
            }
        }

        GsPkt_CloseChain();
    }

    part_mode = actor->def->draw_mode;
    Mdl_SetLayer(inst, part_mode, 3);
    Mdl_UploadLightsCopy(frame, NULL, &res->center, &frame->bones[1].base, 0, 2);
    if (Enemy_GetStatus(actor)) {
        u8 tint;
        s32 tint_idx;

        level = Enemy_GetStatusPulse(actor);
        tint = Enemy_GetStatusTint(actor);
        if (!(level <= 1.0f)) {
            level = 2.0f - level;
        }

        inv_level = 1.0f - level;
        tint_idx = tint;
        fog_color.x = lp(status_tint_colors[tint_idx][0], actor->fog_color.x, level, inv_level);
        fog_color.y = lp(status_tint_colors[tint_idx][1], actor->fog_color.y, level, inv_level);
        fog_color.z = lp(status_tint_colors[tint_idx][2], actor->fog_color.z, level, inv_level);
        fog_color.w = lp(status_tint_colors[tint_idx][3], actor->fog_color.w, level, inv_level);
        fog_range.x = actor->fog_range.x;
        fog_range.y = actor->fog_range.y;
        fog_range.z = lp(status_tint_fog[tint_idx], actor->fog_range.z, level, inv_level);
        fog_range.w = lp(status_tint_fog[tint_idx], actor->fog_range.w, level, inv_level);
        Fog_RangeToParams(&fog_range, &fog_range);
        Fog_SetReg(&fog_range, &fog_color);
    } else {
        Fog_RangeToParams(&fog_range, &actor->fog_range);
        sceVu0CopyVector(&fog_color, &actor->fog_color);
        Fog_SetReg(&fog_range, &fog_color);
    }

    if (Enemy_IsFlashing(actor)) {
        flash_rgb = flash_color;
        flash_rgb.x *= flash_level;
        flash_rgb.y *= flash_level;
        flash_rgb.z *= flash_level;
        Mdl_LerpLightColors(&frame->lights, &flash_rgb, 1.0f);
        flash_level -= 0.05f;
        if (flash_level < 0.0f) {
            flash_level = 1.0f;
        }

        Enemy_ClearFlash(actor);
    }

    level = Enemy_CalcAlpha(actor);
    Mdl_ScaleLightAlpha(&frame->lights, level);
    if (level < 1.0f) {
        depth_sort = 1;
    }

    for (i = 0; i < actor->mesh_count; i++) {
        part_idx = actor->bone_draw_parts[i];
        part_def = actor->part_defs[part_idx];
        if (part_idx == 0xFF) {
            part_mode = actor->def->draw_mode;
        } else {
            part_mode = part_def->draw_mode;
        }

        part_mode.depth_sort |= depth_sort;
        if (Mdl_SetLayer(inst, part_mode, 3)) {
            Fog_SetReg(&fog_range, &fog_color);
            Mdl_UploadLightsCopy(frame, NULL, &res->center, &frame->bones[1].base, 0, 2);
        }

        if (!part_mode.no_pass3) {
            Mdl_DrawMesh(*(*inst)->res, *inst, frame, i, part_mode, depth_sort);
        }

        part_idx = actor->bone_hit_parts[i];
        part_def = actor->part_defs[part_idx];
        part = &actor->parts[part_idx];
        if (part_idx == 0xFF) {
            continue;
        }

        if (part->sfx == NULL) {
            continue;
        }

        if (part->part_flags.f.hidden) {
            continue;
        }

        Seg_Init(&seg, &part_def->hit_pos, &part_def->hit_axis, part_def->hit_pos.w);
        Sfx_SetLine(part->sfx, &seg);
        Sfx_SetTransform(part->sfx, &frame->bones[i + 1].m);
    }

    GsPkt_CloseChain();
    if (!game_settings.no_overlay && !(level <= 0.5f) && res->kagg_count != 0) {
        overlay_mode = part_mode;
        overlay_mode.depth_sort = 0;
        Mdl_SetLayerFixed(overlay_mode, 4);
        Player_CopyLightPos(&light_pos);
        Mdl_DrawWithOverlay(*(*inst)->res, *inst, frame, &light_pos);
        GsPkt_CloseChain();
    }

    game_settings.no_frustum_cull = saved_flag;
}

static inline void Actor_SetDrawnInline(Actor *actor, s32 value) {
    actor->drawn = value;
}

void Enemies_DrawAll(void) {
    Vec v;
    s32 i;
    Actor ***slot;

    if (!game_settings.no_overlay) {
        GsPkt_SetLayerTop(4);
        ScreenFx_BeginOffscreen(0x15E, 0x100, 0x100);
        GsPkt_EndLayer();
    }

    i = 0;
    slot = actor_list.handles;
    for (; i < ACTOR_MAX; i++, slot++) {
        Actor **handle = *slot;

        if (handle != NULL) {
            Actor *actor = *handle;

            if (actor != NULL && actor->id != 0) {
                Enemy_SetVisible(actor, 0, 0);
                Actor_SetDrawnInline(actor, 0);
                if (!actor->busy) {
                    MapObjArea **area_ref = actor->area;
                    MapObjArea *area;

                    if (area_ref == NULL || (area = *area_ref) == NULL ||
                            !area->flags.f.unloading) {
                        if (actor->spawned && actor->active && Enemy_CanAct(actor) != 0) {
                            Enemy_Draw(actor);
                        }
                    }
                }
            }
        }
    }

    if (!game_settings.no_overlay) {
        GsPkt_SetLayerTop(4);
        v.w = (f32)Player_CopyLightPos(0) / 255.0f;
        ScreenFx_EndOffscreen(&v);
        GsPkt_EndLayer();
    }

    Mdl_FlushLayer();
}

void Enemies_RebindData(void) {
    s32 i;

    for (i = 0; i < ACTOR_MAX; i++) {
        Actor **handle = actor_list.handles[i];

        if (handle) {
            Actor *actor = *handle;

            if (actor->spawned) {
                s32 j;
                u8 *data = (*actor->model)->file->addr;

                actor->def = (ActorDef *)(data + actor->def_offset);
                actor->motions = (ActorMotion *)(data + actor->motions_offset);
                for (j = 0; j < actor->part_count; j++) {
                    actor->part_defs[j] = (ActorPartDef *)(data + actor->part_def_offsets[j]);
                }

                actor->body = *actor->body_handle;
                actor->parts = (ActorPart *)(actor->body + 1);
            }
        }
    }
}

void Enemy_Destroy(Actor **handle) {
    Actor *actor;
    MdlRes **model;
    s32 i;
    ActorBody *body;

    actor = *handle;
    model = actor->model;
    actor_list.handles[actor->slot] = 0;
    {
        u16 slot = (*handle)->slot;
        s16 free_idx = actor_list.free_count++;

        actor_list.free_slots[free_idx] = slot;
    }
    if (actor->body_handle != 0) {
        for (i = 0; i < actor->part_count; i++) {
            if (actor->parts[i].sfx != NULL) {
                Sfx_Release(actor->parts[i].sfx);
            }
        }

        if ((*model)->has_tex_dict) {
            Tex_ReleaseList((*model)->file);
        }

        if (((sptr)actor->body->inst) != 0) {
            Mdl_DestroyInstance(enemy_mdl_pool, actor->body->inst);
        }

        if (actor->unk_49C != 0) {
            Pool_Free(enemy_pool, actor->unk_49C);
        }

        if (actor->script != 0) {
            Pool_Free(enemy_pool, actor->script);
        }

        Pool_Free(enemy_pool, actor->body_handle);
    }

    if (actor->def != NULL && (body = actor->body) != NULL && actor->def->has_effects) {
        for (i = 0; i < 8; i++) {
            if (body->effects[i] != NULL) {
                Sfx_Release(body->effects[i]);
            }
        }
    }

    Sfx_FreeStam(actor->sfx_list, 8);
    if (actor->data_slot != 0xFF) {
        EnemyMgr_ReleaseData(handle);
    }

    Pool_Free(enemy_pool, handle);
}

void Enemy_Despawn(Actor *actor) {
    if (actor != NULL) {
        if (!actor->spawned || !actor->active) {
            return;
        }

        Enemy_SetVisible(actor, 0, 1);
        Sfx_ReleaseOwned(actor);
        actor->active = 0;
    }
}

void Enemy_Respawn(Actor *actor) {
    MapObjArea *area;
    MapObjArea **area_ref;
    ActorBody *body;

    if (actor != NULL) {
        if (!(actor->spawned)) {
            actor->respawn_pending = 1;

            return;
        }

        actor->respawn_pending = 0;
        actor->active = 1;
        area_ref = actor->area;
        if (area_ref != NULL) {
            area = *area_ref;
            body = actor->body;
            Map_DecodeTransform((MapTransform *)&area->spawns[actor->spawn_index], &body->pos,
                    &body->rot, &body->scale);
            sceVu0AddVector(&body->pos, &body->pos, &area->offset);
            sceVu0CopyVector(&body->prev_pos, &body->pos);
            sceVu0CopyVector(&body->prev_rot, &body->rot);
        }

        Enemy_InitBody(actor);
        if (actor->id != 0) {
            Enemy_InitState(actor);
            Enemy_SetVisible(actor, 1, 0);
        }
    }
}

static void Enemy_InitBody(Actor *actor) {
    ActorBody *body;
    u32 i;
    ActorPartDef *part_def;
    ActorPart *part;

    if (actor != 0 && actor->id != 0) {
        body = actor->body;
        body->hp = actor->def->max_hp;
        body->dead = 0;
        body->look_blend_rising = 0;
        memset(&body->area, 0, 0x60);
        memset(body->unk_144, 0, sizeof(body->unk_144));
        for (i = 0; i < (u32)actor->part_count; i++) {
            part_def = actor->part_defs[i];
            part = &actor->parts[i];
            part->value = part_def->max_value;
            part->part_flags.f.broken = 0;
            part->part_flags.f.hidden = 0;
            memset(&part->hit_pos, 0, 0x20);
            memset(&part->prev_hit_pos, 0, 0x20);
            memset(&part->attack_seg[0], 0, 0x20);
            memset(&part->prev_attack_seg[0], 0, 0x20);
            if (!(part_def->collider_end.w <= 0.0f)) {
                part->collider_start.w = -100.0f;
                part->collider_end.w = -100.0f;
            }

            Enemy_ReattachPart(actor, i);
            Enemy_ShowPart(actor, i);
        }

        memset(actor->detached_parts, 0, sizeof(actor->detached_parts));
        actor->detached_count = 0;
        actor->busy = 0;
        Script_InitContext(
                actor->script, actor->data_handle, actor->script_offset, SCRIPT_SLOTS_ENEMY);
        Mdl_UpdateBoneMatrices(*body->inst, &mtx_identity, 0);
        Mdl_UpdateBoneMatrices(*body->inst, &mtx_identity, 1);
    }
}

void Enemy_SetSpawn(Actor *actor, MapObjArea **area, u16 spawn_idx) {
    MapSpawn *spawn = &(*area)->spawns[spawn_idx];

    actor->area = area;
    actor->spawn_index = spawn_idx;
    actor->light_index = spawn->light_index;
}

static void Enemy_SetVisible(Actor *actor, s32 visible, s32 show_hidden) {
    ActorBody *body;
    ActorDef *def;
    ActorPart *part;
    s32 i;

    body = actor->body;
    def = actor->def;
    if (actor->parts != NULL) {
        for (i = 0; i < actor->part_count; i++) {
            part = &actor->parts[i];
            if (part != NULL && part->sfx != NULL) {
                if (part->part_flags.f.hidden && show_hidden == 0) {
                    Sfx_SetEnabled(part->sfx, 0);
                } else {
                    Sfx_SetEnabled(part->sfx, visible);
                }
            }
        }
    }

    if (body != NULL && def != NULL) {
        for (i = 0; i < 8; i++) {
            part = &actor->parts[actor->bone_parts[def->effects[i].part]];
            if (body->effects[i] != NULL) {
                if (part != NULL && part->part_flags.f.hidden && show_hidden == 0) {
                    Sfx_SetEnabled(body->effects[i], 0);
                } else {
                    Sfx_SetEnabled(body->effects[i], visible);
                }
            }
        }
    }
}

/* flag is a volatile local of the caller: retail keeps it on the stack. */
static inline FxInstance *Enemy_SpawnSfxInline(Actor *actor, u16 id, volatile s32 *flag) {
    FxInstance *sfx;

    sfx = NULL;
    if (id) {
        if (Sfx_IsLoaded(id)) {
            sfx = Sfx_Spawn(id, 1, 0, 0);
            *flag = 1;
        } else {
            sfx = Sfx_SpawnFromStam(id, (*actor->model)->file, actor->sfx_list, 1, 0, 0);
            *flag = 0;
        }
    }

    return sfx;
}

void Enemy_LoadSfx(Actor *actor) {
    s32 i;
    ActorPart *part;
    /* volatile: retail keeps this local on the stack and reloads it at each use. */
    volatile s32 flag;
    s32 id;
    ActorBody *body;
    u16 unused;

    Sfx_LoadStam((*actor->model)->file, actor->sfx_list, 8);
    for (i = 0; i < actor->part_count; i++) {
        ActorPartDef *part_def = actor->part_defs[i];

        part = &actor->parts[i];
        if (part_def->sfx_id) {
            part->sfx = Enemy_SpawnSfxInline(actor, part_def->sfx_id, &flag);
            part->part_flags.f.shared_sfx = flag;
        }
    }

    if (actor->def->has_effects) {
        body = actor->body;
        body->effects_loaded = 0;
        for (i = 0; i < 8; i++) {
            id = actor->def->effects[i].sfx_id;
            if (id) {
                FxInstance *sfx = NULL;

                if (id) {
                    if (Sfx_IsLoaded(id)) {
                        sfx = Sfx_Spawn(id, 1, 0, 0);
                        flag = 1;
                    } else {
                        sfx = Sfx_SpawnFromStam(
                                id, (*actor->model)->file, actor->sfx_list, 1, 0, 0);
                        flag = 0;
                    }
                }

                body->effects[i] = sfx;
                body->effects_loaded |= (u16)(flag << i);
            }
        }
    }
}

void Enemy_Spawn(Actor **handle) {
    Vec body_bone_pos;
    Vec base_bone_pos;
    char path[256];
    Actor *actor;
    ActorBody *body;
    MdlFrame *frame;
    MdlRes **model;
    s32 i;
    u8 *data;
    ActorPartDef *part_def;
    ActorPart *part;
    MdlInst *inst;

    actor = *handle;
    model = actor->model;
    data = (*model)->file->addr;
    actor->def = (ActorDef *)(data + actor->def_offset);
    actor->motions = (ActorMotion *)(data + actor->motions_offset);
    for (i = 0; i < actor->part_count; i++) {
        actor->part_defs[i] = (ActorPartDef *)(data + actor->part_def_offsets[i]);
    }

    actor->body = actor->body_handle[0];
    actor->parts = (ActorPart *)(actor->body + 1);
    body = actor->body;
    actor->body->inst = Mdl_CreateInstance(enemy_mdl_pool, model, -1, -1);
    actor->body->inst[0]->b2 = 0;
    actor->body->inst[0]->skinned = 1;
    actor->body->pos.y = -170.0f;
    body->hp = actor->def->max_hp;
    actor->collider_count = 0;
    body->base_bone = 0xFF;
    body->body_bone = 0xFF;
    for (i = 0; i < actor->part_count; i++) {
        part_def = actor->part_defs[i];
        part = &actor->parts[i];
        switch (part_def->kind) {
        case ACTOR_PART_PLAYER:
            body->base_bone = part_def->bone;
            body->base_part = i;
            break;
        case ACTOR_PART_BODY:
            body->body_bone = part_def->bone;
            body->body_part = i;
            break;
        }

        part->value = part_def->max_value;
        part->sfx = NULL;
        if (!(part_def->collider_end.w <= 0.0f)) {
            actor->collider_parts[actor->collider_count] = i;
            actor->collider_count++;
            part->collider_start.w = -100.0f;
            part->collider_end.w = -100.0f;
        }
    }

    inst = body->inst[0];
    frame = MDL_FRAME(inst, gs_dbuff_index);
    Mdl_UpdateBoneMatricesCur(inst, &mtx_identity);
    sceVu0CopyVector(&body_bone_pos, &frame->bones[body->body_bone + 1].m.m[3]);
    sceVu0CopyVector(&base_bone_pos, &frame->bones[body->base_bone + 1].m.m[3]);
    body->height = body_bone_pos.y - base_bone_pos.y;
    if (actor_spawn_procs[actor->id] != NULL) {
        actor_spawn_procs[actor->id](actor, 0.0f);
    }

    if (actor->body->scale.x == 0.0f) {
        sceVu0CopyVector(&actor->body->scale, &vec_ones);
    }

    if (actor->area != 0) {
        MapObjArea *area = *actor->area;
        ActorBody *spawn_body = actor->body;

        Map_DecodeTransform((MapTransform *)&area->spawns[actor->spawn_index], &spawn_body->pos,
                &spawn_body->rot, &spawn_body->scale);
        sceVu0AddVector(&spawn_body->pos, &spawn_body->pos, &area->offset);
        sceVu0CopyVector(&spawn_body->prev_pos, &spawn_body->pos);
        sceVu0CopyVector(&spawn_body->prev_rot, &spawn_body->rot);
    }

    actor->unk_49C = 0;
    actor->script = 0;
    if (actor->id != 0) {
        EnemyScr_GetScriptPath(actor->id, path);
        actor->script = Pool_Alloc(enemy_pool, SCRIPT_MGR_SIZE(SCRIPT_SLOTS_ENEMY));
        Script_InitContext(
                actor->script, actor->data_handle, actor->script_offset, SCRIPT_SLOTS_ENEMY);
    }

    if (actor->id != 0) {
        Enemy_UpdateModelMatrix(actor);
    }

    Enemy_LoadSfx(actor);
    actor->awaiting_data = 0;
    actor->spawned = 1;
}

void EnemyData_Parse(Actor **handle, MdlRes **model) {
    s32 def_offset;
    s32 motions_offset;
    u8 *base;
    Actor *actor;
    s32 part_count;
    s32 script_offset;
    StamChunk *chunk;
    StamChunk *child;
    StamBlock *block;
    u32 i;
    u32 count;
    s32 k;
    s32 bone;
    ActorPartDef *part_def;
    s32 part_offsets[24];

    motions_offset = 0;
    def_offset = 0;
    part_count = 0;
    script_offset = 0;
    actor = *handle;
    base = (*model)->file->addr;
    switch (*(s32 *)base) {
    case TAG_STAM:
        chunk = (StamChunk *)(base + ((StamChunk *)base)->child_offset);
        count = ((StamChunk *)base)->child_count;
        for (i = 0; i < count; i++) {
            if (chunk->tag == CHUNK_TAG("STCI")) {
                break;
            }

            chunk = (StamChunk *)((u8 *)chunk + chunk->size);
        }

        child = (StamChunk *)((u8 *)chunk + chunk->child_offset);
        for (i = 0; i < chunk->child_count; i++) {
            switch (child->tag) {
            case TAG_CBDA:
                block = &child->block;
                def_offset = Stam_GetData(block) - base;
                block = (StamBlock *)((u8 *)block + block->next);
                motions_offset = Stam_GetData(block) - base;
                break;
            case TAG_CPTA:
                block = &child->block;
                part_offsets[part_count++] = Stam_GetData(block) - base;
                break;
            case TAG_SCRA:
                block = &child->block;
                script_offset = Stam_GetData(block) - base;
                if (block->size == 0) {
                    script_offset = 0;
                }

                break;
            }

            child = (StamChunk *)((u8 *)child + child->size);
        }

        break;
    }

    actor->body_handle = Pool_Alloc(enemy_pool, part_count * sizeof(ActorPart) + sizeof(ActorBody));
    actor->model = model;
    actor->def_offset = def_offset;
    actor->motions_offset = motions_offset;
    actor->script_offset = script_offset;
    for (k = 0; k < 256; k++) {
        actor->bone_parts[k] = 0xFF;
        actor->bone_draw_parts[k] = 0xFF;
        actor->bone_hit_parts[k] = 0xFF;
        actor->bone_hp_parts[k] = 0xFF;
    }

    for (k = 0; k < part_count; k++) {
        part_def = (ActorPartDef *)(base + part_offsets[k]);
        for (bone = part_def->bone; bone < part_def->bone + part_def->bone_count; bone++) {
            actor->bone_parts[bone] = k;
            if (part_def->own_draw_mode) {
                actor->bone_draw_parts[bone] = (u8)k;
            }

            if (part_def->hittable) {
                actor->bone_hit_parts[bone] = k;
            }

            if (part_def->max_value) {
                actor->bone_hp_parts[bone] = k;
            }
        }
    }

    for (k = 0; k < part_count; k++) {
        actor->part_def_offsets[k] = part_offsets[k];
    }

    actor->mesh_count = (*model)->mesh_count;
    actor->part_count = part_count;
}

void EnemyData_ParseWrap(Actor **handle, MdlRes **model) {
    EnemyData_Parse(handle, model);
}

MdlRes **EnemyData_LoadTextures(MemPoolBlock *data) {
    MdlRes *res;
    MdlRes **handle;
    MemPoolBlock *ttix;

    ttix = NULL;
    handle = Mdl_Load(enemy_mdl_pool, data);
    if (handle == NULL) {
        return NULL;
    }

    res = *handle;
    if (res->has_tex_dict != 0) {
        ttix = res->file;
    }

    if (ttix != NULL) {
        Tex_RegisterTtix(ttix);
    }

    return handle;
}

#pragma explicit_zero_data on

s32 enemy_list_unused_a[] = { 0, 0 };
s32 enemy_list_unused_b[] = { 0, 0 };

#pragma explicit_zero_data reset
