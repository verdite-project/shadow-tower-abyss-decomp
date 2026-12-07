#include "game/map_object.h"
#include "game/player.h"
#include "game/model.h"
#include "game/map_object_records.h"

void MapObj_UpdateNearTrigger(MapObjArea *area, s32 index, f32 dt, f32 unused) {
    MapObjEntry *entry;
    MapObjState *state;
    MapObjNode *node;
    MdlFrame *frame;
    f32 scale_x, scale_z, scale;
    f32 radius;

    entry = &area->entries[index];
    state = &area->states[index];
    node = &area->nodes[entry->node_index];
    frame = Mdl_GetFrameData(state->model);
    if (state->struck) {
        MapObj_UpdateStatus(area, index, dt, unused);

        return;
    }

    scale_x = FIX12_SCALE * u2f(entry->scale_x);
    scale_z = FIX12_SCALE * u2f(entry->scale_z);
    scale = scale_x < scale_z ? scale_z : scale_x;
    radius = u2f(node->reach);
    /* The f32 cast preserves the retail multiply operand order in MWCC. */
    if (MapObj_IsActorNear(
                &frame->bones[1].m.m[3], node->unk_13.f.vertical_reach, radius * (f32)scale)) {
        if (!state->triggered) {
            state->triggered = 1;
            MapObj_SetAnimFrame(area, index, 0xB, 0, 0.0f, 1.0f);

            return;
        }
    } else {
        state->triggered = 0;
    }

    if (node->flags.f.idle_motion && entry->flags.mode == MAP_OBJ_ANIM_MODE_TRIGGER &&
            state->anim_done) {
        MapObj_SetAnimFrame(area, index, 0, 0x80, 0.0f, 1.0f);

        return;
    }

    MapObj_UpdateIdleAnim(area, dt, index, unused);
}

static inline MapObjNode *MapObj_SelNodeInline(
        MapObjArea *area, MapObjEntry *entry, MapObjState *state) {
    MapObjNode *nodes = area->nodes;
    MapObjNode *node = &nodes[entry->node_index];

    if (state->status && node->flags.f.has_alternate_model) {
        return &nodes[node->alternate_node_index];
    }

    return node;
}

void MapObj_UpdateStatus(MapObjArea *area, s32 idx, f32 dt, f32 unused) {
    u32 i = (u32)idx;
    MapObjEntry *entry;
    MapObjState *state;
    MapObjNode *node;
    s32 status;

    state = &area->states[i];
    entry = &area->entries[i];
    node = MapObj_SelNodeInline(area, entry, state);
    status = state->status;
    switch ((u8)status) {
    case MAP_OBJ_STATUS_IDLE:
        MapObj_UpdateIdleAnim(area, dt, i, unused);
        break;
    case MAP_OBJ_STATUS_BREAKING:
        if (state->anim_playing) {
            break;
        }

        if (node->flags.f.fade_on_break) {
            state->status = MAP_OBJ_STATUS_FADING;
            state->timer = 1.0f;
            break;
        }

        state->status = MAP_OBJ_STATUS_FINISHED;
        state->finished = 1;
        break;
    case MAP_OBJ_STATUS_FADING:
        state->timer -= dt;
        if (state->timer < 0.0f) {
            state->status = MAP_OBJ_STATUS_FINISHED;
            state->visible = 0;
            state->finished = 1;
            break;
        }

        state->alpha = state->timer;
        break;
    case MAP_OBJ_STATUS_FINISHED:
        state->finished = 1;
        break;
    }
}

void MapObj_UpdateIdleAnim(MapObjArea *area, f32 dt, u32 i, f32 unused) {
    MapObjEntry *entry;
    MapObjState *state;
    MapObjNode *node;
    MdlInst **handle;

    entry = &area->entries[i];
    state = &area->states[i];
    node = &area->nodes[entry->node_index];
    if (state->status && node->flags.f.has_alternate_model) {
        handle = state->alternate_model;
    } else {
        handle = state->model;
    }

    if (handle == NULL || *handle == NULL) {
        return;
    }

    if ((*handle)->res == NULL || *(*handle)->res == NULL || (*(*handle)->res)->motion_count <= 0) {
        return;
    }

    if (!state->idle_anim || entry->flags.mode != MAP_OBJ_ANIM_MODE_IDLE) {
        return;
    }

    if (state->anim_playing) {
        return;
    }

    state->timer -= dt;
    if (state->timer <= 0.0f) {
        MapObj_SetAnimFrame(area, i, 0, 0, 0.0f, 1.0f);
        state->timer = 1.0f + 2.0f * (RAND16_UNIT * (f32)((u32)Rand_Next() & 0xFFFF));
    }
}

void MapObj_OnMotionEvent(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev, f32 t,
        MdlMotionParam *params, s32 starting) {
    if (starting != 0) {
        switch (ev->kind) {
        case MDL_EVENT_SOUND:
            Attack_PlaySe(inst, bone, ev, params, starting);
            break;
        case MDL_EVENT_EFFECT:
            Attack_SpawnSfx(inst, (MdlRes **)map_obj_event_area->sfx_list, motion, t, bone, ev,
                    params, starting);
            break;
        }
    }
}

void MapObj_ResetBones(MapObjArea *area) {
    s32 i;
    MapObjState *state;
    MapObjNode *node;
    MdlInst **handle;

    for (i = 0; i < area->entry_count; i++) {
        state = &area->states[i];
        node = &area->nodes[area->entries[i].node_index];
        if (state->status && node->flags.f.has_alternate_model) {
            handle = state->alternate_model;
        } else {
            handle = state->model;
        }

        Mdl_CopyOtherFrame(handle);
    }
}
