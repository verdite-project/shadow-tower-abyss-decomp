#include "game/map_object_records.h"
#include "sdk/libvu0.h"
#include "game/save.h"
#include "game/map_object.h"

typedef enum {
    AnimationForward,
    AnimationReverse
} AnimationDirection;

void MapObj_SetAnimFrame(MapObjArea *, u32, s32, s32, f32, f32);
void Mdl_AnimateWrap(MdlInst *, u16, f32);
void Mdl_UpdateBoneMatricesCur(void *, void *);
/* This caller passes the entry's signed halfword item ID. */
void MapObj_SpawnContainedItem(MapObjArea *, s32, s16, void *, s32);

void MapObj_PlayAnimImpl(s32 areaId, s32 index, s32 reverse) {
    MapObjArea *area;
    MapObjEntry *entry;
    MapObjState *currentState;
    MapObjState *state;
    MapObjNode *currentNode;
    MdlInst *model;
    MdlInst **handle;
    MapObjNode *node;
    MapObjEntry *currentEntry;

    area = (MapObjArea *)MapObj_Find(areaId);
    if (area != NULL) {
        entry = &area->entries[index];
        state = &area->states[(s32)index];
        node = &area->nodes[entry->node_index];
        if (node->type == 2 && !(state->flags.b & 3)) {
            state->flags.status.value = 1;
            currentState = &area->states[index];
            currentEntry = &area->entries[index];
            currentNode = &area->nodes[currentEntry->node_index];
            if ((currentState->flags.b & 3) && currentNode->flags.f.b3) {
                currentNode = &area->nodes[currentNode->alternate_node_index];
                handle = currentState->alternateModel;
            } else {
                handle = currentState->model;
            }
            model = *handle;
            if (currentNode->flags.f.b2) {
                MapObj_SetAnimFrame(area, index, 1,
                        (u8)(reverse ? AnimationReverse : AnimationForward), 0.0f, 1.0f);
                Mdl_AnimateWrap(model, model->motion, model->frame);
            } else if (currentNode->flags.f.b7) {
                state->flags.status.value = 2;
                state->timer = 1.0f;
            } else {
                state->flags.status.value = 3;
                state->flags52.f.b4 = 1;
            }
            sceVu0CopyVector(&model->unk_30, &area->offset);
            Mdl_UpdateBoneMatricesCur(model, &state->transform);
            state->flags51.value = 2;
            if (MapState_GetField(areaId, index) == 0) {
                MapObj_SpawnContainedItem(area, index, entry->item_id, entry, 0);
            }
            MapState_SetField(areaId, index, 1);
        }
    }
}
