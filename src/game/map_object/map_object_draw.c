#include "game/gfx.h"
#include "sdk/string.h"
#include "game/player.h"
#include "game/map_object.h"
#include "game/effect.h"
#include "game/map.h"
#include "game/model.h"

void MapObj_DrawAll(MapObjArea *area, s32 (*filter)(MdlInst **, MdlDrawMode), u32 mask,
        u32 drawn_groups, s16 group) {
    s32 i;
    MdlInst *model;
    MdlRes *res;
    MapObjNode *node;
    MdlFrame *frame;
    MdlInst **handle;
    MapFog *fog;
    MapObjState *state;
    MapObjEntry *entry;
    s32 light;
    MdlLights *lights;
    MdlDrawMode mode;
    Mtx mtx;
    Vec player_pos;
    Vec fog_range;
    Vec bounds;
    MdlLights lights_buf;

    for (i = 0; i < area->entry_count; i++) {
        entry = &area->entries[i];
        state = &area->states[i];
        node = &area->nodes[entry->node_index];
        if (state->status && node->flags.f.has_alternate_model) {
            node = &area->nodes[node->alternate_node_index];
            handle = state->alternate_model;
        } else {
            handle = state->model;
        }

        model = *handle;
        mode.w = node->draw_mode.w;
        if (state->sfx != NULL) {
            Sfx_SetEnabled(state->sfx, 0);
        }

        state->drawn = 0;
        if (!state->visible) {
            continue;
        }

        if (node->id == 0xFFFF) {
            continue;
        }

        if (group == -1) {
            if (!(drawn_groups & (1 << entry->group))) {
                continue;
            }
        } else if (!(mask & (1 << entry->group))) {
            continue;
        }

        if (state->alpha < 1.0f) {
            mode.depth_sort = 1;
            mode.blend.translucent = 1;
        }

        if (filter(handle, mode) != 0) {
            continue;
        }

        if (state->sfx != NULL) {
            Sfx_SetEnabled(state->sfx, 1);
        }

        state->drawn = 1;
        res = *model->res;
        frame = Mdl_GetFrameData(handle);
        if (entry->flags.follow_head) {
            Map_BuildNodeMatrix(&mtx, (MapTransform *)entry);
            Player_GetHeadPos(&player_pos);
            sceVu0AddVector(&mtx.m[3], &mtx.m[3], &player_pos);
            mtx.m[3].w = 1.0f;
            sceVu0CopyMatrix((Mtx *)state, &mtx);
        }

        fog = NULL;
        if (entry->flags.has_fog) {
            fog = Map_FindFog(area, entry->fog_id);
        }

        if (fog != NULL) {
            Fog_RangeToParams(&fog_range, &fog->range);
            Fog_SetReg(&fog_range, &fog->color);
        } else {
            Fog_ApplyDefault();
        }

        sceVu0CopyVector(&bounds, &res->center);
        bounds.w *= state->max_scale;
        light = entry->light_index;
        if (state->light_index != 0xFF) {
            light = (s8)state->light_index;
        }

        if ((s8)light == -1) {
            lights = &default_lights;
        } else {
            lights = &area->lights[(s8)light];
        }

        if (node->flags.f.unk_5) {
            frame->lights = *lights;
            if (state->alpha < 1.0f) {
                Mdl_ScaleLightAlpha(&frame->lights, state->alpha);
            }

            Mdl_UploadLightsCopy(frame, NULL, &bounds, &frame->bones[1].m, 0, 2);
        } else {
            if (state->alpha < 1.0f) {
                memcpy(&lights_buf, lights, 0xA0);
                Mdl_ScaleLightAlpha(&lights_buf, state->alpha);
                lights = &lights_buf;
            }

            Mdl_UploadLightsCopy(frame, lights, &bounds, &frame->bones[1].m, 0xC, 0);
        }

        if (mode.unk_1_7) {
            Mdl_DrawMeshes(res, model, frame, mode);
        } else {
            Mdl_DrawMeshesB(res, model, frame, mode);
        }

        area->objects_drawn++;
        GsPkt_CloseChain();
    }
}

u8 MapObj_GetMaterial(MapObjArea *area, MapObjEntry *entry) {
    MapObjNode *node;

    if ((area == NULL) || (entry == NULL)) {
        return 0;
    }

    node = &area->nodes[entry->node_index];

    return node->unk_13.f.material;
}
