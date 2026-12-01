#include "game/map_object_records.h"
#include "game/model.h"

void MapObj_SetAnimFrame(MapObjArea *area, u32 index, s32 anim, s32 flags, f32 frame, f32 speed) {
    MapObjState *state;
    MdlInst *model;
    MdlRes **motion;
    MdlInst **modelHandle;
    u16 animationIndex;
    u16 nodeIndex;
    MapObjNode *nodes;
    MapObjNode *node;
    MapObjAnimationMap *animation;
    f32 length;
    MapObjState *states;
    MapObjEntry *entry;
    u32 status;

    if (area == NULL || index >= area->entry_count) {
        return;
    }
    states = ((volatile MapObjArea *)area)->states;
    state = &states[index];
    status = state->status;
    entry = &area->entries[index];
    nodeIndex = entry->node_index;
    nodes = area->nodes;
    node = &nodes[nodeIndex];
    if (status && node->flags.f.b3) {
        animationIndex = area->nodes[node->alternate_node_index].id;
        modelHandle = state->alternate_model;
    } else {
        modelHandle = state->model;
        animationIndex = nodeIndex;
    }
    model = *modelHandle;
    motion = model->res;
    animation = &area->animations[animationIndex];
    if (motion == NULL || *motion == NULL) {
        return;
    }
    if ((*motion)->motion_count <= 0) {
        return;
    }
    if (anim < 0 || (u32)anim >= animation->count) {
        return;
    }
    anim = animation->motion_ids[anim];
    if (anim == 0xFF) {
        return;
    }
    Mdl_SetBoneRotation(model, anim, speed, 0.0f, 0.0f);
    state->b2 = 1;
    state->b4 = 0;
    length = Mdl_GetMotionLength(*motion, anim);
    if (flags & 0x80) {
        state->b3 = 1;
    } else {
        state->b3 = 0;
    }
    if (flags & 0x40) {
        state->b5 = 1;
    } else {
        state->b5 = 0;
    }
    if (!(flags & 1)) {
        model->frame = frame;
        model->prev_frame = frame;
        model->blend_frames = model->frame;
    } else {
        model->frame = length - frame;
        if (model->frame < 0.0f) {
            model->frame = 0.0f;
        }
        model->prev_frame = model->frame;
        model->blend_frames = model->frame;
    }
}
