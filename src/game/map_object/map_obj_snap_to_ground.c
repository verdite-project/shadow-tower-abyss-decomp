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

extern MapObjArea **map_sbss_00201E88[2];

void MapObj_SetAnimFrame(MapObjArea *, u32, s32, s32, f32, f32);
void Mdl_AnimateWrap(MdlInst *, u16, f32);
void Mdl_UpdateBoneMatricesCur(void *, void *);

void MapObj_SnapToGround(MapVector pos, MapVector rot, f32 scale, f32 maxHeight) {
    MapObjNode *definition;
    MapObjArea ***areaHandle;
    s32 slot;
    MapObjArea *area;
    s32 index;
    MapObjState *object;
    MapObjEntry *placement;
    s8 *frame;
    s8 *model;
    s8 **modelHandle;
    MapObjState *currentObject;
    MapObjNode *currentDefinition;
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
        if (area->flags.f.b1) {
            continue;
        }
        if (!area->flags.f.b0) {
            continue;
        }
        for (index = 0; index < area->entry_count; index++) {
            placement = &area->entries[index];
            object = &area->states[index];
            definition = &area->nodes[placement->node_index];
            frame = (s8 *)Mdl_GetFrameData((void *)(object->model));
            if (definition->type != 4) {
                continue;
            }
            if (!object->b19) {
                continue;
            }
            if (object->status) {
                continue;
            }
            if (object->b26) {
                continue;
            }
            scaleX = (1.0f / 4096.0f) * u2f(placement->scale_x);
            objectScale = (1.0f / 4096.0f) * u2f(placement->scale_z);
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
            object->status = 1;
            currentObject = &area->states[index];
            currentDefinition = &area->nodes[area->entries[index].node_index];
            if ((currentObject->status) && currentDefinition->flags.f.b3) {
                currentDefinition = &area->nodes[currentDefinition->alternate_node_index];
                modelHandle = currentObject->alternate_model;
            } else {
                modelHandle = currentObject->model;
            }
            model = *modelHandle;
            if (currentDefinition->flags.f.b2) {
                MapObj_SetAnimFrame(area, index, 1, 0, 0.0f, 1.0f);
                Mdl_AnimateWrap((MdlInst *)(model), *(u16 *)(model + 8), *(f32 *)(model + 0xC));
            } else if (currentDefinition->flags.f.b7) {
                object->status = 2;
                object->timer = 1.0f;
            } else {
                object->status = 3;
                object->b20 = 1;
            }
            sceVu0CopyVector(model + 0x30, &area->offset);
            Mdl_UpdateBoneMatricesCur(model, &object->transform);
            object->b26 = 1;
        }
    }
}
