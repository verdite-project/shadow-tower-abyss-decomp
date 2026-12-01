#include "obj3d.h"
#include "game/map_object_records.h"
#include "game/save.h"

typedef struct {
    s16 otherCounts[2];
    s16 counts[2];
    Obj3D *objects[2][16];
} ItemObjectPool;

extern MapObjArea **map_sbss_00201E88[2];
extern volatile ItemObjectPool item_object_spawn_bss_004AC5A0;

void ItemObj_SaveState(void) {
    MapObjArea *map;
    s32 index;
    s32 bank;
    MapObjArea ***maps;

    maps = map_sbss_00201E88;
    for (bank = 0; bank < 2; bank++) {
        if (maps[bank] != NULL && (map = *maps[bank]) != NULL && (map->flags.b & 1)) {
            MapState_OffsetObjects(map->id);
            for (index = 0; index < item_object_spawn_bss_004AC5A0.counts[bank]; index++) {
                Obj3D *item = item_object_spawn_bss_004AC5A0.objects[bank][index];

                if (item->item_id != -1) {
                    MapState_SetObjectPos(map->id, index, item->item_id, &item->pos, &item->rot);
                }
            }
        }
    }
}
