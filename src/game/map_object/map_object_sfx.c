#include "game/map.h"
#include "game/map_object.h"
#include "game/effect.h"

static inline s32 MapObj_IsAreaActiveInline(MapObjArea **handle) {
    s32 active;

    if (handle != NULL) {
        active = ((*handle)->flags.f.active) != 0;
    } else {
        active = 0;
    }

    return active;
}

static inline MapObjArea **MapObj_AreaHandleInline(s32 idx) {
    return ((MapObjArea ***)&map_areas)[idx];
}

static inline MapObjArea *MapObj_FindAreaInline(s32 area_id) {
    MapObjArea **handle = MapObj_AreaHandleInline(0);
    MapObjArea *area = NULL;

    if (MapObj_IsAreaActiveInline(handle) && (*handle)->id == area_id) {
        area = *handle;
    }

    if (MapObj_IsAreaActiveInline(handle = MapObj_AreaHandleInline(1)) &&
            (*handle)->id == area_id) {
        area = *handle;
    }

    return area;
}

static inline s32 MapObj_FindSfxIndexInline(MapObjArea *area, s32 id) {
    s32 i;

    if (area == NULL) {
        return -1;
    }

    for (i = 0; i < area->sfx_count; i++) {
        if (id == area->sfx_entries[i].id % 100) {
            return i;
        }
    }

    return -1;
}

void MapObj_SetSfxMatrix(s32 area_id, s32 id, Mtx *matrix) {
    s32 idx;
    MapObjArea *area;

    area = MapObj_FindAreaInline(area_id);
    idx = MapObj_FindSfxIndexInline(MapObj_FindAreaInline(area_id), id);
    if (area != NULL && idx != -1) {
        Sfx_SetMatrixOrAim(area->sfx_slots[idx].effect, matrix);
    }
}

void MapObj_GetSfxMatrix(s32 area_id, s32 id, Mtx *matrix) {
    s32 idx;
    MapObjArea *area;

    area = MapObj_FindAreaInline(area_id);
    idx = MapObj_FindSfxIndexInline(MapObj_FindAreaInline(area_id), id);
    if (area != NULL && idx != -1) {
        Sfx_GetMatrix(area->sfx_slots[idx].effect, (Mtx *)((f32(*)[4])matrix));
    }
}

static inline s32 MapObj_IsAreaActiveInlineB(MapObjArea **handle) {
    s32 r;

    if (handle != 0) {
        r = ((*handle)->flags.f.active) != 0;
    } else {
        r = 0;
    }

    return r;
}

static inline MapObjArea *MapObj_FindAreaInlineB(s32 area_id) {
    MapObjArea **handle = ((MapObjArea ***)&map_areas)[0];
    MapObjArea *area = 0;

    if (MapObj_IsAreaActiveInlineB(handle) && (*handle)->id == area_id) {
        area = *handle;
    }

    if (MapObj_IsAreaActiveInlineB(handle = ((MapObjArea ***)&map_areas)[1]) &&
            (*handle)->id == area_id) {
        area = *handle;
    }

    return area;
}

static inline s32 MapObj_FindSfxIndexInlineB(MapObjArea *area, s32 id) {
    s32 i;

    if (area == 0) {
        return -1;
    }

    for (i = 0; i < area->sfx_count; i++) {
        if (id == area->sfx_entries[i].id % 100) {
            return i;
        }
    }

    return -1;
}

void MapObj_SetSfxVisible(s32 area_id, s32 id, s32 visible) {
    s32 idx;
    MapObjArea *area;

    area = MapObj_FindAreaInlineB(area_id);
    idx = MapObj_FindSfxIndexInlineB(MapObj_FindAreaInlineB(area_id), id);
    if (area != 0 && idx != -1) {
        MapSfxSlot *slot = &area->sfx_slots[idx];

        slot->manual_visibility = 1;
        Sfx_SetEnabled(slot->effect, (s32)(visible));
    }
}

s32 MapObj_SetBgColor(s32 area_id, f32 red, f32 green, f32 blue, f32 alpha) {
    MapObjArea *area = NULL;
    s32 active;

    if (map_areas[0] != NULL) {
        active = ((*map_areas[0])->flags.f.active) != 0;
    } else {
        active = 0;
    }

    if (active != 0) {
        if ((*map_areas[0])->id == area_id) {
            area = *map_areas[0];
        }
    }

    active = map_areas[1] ? ((*map_areas[1])->flags.f.active) != 0 : 0;
    if (active != 0) {
        if ((*map_areas[1])->id == area_id) {
            area = *map_areas[1];
        }
    }

    if (area == NULL) {
        return -1;
    }

    area->sys->bg_color[0] = red;
    area->sys->bg_color[1] = green;
    area->sys->bg_color[2] = blue;
    area->sys->bg_color[3] = alpha;

    return 1;
}

static inline s32 MapObj_IsAreaActiveInlineC(MapObjArea **handle) {
    if (handle != NULL) {
        return ((*handle)->flags.f.active) != 0;
    }

    return 0;
}

static inline MapObjArea *MapObj_FindAreaInlineC(s32 area_id) {
    MapObjArea *area = NULL;

    if (MapObj_IsAreaActiveInlineC(map_areas[0]) && (*map_areas[0])->id == area_id) {
        area = *map_areas[0];
    }

    if (MapObj_IsAreaActiveInlineC(map_areas[1]) && (*map_areas[1])->id == area_id) {
        area = *map_areas[1];
    }

    return area;
}

s32 MapObj_GetBgColor(s32 area_id, f32 *out_red, f32 *out_green, f32 *out_blue, f32 *out_alpha) {
    MapObjArea *area = MapObj_FindAreaInlineC(area_id);

    if (area == NULL) {
        return -1;
    }

    *out_red = area->sys->bg_color[0];
    *out_green = area->sys->bg_color[1];
    *out_blue = area->sys->bg_color[2];
    *out_alpha = area->sys->bg_color[3];

    return 1;
}

static inline MapPart *MapObj_FindPartInline(MapObjArea *area, s32 id) {
    s32 i;

    if (area == NULL) {
        return NULL;
    }

    for (i = 0; i < area->part_count; i++) {
        if (id == area->parts[i].id) {
            return &area->parts[i];
        }
    }

    return NULL;
}

s32 MapObj_SetPartLight(s32 area_id, s32 id, s32 light) {
    MapPart *part = MapObj_FindPartInline(MapObj_FindAreaInlineC(area_id), id);

    if (part == NULL) {
        return -1;
    }

    part->light_index = light;

    return 1;
}

static inline s32 MapObj_FloorPartIndexInline(s32 *out_area_id) {
    MapObjArea *area;

    if (player_map_area != NULL) {
        area = (MapObjArea *)*(sptr *)player_map_area;
    } else {
        return -1;
    }

    if (player_map_area == NULL) {
        if (out_area_id) {
            *out_area_id = -1;
        }

        return -1;
    }

    if (out_area_id) {
        *out_area_id = area->id;
    }

    if (area->floor_part) {
        return area->floor_part - area->parts;
    }

    return -1;
}

s32 MapObj_GetFloorPart(s32 *out_area_id) {
    MapObjArea *area;
    s32 i;

    if (player_map_area != NULL) {
        area = (MapObjArea *)*(sptr *)player_map_area;
    } else {
        return -1;
    }

    i = MapObj_FloorPartIndexInline(out_area_id);
    if (i == -1) {
        return -1;
    } else {
        return area->parts[i].id;
    }
}

static inline s32 MapObj_FloorEntryIndexInline(
        MapObjArea **handle, MapObjArea *area, s32 *out_area_id) {
    if (handle == 0) {
        if (out_area_id) {
            *out_area_id = -1;
        }

        return -1;
    }

    if (out_area_id) {
        *out_area_id = area->id;
    }

    if (area->floor_entry) {
        return area->floor_entry - area->entries;
    }

    return -1;
}

s32 MapObj_GetFloorEntry(s32 *out_area_id) {
    MapObjArea *area;
    s32 i;

    if (player_map_area) {
        area = (MapObjArea *)*(sptr *)player_map_area;
    } else {
        return -1;
    }

    i = MapObj_FloorEntryIndexInline(player_map_area, area, out_area_id);
    if (i == -1) {
        return -1;
    }

    return area->entries[i].id;
}
