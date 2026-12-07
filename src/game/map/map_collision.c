#include "game/input_port.h"
#include "game/player.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/map.h"
#include "game/model.h"

/* The definition takes a u8 mask; these calls pass their s32 untouched. */
s32 Coll_RayVsModel(CollHit *, MdlInst *, CollLine *, s32, MapObjArea *, s32);

static inline s32 MapObj_SendActivate(MapObjMsg *msg, s32 type, s32 obj_id, s32 area_id,
        s32 entry_idx, Vec *rel, f32 yaw, f32 facing, f32 bearing, s32 pressed) {
    if (game_settings.no_object_collision) {
        return 0;
    }

    msg->type = type;
    msg->a = obj_id;
    msg->b = area_id;
    msg->c = entry_idx;
    msg->x = rel->x;
    msg->y = rel->y;
    msg->z = rel->z;
    msg->w = rel->w;
    msg->f = pressed;
    msg->p = facing;
    msg->h = yaw;
    msg->r = bearing;

    return Event_CheckTrigger(msg);
}

s32 MapObj_CheckActivate(MapObjArea *area, s32 entry_idx, s32 type) {
    Vec player_pos;
    Mtx mtx;
    Vec rel;
    MapObjMsg msg;
    s32 obj_id;
    MapObjState *state;
    ActorCtl *ctl;
    f32 angle, yaw, bearing, facing;
    s32 pressed;
    s32 result;
    s32 unused;
    MapObjEntry *entry = &area->entries[entry_idx];

    state = &area->states[entry_idx];
    obj_id = entry->id % 100;
    if (obj_id != 0) {
        ctl = &player_actor->body->ctl;
        sceVu0CopyVector(&player_pos, &ctl->pos);
        angle = PI + ctl->body->rot.y;
        yaw = 180.0f *
              ((angle - TWO_PI * (s32)(INV_TWO_PI * angle)) + (angle < 0.0f ? TWO_PI : 0.0f) - PI) /
              PI;
        sceVu0CopyMatrix(&mtx, &Mdl_GetFrameData(state->model)->bones[1].m);
        sceVu0SubVector(&rel, &mtx.m[3], &player_pos);
        {
            f32 d = sqrtf(sceVu0InnerProduct(&rel, &rel));

            rel.w = d;
        }
        bearing = 180.0f * atan2f(-rel.x, -rel.z) / PI;
        facing = 180.0f * atan2f(mtx.m[2].x, mtx.m[2].z) / PI;
        pressed = (input_ports[0].pressed & PAD_CIRCLE) != 0;
        result = MapObj_SendActivate(
                &msg, type, obj_id, area->id, entry_idx, &rel, yaw, facing, bearing, pressed);
    } else {
        result = 0;
    }

    return result;
}

MapObjEntry *MapObj_GetSection(MapObjArea *area, CollHit *hit, MapObjState **state) {
    MapObjEntry *entry;

    entry = hit->entry;
    if (entry == NULL) {
        return NULL;
    }

    if (hit->object != area) {
        return NULL;
    }

    if (state != NULL) {
        *state = hit->state;
    }

    return entry;
}

MapPart *MapObj_FindCollider(MapObjArea *area, CollHit *hit) {
    MdlSections sections;
    MapPart *result = NULL;
    MdlRes *res;
    u16 *counts;
    u8 *base;
    s32 idx;
    MapPart *part;

    if (hit->group_counts == 0) {
        return NULL;
    }

    res = *area->res;
    if (hit->model != res) {
        return NULL;
    }

    base = res->file->addr;
    Mdl_GetSectionPtrs(res, &sections);
    idx = hit->part;
    if (idx != -1) {
        /* the index is added first: &area->parts[idx] swaps the addu operands */
        part = (MapPart *)((u8 *)(idx * sizeof(MapPart)) + (sptr)area->parts);
        counts = (u16 *)(base + sections.hitgs[part->coll_mesh].hitg_offset);
        if (counts == hit->group_counts) {
            result = part;
        }
    }

    return result;
}

static void MapObj_QueryColliders(MapObjArea *area, CollHit *hit, CollSegment *ray, u8 mask,
        s32 mode, s32 *out_count, s32 max, CollHit *list) {
    s32 j;
    s32 count;
    s32 found;
    CollHit obj_hit;
    s32 i;
    MapObjState *state;
    MapObjEntry *entry;
    MapObjNode *node;
    MdlInst **inst;
    MdlRes *res;

    count = 0;
    if (area->flags.f.active) {
        Coll_QueryMapCells(
                hit, *area->part_states->model, ray, mask, mode, &count, max, list, area, 0);
        for (j = 0; j < max; j++) {
            list[j].object = area;
        }

        hit->object = area;
        if (mode >= 0 && count != 0) {
            if (out_count) {
                *out_count = count;
            }

            return;
        }

        if (!game_settings.no_object_collision) {
            for (i = 0; i < area->entry_count; i++) {
                state = &area->states[i];
                entry = &area->entries[i];
                node = &area->nodes[entry->node_index];
                if (!(state->status) && !state->finished && state->visible) {
                    inst = state->model;
                    res = *(*inst)->res;
                    found = 0;
                    if (res->hitg_count) {
                        if (hit->group_counts) {
                            Coll_QueryMapCells(&obj_hit, *inst, ray, mask, mode, &found,
                                    max - count, &list[count], 0,
                                    node->draw_mode.blend.skip_mesh_0);
                        } else {
                            Coll_QueryMapCells(hit, *inst, ray, mask, mode, &found, max - count,
                                    &list[count], 0, node->draw_mode.blend.skip_mesh_0);
                            if (hit->group_counts) {
                                hit->object = area;
                                hit->state = state;
                                hit->entry = entry;
                            }
                        }

                        for (j = 0; j < found; j++) {
                            (&list[count])[j].object = area;
                            (&list[count])[j].entry = entry;
                            (&list[count])[j].state = state;
                        }

                        count += found;
                    }
                }
            }
        }

        if (out_count) {
            *out_count = count;
        }
    }
}

void MapColl_QueryHit(MapObjArea *area, CollHit *hit, CollSegment *ray, u8 mask, s32 mode) {
    if (mode < -1) {
        mode = -1;
    }

    MapObj_QueryColliders(area, hit, ray, mask, mode, NULL, 0, NULL);
}

s32 MapColl_RayVsObjects(MapObjArea *area, CollHit *hit, CollLine *line, s32 mask, s32 flags) {
    CollLine ray;
    s32 i;
    MapObjState *state;
    MapObjEntry *entry;
    MapObjNode *node;
    u8 opts;

    if (area == NULL) {
        return 0;
    }

    if (hit == NULL) {
        return 0;
    }

    if (line == NULL) {
        return 0;
    }

    if (mask == 0) {
        return 0;
    }

    if (flags == 0) {
        return 0;
    }

    if (!(area->flags.f.active)) {
        return 0;
    }

    ray = *line;
    opts = flags;
    if (opts & 1) {
        if (Coll_RayVsModel(hit, *area->part_states->model, &ray, mask, area, 0)) {
            sceVu0CopyVector(&ray.end, &hit->contact[0]);
            hit->object = area;
            if (opts & 4) {
                return 1;
            }
        }
    }

    if (!(opts & 2)) {
        return (sptr)hit->group_counts;
    }

    if (game_settings.no_object_collision) {
        return (sptr)hit->group_counts;
    }

    for (i = 0; i < area->entry_count; i++) {
        state = &area->states[i];
        entry = &area->entries[i];
        node = &area->nodes[entry->node_index];
        if (state->status) {
            continue;
        }

        if (state->finished) {
            continue;
        }

        if (!state->visible) {
            continue;
        }

        if (Coll_RayVsModel(hit, *state->model, &ray, mask, 0, node->draw_mode.blend.skip_mesh_0)) {
            sceVu0CopyVector(&ray.end, &hit->contact[0]);
            hit->object = area;
            hit->state = state;
            hit->entry = entry;
            if (opts & 4) {
                return 1;
            }
        }
    }

    return (sptr)hit->group_counts;
}

s32 MapColl_RayCast(
        MapObjArea *area, CollHit *out, CollSegment *ray, u16 entry_idx, u8 mask, u8 first_hit) {
    CollHit cur;
    MapObjNode *node;
    MapObjState *state;
    MdlRes *res;
    s32 i;
    s32 found;
    MdlFrame *frame;
    MapObjEntry *entry;
    MdlInst *inst;
    CollMeshOffsets *meshes;
    u8 *data;
    s32 *mesh;
    u32 mesh_idx;
    f32 best;

    found = 0;
    if (game_settings.no_object_collision) {
        return 0;
    }

    if (!mask || area == NULL) {
        return 0;
    }

    if (area->flags.f.no_collision || !area->flags.f.active) {
        return 0;
    }

    if (entry_idx >= area->entry_count) {
        return 0;
    }

    entry = &area->entries[entry_idx];
    state = &area->states[entry_idx];
    node = &area->nodes[entry->node_index];
    if (!node->flags.f.collidable) {
        return 0;
    }

    if ((state->status) || state->finished || !state->visible) {
        return 0;
    }

    if (!Coll_SphereVsSphere(ray, &state->collision_sphere)) {
        return 0;
    }

    if (state->model == NULL || (inst = *state->model) == NULL) {
        return 0;
    }

    if (inst->res == NULL || (res = *inst->res) == NULL) {
        return 0;
    }

    meshes = (CollMeshOffsets *)((uptr)res->meshes + res->mesh_count * sizeof(MdlMesh) +
                                 res->motion_count * sizeof(MdlMotion) +
                                 res->track_count * sizeof(s32));
    data = res->file->addr;
    frame = Mdl_GetFrameData(state->model);
    if (frame == NULL || res->hitg_count == 0) {
        return 0;
    }

    memset(&cur, 0, sizeof(cur));
    best = 1.0f;
    if (!(ray->d.w <= 0.0f)) {
        best += ray->p.w / ray->d.w;
    }

    for (i = node->draw_mode.blend.skip_mesh_0 != 0; i < inst->bone_count; i++) {
        mesh_idx = (frame->bones + 1)[i].coll_mesh;
        if (mesh_idx != 0xFF && mesh_idx < res->hitg_count) {
            mesh = meshes[mesh_idx];
            if (mesh[MESH_COUNTS] != 0 && mesh[MESH_BOUNDS] != 0 &&
                    Coll_RayVsMesh(&cur, mesh, data, ray, &frame->bones[i + 1].m, mask,
                            !(state->max_scale > 1.0f)) != 0 &&
                    cur.contact[0].w < best) {
                best = cur.contact[0].w;
                sceVu0CopyVector(&out->contact[0], &cur.contact[0]);
                sceVu0CopyVector(&out->contact[1], &cur.contact[1]);
                out->model = res;
                out->group_counts = cur.group_counts;
                out->strip = cur.strip;
                out->vertex = cur.vertex;
                out->part = i;
                out->object = area;
                out->state = state;
                out->entry = entry;
                found = 1;
                if (first_hit) {
                    return found;
                }
            }
        }
    }

    return found;
}

s32 MapColl_CapsuleCast(
        MapObjArea *area, CollHit *out, Vec *endpoints, u16 entry_idx, u8 mask, u8 first_hit) {
    MapObjNode *node;
    MapObjState *state;
    MdlRes *res;
    s32 found;
    s32 i;
    MdlFrame *frame;
    s32 unused;
    MapObjEntry *entry;
    MdlInst **model;
    MdlInst *inst;
    CollMeshOffsets *meshes;
    u8 *data;
    s32 *mesh;
    u32 mesh_idx;

    found = 0;
    if (game_settings.no_object_collision) {
        return 0;
    }

    if (!mask || area == NULL) {
        return 0;
    }

    if (area->flags.f.no_collision || !area->flags.f.active) {
        return 0;
    }

    if (!(entry_idx < area->entry_count)) {
        return 0;
    }

    entry = &area->entries[entry_idx];
    state = &area->states[entry_idx];
    node = &area->nodes[entry->node_index];
    if (!node->flags.f.collidable) {
        return 0;
    }

    if ((state->status) || state->finished || !state->visible) {
        return 0;
    }

    if (!Coll_SegmentVsSphere(endpoints, endpoints + 1, &state->collision_sphere, 0.0f)) {
        return 0;
    }

    if ((model = state->model) == NULL || (inst = *model) == NULL) {
        return 0;
    }

    if (inst->res == NULL || (res = *inst->res) == NULL) {
        return 0;
    }

    meshes = (CollMeshOffsets *)((uptr)res->meshes + res->mesh_count * sizeof(MdlMesh) +
                                 res->motion_count * sizeof(MdlMotion) +
                                 res->track_count * sizeof(s32));
    data = res->file->addr;
    frame = Mdl_GetFrameData(model);
    if (frame == NULL || res->hitg_count == 0) {
        return 0;
    }

    for (i = node->draw_mode.blend.skip_mesh_0 != 0; i < inst->bone_count; i++) {
        mesh_idx = (frame->bones + 1)[i].coll_mesh;
        if (mesh_idx != 0xFF && mesh_idx < res->hitg_count) {
            mesh = meshes[mesh_idx];
            if (mesh[MESH_COUNTS] != 0 && mesh[MESH_BOUNDS] != 0 &&
                    Coll_CapsuleVsMesh(out, mesh, data, endpoints, endpoints + 1,
                            &frame->bones[i + 1].m, mask, !(state->max_scale > 1.0f)) != 0) {
                out->model = res;
                out->part = i;
                out->object = area;
                out->state = state;
                out->entry = entry;
                found = 1;
                if (first_hit) {
                    return found;
                }
            }
        }
    }

    return found;
}

s32 MapColl_SphereCast(
        MapObjArea *area, CollHit *out, Vec *sphere, u16 entry_idx, u8 mask, u8 first_hit) {
    MdlFrame *frame;
    MapObjState *state;
    MdlRes *res;
    MapObjNode *node;
    s32 i;
    s32 found;
    MapObjEntry *entry;
    MdlInst *inst;
    CollMeshOffsets *meshes;
    s32 *mesh;
    u8 *data;
    u32 mesh_idx;
    f32 radii;

    found = 0;
    if (game_settings.no_object_collision) {
        return 0;
    }

    if (!mask || area == NULL) {
        return 0;
    }

    if (area->flags.f.no_collision || !area->flags.f.active) {
        return 0;
    }

    if (!(entry_idx < area->entry_count)) {
        return 0;
    }

    entry = &area->entries[entry_idx];
    state = &area->states[entry_idx];
    node = &area->nodes[entry->node_index];
    if (!node->flags.f.collidable) {
        return 0;
    }

    if ((state->status) || state->finished || !state->visible) {
        return 0;
    }

    radii = state->collision_sphere.w + sphere->w;
    if (!(Vec_DistSq(sphere, &state->collision_sphere) <= radii * radii)) {
        return 0;
    }

    if (state->model == NULL || (inst = *state->model) == NULL) {
        return 0;
    }

    if (inst->res == NULL || (res = *inst->res) == NULL) {
        return 0;
    }

    meshes = (CollMeshOffsets *)((uptr)res->meshes + res->mesh_count * sizeof(MdlMesh) +
                                 res->motion_count * sizeof(MdlMotion) +
                                 res->track_count * sizeof(s32));
    data = res->file->addr;
    frame = Mdl_GetFrameData(state->model);
    if (frame == NULL || res->hitg_count == 0) {
        return 0;
    }

    for (i = node->draw_mode.blend.skip_mesh_0 != 0; i < inst->bone_count; i++) {
        mesh_idx = (frame->bones + 1)[i].coll_mesh;
        if (mesh_idx != 0xFF && mesh_idx < res->hitg_count) {
            mesh = meshes[mesh_idx];
            if (mesh[MESH_COUNTS] != 0 && mesh[MESH_BOUNDS] != 0 &&
                    Coll_SphereVsMesh(out, mesh, data, sphere, &frame->bones[i + 1].m, mask,
                            !(state->max_scale > 1.0f)) != 0) {
                out->model = res;
                out->part = i;
                out->object = area;
                out->state = state;
                out->entry = entry;
                found = 1;
                if (first_hit) {
                    return found;
                }
            }
        }
    }

    return found;
}

s32 MapColl_RayCastAll(MapObjArea *area, CollHit *out, CollSegment *ray, u8 mask, u8 first_hit) {
    CollHit cur;
    MapPartState *state;
    MdlRes *res;
    s32 i;
    s32 found;
    MdlFrame *frame;
    MapPart *part;
    CollMeshOffsets *meshes;
    u8 *data;
    s32 *mesh;
    u32 mesh_idx;
    f32 best;

    found = 0;
    if (!mask || area == NULL) {
        return 0;
    }

    if (area->flags.f.no_collision || !area->flags.f.active) {
        return 0;
    }

    if (area->res == NULL || (res = *area->res) == NULL) {
        return 0;
    }

    part = area->parts;
    state = area->part_states;
    meshes = (CollMeshOffsets *)((uptr)res->meshes + res->mesh_count * sizeof(MdlMesh) +
                                 res->motion_count * sizeof(MdlMotion) +
                                 res->track_count * sizeof(s32));
    data = res->file->addr;
    frame = Mdl_GetFrameData(state->model);
    if (frame == NULL || res->hitg_count == 0) {
        return 0;
    }

    memset(&cur, 0, sizeof(cur));
    best = 1.0f;
    if (!(ray->d.w <= 0.0f)) {
        best += ray->p.w / ray->d.w;
    }

    for (i = 0; i < area->part_count; i++, part++, state++) {
        if (part->coll_mesh != -1 && state->flags.f.collidable && !state->flags.f.no_collision) {
            mesh_idx = (frame->bones + 1)[i].coll_mesh;
            if (mesh_idx != 0xFF && mesh_idx < res->hitg_count) {
                mesh = meshes[mesh_idx];
                if (mesh[MESH_COUNTS] != 0 && mesh[MESH_BOUNDS] != 0 &&
                        Coll_RayVsMesh(&cur, mesh, data, ray, &frame->bones[i + 1].m, mask, 1) !=
                                0 &&
                        cur.contact[0].w < best) {
                    best = cur.contact[0].w;
                    sceVu0CopyVector(&out->contact[0], &cur.contact[0]);
                    sceVu0CopyVector(&out->contact[1], &cur.contact[1]);
                    out->model = res;
                    out->group_counts = cur.group_counts;
                    out->strip = cur.strip;
                    out->vertex = cur.vertex;
                    out->part = i;
                    out->object = area;
                    out->state = NULL;
                    out->entry = NULL;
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
