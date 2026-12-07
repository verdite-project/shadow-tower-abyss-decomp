#include "game/map.h"
#include "game/map_object.h"

MapObjArea *MapObj_Find(s32 area_id) {
    s32 active;
    s32 active2;
    MapObjArea *area0;
    MapObjArea *area1;
    MapObjArea *area;

    area = NULL;
    if (map_areas[0] != NULL) {
        active = ((*map_areas[0])->flags.f.active) != 0;
    } else {
        active = 0;
    }

    if (active != 0) {
        area0 = *map_areas[0];
        if (area0->id == area_id) {
            area = area0;
        }
    }

    active2 = 0;
    if (map_areas[1] != NULL) {
        active2 = ((*map_areas[1])->flags.f.active) != 0;
    }

    if (active2 != 0) {
        area1 = *map_areas[1];
        if (area1->id == area_id) {
            area = area1;
        }
    }

    return area;
}
