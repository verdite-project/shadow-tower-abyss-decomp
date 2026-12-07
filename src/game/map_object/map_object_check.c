#include "sdk/string.h"
#include "sdk/math.h"
#include "game/enemy.h"
#include "game/player.h"
#include "game/map.h"
#include "game/map_object.h"
#include "game/model.h"

s32 MapObj_CheckFacing(MapObjArea *area, s32 idx) {
    Vec player_pos;
    Vec local;
    Vec delta;
    Mtx mtx;
    CollHit hit;
    Vec ray[2];
    MapObjState *state;
    MapObjNode *node;
    MapObjEntry *entry;
    MdlFrame *frame;
    ActorCtl *ctl;
    f32 d;

    state = &area->states[idx];
    entry = &area->entries[idx];
    node = &area->nodes[entry->node_index];
    frame = Mdl_GetFrameData(state->model);
    ctl = Player_GetCtl();
    if (ctl == 0) {
        return 0;
    }

    if (!state->visible) {
        return 0;
    }

    if (state->status) {
        return 0;
    }

    Player_GetFootPos(&player_pos);
    sceVu0SubVector(&delta, &player_pos, &frame->bones[1].m.m[3]);
    if (!node->unk_13.f.vertical_reach) {
        delta.y = 0.0f;
    }

    d = sqrtf(sceVu0InnerProduct(&delta, &delta));
    if (!(d <= u2f(node->reach))) {
        return 0;
    }

    sceVu0CopyMatrix(&mtx, &frame->bones[1].m);
    sceVu0CopyVector(&mtx.m[3], &vec_zero);
    mtx.m[3].w = 1.0f;
    sceVu0InversMatrix(&mtx, &mtx);
    sceVu0ApplyMatrix(&local, &mtx, &delta);
    d = fabsf(atan2f(-local.x, -local.z));
    if (!(d <= PI * u2f(node->view_angle) / 180.0f)) {
        return 0;
    }

    if (!node->flags.f.collidable) {
        sceVu0ScaleVector(&delta, &delta, -1.0f);
        d = atan2f(-delta.x, -delta.z) - WRAP(ctl->body->rot.y);
        if (fabsf(WRAP(d)) <= 0.5235988f) {
            return 1;
        }
    } else {
        sceVu0RotMatrixX(&mtx, &mtx_identity, WRAP(WRAP(ctl->body->rot.x)));
        sceVu0RotMatrixZ(&mtx, &mtx, WRAP(WRAP(ctl->body->rot.z)));
        sceVu0RotMatrixY(&mtx, &mtx, WRAP(WRAP(PI + ctl->body->rot.y)));
        local.x = 0.0f;
        local.y = 0.0f;
        local.z = u2f(node->reach);
        local.w = 1.0f;
        sceVu0ApplyMatrix(&local, &mtx, &local);
        sceVu0CopyVector(&ray[0], &ctl->body->pos);
        sceVu0AddVector(&ray[1], &ctl->body->pos, &local);
        memset(&hit, 0, sizeof(hit));
        if (MapColl_CapsuleCast(area, &hit, ray, idx, 6, 1)) {
            return 1;
        }
    }

    return 0;
}

s32 MapObj_IsActorNear(Vec *center, s32 with_y, f32 radius) {
    Vec pos;
    Actor *actor;

    radius = radius * radius;
    Player_GetFootPos(&pos);
    if (with_y != 0) {
        if (Vec_DistSq(&pos, center) <= radius) {
            return 1;
        }
    } else {
        if (Vec_DistSqXZ(&pos, center) <= radius) {
            return 1;
        }
    }

    actor = ActorList_FirstActive();
    if (actor != NULL) {
        do {
            if (actor->id != 0) {
                Enemy_CopyPosition(actor, &pos);
                if (with_y != 0) {
                    if (Vec_DistSq(&pos, center) <= radius) {
                        return 1;
                    }
                } else {
                    if (Vec_DistSqXZ(&pos, center) <= radius) {
                        return 1;
                    }
                }
            }

            actor = ActorList_NextActive();
        } while (actor != NULL);
    }

    return 0;
}

void MapObj_TriggerBySwing(sceVu0FVECTOR pos, sceVu0FVECTOR rot, f32 reach, f32 max_height) {
    MapObjNode *node;
    MapObjArea ***handle;
    s32 slot;
    MapObjArea *area;
    s32 index;
    MapObjState *state;
    MapObjEntry *entry;
    MdlFrame *frame;
    MdlInst *model;
    MdlInst **model_handle;
    MapObjState *sel_state;
    MapObjNode *sel_node;
    f32 scale_x;
    f32 scale;
    f32 range;
    f32 turn;
    f32 wrapped;
    f32 angle_diff;
    Vec delta;

    for (slot = 0, handle = map_areas; slot < 2; slot++, handle++) {
        if (*handle == NULL) {
            continue;
        }

        area = **handle;
        if (area == NULL) {
            continue;
        }

        if (area->flags.f.no_collision) {
            continue;
        }

        if (!area->flags.f.active) {
            continue;
        }

        for (index = 0; index < area->entry_count; index++) {
            entry = &area->entries[index];
            state = &area->states[index];
            node = &area->nodes[entry->node_index];
            frame = Mdl_GetFrameData(state->model);
            if (node->type != MAP_OBJ_SWING_TRIGGER) {
                continue;
            }

            if (!state->visible) {
                continue;
            }

            if (state->status) {
                continue;
            }

            if (state->struck) {
                continue;
            }

            scale_x = FIX12_SCALE * u2f(entry->scale_x);
            scale = FIX12_SCALE * u2f(entry->scale_z);
            /* Keep the retail branch layout for the maximum of the X and Z scales. */
            if (scale_x < scale) {
                scale = scale;
            } else {
                scale = scale_x;
            }

            range = reach * scale;
            sceVu0SubVector(&delta, (Vec *)pos, &frame->bones[1].m.m[3]);
            if (!(fabsf(delta.y) <= max_height)) {
                continue;
            }

            delta.y = 0.0f;
            if (!(sceVu0InnerProduct(&delta, &delta) <= range * range)) {
                continue;
            }

            sceVu0ScaleVector(&delta, &delta, -1.0f);
            range = PI + rot[1];
            turn = range < 0.0f ? TWO_PI : 0.0f;
            wrapped = range - TWO_PI * (s32)(INV_TWO_PI * range);
            angle_diff = atan2f(-delta.x, -delta.z) - (wrapped + turn - PI);
            if (!(fabsf(WRAP(angle_diff)) <= 1.39626348f)) {
                continue;
            }

            state->status = MAP_OBJ_STATUS_BREAKING;
            sel_state = &area->states[index];
            sel_node = &area->nodes[area->entries[index].node_index];
            if ((sel_state->status) && sel_node->flags.f.has_alternate_model) {
                sel_node = &area->nodes[sel_node->alternate_node_index];
                model_handle = sel_state->alternate_model;
            } else {
                model_handle = sel_state->model;
            }

            model = *model_handle;
            if (sel_node->flags.f.break_motion) {
                MapObj_SetAnimFrame(area, index, 1, 0, 0.0f, 1.0f);
                Mdl_AnimateAll(model, model->motion, model->frame);
            } else if (sel_node->flags.f.fade_on_break) {
                state->status = MAP_OBJ_STATUS_FADING;
                state->timer = 1.0f;
            } else {
                state->status = MAP_OBJ_STATUS_FINISHED;
                state->finished = 1;
            }

            sceVu0CopyVector(&model->root_offset, &area->offset);
            Mdl_UpdateBoneMatricesCur(model, &state->transform);
            state->struck = 1;
        }
    }
}
