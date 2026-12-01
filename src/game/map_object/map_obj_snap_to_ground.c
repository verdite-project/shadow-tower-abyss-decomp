#include "game/map_object_records.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"

typedef f32 MapVector[4] __attribute__((aligned(16)));

typedef union {
    u8 raw;
    struct {
        u8 state : 2;
    } bits;
} ObjectStatus;

typedef struct {
    u8 pad0[0x12];
    u16 scaleX, scaleY, scaleZ;
    u16 definitionIndex;
    u8 pad1A[0x16];
} ObjectPlacement;

typedef struct {
    u8 pad0[4];
    u16 type;
    u16 alternateIndex;
    u8 pad8[0xA];
    Bits8 flags;
    u8 pad13[0x2D];
} ObjectDefinition;

typedef struct {
    Mtx transform;
    s8 **model, **alternateModel;
    u8 pad48[8];
    ObjectStatus status;
    u8 pad51;
    Bits8 flags52, flags53;
    u8 pad54[8];
    f32 timer;
    u8 pad60[0x20];
} MapObject;

extern MapObjArea **map_sbss_00201E88[2];

void *Mdl_GetFrameData(void *);
void MapObj_SetAnimFrame(MapObjArea *, u32, s32, s32, f32, f32);
void Mdl_AnimateWrap(MdlInst *, u16, f32);
void Mdl_UpdateBoneMatricesCur(void *, void *);

void MapObj_SnapToGround(MapVector pos, MapVector rot, f32 scale, f32 maxHeight) {
    ObjectDefinition *definition;
    MapObjArea ***areaHandle;
    s32 slot;
    MapObjArea *area;
    s32 index;
    MapObject *object;
    ObjectPlacement *placement;
    s8 *frame;
    s8 *model;
    s8 **modelHandle;
    MapObject *currentObject;
    ObjectDefinition *currentDefinition;
    f32 scaleX;
    f32 objectScale;
    f32 range;
    f32 turn;
    f32 wrapped;
    f32 angleDiff;
    Vec delta;

    for (slot = 0, areaHandle = map_sbss_00201E88; slot < 2; slot++, areaHandle++) {
        if (*areaHandle == NULL) {
            continue;
        }
        area = **areaHandle;
        if (area == NULL) {
            continue;
        }
        if (area->x1D8.b1) {
            continue;
        }
        if (!area->x1D8.b0) {
            continue;
        }
        for (index = 0; index < area->entryCount; index++) {
            placement = &((ObjectPlacement *)area->entries)[index];
            object = &((MapObject *)area->states)[index];
            definition = &((ObjectDefinition *)area->nodes)[placement->definitionIndex];
            frame = (s8 *)Mdl_GetFrameData((void *)(object->model));
            if (definition->type != 4) {
                continue;
            }
            if (!object->flags52.b3) {
                continue;
            }
            if (object->status.raw & 3) {
                continue;
            }
            if (object->flags53.b2) {
                continue;
            }
            scaleX = (1.0f / 4096.0f) * u2f(placement->scaleX);
            objectScale = (1.0f / 4096.0f) * u2f(placement->scaleZ);
            /* Keep the retail branch layout for the maximum of the X and Z scales. */
            if (scaleX < objectScale) {
                objectScale = objectScale;
            } else {
                objectScale = scaleX;
            }
            range = scale * objectScale;
            sceVu0SubVector(&delta, pos, (Vec *)(frame + 0x230));
            if (!(fabsf(delta.y) <= maxHeight)) {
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
            angleDiff = atan2f(-delta.x, -delta.z) - (wrapped + turn - PI);
            if (!(fabsf(WRAP(angleDiff)) <= 1.39626348f)) {
                continue;
            }
            object->status.bits.state = 1;
            currentObject = &((MapObject *)area->states)[index];
            currentDefinition = &((ObjectDefinition *)
                            area->nodes)[((ObjectPlacement *)area->entries)[index].definitionIndex];
            if ((currentObject->status.raw & 3) && currentDefinition->flags.b3) {
                currentDefinition =
                        &((ObjectDefinition *)area->nodes)[currentDefinition->alternateIndex];
                modelHandle = currentObject->alternateModel;
            } else {
                modelHandle = currentObject->model;
            }
            model = *modelHandle;
            if (currentDefinition->flags.b2) {
                MapObj_SetAnimFrame(area, index, 1, 0, 0.0f, 1.0f);
                Mdl_AnimateWrap((MdlInst *)(model), *(u16 *)(model + 8), *(f32 *)(model + 0xC));
            } else if (currentDefinition->flags.b7) {
                object->status.bits.state = 2;
                object->timer = 1.0f;
            } else {
                object->status.bits.state = 3;
                object->flags52.b4 = 1;
            }
            sceVu0CopyVector(model + 0x30, &area->offset);
            Mdl_UpdateBoneMatricesCur(model, &object->transform);
            object->flags53.b2 = 1;
        }
    }
}
