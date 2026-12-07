#include "game/map.h"
#include "game/map_object.h"
#include "sdk/string.h"
#include "game/save.h"
#include "game/script.h"
#include "game/ui.h"
#include "game/item.h"

void MapObj_SpawnContainedItem(
        MapObjArea *area, s32 idx, s32 item_id, MapObjEntry *entry, s32 lift);

s32 MapObj_UseItem(s16 item_id) {
    MapObjMsg msg;
    MapObjEntry *entry;
    MapObjArea *area;
    s32 i;
    s32 slot;
    s32 obj_id;
    s32 result;
    s32 taken;
    s32 area_id;
    MapObjArea ***handle;

    handle = map_areas;
    result = 0;
    slot = 0;
    do {
        if (*handle != NULL) {
            area = **handle;
            if (area != NULL) {
                for (i = 0; i < area->entry_count; i++) {
                    entry = &area->entries[i];
                    if (area->states[i].no_interact == 0 && MapObj_CheckFacing(area, i) != 0) {
                        obj_id = entry->id % 100;
                        area_id = area->id;
                        if (obj_id == 0) {
                            taken = 0;
                        } else {
                            trigger_item[0] = item_id;
                            memset(&msg, 0, sizeof(msg));
                            msg.type = TRIGGER_ITEM;
                            msg.a = obj_id;
                            msg.b = area_id;
                            msg.c = i;
                            taken = Event_CheckTrigger(&msg);
                        }

                        result |= taken;
                    }
                }
            }
        }

        slot++;
        handle++;
    } while (slot < 2);

    return result;
}

s32 MapObj_Interact(void) {
    MapObjMsg msg;
    MapObjNode *node;
    MapObjArea ***handle;
    MapObjArea *area;
    s32 i;
    s32 slot;
    MapObjEntry *entry;
    MapObjState *state;
    s32 obj_id;
    s32 area_id;

    handle = map_areas;
    slot = 0;
    do {
        if (*handle != NULL) {
            area = **handle;
            if (area != NULL) {
                for (i = 0; i < area->entry_count; i++) {
                    entry = &area->entries[i];
                    state = &area->states[i];
                    node = &area->nodes[entry->node_index];
                    if (state->no_interact == 0 && MapObj_CheckFacing(area, i) != 0) {
                        if (node->type == MAP_OBJ_TRIGGER &&
                                entry->flags.trigger_kind == MAP_OBJ_TRIGGER_USE &&
                                !state->triggered) {
                            MapObj_SetAnimFrame(area, i, 11, 0, 0.0f, 1.0f);
                            state->triggered = 1;
                            MapState_SetField(area->id, i, 1);
                        } else if (node->type == MAP_OBJ_CONTAINER && !state->opened) {
                            MapObj_SetAnimFrame(area, i, 10, 0, 0.0f, 1.0f);
                            state->opened = 1;
                            MapState_SetField(area->id, i, 1);
                            MapObj_SpawnContainedItem(area, i, entry->item_id, entry, 1);
                        }

                        obj_id = entry->id % 100;
                        area_id = area->id;
                        if (obj_id != 0) {
                            memset(&msg, 0, sizeof(msg));
                            msg.type = TRIGGER_OPEN;
                            msg.a = obj_id;
                            msg.b = area_id;
                            msg.c = i;
                            Event_CheckTrigger(&msg);
                        }
                    }
                }
            }
        }

        slot++;
        handle++;
    } while (slot < 2);

    return 0;
}

Obj3D *MapObj_SearchFacingCorpse(void) {
    MapObjArea *area;
    s32 i;
    s32 slot;
    MapObjEntry *entry;
    MapObjState *state;
    MapObjNode *node;
    MdlFrame *frame;
    Obj3D *item;
    Vec rot;
    MapObjArea ***handle;

    for (slot = 0, handle = &map_areas[0]; slot < 2; slot++, handle++) {
        if (*handle == NULL) {
            continue;
        }

        area = **handle;
        if (area == NULL) {
            continue;
        }

        for (i = 0; i < area->entry_count; i++) {
            entry = &area->entries[i];
            state = &area->states[i];
            node = &area->nodes[entry->node_index];
            frame = Mdl_GetFrameData(state->model);
            if (node->type != MAP_OBJ_CORPSE) {
                continue;
            }

            if (state->no_interact) {
                continue;
            }

            if (!MapObj_CheckFacing(area, i)) {
                continue;
            }

            if (!state->searched) {
                MapObj_SetAnimFrame(area, i, 10, 0, 0.0f, 1.0f);
                state->searched = 1;
                MapState_SetField(area->id, i, 1);
            }

            if (MapState_GetField(area->id, i) & 2) {
                Msg_ShowById(MSG_IT_IS_DEAD);

                return NULL;
            }

            if (!Inventory_CanObtain(entry->item_id, 0)) {
                Msg_ShowById(MSG_IT_IS_DEAD);

                return NULL;
            }

            if (!Inventory_CanCarry(entry->item_id)) {
                Msg_ShowById(MSG_CANT_CARRY);

                return NULL;
            }

            rot.x = FIX12_SCALE * entry->rot_x;
            rot.y = FIX12_SCALE * entry->rot_y;
            rot.z = FIX12_SCALE * entry->rot_z;
            rot.w = 0.0f;
            item = ItemObj_SpawnAt(entry->item_id, &frame->bones[1].m.m[3], &rot);
            if (item == NULL) {
                return NULL;
            }

            item->area = map_areas[slot];
            item->slot = i;
            item->opts.f.spawned = 1;

            return item;
        }
    }

    return NULL;
}
