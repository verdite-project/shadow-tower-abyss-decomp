#include "game/map_object_records.h"

typedef struct {
    u8 pad0[0x40];
    s8 **model;
    u8 pad44[0xC];
    Bits8 flags50;
    u8 pad51;
    Bits8 flags52, flags53;
    u8 pad54[0x2C];
} TrapObject;

void *Mdl_GetFrameData(void *);
s32 MapObj_IsActorNear(s8 *, s32, f32);
void MapObj_SetAnimFrame(MapObjArea *, u32, s32, s32, f32, f32);
void Trap_UpdateIdle(MapObjArea *, s32, f32, f32);
void Trap_SetState(MapObjArea *, f32, u32, f32);

void Trap_Update(MapObjArea *area, s32 index, f32 dt, f32 x) {
    MapObjEntry *placement;
    TrapObject *object;
    MapObjNode *definition;
    s8 *frame;
    f32 scaleX, scaleZ, horizontalScale;
    f32 radius;

    placement = &area->entries[index];
    object = &((TrapObject *)area->states)[index];
    definition = &area->nodes[placement->node_index];
    frame = (s8 *)Mdl_GetFrameData((void *)(object->model));
    if (object->flags53.b2) {
        Trap_UpdateIdle(area, index, dt, x);
        return;
    }
    scaleX = (1.0f / 4096.0f) * u2f(placement->scale_x);
    scaleZ = (1.0f / 4096.0f) * u2f(placement->scale_z);
    horizontalScale = scaleX < scaleZ ? scaleZ : scaleX;
    radius = u2f(definition->unk_0E);
    /* The f32 cast preserves the retail multiply operand order in MWCC. */
    if (MapObj_IsActorNear(frame + 0x230, definition->unk_13.f.b3, radius * (f32)horizontalScale)) {
        if (!object->flags52.b6) {
            object->flags52.b6 = 1;
            MapObj_SetAnimFrame(area, index, 0xB, 0, 0.0f, 1.0f);
            return;
        }
    } else {
        object->flags52.b6 = 0;
    }
    if (definition->flags.f.b0 && placement->flags.mode == 1 && object->flags50.b4) {
        MapObj_SetAnimFrame(area, index, 0, 0x80, 0.0f, 1.0f);
        return;
    }
    Trap_SetState(area, dt, index, x);
}
