#include "game/effect.h"
#include "game/gfx.h"
#include "game/map.h"
#include "game/sound.h"
#include "game/enemy.h"
#include "sdk/math.h"
#include "game/map_object.h"
#include "game/item.h"
#include "game/player.h"

static inline void MapColl_RecordHit(CollHit *hit, MapObjArea *area, MdlRes *model, s32 part) {
    hit->model = model;
    hit->part = part;
    hit->object = area;
    hit->state = NULL;
    hit->entry = NULL;
}

s32 MapColl_CapsuleCastAll(MapObjArea *area, CollHit *hit, Vec *endpoints, u8 mask, u8 first_hit) {
    MapPartState *part_state;
    MdlRes *model;
    s32 part;
    s32 found;
    MdlFrame *frames;
    MapPart *part_def;
    CollMeshOffsets *meshes;
    u8 *data;
    s32 *offsets;
    u32 mesh_idx;

    found = 0;
    if (!mask || area == NULL) {
        return 0;
    }

    if (area->flags.f.no_collision || !area->flags.f.active) {
        return 0;
    }

    if (area->res == NULL || (model = *area->res) == NULL) {
        return 0;
    }

    part_def = area->parts;
    part_state = area->part_states;
    meshes = (CollMeshOffsets *)((uptr)model->meshes + model->mesh_count * sizeof(MdlMesh) +
                                 model->motion_count * sizeof(MdlMotion) +
                                 model->track_count * sizeof(s32));
    data = model->file->addr;
    frames = Mdl_GetFrameData(part_state->model);
    if (frames == NULL || model->hitg_count == 0) {
        return 0;
    }

    for (part = 0; part < area->part_count; part++, part_def++, part_state++) {
        if (part_def->coll_mesh != -1 && part_state->flags.f.collidable &&
                !part_state->flags.f.no_collision) {
            mesh_idx = frames->bones[part + 1].coll_mesh;
            if (mesh_idx != 0xFF && mesh_idx < model->hitg_count) {
                offsets = meshes[mesh_idx];
                if (offsets[MESH_COUNTS] != 0 && offsets[MESH_BOUNDS] != 0 &&
                        Coll_CapsuleVsMesh(hit, offsets, data, endpoints, endpoints + 1,
                                &frames->bones[part + 1].m, mask, 1)) {
                    MapColl_RecordHit(hit, area, model, part);
                    found = 1;
                    if (first_hit) {
                        return found;
                    }
                }
            }
        }
    }

    return found;
}

s32 MapColl_SphereCastAll(MapObjArea *area, CollHit *hit, Vec *sphere, u8 mask, u8 first_hit) {
    MapPartState *part_state;
    MdlRes *model;
    s32 part;
    s32 found;
    MdlFrame *frames;
    MapPart *part_def;
    CollMeshOffsets *meshes;
    u8 *data;
    s32 *offsets;
    u32 mesh_idx;

    found = 0;
    if (!mask || area == NULL) {
        return 0;
    }

    if (area->flags.f.no_collision || !area->flags.f.active) {
        return 0;
    }

    if (area->res == NULL || (model = *area->res) == NULL) {
        return 0;
    }

    part_def = area->parts;
    part_state = area->part_states;
    meshes = (CollMeshOffsets *)((uptr)model->meshes + model->mesh_count * sizeof(MdlMesh) +
                                 model->motion_count * sizeof(MdlMotion) +
                                 model->track_count * sizeof(s32));
    data = model->file->addr;
    frames = Mdl_GetFrameData(part_state->model);
    if (frames == NULL || model->hitg_count == 0) {
        return 0;
    }

    for (part = 0; part < area->part_count; part++, part_def++, part_state++) {
        if (part_def->coll_mesh != -1 && part_state->flags.f.collidable &&
                !part_state->flags.f.no_collision) {
            mesh_idx = frames->bones[part + 1].coll_mesh;
            if (mesh_idx != 0xFF && mesh_idx < model->hitg_count) {
                offsets = meshes[mesh_idx];
                if (offsets[MESH_COUNTS] != 0 && offsets[MESH_BOUNDS] != 0 &&
                        Coll_SphereVsMesh(
                                hit, offsets, data, sphere, &frames->bones[part + 1].m, mask, 1)) {
                    MapColl_RecordHit(hit, area, model, part);
                    found = 1;
                    if (first_hit) {
                        return found;
                    }
                }
            }
        }
    }

    return found;
}

static void Map_GetNodeTransform(MdlRes *res, MdlFrame *frame, s32 i, Vec *pivot, Mtx *m) {
    MdlMesh *meshes;
    MdlBone *bone;
    u8 *data;
    sptr geom;
    u8 mesh_idx;

    meshes = res->meshes;
    bone = &frame->bones[i];
    data = res->file->addr;
    mesh_idx = bone->index;
    if (mesh_idx == 0xFF) {
        sceVu0CopyVector(pivot, &vec_zero);
        sceVu0CopyMatrix(m, &mtx_identity);
    } else {
        geom = (sptr)data + meshes[mesh_idx].geom;
        /* read as a byte: the has_bounds bit-field test fills the branch delay slot differently */
        if (*(u8 *)(geom + 0xF) & 1) {
            sceVu0CopyVector(pivot, (void *)(geom + 0x10));
            sceVu0CopyMatrix(m, (Mtx *)bone);
        } else {
            sceVu0CopyVector(pivot, &vec_zero);
            sceVu0CopyMatrix(m, &mtx_identity);
        }
    }
}

static inline void Map_BuildPartMatrixInline(MapPart *part, Mtx *m) {
    f32 pos[4];
    f32 rot[4];
    f32 scl[4];
    u32 k;

    for (k = 0; k < 3; k++) {
        pos[k] = part->pos[k];
        rot[k] = FIX12_SCALE * part->rot[k];
        scl[k] = FIX12_SCALE * u2f(part->scale[k]);
    }

    pos[3] = 1.0f;
    rot[3] = 0.0f;
    scl[3] = 1.0f;
    Mtx_Compose(m, (Vec *)pos, (Vec *)rot, (Vec *)scl);
}

static inline void Map_BuildPartMatrixInlineB(MapPart *part, Mtx *m) {
    f32 pos[4];
    f32 rot[4];
    f32 scl[4];
    s32 k;

    for (k = 0; k < 3; k++) {
        pos[k] = part->pos[k];
        rot[k] = FIX12_SCALE * part->rot[k];
        scl[k] = FIX12_SCALE * u2f(part->scale[k]);
    }

    pos[3] = 1.0f;
    rot[3] = 0.0f;
    scl[3] = 1.0f;
    Mtx_Compose(m, (Vec *)pos, (Vec *)rot, (Vec *)scl);
}

static void Map_DrawArea(MapObjArea *area, s32 (*filter)(MdlInst **, MdlDrawMode)) {
    u32 *masks;
    u32 mask;
    u32 player_mask;
    u32 drawn_groups;
    s16 group;
    MdlRes *res;
    s32 group_idx;
    MdlInst **inst;
    s32 i;
    MdlFrame *frame;
    MapPart *part;
    MapPartState *state;
    MapObjArea *player_area;
    s16 player_group;
    u32 bit;
    MapFog *fog;
    s32 light;
    MdlDrawMode mode;
    Vec head_pos;
    Vec fog_range;
    Mtx mtx;
    Vec pivot;
    Vec translation;

    masks = area->grp;
    mask = 0;
    player_mask = 0;
    drawn_groups = 0;
    if (!area->flags.f.active) {
        return;
    }

    group = area->group;
    if (area->group_override != -2) {
        group = area->group_override;
    }

    group_idx = group;
    if (group_idx != -1) {
        mask = masks[group_idx];
    }

    if (player_map_area != 0 && (player_area = *player_map_area) != 0 && player_area != area) {
        player_group = player_area->group;
        if (player_area->group_override != -2) {
            player_group = player_area->group_override;
        }

        if (player_group != -1) {
            player_mask = player_area->grp[player_group + 0x20];
        }
    }

    inst = area->part_states->model;
    frame = Mdl_GetFrameData(inst);
    part = area->parts;
    state = area->part_states;
    res = *(*inst)->res;
    for (i = 0; i < area->part_count; i++, part++, state++) {
        mode.w = part->draw_mode.w;
        if (part->mesh_index == -1) {
            continue;
        }

        if (part->flags.f.hidden) {
            continue;
        }

        if (!state->flags.f.collidable) {
            continue;
        }

        part->flags.f.drawn = 0;
        if (group_idx == -1) {
            if (!mode.ungrouped) {
                continue;
            }

            if (part->only_in_area != 0 && player_area_id != part->only_in_area) {
                continue;
            }

            bit = 1 << part->group;
            if (!(player_mask & bit)) {
                continue;
            }
        } else {
            bit = 1 << part->group;
            if (!(mask & bit)) {
                continue;
            }
        }

        drawn_groups |= bit;
        part->flags.f.drawn = 1;
        if (filter(inst, mode) != 0) {
            continue;
        }

        if (part->flags.f.follow_head) {
            Map_BuildPartMatrixInline(part, &frame->bones[i + 1].base);
            Map_BuildPartMatrixInlineB(part, &frame->bones[i + 1].m);
            Player_GetPrevHeadPos(&head_pos);
            sceVu0AddVector(
                    &frame->bones[i + 1].base.m[3], &frame->bones[i + 1].base.m[3], &head_pos);
            sceVu0AddVector(&frame->bones[i + 1].m.m[3], &frame->bones[i + 1].m.m[3], &head_pos);
            frame->bones[i + 1].base.m[3].w = 1.0f;
            frame->bones[i + 1].m.m[3].w = 1.0f;
        }

        fog = part->flags.f.has_fog ? Map_FindFog(area, part->fog_id) : 0;
        if (fog != 0) {
            Fog_RangeToParams(&fog_range, &fog->range);
            Fog_SetReg(&fog_range, &fog->color);
        } else {
            Fog_ApplyDefault();
        }

        light = part->light_index;
        Map_GetNodeTransform(res, frame, i + 1, &pivot, &mtx);
        sceVu0CopyVector(&translation, &mtx.m[3]);
        sceVu0CopyVector(&mtx.m[3], &vec_zero);
        {
            f32 pivot_w;

            mtx.m[3].w = 1.0f;
            pivot_w = pivot.w;
            pivot.w = 1.0f;
            sceVu0ApplyMatrix(&pivot, &mtx, &pivot);
            pivot.w = pivot_w;
        }
        sceVu0CopyVector(&mtx.m[3], &translation);
        if ((s8)light == -1) {
            Mdl_UploadLightsCopy(frame, &default_lights, &pivot, &mtx, 0xC, 0);
        } else {
            Mdl_UploadLightsCopy(frame, &area->lights[(s8)light], &pivot, &mtx, 0xC, 0);
        }

        Mdl_DrawBoneMesh(*(*inst)->res, *inst, frame, i + 1, mode);
        area->parts_drawn++;
    }

    GsPkt_CloseChain();
    MapObj_DrawAll(area, filter, mask, drawn_groups, group);
}

static s32 Map_FilterOpaque(MdlInst **inst, MdlDrawMode mode) {
    if (!mode.pass0) {
        return 1;
    }

    Mdl_SetLayer(inst, mode, 0);

    return 0;
}

static s32 Map_FilterTranslucent(MdlInst **inst, MdlDrawMode mode) {
    if (mode.no_pass3) {
        return 1;
    }

    Mdl_SetLayer(inst, mode, 3);

    return 0;
}

void Map_Draw(MapObjArea *area) {
    area->parts_drawn = 0;
    area->objects_drawn = 0;
    if (!area->flags.f.no_draw && !area->flags.f.unloading) {
        Gfx_SetCullFar(u2f(area->sys->cull_far));
        if (area->sys->flags & MAP_SYS_DRAW_OPAQUE) {
            Map_DrawArea(area, Map_FilterOpaque);
        }

        Map_DrawArea(area, Map_FilterTranslucent);
        Mdl_FlushLayer();
        if (area->moved_frames) {
            area->moved_frames--;
        }
    }
}

void Map_ApplyCullFar(MapObjArea *area) {
    u32 far = area->sys->cull_far;

    Gfx_SetCullFar(far);
}

MapLightDef *Map_GetLightDef(MapObjArea *area, s32 i) {
    return &area->ltd[i];
}

void Map_BuildLights(MapObjArea *area) {
    s32 i;

    for (i = 0; i < area->ltd_count; i++) {
        MapLightDef *def = &area->ltd[i];

        Light_BuildModelLights(&area->lights[i], &def->v[0], &def->v[2], &vec_zero, &vec_zero,
                &def->v[1], &def->v[3], &vec_zero, &vec_zero, &def->v[5], &def->v[4]);
    }
}

static void Map_UpdateSfxVisibility(MapObjArea *area) {
    MapSfxEntry *entry;
    s32 mask;
    s32 player_mask;
    s32 i;
    MapSfxSlot *slot;
    s32 entry_off;
    s32 slot_off;
    s32 group_idx;
    MapObjArea *player_area;
    u32 *masks;
    s16 group;

    player_mask = 0;
    mask = 0;
    if (area != NULL && area->flags.f.active) {
        masks = area->grp;
        group = area->group;
        if (area->group_override != -2) {
            group = area->group_override;
        }

        group_idx = group;
        if (group_idx != -1) {
            mask = masks[group_idx];
        }

        if (player_map_area != NULL && (player_area = *player_map_area) != NULL &&
                player_area != area && player_area->group != -1) {
            player_mask = player_area->grp[player_area->group + 0x20];
        }

        i = 0;
        if (0 < area->sfx_count) {
            entry_off = 0;
            slot_off = 0;
            do {
                entry = (MapSfxEntry *)((s8 *)area->sfx_entries + entry_off);
                slot = (MapSfxSlot *)((s8 *)area->sfx_slots + slot_off);
                if (slot->effect != NULL && !slot->manual_visibility) {
                    Sfx_SetEnabled(slot->effect, 0);
                    if (entry->grp_bit < 0x20) {
                        if (group_idx == -1) {
                            if (!(player_mask & (1 << entry->grp_bit))) {
                            } else {
                                goto on;
                            }
                        } else if (!(mask & (1 << entry->grp_bit))) {
                        } else {
                            goto on;
                        }
                    } else if (group_idx != -1) {
on:
                        Sfx_SetEnabled(slot->effect, 1);
                    }
                }

                i++;
                entry_off += sizeof(MapSfxEntry);
                slot_off += sizeof(MapSfxSlot);
            } while (i < area->sfx_count);
        }
    }
}

static inline s32 Map_IsSpawnInRange(MapSpawn *spawn, MapObjArea *area, u16 *range) {
    Vec pos;
    Vec player_pos;
    /* volatile: retail keeps this local on the stack and reloads it at each use. */
    volatile f32 dy;
    f32 dist;
    s32 k;

    Player_GetFootPos(&player_pos);
    for (k = 0; k < 3; k++) {
        (&pos.x)[k] = spawn->pos[k];
    }

    pos.w = 1.0f;
    sceVu0AddVector(&pos, &pos, &area->offset);
    dy = fabsf(pos.y - player_pos.y);
    dist = Vec_DistXZ(&pos, &player_pos);
    if (u2f(range[0]) < dist) {
        goto no;
    }

    if (range[1] == 0) {
        goto yes;
    }

    if (dy <= u2f(range[1])) {
        goto yes;
    }

no:

    return 0;
yes:

    return 1;
}

static void Map_UpdateEnemySpawns(MapObjArea *area) {
    s32 slot;
    s32 i;
    MapSpawn *spawn;
    MapSpawnState *state;
    u32 spawn_id;
    u32 word;
    u32 bit;
    u32 *spawned;
    MapSpawn *re_spawn;
    Actor *enemy;
    u32 re_bit;
    u32 re_word;
    MapSpawnState *re_state;
    u32 *held;

    slot = -1;
    if (map_areas[0] && *map_areas[0] == area) {
        slot = 0;
    }

    if (map_areas[1] && *map_areas[1] == area) {
        slot = 1;
    }

    for (i = 0; i < area->spawn_count; i++) {
        spawn = &area->spawns[i];
        state = &area->spawn_states[i];
        spawn_id = spawn->id % 100;
        word = spawn_id >> 5;
        bit = 1 << (spawn_id & 31);
        if (MapState_GetCounter(area->id, spawn_id) < spawn->max_count) {
            spawned = &area->spawned[word];
            if (!(*spawned & bit) && Map_IsSpawnInRange(spawn, area, (u16 *)&spawn->spawn_range)) {
                state->frame = Frame_IncCounter();
                state->enemy = EnemyData_Alloc(spawn->enemy_id);
                Enemy_SetSpawn(*state->enemy, map_areas[slot], i);
                *spawned |= bit;
            }
        }
    }

    for (i = 0; i < area->spawn_count; i++) {
        re_spawn = &area->spawns[i];
        re_state = &area->spawn_states[i];
        spawn_id = re_spawn->id % 100;
        re_word = spawn_id >> 5;
        re_bit = 1 << (spawn_id & 31);
        if (re_state->enemy == 0) {
            continue;
        }

        enemy = *re_state->enemy;
        if (enemy == 0) {
            continue;
        }

        if (!enemy->spawned) {
            continue;
        }

        if (enemy->spawned && enemy->active) {
            if ((u8)Enemy_IsRemoved(enemy) == 1) {
                Enemy_Despawn(enemy);
                if (!re_spawn->flags.uncounted && area->enemies_active) {
                    area->enemies_active--;
                }

                area->respawn_held[re_word] |= re_bit;
            } else if (!re_spawn->flags.uncounted &&
                       !Map_IsSpawnInRange(re_spawn, area, (u16 *)&re_spawn->spawn_range)) {
                Enemy_Despawn(enemy);
                if (area->enemies_active) {
                    area->enemies_active--;
                }

                area->respawn_held[re_word] |= re_bit;
            }
        } else if (MapState_GetCounter(area->id, spawn_id) < re_spawn->max_count) {
            if (re_spawn->flags.mode != 2 || (area->respawn_enabled[re_word] & re_bit)) {
                if (Map_IsSpawnInRange(re_spawn, area, (u16 *)&re_spawn->respawn_range)) {
                    if (!re_spawn->flags.uncounted &&
                            !(area->enemies_active < area->sys->enemy_limit)) {
                        if (!re_spawn->flags.b4) {
                            area->respawn_held[re_word] |= re_bit;
                        }
                    } else if (re_spawn->flags.mode == 1) {
                        Enemy_Respawn(enemy);
                        if (!re_spawn->flags.uncounted) {
                            area->enemies_active++;
                        }
                    } else {
                        held = &area->respawn_held[re_word];
                        if (!(*held & re_bit)) {
                            if ((u32)Rand_Next() % 100 < re_spawn->respawn_chance) {
                                Enemy_Respawn(enemy);
                                if (!re_spawn->flags.uncounted) {
                                    area->enemies_active++;
                                }
                            }

                            *held |= re_bit;
                        }
                    }
                } else {
                    area->respawn_held[re_word] &= ~re_bit;
                }
            }
        }
    }
}

void Map_UpdateBones(MapObjArea *area) {
    if (area == NULL || area->part_states == NULL) {
        return;
    }

    Mdl_UpdateBoneMatricesCur(*area->part_states->model, &mtx_identity);
    MapObj_ResetBones(area);
}

void Map_UpdateArea(MapObjArea *area, f32 dt) {
    ScriptMgr **script;

    Mdl_UpdateBoneMatricesCur(*area->part_states->model, &mtx_identity);
    MapObj_UpdateAll(area, dt);
    Map_UpdateEnemySpawns(area);
    Map_UpdateSfxVisibility(area);
    script = area->script;
    if (script != NULL) {
        Script_RunAll(*script);
    }
}

static inline f32 Map_CompareOffset(Vec *a, Vec *b) {
    f32 d;

    if ((d = a->x - b->x) != 0.0f) {
        return d;
    }

    if ((d = a->y - b->y) != 0.0f) {
        return d;
    }

    d = a->z - b->z;

    return d != 0.0f ? d : 0.0f;
}

void Map_SetOrigin(MapObjArea *area, Vec *offset) {
    if (Map_CompareOffset(&area->offset, offset) != 0.0f) {
        sceVu0CopyVector(&area->offset, offset);
        area->offset.w = 0.0f;
        area->moved_frames = 2;
        if (area->flags.f.active) {
            sceVu0CopyVector(&(*area->part_states->model)->root_offset, &area->offset);
        }
    }
}

void Map_RecenterWorld(void) {
    Vec shift;
    s32 side;
    MapObjArea **other;
    MapObjArea *area;

    side = !map_slot;
    if (recenter_state != 0) {
        sceVu0CopyVector(&shift, &recenter_offset);
        area = *map_areas[side];
        if (Map_CompareOffset(&area->offset, &vec_zero) != 0.0f) {
            sceVu0CopyVector(&area->offset, &vec_zero);
            area->offset.w = 0.0f;
            area->moved_frames = 2;
            if (area->flags.f.active) {
                sceVu0CopyVector(&(*area->part_states->model)->root_offset, &area->offset);
            }
        }

        sceVu0ScaleVector(&shift, &shift, -1.0f);
        other = map_areas[!side];
        if (other != 0) {
            area = *other;
            if (Map_CompareOffset(&area->offset, &shift) != 0.0f) {
                sceVu0CopyVector(&area->offset, &shift);
                area->offset.w = 0.0f;
                area->moved_frames = 2;
                if (area->flags.f.active) {
                    sceVu0CopyVector(&(*area->part_states->model)->root_offset, &area->offset);
                }
            }
        }

        ActorList_TranslateAll(&shift);
        ItemObj_UpdateTransforms(&shift);
        Sfx_OffsetAll(&shift);
        ScreenFx_SetFadeColor(&shift);
        Light_OffsetAll(&shift);
        PointLight_OffsetAll(&shift);
        Glow_OffsetAll(&shift);
        SndEmit_OffsetPositions(&shift);
        recenter_state = -1;
    }
}

void Map_ResetArea(MapObjArea *area) {
    u8 *base;
    sptr ptr;
    s32 i;

    base = (*area->res)->file->addr;
    if (area->part_count) {
        area->parts = (MapPart *)(base + area->par_offset);
    }

    if (area->entry_count) {
        area->entries = (MapObjEntry *)(base + area->obj_offset);
    }

    if (area->spawn_count) {
        area->spawns = (MapSpawn *)(base + area->chr_offset);
    }

    if (area->ite_count) {
        area->items = (MapItem *)(base + area->ite_offset);
    }

    if (area->ltd_count) {
        area->ltd = (MapLightDef *)(base + area->ltd_offset);
    }

    if (area->ltp_count) {
        area->ltp = (MapGlow *)(base + area->ltp_offset);
    }

    if (area->se_count) {
        area->se = (MapSeSource *)(base + area->se_offset);
    }

    if (area->sfx_count) {
        area->sfx_entries = (MapSfxEntry *)(base + area->sfx_offset);
    }

    if (area->fog_count) {
        area->fog = (MapFog *)(base + area->fog_offset);
    }

    if (area->eff_count) {
        area->eff = (MapPointLight *)(base + area->eff_offset);
    }

    area->scr = area->scr_offset ? (s8 *)(base + area->scr_offset) : 0;
    area->msg = area->msg_offset ? (MapMsgTable *)(base + area->msg_offset) : 0;
    area->grp = (u32 *)(base + area->grp_offset);
    area->sys = (MapSys *)(base + area->sys_offset);
    area->nodes = (MapObjNode *)(base + area->node_offset);
    area->rout = area->rout_offset ? (MapRoute *)(base + area->rout_offset) : 0;
    area->links = area->sys->links;
    ptr = (sptr)*area->work;
    if (area->part_count) {
        area->part_states = (MapPartState *)ptr;
    }

    ptr += area->part_count * sizeof(MapPartState);
    if (area->spawn_count) {
        area->spawn_states = (MapSpawnState *)ptr;
    }

    ptr += area->spawn_count * sizeof(MapSpawnState);
    if (area->ite_count) {
        area->item_states = (MapItemState *)ptr;
    }

    ptr += area->ite_count * sizeof(MapItemState);
    ptr = (ptr + 0xF) & ~0xF;
    if (area->entry_count) {
        area->states = (MapObjState *)ptr;
    }

    ptr += area->entry_count * sizeof(MapObjState);
    ptr = (ptr + 0xF) & ~0xF;
    if (area->ltd_count) {
        area->lights = (MdlLights *)ptr;
    }

    ptr += area->ltd_count * sizeof(MdlLights);
    if (area->ltp_count) {
        area->glows = (s32 *)ptr;
    }

    ptr += area->ltp_count * 4;
    if (area->sfx_count) {
        area->sfx_slots = (MapSfxSlot *)ptr;
    }

    ptr += area->sfx_count * sizeof(MapSfxSlot);
    if (area->animation_count) {
        area->animations = (MapObjAnimationMap *)ptr;
    }

    for (i = 0; i < area->animation_count; i++) {
        MapObjAnimationMap *anim = &area->animations[i];

        anim->motion_ids = (*area->res)->file->addr + anim->motion_offset;
    }
}

void Map_CopyOrigin(MapObjArea *area, void *out) {
    sceVu0CopyVector(out, &area->offset);
}

Vec recenter_offset;
