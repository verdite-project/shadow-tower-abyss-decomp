#include "game/map_object_records.h"

typedef struct {
    u8 pad0[0x12];
    u16 scaleX, scaleY, scaleZ;
    u16 definitionIndex;
    u8 pad1A[0xA];
    struct {
        u8 : 2;
        u8 mode : 2;
    } flags;
    u8 pad25[0xB];
} TrapPlacement;

typedef struct {
    u8 pad0[0xE];
    u16 radius;
    u8 pad10[2];
    Bits8 flags12, flags13;
    u8 pad14[0x2C];
} TrapDefinition;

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
    TrapPlacement *placement;
    TrapObject *object;
    TrapDefinition *definition;
    s8 *frame;
    f32 scaleX, scaleZ, horizontalScale;
    f32 radius;

    placement = &((TrapPlacement *)area->entries)[index];
    object = &((TrapObject *)area->states)[index];
    definition = &((TrapDefinition *)area->nodes)[placement->definitionIndex];
    frame = (s8 *)Mdl_GetFrameData((void *)(object->model));
    if (object->flags53.b2) {
        Trap_UpdateIdle(area, index, dt, x);
        return;
    }
    scaleX = (1.0f / 4096.0f) * u2f(placement->scaleX);
    scaleZ = (1.0f / 4096.0f) * u2f(placement->scaleZ);
    horizontalScale = scaleX < scaleZ ? scaleZ : scaleX;
    radius = u2f(definition->radius);
    /* The f32 cast preserves the retail multiply operand order in MWCC. */
    if (MapObj_IsActorNear(frame + 0x230, definition->flags13.b3, radius * (f32)horizontalScale)) {
        if (!object->flags52.b6) {
            object->flags52.b6 = 1;
            MapObj_SetAnimFrame(area, index, 0xB, 0, 0.0f, 1.0f);
            return;
        }
    } else {
        object->flags52.b6 = 0;
    }
    if (definition->flags12.b0 && placement->flags.mode == 1 && object->flags50.b4) {
        MapObj_SetAnimFrame(area, index, 0, 0x80, 0.0f, 1.0f);
        return;
    }
    Trap_SetState(area, dt, index, x);
}
