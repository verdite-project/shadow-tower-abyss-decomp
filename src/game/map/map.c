#include "game/map_object.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "game/map.h"
#include "game/script.h"
#include "game/item.h"
#include "game/math.h"
#include "game/effect.h"
#include "game/item_id.h"

MapStream map_stream;

static void Map_StreamUpdate(void) {
    char path[256];
    s32 chunk;
    s32 qwords;
    s32 bulk;
    s32 rest;
    u8 *data;

    if (map_area_pool == 0) {
        return;
    }

    if (map_area_pool->planned && map_area_pool->dead_count != 0) {
        return;
    }

    if (map_stream.request != -1) {
        if (map_stream.task != 0) {
            if ((u8)Res_GetState(map_stream.task)) {
                Res_Release(map_stream.task);
            } else {
                Res_Free(map_stream.task);
                map_stream.task = 0;
            }
        }

        if (map_stream.task != 0) {
            return;
        }

        map_stream.ready = 0;
        map_stream.id = map_stream.request;
        map_stream.origin.x = map_stream.origin.x;
        map_stream.origin.y = map_stream.origin.y;
        map_stream.origin.z = map_stream.origin.z;
        map_stream.origin.w = map_stream.origin.w;
        map_stream.request = -1;
        Map_GetFile(map_stream.id, path, &map_stream.size);
        map_stream.area = Map_AllocAreaBuf(map_stream.id);
        map_stream.copied = 0;
        map_stream.task = Res_StartRead(path, 0x100, load_buf);
        map_stream.copied = Res_GetPackedOffset(map_stream.task);
        map_stream.lz_started = 0;
        Res_SetContinuous(map_stream.task, 0);
    } else if (map_stream.id != -1) {
        switch ((u8)Res_GetState(map_stream.task)) {
        case RES_TASK_FREE:
            break;
        case RES_TASK_CHUNK_READY:
            chunk = map_stream.size - map_stream.copied;
            chunk = umin(chunk, 0x80000);
            qwords = chunk >> 4;
            bulk = qwords << 4;
            rest = chunk - bulk;
            FlushCache(0);
            Dma_SprCopy(((*map_stream.area)->file->addr + map_stream.copied), load_buf, qwords);
            if (rest > 0) {
                memcpy(((*map_stream.area)->file->addr + map_stream.copied) + bulk, load_buf + bulk,
                        rest);
            }

            map_stream.copied += chunk;
            Res_Resume(map_stream.task);
            break;
        case RES_TASK_CLOSED:
        case RES_TASK_READ_DONE:
            if (map_stream.ready == 0) {
                data = (*map_stream.area)->file->addr;
                if (map_stream.lz_started == 0) {
                    if (Res_LzInit(map_stream.task, data, data, map_stream.size)) {
                        map_stream.lz_started = 1;
                    }
                }

                if (map_stream.lz_started) {
                    if (Res_LzStep(map_stream.task, 2)) {
                        break;
                    }
                }

                map_stream.lz_started = 0;
                Map_LoadTextures(map_stream.area);
                Map_SetOrigin(*map_stream.area, &map_stream.origin);
                map_stream.ready = 1;
            }

            break;
        case RES_TASK_READING:
        case RES_TASK_WAITING:
        case RES_TASK_READING_B:
            game_settings.loading = 1;
            break;
        }
    }
}

void Map_StreamFlush(void) {
    if (map_stream.task != 0) {
        Res_Release(map_stream.task);
        map_stream.task = 0;
    }

    map_stream.forced = 0;
    map_stream.task = 0;
    map_stream.id = -1;
    map_stream.request = -1;
    map_stream.ready = 0;
    map_stream.area = 0;
    map_stream.lz_started = 0;
}

static inline void Map_StreamFlushInline(void) {
    if (map_stream.task != 0) {
        Res_Release(map_stream.task);
        map_stream.task = 0;
    }

    map_stream.forced = 0;
    map_stream.task = 0;
    map_stream.id = -1;
    map_stream.request = -1;
    map_stream.ready = 0;
    map_stream.area = 0;
    map_stream.lz_started = 0;
}

static inline s32 Map_StreamGetStateInline(void) {
    s32 state = 0;

    if (map_stream.task != 0) {
        state = Res_GetState(map_stream.task);
    }

    return state;
}

void Map_StreamStart(void) {
    MapObjArea *area;
    u8 *data;

    if (map_stream.id != -1) {
        if ((u8)Map_StreamGetStateInline() != RES_TASK_CLOSED &&
                (u8)Map_StreamGetStateInline() != RES_TASK_READ_DONE) {
            while (!map_stream.ready) {
                Res_Update();
            }
        } else if (map_stream.ready == 0) {
            data = (*map_stream.area)->file->addr;
            if (map_stream.lz_started == 0) {
                if (Res_LzInit(map_stream.task, data, data, map_stream.size)) {
                    map_stream.lz_started = 1;
                }
            }

            if (map_stream.lz_started) {
                while (Res_LzStep(map_stream.task, 2)) {
                }
            }

            Map_LoadTextures(map_stream.area);
            Map_SetOrigin(*map_stream.area, &map_stream.origin);
        }

        area = *map_stream.area;
        Map_OnAreaLoadedWrap(map_stream.area);
        (*area->part_states->model)->hide_frames = 1;
        Map_StreamFlushInline();
    }
}

s32 Map_StreamGetResult(MapStreamResult *out) {
    s32 state = 0;

    if (map_stream.task) {
        state = Res_GetState(map_stream.task);
    }

    if (out) {
        sceVu0CopyVector(&out->origin, &map_stream.origin);
        out->area_id = map_stream.id;
        out->state = state;
        out->area = map_stream.area;
    }

    return state;
}

void Map_RequestArea(s32 area_id, Vec *pos, s32 force) {
    if (map_stream.id != area_id && (map_stream.forced == 0 || force != 0)) {
        if (map_stream.ready == 0 && map_stream.id != -1) {
            Map_FreeArea(map_stream.area);
        }

        map_stream.request = area_id;
        map_stream.origin.x = -pos->x;
        map_stream.origin.y = -pos->y;
        map_stream.origin.z = -pos->z;
        map_stream.forced = force;
        map_stream.origin.w = 0.0f;
    }
}

void Map_StreamInit(void) {
    if (map_stream.task != 0) {
        Res_Release(map_stream.task);
        map_stream.task = 0;
    }

    map_stream.forced = 0;
    map_stream.task = 0;
    map_stream.id = -1;
    map_stream.request = -1;
    map_stream.ready = 0;
    map_stream.area = 0;
    map_stream.lz_started = 0;
    map_stream.origin.x = 0.0f;
    map_stream.origin.y = 0.0f;
    map_stream.origin.z = 0.0f;
    map_stream.origin.w = 0.0f;
    Res_RegisterPoller((void (*)(s32))Map_StreamUpdate);
    memset(&map_stream, 0, sizeof(MapStream));
    map_stream.id = -1;
    map_stream.request = -1;
}

void MapObj_DropItem(u16 area_id, u16 map_item_id) {
    MapObjArea **handle;
    s32 i;
    MapObjArea *unused;

    handle = 0;
    if (map_areas[0]) {
        MapObjArea *cur = *map_areas[0];

        if (cur && cur->id == area_id) {
            handle = map_areas[0];
        }
    }

    if (map_areas[1]) {
        MapObjArea *cur = *map_areas[1];

        if (cur && cur->id == area_id) {
            handle = map_areas[1];
        }
    }

    if (handle == 0) {
        return;
    }

    i = 0;
    if (0 < (*handle)->ite_count) {
        do {
            MapItemState *state;
            MapItem *cur;

            cur = &(*handle)->items[i];
            state = &(*handle)->item_states[i];
            if (cur->id == map_item_id) {
                ItemObj_DropToGround(handle, state->object, *handle);
            }

            i++;
        } while (i < (*handle)->ite_count);
    }
}

void MapObj_SpawnItem(
        s32 item_id, Vec *pos, Vec *rot, Vec *unused, u16 unused2, u16 area_id, s32 ground) {
    MapObjArea **handle;
    MapObjArea **cand;

    handle = 0;
    cand = map_areas[0];
    if (cand && *cand && (*cand)->id == area_id) {
        handle = cand;
    }

    cand = map_areas[1];
    if (cand && *cand && (*cand)->id == area_id) {
        handle = cand;
    }

    if (handle && (u32)item_id < ITEM_MAX && area_id < 200 && Inventory_CanObtain(item_id, 1)) {
        ItemObj_Drop(handle, item_id, pos, rot, ground, 0);
    }
}

void MapObj_SendEvent(MapObjArea *area, s32 entered) {
    ScriptMgr **script;

    if (area != NULL) {
        script = area->script;
        if ((script != NULL) && (area->flags.f.active)) {
            Script_SendEvent(
                    *script, (entered != 0) ? SCRIPT_EVENT_MAP_ENTER : SCRIPT_EVENT_MAP_LEAVE, 0);
        }
    }
}

MapObjArea **Map_FindLoaded(MapObjArea *area) {
    if ((map_areas[0] != NULL) && (*map_areas[0] == area)) {
        return map_areas[0];
    }

    if ((map_areas[1] != NULL) && (*map_areas[1] == area)) {
        return map_areas[1];
    }

    return NULL;
}

void Map_SetGroupOverride(s32 area_id, s32 group) {
    MapObjArea *area = 0;

    if ((map_areas[0] ? (*map_areas[0])->flags.f.active != 0 : 0) &&
            (*map_areas[0])->id == area_id) {
        area = *map_areas[0];
    }

    if ((map_areas[1] ? (*map_areas[1])->flags.f.active != 0 : 0) &&
            (*map_areas[1])->id == area_id) {
        area = *map_areas[1];
    }

    if (area) {
        area->group_override = group;
    }
}

static inline s32 Map_IsActiveInline(MapObjArea **handle) {
    return handle ? ((*handle)->flags.f.active != 0) : 0;
}

s16 Map_GetLightIndex(s32 id, s32 base) {
    s32 slot = -1;

    if (Map_IsActiveInline(map_areas[0]) && (*map_areas[0])->id == id) {
        slot = 0;
    }

    if (Map_IsActiveInline(map_areas[1]) && (*map_areas[1])->id == id) {
        slot = 1;
    }

    if (slot == -1) {
        return slot;
    }

    return base + slot * 64;
}

static inline MapObjArea *Map_FindActiveInline(s32 area_id) {
    s32 active0;
    s32 active1;
    MapObjArea *area0;
    MapObjArea *area1;
    MapObjArea *area;

    area = NULL;
    if (map_areas[0] != NULL) {
        active0 = ((*map_areas[0])->flags.f.active) != 0;
    } else {
        active0 = 0;
    }

    if (active0 != 0) {
        area0 = *map_areas[0];
        if (area0->id == area_id) {
            area = area0;
        }
    }

    active1 = map_areas[1] != NULL ? ((*map_areas[1])->flags.f.active) != 0 : 0;
    if (active1 != 0) {
        area1 = *map_areas[1];
        if (area1->id == area_id) {
            area = area1;
        }
    }

    return area;
}

u16 Map_GetGlowIndex(s32 area_id, s32 glow_id) {
    MapObjArea *area;
    MapGlow *unused;
    s32 i;

    area = Map_FindActiveInline(area_id);
    if (area != NULL) {
        for (i = 0; i < area->ltp_count; i++) {
            if (glow_id == area->ltp[i].id % 100) {
                return area->glows[i];
            }
        }
    }

    return 0;
}

void MapObj_SpawnSfx(s16 area_id, s16 effect_id, Vec *pos, Vec *rot) {
    Mtx mtx;
    Vec scale;
    s32 loaded0;
    s32 loaded1;
    MapObjArea *area0;
    MapObjArea *area1;
    MapObjArea *area;
    FxInstance *fx;

    area = NULL;
    if (map_areas[0] != NULL) {
        loaded0 = ((*map_areas[0])->flags.f.active) != 0;
    } else {
        loaded0 = 0;
    }

    if (loaded0 != 0) {
        area0 = *map_areas[0];
        if (area0->id == area_id) {
            area = area0;
        }
    }

    if (map_areas[1] != NULL) {
        loaded1 = ((*map_areas[1])->flags.f.active) != 0;
    } else {
        loaded1 = 0;
    }

    if (loaded1 != 0) {
        area1 = *map_areas[1];
        if (area1->id == area_id) {
            area = area1;
        }
    }

    if (effect_id <= 0 || effect_id > 0x3FF) {
        return;
    }

    fx = Sfx_Spawn(effect_id, 0, 0, 0);
    if (fx != NULL) {
        if (area != NULL) {
            sceVu0AddVector(pos, pos, &area->offset);
        }

        scale.z = 1.0f;
        scale.y = 1.0f;
        scale.x = 1.0f;
        Mtx_Compose(&mtx, pos, rot, &scale);
        Sfx_SetTransform(fx, &mtx);
    }
}
