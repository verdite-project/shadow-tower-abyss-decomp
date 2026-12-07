#include "game/effect.h"
#include "game/gfx.h"
#include "game/map.h"
#include "game/player.h"
#include "game/model.h"
#include "game/map_object.h"
#include "game/item_id.h"
#include "game/math.h"

static void MapObj_RestoreState(MapObjArea *area, u32 i);
void MapObj_SpawnContainedItem(
        MapObjArea *area, s32 idx, s32 item_id, MapObjEntry *entry, s32 lift);
/* As this unit's calls were compiled (s16 id, u16 slot); item.h's types convert them. */
s32 Inventory_CanObtain(s16, s32);
void ItemObj_SpawnFromMap(MapObjArea **, s32, Vec *, Vec *, u16);

void MapObj_UpdateAll(MapObjArea *area, f32 dt) {
    s32 i;
    MapObjEntry *entry;
    MapObjState *state;
    MapObjNode *node;
    MdlInst **handle;
    MdlInst *model;
    MdlRes **res;
    s32 run_events;
    MapObjState *auto_state;
    MapObjEntry *auto_entry;
    MdlFrame *frame;
    f32 length;
    u8 anim_done;
    u16 effect_id;
    Vec player_pos;
    MapObjState *sel_state;
    MapObjEntry *sel_entry;
    MapObjNode *nodes;

    for (i = 0; i < area->entry_count; i++) {
        entry = &area->entries[i];
        state = &area->states[i];
        run_events = 0;
        if (!area->flags.f.restored) {
            MapObj_RestoreState(area, i);
        }

        sel_state = &area->states[i];
        sel_entry = &area->entries[i];
        nodes = area->nodes;
        node = &nodes[sel_entry->node_index];
        if (sel_state->status && node->flags.f.has_alternate_model) {
            node = &nodes[node->alternate_node_index];
            handle = sel_state->alternate_model;
        } else {
            handle = sel_state->model;
        }

        model = *handle;
        res = model->res;
        sceVu0CopyVector(&model->root_offset, &area->offset);
        if (area->moved_frames != 0) {
            state->refresh_frames = 2;
        }

        MapObj_CheckProximity(entry, state, area->id, i);
        switch (node->type) {
        case MAP_OBJ_STATIC:
            MapObj_UpdateIdleAnim(area, dt, i, 0.0f);
            break;
        case MAP_OBJ_TRIGGER:
            auto_entry = &area->entries[i];
            auto_state = &area->states[i];
            if (auto_state->triggered) {
                break;
            }

            if (auto_entry->flags.trigger_kind == MAP_OBJ_TRIGGER_PROXIMITY) {
                frame = Mdl_GetFrameData(auto_state->model);
                Player_GetFootPos(&player_pos);
                if (Vec_DistB(&player_pos, &frame->bones[1].m.m[3]) <=
                        (f32)auto_entry->trigger_distance) {
                    MapObj_SetAnimFrame(area, i, 0xB, 0, 0.0f, 1.0f);
                    auto_state->triggered = 1;
                    MapState_SetField(area->id, i, 1);
                    break;
                }
            }

            MapObj_UpdateIdleAnim(area, dt, i, 0.0f);
            break;
        case MAP_OBJ_BREAKABLE:
            MapObj_UpdateStatus(area, i, dt, 0.0f);
            break;
        case MAP_OBJ_CONTAINER:
            if (!area->states[i].opened) {
                MapObj_UpdateIdleAnim(area, dt, i, 0.0f);
            }

            break;
        case MAP_OBJ_SWING_TRIGGER:
            MapObj_UpdateNearTrigger(area, i, dt, 0.0f);
            break;
        case MAP_OBJ_CORPSE:
            if (!area->states[i].searched) {
                MapObj_UpdateIdleAnim(area, dt, i, 0.0f);
            }

            break;
        }

        if ((entry->anim_flags.f.animate_always ||
                    (!entry->anim_flags.f.animate_always && state->visible && state->drawn)) &&
                (*res)->motion_count != 0 && state->anim_playing) {
            length = Mdl_GetMotionLength(*res, model->motion);
            model->prev_frame = model->frame;
            if (state->anim_reverse) {
                model->frame -= dt * model->speed;
            } else {
                model->frame += dt * model->speed;
            }

            anim_done = state->anim_done;
            if (!anim_done && state->visible) {
                run_events = 1;
            }

            if (state->anim_loop) {
                if (state->anim_reverse) {
                    if (model->frame < 0.0f) {
                        model->frame = model->frame + length;
                    }
                } else {
                    if (!(model->frame <= length)) {
                        model->frame = model->frame - length;
                    }
                }
            } else {
                if (anim_done) {
                    state->anim_playing = 0;
                }

                if (state->anim_reverse) {
                    if (model->frame < 0.0f) {
                        model->frame = 0.0f;
                        state->anim_done = 1;
                    }
                } else {
                    if (!(model->frame <= length)) {
                        model->frame = length;
                        state->anim_done = 1;
                    }
                }
            }

            Mdl_AnimateAll(model, model->motion, model->frame);
            state->refresh_frames = 2;
        }

        if (state->refresh_frames) {
            Mdl_UpdateBoneMatricesCur(model, (Mtx *)state);
            state->refresh_frames--;
        }

        if (run_events) {
            map_obj_event_area = area;
            Mdl_RunMotionEvents(model, model->motion, model->frame, model->prev_frame,
                    (MdlMotionEventFn)MapObj_OnMotionEvent);
        }

        frame = Mdl_GetFrameData(handle);
        if (!state->finished && state->visible && !state->status && node->flags.f.collidable) {
            sceVu0CopyVector(&state->collision_sphere, &node->collision_sphere);
            state->collision_sphere.w = 1.0f;
            sceVu0ApplyMatrix(
                    &state->collision_sphere, &frame->bones[1].m, &state->collision_sphere);
            state->collision_sphere.w = node->collision_sphere.w * state->max_scale;
        }

        if (!area->flags.f.restored && entry->flags.has_effect &&
                (effect_id = node->effect_id) != 0) {
            if (Sfx_IsLoaded(effect_id)) {
                state->sfx = Sfx_Spawn(node->effect_id, 0, 0, 0);
            } else {
                state->sfx = Sfx_SpawnFromStam(
                        node->effect_id, (*area->res)->file, area->sfx_list, 0, 0, 0);
            }
        }

        if (state->sfx != 0) {
            if (node->sfx_mesh < (*res)->mesh_count) {
                Sfx_SetTransform(state->sfx, &frame->bones[node->sfx_mesh + 1].m);
            } else {
                Sfx_SetTransform(state->sfx, &frame->bones[1].m);
            }
        }
    }

    area->flags.f.restored = 1;
}

static void MapObj_RestoreState(MapObjArea *area, u32 i) {
    MapObjNode *node;
    MdlInst *model;
    MdlInst **handle;
    s32 saved;
    MapObjState *state;
    MapObjEntry *entry;
    s32 mode;
    MdlRes **res;

    entry = &area->entries[i];
    state = &area->states[i];
    node = &area->nodes[entry->node_index];
    if (state->status && node->flags.f.has_alternate_model) {
        node = &area->nodes[node->alternate_node_index];
        handle = state->alternate_model;
    } else {
        handle = state->model;
    }

    model = *handle;
    res = model->res;
    if ((node->flags.f.idle_motion) && (*res)->motion_count != 0) {
        mode = entry->flags.mode;
        if (mode == 1) {
            MapObj_SetAnimFrame(area, i, 0, 0x80, 0.0f, 1.0f);
        } else if (mode == 2) {
            MapObj_SetAnimFrame(area, i, 0, 0, 0.0f, 1.0f);
            state->idle_anim = 1;
        }
    }

    saved = MapState_GetField(area->id, i);
    switch (node->type) {
    case MAP_OBJ_STATIC:
        break;
    case MAP_OBJ_TRIGGER:
        if (saved & 1) {
            MapObj_SetAnimFrame(area, i, 0xB, 1, 0.0f, 1.0f);
            state->triggered = 1;
        }

        break;
    case MAP_OBJ_BREAKABLE:
        if (saved & 1) {
            MapObjState *sel_state;
            MapObjNode *sel_node;
            MapObjEntry *sel_entry;

            state->status = MAP_OBJ_STATUS_FINISHED;
            state->finished = 1;
            sel_state = &area->states[i];
            sel_entry = &area->entries[i];
            sel_node = &area->nodes[sel_entry->node_index];
            if (sel_state->status && sel_node->flags.f.has_alternate_model) {
                sel_node = &area->nodes[sel_node->alternate_node_index];
                handle = sel_state->alternate_model;
            } else {
                handle = sel_state->model;
            }

            model = *handle;
            MapObj_SetAnimFrame(area, i, 1, 1, 0.0f, 1.0f);
            if (sel_node->flags.f.fade_on_break) {
                state->visible = 0;
            }

            if (!(saved & 2)) {
                MapObj_SpawnContainedItem(area, i, entry->item_id, entry, 0);
            }
        }

        break;
    case MAP_OBJ_CONTAINER:
        if (saved & 1) {
            MapObj_SetAnimFrame(area, i, 0xA, 1, 0.0f, 1.0f);
            state->opened = 1;
            if (!(saved & 2)) {
                MapObj_SpawnContainedItem(area, i, entry->item_id, entry, 1);
            }
        }

        break;
    case MAP_OBJ_SWING_TRIGGER:
        state->triggered = 0;
        break;
    case MAP_OBJ_CORPSE:
        if (saved & 1) {
            MapObj_SetAnimFrame(area, i, 0xA, 1, 0.0f, 1.0f);
            state->searched = 1;
        }

        break;
    }

    if (state->anim_playing) {
        Mdl_AnimateIntoFrame(model, model->motion, !(gs_dbuff_index != 0), model->frame);
        Mdl_CopyOtherFrame(handle);
    }

    state->refresh_frames = 2;
}

void MapObj_SpawnContainedItem(
        MapObjArea *area, s32 idx, s32 item_id, MapObjEntry *entry, s32 lift) {
    s32 slot;
    Vec pos;
    Vec rot;
    Vec scale;

    slot = -1;
    if ((s16)item_id <= 0 || !((s16)item_id < ITEM_MAX)) {
        return;
    }

    if (map_areas[0] && *map_areas[0] && *map_areas[0] == area) {
        slot = 0;
    }

    if (map_areas[1] && *map_areas[1] && *map_areas[1] == area) {
        slot = 1;
    }

    if (slot == -1) {
        return;
    }

    if (!Inventory_CanObtain(item_id, 0)) {
        return;
    }

    Map_DecodeTransform((MapTransform *)entry, &pos, &rot, &scale);
    if (lift) {
        pos.y -= 20.0f;
    }

    ItemObj_SpawnFromMap(map_areas[slot], item_id, &pos, &rot, idx);
}

#define MAX(a, b) ((a) < (b) ? (b) : (a))

void MapObj_Create(MdlPool *pool, MapObjArea *area, s32 objects) {
    Vec pos;
    Vec rot;
    Vec scale;
    MdlRes ***anim_res[256];
    u32 *anim_counts[256];
    s32 *anim_offsets[256];
    s32 i;
    MapObjEntry *entry;
    s32 buf;
    MapObjState *state;
    MapObjNode *node;
    s16 node_idx;

    if (objects) {
        for (i = 0; i < area->animation_count; i++) {
            anim_res[i] = &area->animations[i].res;
            anim_counts[i] = &area->animations[i].count;
            anim_offsets[i] = &area->animations[i].motion_offset;
        }

        Mdl_LoadAnimModels(pool, (*area->res)->file, anim_res, anim_counts, anim_offsets);
        for (i = 0; i < area->animation_count; i++) {
            Mdl_SetTextures(**anim_res[i], area->file, 0);
        }
    }

    for (i = 0; i < area->entry_count; i++) {
        entry = &area->entries[i];
        state = &area->states[i];
        node = &area->nodes[entry->node_index];
        node_idx = entry->node_index;
        state->create_stamp = Frame_IncCounter();
        state->unk_4C = node->threshold;
        state->b6 = node->flags.f.unk_1;
        state->b7 = node->flags.f.break_motion;
        state->b8 = node->flags.f.has_alternate_model;
        state->light_index = 0xFF;
        state->visible = 1;
        state->refresh_frames = 2;
        state->alpha = 1.0f;
        Map_DecodeTransform((MapTransform *)entry, &pos, &rot, &scale);
        Mtx_Compose((Mtx *)state, &pos, &rot, &scale);
        state->max_scale = MAX(MAX(scale.x, scale.y), scale.z);
        state->model = Mdl_CreateInstance(pool, area->animations[node_idx].res, -1, -1);
        (*state->model)->b2 = 0;
        for (buf = 0; buf < 2; buf++) {
            gs_dbuff_index = buf;
            Mdl_UpdateBoneMatricesCur(*state->model, (Mtx *)state);
        }

        if (node->flags.f.has_alternate_model &&
                area->nodes[node->alternate_node_index].id < area->animation_count) {
            state->alternate_model = Mdl_CreateInstance(
                    pool, area->animations[area->nodes[node->alternate_node_index].id].res, -1, -1);
            (*state->alternate_model)->b2 = 0;
            for (buf = 0; buf < 2; buf++) {
                gs_dbuff_index = buf;
                Mdl_UpdateBoneMatricesCur(*state->alternate_model, (Mtx *)state);
            }
        }
    }
}

MapObjArea *map_obj_event_area;
