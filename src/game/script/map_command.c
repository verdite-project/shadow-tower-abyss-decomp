#include "game/item_id.h"
#include "game/input_port.h"
#include "game/input.h"
#include "game/map.h"
#include "game/map_object.h"
#include "game/player.h"
#include "game/enemy.h"
#include "game/gfx.h"
#include "game/sound.h"
#include "game/effect.h"
#include "game/item.h"
#include "sdk/math.h"

static s32 Event_IsPlayerFacing(Actor *actor, f32 *out_dist, f32 *out_facing);
static s32 Script_SetPartsLight(s32 area_id, s32 id, s32 light);
/* Not in item.h: its callers disagree on the id's type (s16 in two units, s32 elsewhere). */
void Inventory_ChangeCount(s32 id, s32 n, s32 durability);

s32 map_busy_count;
u8 map_cmd_unused_byte;
u8 trigger_item[4];

u8 *Map_FindMessage(s32 area_id, s32 msg_id) {
    MapMsgTable *table;
    MapMsgEntry *entry;
    s32 i;
    MapObjArea **area_ref;
    s32 j;
    MapObjArea ***iter;

    for (i = 0, iter = map_areas; i < 2; i++, iter++) {
        area_ref = *iter;
        if (area_ref != NULL && *area_ref != NULL && (*area_ref)->id == area_id) {
            table = (*area_ref)->msg;
            if (table != NULL) {
                entry = table->entries;
                for (j = 0; j < table->count; j++, entry++) {
                    if (entry->id == msg_id) {
                        return (u8 *)table + entry->offset;
                    }
                }
            }
        }
    }

    return NULL;
}

Actor *Event_FindEnemyBySpawn(s32 area_id, s32 spawn_id) {
    Actor *actor;
    s32 actor_area_id;
    s32 actor_spawn_id;
    s32 it;

    it = 0;
    for (actor = ActorList_Next(&it); actor != NULL; actor = ActorList_Next(&it)) {
        if (Actor_IsPlayer(actor) == 0) {
            actor_spawn_id = Enemy_GetSpawnId(actor) & 0xFF;
            actor_area_id = Enemy_GetAreaId(actor) & 0xFF;
            if ((actor_spawn_id & 0xFF) == spawn_id && (actor_area_id & 0xFF) == area_id) {
                return actor;
            }
        }
    }

    return NULL;
}

s32 Event_CheckTalk(void) {
    MapObjMsg msg;

    msg.type = TRIGGER_EXAMINE;
    msg.r = 0.0f;
    msg.c = -1;
    msg.b = -1;
    msg.a = -1;
    msg.p = 0.0f;
    msg.h = 0.0f;
    msg.w = 0.0f;
    msg.z = 0.0f;
    msg.y = 0.0f;
    msg.x = 0.0f;
    msg.f = (input_ports[0].pressed & PAD_CIRCLE) != 0;
    Event_CheckTrigger(&msg);

    return 0;
}

static inline s32 Event_IsBelow(f32 value, u32 bits) {
    s32 result = 0;

    if (value < u2f(bits)) {
        result = 1;
    }

    return result;
}

static inline s32 Event_SendObjEvent(s32 area_id, s32 entry, s32 mask) {
    s32 result = -1;

    if ((MapObj_FindEntry(area_id, entry)->id / OBJ_TRIG_EVENT_STEP) & mask) {
        result = Script_SendEvent(
                *MapObj_Find(area_id)->script, entry + mask * OBJ_TRIG_EVENT_STEP, 0);
    }

    return result;
}

static inline s32 Event_SendAreaEvent(MapObjMsg *msg, s32 result) {
    s32 event = msg->a;
    MapObjArea *area = MapObj_Find(msg->b);

    if (event == 0) {
        return result;
    }

    result = Script_SendEvent(*area->script, event, 0);

    return result;
}

s32 Event_CheckTrigger(MapObjMsg *msg) {
    s32 result = -1;
    f32 dist;

    switch (msg->type) {
    case TRIGGER_NEAR:
        dist = msg->w;
        if (Event_IsBelow(dist, MapObj_FindNode(msg->b, msg->a)->reach)) {
            result = Event_SendObjEvent(msg->b, msg->a, OBJ_TRIG_NEAR);
        }

        break;
    case TRIGGER_OPEN:
        if (Event_SendObjEvent(msg->b, msg->a, OBJ_TRIG_OPEN) != -1) {
            result = 1;
        }

        break;
    case TRIGGER_HIT:
        if (Event_SendObjEvent(msg->b, msg->a, OBJ_TRIG_HIT) != -1) {
            result = 1;
        }

        break;
    case TRIGGER_STEP:
        if (Event_SendObjEvent(msg->b, msg->a, OBJ_TRIG_STEP) != -1) {
            result = 1;
        }

        break;
    case TRIGGER_2:
        if (Event_SendObjEvent(msg->b, msg->a, OBJ_TRIG_2) != -1) {
            result = 1;
        }

        break;
    case TRIGGER_ITEM: {
        s32 item_id = trigger_item[0];

        if ((item_id >= ITEM_KEY_FIRST && item_id <= ITEM_KEY_LAST) ||
                (msg->a == 99 && item_id == ITEM_CUNES)) {
            if (Event_SendObjEvent(msg->b, msg->a, OBJ_TRIG_ITEM) != -1) {
                result = 1;
            }
        }

        break;
    }
    case TRIGGER_EXAMINE: {
        f32 dist_to;
        f32 facing;
        s32 it = 0;
        Actor *actor;

        for (actor = ActorList_Next(&it); actor; actor = ActorList_Next(&it)) {
            ActorList_SetCurrent(actor);
            if (Event_IsPlayerFacing(actor, &dist_to, &facing) && Enemy_IsTalkable(actor) &&
                    msg->f && EnemyScr_Talk(actor) == 1) {
                result = 1;
            }
        }

        break;
    }
    case TRIGGER_PICKUP: {
        if (Event_SendAreaEvent(msg, result) != -1) {
            result = 1;
        }

        break;
    }
    case TRIGGER_6:
        break;
    }

    return result != -1;
}

static s32 Event_IsPlayerFacing(Actor *actor, f32 *out_dist, f32 *out_facing) {
    f32 range;
    f32 param;
    Vec player_pos;
    Vec enemy_pos;
    Vec to_enemy;
    Vec player_fwd;
    Vec enemy_fwd;
    f32 dist;
    f32 cos_limit;
    f32 facing;
    u8 result = 0;

    Enemy_GetParamAngles(actor, &range, &param);
    Player_CopyVec(&player_pos);
    Enemy_CopyPosition(actor, &enemy_pos);
    player_pos.y = 0.0f;
    enemy_pos.y = 0.0f;
    sceVu0SubVector(&to_enemy, &enemy_pos, &player_pos);
    dist = sqrtf(sceVu0InnerProduct(&to_enemy, &to_enemy));
    if (out_dist) {
        *out_dist = dist;
    }

    if (dist < range) {
        cos_limit = cosf(PI_OVER_3);
        Player_GetForwardVector(&player_fwd);
        if (!(dist <= 0.0f)) {
            to_enemy.x /= dist;
            to_enemy.y /= dist;
            to_enemy.z /= dist;
        }

        facing = sceVu0InnerProduct(&to_enemy, &player_fwd);
        if (out_facing) {
            *out_facing = facing;
        }

        if (!(facing <= cos_limit)) {
            cos_limit = cosf(PI_OVER_3);
            to_enemy.x = -to_enemy.x;
            to_enemy.y = -to_enemy.y;
            to_enemy.z = -to_enemy.z;
            Enemy_GetForwardVector(actor, &enemy_fwd);
            if (!(sceVu0InnerProduct(&to_enemy, &enemy_fwd) <= cos_limit)) {
                result = 1;
            }
        }
    }

    return result;
}

#define MAP_OBJ_STATE_STRIDE sizeof(MapObjState)

void MapCmd_SetUnusedByte(ScriptCmd *cmd) {
    map_cmd_unused_byte = cmd->args[0].v.uc;
}

void MapCmd_FadeTo(ScriptCmd *cmd) {
    Vec color;
    f32 seconds;

    seconds = (f32)cmd->args[4].v.u / 30.0f;
    color.x = u2f(cmd->args[0].v.uc);
    color.y = u2f(cmd->args[1].v.uc);
    color.z = u2f(cmd->args[2].v.uc);
    color.w = u2f(cmd->args[3].v.uc);
    ScreenFx_SetFilterTarget(&color, seconds);
}

void MapCmd_NotifyEnemies(ScriptCmd *cmd) {
    s32 it;
    Actor *actor;

    it = 0;
    for (actor = ActorList_Next(&it); actor != NULL; actor = ActorList_Next(&it)) {
        if (Actor_IsPlayer(actor) == 0) {
            u8 spawn_id = Enemy_GetSpawnId(actor);
            u8 area_id = Enemy_GetAreaId(actor);

            if (spawn_id == cmd->args[1].v.uc && area_id == cmd->args[0].v.uc) {
                EnemyScr_Notify(actor, cmd->args[0].v.uc, cmd->args[2].v.uc, cmd->args[3].v.uc);
            }
        }
    }
}

void MapCmd_SetGroupOverride(ScriptCmd *cmd) {
    s32 area_id;

    area_id = cmd->args[0].v.i;
    if (area_id < 201) {
        Map_SetGroupOverride(area_id, cmd->args[1].v.s);
    }
}

void MapCmd_GetFlagByte(ScriptCmd *cmd) {
    u8 *out = Script_GetArgPtr(cmd, 2);
    u8 map_id = cmd->args[0].v.uc;
    s32 byte_idx;

    if (map_id <= 200) {
        byte_idx = cmd->args[1].v.uc;
        if (byte_idx <= 32) {
            *out = (u32)MapState_GetWord(map_id, (u32)byte_idx >> 2) >> ((byte_idx % 4) * 8);
        }
    }
}

void MapCmd_SetFlagByte(ScriptCmd *cmd) {
    s32 word;
    s32 shift_bytes;
    u32 mask = 0;
    s32 map_id = cmd->args[0].v.uc;
    s32 byte_idx;

    if (map_id <= 200 && (byte_idx = cmd->args[1].v.uc) <= 32 && cmd->args[2].v.uc <= 255) {
        word = (u32)byte_idx / 4;
        shift_bytes = byte_idx % 4;
        switch (shift_bytes) {
        case 0:
            mask = 0xFFFFFF00;
            break;
        case 1:
            mask = 0xFFFF00FF;
            break;
        case 2:
            mask = 0xFF00FFFF;
            break;
        case 3:
            mask = 0x00FFFFFF;
            break;
        }

        MapState_SetWord(cmd->args[0].v.uc, word,
                (mask & MapState_GetWord((u8)map_id, word)) |
                        (cmd->args[2].v.uc << (shift_bytes * 8)));
    }
}

void MapCmd_GetButtonPressed(ScriptCmd *cmd) {
    s32 *out = Script_GetArgPtr(cmd, 1);
    s32 button = cmd->args[0].v.i;

    if (button < 12) {
        switch (button) {
        case SCR_BUTTON_UP:
            *out = input_ports[0].pressed & PAD_UP;
            break;
        case SCR_BUTTON_DOWN:
            *out = input_ports[0].pressed & PAD_DOWN;
            break;
        case SCR_BUTTON_LEFT:
            *out = input_ports[0].pressed & PAD_LEFT;
            break;
        case SCR_BUTTON_RIGHT:
            *out = input_ports[0].pressed & PAD_RIGHT;
            break;
        case SCR_BUTTON_TRIANGLE:
            *out = input_ports[0].pressed & PAD_TRIANGLE;
            break;
        case SCR_BUTTON_CROSS:
            *out = input_ports[0].pressed & PAD_CROSS;
            break;
        case SCR_BUTTON_SQUARE:
            *out = input_ports[0].pressed & PAD_SQUARE;
            break;
        case SCR_BUTTON_CIRCLE:
            *out = input_ports[0].pressed & PAD_CIRCLE;
            break;
        case SCR_BUTTON_L1:
            *out = input_ports[0].pressed & PAD_L1;
            break;
        case SCR_BUTTON_R1:
            *out = input_ports[0].pressed & PAD_R1;
            break;
        case SCR_BUTTON_L2:
            *out = input_ports[0].pressed & PAD_L2;
            break;
        case SCR_BUTTON_R2:
            *out = input_ports[0].pressed & PAD_R2;
            break;
        }
    }
}

void MapCmd_NopA(ScriptCmd *cmd) {}

void MapCmd_NopB(ScriptCmd *cmd) {}

void MapCmd_GetLight(ScriptCmd *cmd) {
    s32 area_id = cmd->args[0].v.i;
    s32 light_id = cmd->args[1].v.i;
    f32 *out_x = Script_GetArgPtr(cmd, 2);
    f32 *out_y = Script_GetArgPtr(cmd, 3);
    f32 *out_z = Script_GetArgPtr(cmd, 4);
    f32 *out_w = Script_GetArgPtr(cmd, 5);
    f32 *out_r = Script_GetArgPtr(cmd, 6);
    f32 *out_g = Script_GetArgPtr(cmd, 7);
    f32 *out_b = Script_GetArgPtr(cmd, 8);
    f32 *out_a = Script_GetArgPtr(cmd, 9);
    f32 *out_range0 = Script_GetArgPtr(cmd, 10);
    f32 *out_range1 = Script_GetArgPtr(cmd, 11);
    f32 *out_range2 = Script_GetArgPtr(cmd, 12);
    f32 *out_range3 = Script_GetArgPtr(cmd, 13);
    f32 *out_intensity = Script_GetArgPtr(cmd, 14);
    f32 *out_exponent = Script_GetArgPtr(cmd, 15);
    Light *light = LightGroup_Get(Map_GetLightIndex(area_id, light_id));

    if (light) {
        *out_x = light->pos.x;
        *out_y = light->pos.y;
        *out_z = light->pos.z;
        *out_w = light->pos.w;
        *out_r = 255.0f * light->color.x;
        *out_g = 255.0f * light->color.y;
        *out_b = 255.0f * light->color.z;
        *out_a = light->color.w;
        *out_range0 = light->range.x;
        *out_range1 = light->range.y;
        *out_range2 = light->range.z;
        *out_range3 = light->range.w;
        *out_intensity = light->intensity;
        *out_exponent = light->exponent;
    }
}

void MapCmd_SetLight(ScriptCmd *cmd) {
    f32 w = cmd->args[5].v.f;
    f32 alpha = cmd->args[9].v.f;
    f32 range0 = cmd->args[10].v.f;
    f32 range1 = cmd->args[11].v.f;
    f32 range2 = cmd->args[12].v.f;
    f32 range3 = cmd->args[13].v.f;
    f32 intensity = cmd->args[14].v.f;
    f32 exponent = cmd->args[15].v.f;
    f32 x = cmd->args[2].v.f;
    f32 y = cmd->args[3].v.f;
    f32 z = cmd->args[4].v.f;
    f32 red = cmd->args[6].v.f / 255.0f;
    f32 green = cmd->args[7].v.f / 255.0f;
    f32 blue = cmd->args[8].v.f / 255.0f;
    /* volatile: retail reads it from memory each time it is named, in source order. */
    s32 area_id = ((volatile ScriptCmd *)cmd)->args[0].v.i;
    s32 light_id = ((volatile ScriptCmd *)cmd)->args[1].v.i;
    Light *light = LightGroup_Get(Map_GetLightIndex(area_id, light_id));

    if (light) {
        light->pos.x = x;
        light->pos.y = y;
        light->pos.z = z;
        light->pos.w = w;
        light->color.x = red;
        light->color.y = green;
        light->color.z = blue;
        light->color.w = alpha;
        light->range.x = range0;
        light->range.y = range1;
        light->range.z = range2;
        light->range.w = range3;
        light->intensity = intensity;
        light->exponent = exponent;
    }
}

void MapCmd_GetGlow(s32 *cmd) {
    s32 area_id = cmd[2];
    s32 glow_id = cmd[4];
    f32 *out_x = Script_GetArgPtr((ScriptCmd *)cmd, 2);
    f32 *out_y = Script_GetArgPtr((ScriptCmd *)cmd, 3);
    f32 *out_z = Script_GetArgPtr((ScriptCmd *)cmd, 4);
    f32 *out_r = Script_GetArgPtr((ScriptCmd *)cmd, 5);
    f32 *out_g = Script_GetArgPtr((ScriptCmd *)cmd, 6);
    f32 *out_b = Script_GetArgPtr((ScriptCmd *)cmd, 7);
    f32 *out_radius = Script_GetArgPtr((ScriptCmd *)cmd, 8);
    f32 *out_height = Script_GetArgPtr((ScriptCmd *)cmd, 9);
    Vec pos;
    Vec color;

    Glow_GetParams((u16)Map_GetGlowIndex(area_id, glow_id), &pos, &color, out_radius, out_height);
    *out_x = pos.x;
    *out_y = pos.y;
    *out_z = pos.z;
    *out_r = color.x;
    *out_g = color.y;
    *out_b = color.z;
}

void MapCmd_SetGlow(ScriptCmd *cmd) {
    s32 area_id = cmd->args[0].v.i;
    f32 radius = cmd->args[8].v.f;
    s32 glow_id = cmd->args[1].v.i;
    f32 height = cmd->args[9].v.f;
    Vec pos;
    Vec color;

    pos.x = cmd->args[2].v.f;
    pos.y = cmd->args[3].v.f;
    pos.z = cmd->args[4].v.f;
    pos.w = 1.0f;
    color.x = cmd->args[5].v.f;
    color.y = cmd->args[6].v.f;
    color.z = cmd->args[7].v.f;
    color.w = 0.0f;
    Glow_SetParams((u16)Map_GetGlowIndex(area_id, glow_id), &pos, &color, radius, height);
}

void MapCmd_LerpLightDef(ScriptCmd *cmd) {
    f32 t = cmd->args[4].v.f;
    s32 from_idx = cmd->args[2].v.i;
    s32 to_idx = cmd->args[3].v.i;
    s32 flags = cmd->args[5].v.i;
    MapLightDef *def;
    MapLightDef *to, *from;
    s32 area_id = cmd->args[0].v.i;
    f32 inv_t = 1.0f - t;

    def = Map_GetLightDef(MapObj_Find(area_id), cmd->args[1].v.i);
    from = Map_GetLightDef(MapObj_Find(area_id), from_idx);
    to = Map_GetLightDef(MapObj_Find(area_id), to_idx);
    if (def != 0 && from != 0 && to != 0) {
        if (flags & 0x1) {
            def->v[4].x = from->v[4].x * inv_t + to->v[4].x * t;
            def->v[4].y = from->v[4].y * inv_t + to->v[4].y * t;
            def->v[4].z = from->v[4].z * inv_t + to->v[4].z * t;
            def->v[4].w = from->v[4].w * inv_t + to->v[4].w * t;
        }

        if (flags & 0x2) {
            def->v[1].x = from->v[1].x * inv_t + to->v[1].x * t;
            def->v[1].y = from->v[1].y * inv_t + to->v[1].y * t;
            def->v[1].z = from->v[1].z * inv_t + to->v[1].z * t;
            def->v[1].w = from->v[1].w * inv_t + to->v[1].w * t;
            def->v[0].x = from->v[0].x * inv_t + to->v[0].x * t;
            def->v[0].y = from->v[0].y * inv_t + to->v[0].y * t;
            def->v[0].z = from->v[0].z * inv_t + to->v[0].z * t;
            def->v[0].w = from->v[0].w * inv_t + to->v[0].w * t;
        }

        if (flags & 0x4) {
            def->v[3].x = from->v[3].x * inv_t + to->v[3].x * t;
            def->v[3].y = from->v[3].y * inv_t + to->v[3].y * t;
            def->v[3].z = from->v[3].z * inv_t + to->v[3].z * t;
            def->v[3].w = from->v[3].w * inv_t + to->v[3].w * t;
            def->v[2].x = from->v[2].x * inv_t + to->v[2].x * t;
            def->v[2].y = from->v[2].y * inv_t + to->v[2].y * t;
            def->v[2].z = from->v[2].z * inv_t + to->v[2].z * t;
            def->v[2].w = from->v[2].w * inv_t + to->v[2].w * t;
        }

        if (flags & 0x8) {
            def->v[5].x = from->v[5].x * inv_t + to->v[5].x * t;
        }

        if (flags & 0x10) {
            def->v[5].y = from->v[5].y * inv_t + to->v[5].y * t;
        }

        if (flags & 0x20) {
            def->v[5].z = from->v[5].z * inv_t + to->v[5].z * t;
        }

        if (flags & 0x40) {
            def->v[5].w = from->v[5].w * inv_t + to->v[5].w * t;
        }

        Map_BuildLights(MapObj_Find(area_id));
    }
}

void MapCmd_SetLightDefB(ScriptCmd *cmd) {
    MapLightDef *def;
    s32 area_id;
    f32 v4x;
    f32 v4y;
    f32 v4z;
    f32 v4w;
    f32 v5x;

    v4x = cmd->args[2].v.f;
    area_id = cmd->args[0].v.i;
    v4y = cmd->args[3].v.f;
    v4z = cmd->args[4].v.f;
    v4w = cmd->args[5].v.f;
    v5x = cmd->args[6].v.f;
    def = Map_GetLightDef(MapObj_Find(area_id), cmd->args[1].v.i);
    if (def != NULL) {
        def->v[4].x = v4x;
        def->v[4].y = v4y;
        def->v[4].z = v4z;
        def->v[4].w = v4w;
        if (v5x != -100.0f) {
            def->v[5].x = v5x;
        }

        Map_BuildLights(MapObj_Find(area_id));
    }
}

void MapCmd_SetLightDef(ScriptCmd *cmd) {
    s32 area_id;
    MapLightDef *def;

    area_id = cmd->args[0].v.i;
    def = Map_GetLightDef(MapObj_Find(area_id), cmd->args[1].v.i);
    if (def != NULL) {
        def->v[1].x = (f32)cmd->args[2].v.f;
        def->v[1].y = (f32)cmd->args[3].v.f;
        def->v[1].z = (f32)cmd->args[4].v.f;
        def->v[1].w = (f32)cmd->args[5].v.f;
        def->v[3].x = (f32)cmd->args[6].v.f;
        def->v[3].y = (f32)cmd->args[7].v.f;
        def->v[3].z = (f32)cmd->args[8].v.f;
        def->v[3].w = (f32)cmd->args[9].v.f;
        def->v[4].x = (f32)cmd->args[10].v.f;
        def->v[4].y = (f32)cmd->args[11].v.f;
        def->v[4].z = (f32)cmd->args[12].v.f;
        def->v[4].w = (f32)cmd->args[13].v.f;
        def->v[5].x = (f32)cmd->args[14].v.f;
        def->v[5].y = (f32)cmd->args[15].v.f;
        Map_BuildLights(MapObj_Find(area_id));
    }
}

void MapCmd_GetLightDef(ScriptCmd *cmd) {
    MapLightDef *def;
    s32 area_id;

    area_id = cmd->args[0].v.i;
    def = Map_GetLightDef(MapObj_Find(area_id), cmd->args[1].v.i);
    if (def != 0) {
        f32 value;
        f32 *out;

        value = def->v[1].x;
        out = Script_GetArgPtr(cmd, 2);
        *out = value;
        value = def->v[1].y;
        out = Script_GetArgPtr(cmd, 3);
        *out = value;
        value = def->v[1].z;
        out = Script_GetArgPtr(cmd, 4);
        *out = value;
        value = def->v[1].w;
        out = Script_GetArgPtr(cmd, 5);
        *out = value;
        value = def->v[3].x;
        out = Script_GetArgPtr(cmd, 6);
        *out = value;
        value = def->v[3].y;
        out = Script_GetArgPtr(cmd, 7);
        *out = value;
        value = def->v[3].z;
        out = Script_GetArgPtr(cmd, 8);
        *out = value;
        value = def->v[3].w;
        out = Script_GetArgPtr(cmd, 9);
        *out = value;
        value = def->v[4].x;
        out = Script_GetArgPtr(cmd, 10);
        *out = value;
        value = def->v[4].y;
        out = Script_GetArgPtr(cmd, 11);
        *out = value;
        value = def->v[4].z;
        out = Script_GetArgPtr(cmd, 12);
        *out = value;
        value = def->v[4].w;
        out = Script_GetArgPtr(cmd, 13);
        *out = value;
        value = def->v[5].x;
        out = Script_GetArgPtr(cmd, 14);
        *out = value;
        value = def->v[5].y;
        out = Script_GetArgPtr(cmd, 15);
        *out = value;
        Map_BuildLights(MapObj_Find(area_id));
    }
}

void MapCmd_GetObjectLight(ScriptCmd *cmd) {
    s32 area_id = cmd->args[0].v.i;
    s32 id = cmd->args[1].v.i;
    s32 *out = Script_GetArgPtr(cmd, 2);

    *out = MapObj_GetLight(area_id, id);
}

void MapCmd_SetObjectLight(ScriptCmd *cmd) {
    MapObj_SetLight(cmd->args[0].v.uc, cmd->args[1].v.uc, cmd->args[2].v.uc);
}

void MapCmd_GetPlayerAreaId(ScriptCmd *cmd) {
    s32 *out;
    s32 area_id;
    s32 in_area;

    out = Script_GetArgPtr(cmd, 0);
    if (out != NULL) {
        in_area = 0;
        if ((player_map_area != NULL) && (*player_map_area != NULL)) {
            in_area = 1;
        }

        area_id = 0;
        if (in_area != 0) {
            area_id = (*player_map_area)->id;
        }

        *out = area_id;
    }
}

void MapCmd_SetObjectAnimLoop(ScriptCmd *cmd) {
    s32 area_id;
    s32 value;
    s32 node;
    MapObjArea *area;
    MapObjState *state;

    area_id = cmd->args[0].v.i;
    value = cmd->args[2].v.i;
    node = MapObj_FindEntryIndex(area_id, cmd->args[1].v.i);
    if (node >= 0) {
        area = MapObj_Find(area_id);
        if (area != NULL) {
            state = &area->states[node];
            if ((state != NULL) && (state != NULL)) {
                state->anim_loop = value;
            }
        }
    }
}

void MapCmd_SetObjectIdleAnim(ScriptCmd *cmd) {
    s32 area_id = cmd->args[0].v.i;
    s32 value = cmd->args[2].v.i;
    s32 node = MapObj_FindEntryIndex(area_id, cmd->args[1].v.i);
    MapObjArea *area;
    MapObjState *state;

    if (node < 0) {
        return;
    }

    area = MapObj_Find(area_id);
    if (!area) {
        return;
    }

    state = &area->states[node];
    if (state) {
        state->idle_anim = value;
    }
}

MapPartState *MapCmd_FindPartState(s32 area_id, s32 id) {
    MapObjArea *area;
    MapPart *part;
    MapPartState *state;
    s32 i;

    area = MapObj_Find(area_id);
    if (area == NULL) {
        return NULL;
    }

    part = area->parts;
    state = area->part_states;
    for (i = 0; i < area->part_count; i++) {
        if (part == NULL) {
            return NULL;
        }

        if (state == NULL) {
            return NULL;
        }

        if (part[0].id == id) {
            return state;
        }

        part++;
        state++;
    }

    return NULL;
}

void MapCmd_SetPartFlag(ScriptCmd *cmd) {
    u32 value = cmd->args[2].v.u;
    MapPartState *state = MapCmd_FindPartState(cmd->args[0].v.u, cmd->args[1].v.u);

    if (state != 0) {
        state->flags.f.collidable = value;
    }
}

void MapCmd_RequestMapBgmBank(void) {
    Snd_RequestMapBgmBank();
}

void MapCmd_StopSe(ScriptCmd *cmd) {
    SndCh_StopNow(cmd->args[0].v.i);
}

void MapCmd_PlaySeAt(ScriptCmd *cmd) {
    s32 *out = Script_GetArgPtr(cmd, 2);
    Vec pos;

    pos.x = cmd->args[3].v.f;
    pos.y = cmd->args[4].v.f;
    pos.z = cmd->args[5].v.f;
    pos.w = 1.0f;
    *out = Snd_PlaySeAt(cmd->args[0].v.i, cmd->args[1].v.i, &pos);
}

void MapCmd_PlaySeOnObject(ScriptCmd *cmd) {
    MapObjArea **area_slot;
    MapObjArea *area;
    MdlFrame *frame;
    s32 *out;
    s32 node;
    VecXZ radius;
    s32 channel;

    area_slot = 0;
    area = MapObj_Find(cmd->args[3].v.uc);
    if (area) {
        if (map_areas[0]) {
            MapObjArea *area0 = *map_areas[0];

            if (area0 && area0 == area) {
                area_slot = map_areas[0];
            }
        }

        if (map_areas[1] && *map_areas[1] && *map_areas[1] == area) {
            area_slot = map_areas[1];
        }

        if (area_slot) {
            node = MapObj_FindEntryIndex(cmd->args[3].v.uc, cmd->args[4].v.us);
            if (node >= 0) {
                frame = Mdl_GetFrameData(
                        ((MapObjState *)((s8 *)area->states + node * MAP_OBJ_STATE_STRIDE))->model);
                if (frame) {
                    out = Script_GetArgPtr(cmd, 2);
                    *out = Snd_PlaySeAtHandle(cmd->args[0].v.i, cmd->args[1].v.i, area_slot,
                            (s8 *)&frame->bones[1].m.m[3] - (s8 *)area);
                    channel = *out;
                    radius.x = cmd->args[5].v.f;
                    radius.z = cmd->args[6].v.f;
                    if (cmd->args[5].v.f != -1.0f) {
                        SndCh_SetRadius(channel, (f32 *)&radius);
                    }
                }
            }
        }
    }
}

void MapCmd_PlaySeAtXYZ(ScriptCmd *cmd) {
    Vec pos;

    pos.x = cmd->args[2].v.f;
    pos.y = cmd->args[3].v.f;
    pos.z = cmd->args[4].v.f;
    pos.w = 1.0f;
    Snd_PlaySeAt(cmd->args[0].v.i, cmd->args[1].v.i, &pos);
}

void MapCmd_PlaySeOnObjectB(ScriptCmd *cmd) {
    MapObjArea **area_slot;
    MapObjArea *area;
    s32 node;
    MdlFrame *frame;
    s32 channel;
    Float2 radius;

    area_slot = 0;
    area = MapObj_Find(cmd->args[2].v.uc);
    if (area == 0) {
        return;
    }

    if (map_areas[0]) {
        MapObjArea *area0 = *map_areas[0];

        if (area0 && area0 == area) {
            area_slot = map_areas[0];
        }
    }

    if (map_areas[1] && *map_areas[1] && *map_areas[1] == area) {
        area_slot = map_areas[1];
    }

    if (area_slot == 0) {
        return;
    }

    node = MapObj_FindEntryIndex(cmd->args[2].v.uc, cmd->args[3].v.us);
    if (node < 0) {
        return;
    }

    frame = Mdl_GetFrameData(
            ((MapObjState *)((s8 *)area->states + node * MAP_OBJ_STATE_STRIDE))->model);
    if (frame == 0) {
        return;
    }

    channel = Snd_PlaySeAtHandle(cmd->args[0].v.i, cmd->args[1].v.i, area_slot,
            (s8 *)&frame->bones[1].m.m[3] - (s8 *)area);
    radius.a = cmd->args[4].v.f;
    radius.b = cmd->args[5].v.f;
    if (cmd->args[4].v.f != -1.0f) {
        SndCh_SetRadius(channel, (f32 *)&radius);
    }
}

void MapCmd_LerpFog(ScriptCmd *cmd) {
    f32 t = cmd->args[4].v.f;
    s32 from_idx = cmd->args[2].v.i;
    s32 to_idx = cmd->args[3].v.i;
    s32 area_id = cmd->args[0].v.i;
    f32 inv_t = 1.0f - t;
    MapFog *fog, *from, *to;

    fog = Map_FindFog(MapObj_Find(area_id), cmd->args[1].v.i);
    from = Map_FindFog(MapObj_Find(area_id), from_idx);
    to = Map_FindFog(MapObj_Find(area_id), to_idx);
    if (fog != 0 && from != 0 && to != 0) {
        fog->pos.x = from->pos.x * inv_t + to->pos.x * t;
        fog->pos.y = from->pos.y * inv_t + to->pos.y * t;
        fog->pos.z = from->pos.z * inv_t + to->pos.z * t;
        fog->pos.w = from->pos.w * inv_t + to->pos.w * t;
        fog->color.x = from->color.x * inv_t + to->color.x * t;
        fog->color.y = from->color.y * inv_t + to->color.y * t;
        fog->color.z = from->color.z * inv_t + to->color.z * t;
        fog->color.w = from->color.w * inv_t + to->color.w * t;
        fog->range.x = from->range.x * inv_t + to->range.x * t;
        fog->range.y = from->range.y * inv_t + to->range.y * t;
        fog->range.z = from->range.z * inv_t + to->range.z * t;
        fog->range.w = from->range.w * inv_t + to->range.w * t;
        fog->intensity = from->intensity * inv_t + to->intensity * t;
        fog->exponent = from->exponent * inv_t + to->exponent * t;
    }
}

void MapCmd_GetFog(ScriptCmd *cmd) {
    s32 area_id = cmd->args[0].v.i;
    s32 fog_idx = cmd->args[1].v.i;
    f32 *out_x = Script_GetArgPtr(cmd, 2);
    f32 *out_y = Script_GetArgPtr(cmd, 3);
    f32 *out_z = Script_GetArgPtr(cmd, 4);
    f32 *out_w = Script_GetArgPtr(cmd, 5);
    f32 *out_r = Script_GetArgPtr(cmd, 6);
    f32 *out_g = Script_GetArgPtr(cmd, 7);
    f32 *out_b = Script_GetArgPtr(cmd, 8);
    f32 *out_a = Script_GetArgPtr(cmd, 9);
    f32 *out_range0 = Script_GetArgPtr(cmd, 10);
    f32 *out_range1 = Script_GetArgPtr(cmd, 11);
    f32 *out_range2 = Script_GetArgPtr(cmd, 12);
    f32 *out_range3 = Script_GetArgPtr(cmd, 13);
    f32 *out_intensity = Script_GetArgPtr(cmd, 14);
    f32 *out_exponent = Script_GetArgPtr(cmd, 15);
    MapFog *fog = Map_FindFog(MapObj_Find(area_id), fog_idx);

    if (fog != 0) {
        *out_x = fog->pos.x;
        *out_y = fog->pos.y;
        *out_z = fog->pos.z;
        *out_w = fog->pos.w;
        *out_r = 255.0f * fog->color.x;
        *out_g = 255.0f * fog->color.y;
        *out_b = 255.0f * fog->color.z;
        *out_a = fog->color.w;
        *out_range0 = fog->range.x;
        *out_range1 = fog->range.y;
        *out_range2 = fog->range.z;
        *out_range3 = fog->range.w;
        *out_intensity = fog->intensity;
        *out_exponent = fog->exponent;
    }
}

void MapCmd_SetFog(ScriptCmd *cmd) {
    f32 pos_w;
    f32 alpha;
    f32 range0;
    f32 range1;
    f32 range2;
    f32 range3;
    f32 intensity;
    f32 exponent;
    f32 red_f;
    f32 green_f;
    f32 blue_f;
    MapFog *fog;
    f32 red;
    f32 green;
    f32 blue;

    red = cmd->args[6].v.f;
    green = cmd->args[7].v.f;
    pos_w = cmd->args[5].v.f;
    alpha = cmd->args[9].v.f;
    range0 = cmd->args[10].v.f;
    range1 = cmd->args[11].v.f;
    range2 = cmd->args[12].v.f;
    range3 = cmd->args[13].v.f;
    intensity = cmd->args[14].v.f;
    exponent = cmd->args[15].v.f;
    blue = cmd->args[8].v.f;
    red_f = red / 255.0f;
    green_f = green / 255.0f;
    blue_f = blue / 255.0f;
    fog = Map_FindFog(MapObj_Find(cmd->args[0].v.i), cmd->args[1].v.i);
    if (fog) {
        fog->pos.w = pos_w;
        fog->color.x = red_f;
        fog->color.y = green_f;
        fog->color.z = blue_f;
        fog->color.w = alpha;
        fog->range.x = range0;
        fog->range.y = range1;
        fog->range.z = range2;
        fog->range.w = range3;
        fog->intensity = intensity;
        fog->exponent = exponent;
    }
}

void MapCmd_GetTimer(ScriptCmd *cmd) {
    s32 *out = Script_GetArgPtr(cmd, 0);

    *out = frame_counter;
}

void MapCmd_AdjustBusy(ScriptCmd *cmd) {
    s32 unused;
    s32 *out;
    s32 mode;
    u8 mode_arg;
    s32 kind;

    mode_arg = cmd->args[0].v.uc;
    kind = cmd->args[1].v.i;
    out = Script_GetArgPtr(cmd, 2);
    if (out == NULL) {
        *out = 0;
        out = &unused;
    } else {
        *out = 1;
    }

    mode = mode_arg;
    if (mode < 0 || mode >= 2) {
        *out = 0;

        return;
    }

    switch (kind) {
    case 0:
        switch (mode) {
        case SCR_BUSY_DOWN:
            if (map_busy_count <= 0) {
                *out = 0;
            } else {
                map_busy_count--;
                *out = 1;
            }

            break;
        case SCR_BUSY_UP:
            if (map_busy_count >= 0xFF) {
                *out = 0;
            } else {
                map_busy_count++;
                *out = 1;
            }

            break;
        }

        break;
    case 1:
        switch (mode) {
        case SCR_BUSY_DOWN:
            if (map_busy_count <= 0) {
                *out = 0;
            } else {
                map_busy_count--;
                *out = 1;
            }

            break;
        case SCR_BUSY_UP:
            if (map_busy_count != 0) {
                *out = 0;
            } else {
                map_busy_count++;
                *out = 1;
            }

            break;
        }

        break;
    case 2:
        switch (mode) {
        case SCR_BUSY_DOWN:
            break;
        case SCR_BUSY_UP:
            if (map_busy_count >= 0xFF) {
                *out = 0;
            } else {
                map_busy_count++;
                *out = 1;
            }

            break;
        }

        break;
    default:
        *out = 0;
        break;
    }

    if (map_busy_count == 0) {
        Game_SetBusy(0);
    } else if (map_busy_count > 0) {
        Game_SetBusy(1);
    }
}

void MapCmd_SetBgColor(ScriptCmd *cmd) {
    MapObj_SetBgColor(cmd->args[0].v.u, cmd->args[1].v.f, cmd->args[2].v.f, cmd->args[3].v.f,
            cmd->args[4].v.f);
}

void MapCmd_GetBgColor(ScriptCmd *cmd) {
    s32 area_id = cmd->args[0].v.i;
    void *out_r = Script_GetArgPtr(cmd, 1);
    void *out_g = Script_GetArgPtr(cmd, 2);
    void *out_b = Script_GetArgPtr(cmd, 3);

    MapObj_GetBgColor(area_id, out_r, out_g, out_b, Script_GetArgPtr(cmd, 4));
}

void MapCmd_GetEnemyRotation(ScriptCmd *cmd) {
    f32 *out_x = Script_GetArgPtr(cmd, 2);
    f32 *out_y = Script_GetArgPtr(cmd, 3);
    f32 *out_z = Script_GetArgPtr(cmd, 4);
    void *enemy;
    Vec rot;

    if ((enemy = Event_FindEnemyBySpawn(cmd->args[0].v.uc, cmd->args[1].v.uc)) == 0) {
        *out_x = 0.0f;
        *out_y = 0.0f;
        *out_z = 0.0f;
    } else {
        Enemy_CopyRotation(enemy, &rot);
        *out_x = 180.0f * rot.x / PI;
        *out_y = 180.0f * rot.y / PI;
        *out_z = 180.0f * rot.z / PI;
    }
}

void MapCmd_GetEnemyPosition(ScriptCmd *cmd) {
    f32 *out_x = Script_GetArgPtr(cmd, 2);
    f32 *out_y = Script_GetArgPtr(cmd, 3);
    f32 *out_z = Script_GetArgPtr(cmd, 4);
    Actor *enemy;
    Vec pos;

    if (!(enemy = Event_FindEnemyBySpawn(cmd->args[0].v.uc, cmd->args[1].v.uc))) {
        *out_x = 0.0f;
        *out_y = 0.0f;
        *out_z = 0.0f;

        return;
    }

    Enemy_CopyPosition(enemy, &pos);
    *out_x = pos.x;
    *out_y = pos.y;
    *out_z = pos.z;
}

void MapCmd_SetPartLight(ScriptCmd *cmd) {
    MapObj_SetPartLight(cmd->args[0].v.i, cmd->args[1].v.i, cmd->args[2].v.i);
}

void MapCmd_LerpLight(ScriptCmd *cmd) {
    f32 t;
    f32 inv_t;
    s32 from_idx;
    s32 to_idx;
    s32 area_id;
    Light *light;
    Light *from;
    Light *to;

    t = cmd->args[4].v.f;
    from_idx = cmd->args[2].v.u;
    to_idx = cmd->args[3].v.u;
    area_id = cmd->args[0].v.u;
    inv_t = 1.0f - t;
    light = LightGroup_Get(Map_GetLightIndex(area_id, cmd->args[1].v.u));
    from = LightGroup_Get(Map_GetLightIndex(area_id, from_idx));
    to = LightGroup_Get(Map_GetLightIndex(area_id, to_idx));
    if (light && from && to) {
        light->pos.w = from->pos.w * inv_t + to->pos.w * t;
        light->color.x = from->color.x * inv_t + to->color.x * t;
        light->color.y = from->color.y * inv_t + to->color.y * t;
        light->color.z = from->color.z * inv_t + to->color.z * t;
        light->color.w = from->color.w * inv_t + to->color.w * t;
        light->range.x = from->range.x * inv_t + to->range.x * t;
        light->range.y = from->range.y * inv_t + to->range.y * t;
        light->range.z = from->range.z * inv_t + to->range.z * t;
        light->range.w = from->range.w * inv_t + to->range.w * t;
        light->intensity = from->intensity * inv_t + to->intensity * t;
        light->exponent = from->exponent * inv_t + to->exponent * t;
    }
}

void MapCmd_RequestEvent(ScriptCmd *cmd) {
    s32 kind;

    kind = cmd->args[0].v.i;
    if (kind == SCR_REQ_SAVE) {
        Game_TryRequestEvent(MENU_SAVE_CARD);
    }

    if (kind == SCR_REQ_MERCHANT) {
        Game_TryRequestEvent(MENU_MERCHANT);
    }

    if (kind == SCR_REQ_HEAL) {
        Game_TryRequestEvent(MENU_REQ_HEAL);
    }

    if (kind == SCR_REQ_REPAIR) {
        Game_TryRequestEvent(MENU_REQ_REPAIR);
    }

    if (kind == SCR_REQ_DEMO_END) {
        Game_TryRequestEvent(MENU_DEMO_END);
    }
}

void MapCmd_SetRespawn(ScriptCmd *cmd) {
    MapObjArea *area;
    u32 i;
    MapSpawn *spawn;

    area = MapObj_Find(cmd->args[0].v.uc);
    if (area) {
        i = 0;
        if (i < area->spawn_count) {
            spawn = area->spawns;
            do {
                if (spawn->id == cmd->args[1].v.us) {
                    u32 id = spawn->id;
                    u32 word = id >> 5;
                    u32 bit = 1 << ((s32)id % 32);

                    if (cmd->args[2].v.uc) {
                        area->respawn_enabled[word] |= bit;
                        area->respawn_held[word] &= ~bit;

                        return;
                    } else {
                        area->respawn_enabled[word] &= ~bit;

                        return;
                    }
                }

                i++;
                spawn++;
            } while (i < area->spawn_count);
        }
    }
}

void MapCmd_IsBusy(ScriptCmd *cmd) {
    u8 *out = Script_GetArgPtr(cmd, 0);
    u8 busy = Game_GetBusy();

    *out = busy | (u8)Player_IsActionLocked();
}

void MapCmd_Sqrt(ScriptCmd *cmd) {
    f32 value = cmd->args[0].v.f;
    f32 *out = Script_GetArgPtr(cmd, 1);

    *out = sqrtf(value);
}

void MapCmd_SetTexScroll(ScriptCmd *cmd) {
    TexAnim_SetScroll(cmd->args[0].v.u, cmd->args[1].v.u, cmd->args[2].v.f, cmd->args[3].v.f);
}

void MapCmd_SpawnItem(ScriptCmd *cmd) {
    Vec pos, rot, unused_vec;
    s32 item_id = cmd->args[0].v.i;
    u16 unused = cmd->args[10].v.us;
    u16 area_id = cmd->args[11].v.us;
    s32 ground = cmd->args[12].v.i;

    pos.x = cmd->args[1].v.f;
    pos.y = cmd->args[2].v.f;
    pos.z = cmd->args[3].v.f;
    pos.w = 1.0f;
    rot.x = cmd->args[4].v.f;
    rot.y = cmd->args[5].v.f;
    rot.z = cmd->args[6].v.f;
    rot.w = 1.0f;
    unused_vec.x = cmd->args[7].v.f;
    unused_vec.y = cmd->args[8].v.f;
    unused_vec.z = cmd->args[9].v.f;
    unused_vec.w = 1.0f;
    MapObj_SpawnItem(item_id, &pos, &rot, &unused_vec, unused, area_id, ground);
}

void MapCmd_Random(ScriptCmd *cmd) {
    s32 *out = Script_GetArgPtr(cmd, 0);
    s32 value = Rand_Next();

    if (value < 0) {
        value = -value;
    }

    *out = value;
}

void MapCmd_AccessWaterWarpColor(ScriptCmd *cmd) {
    s32 mode;
    f32 x, y, z;
    f32 *out_x;
    f32 *out_y;
    f32 *out_z;
    f32 *color;

    mode = cmd->args[0].v.i;
    x = cmd->args[1].v.f;
    y = cmd->args[2].v.f;
    z = cmd->args[3].v.f;
    out_x = Script_GetArgPtr(cmd, 4);
    out_y = Script_GetArgPtr(cmd, 5);
    out_z = Script_GetArgPtr(cmd, 6);
    color = WaterWarp_GetColor();
    if (color != NULL) {
        if (mode == 0) {
            color[0] = x;
            color[1] = y;
            color[2] = z;
        } else if (out_x != NULL && out_y != NULL && out_z != NULL) {
            *out_x = color[0];
            *out_y = color[1];
            *out_z = color[2];
        }
    }
}

void MapCmd_DropItem(ScriptCmd *cmd) {
    MapObj_DropItem((s32)cmd->args[0].v.us, (s32)cmd->args[1].v.us);
}

void MapCmd_GetMaxHp(ScriptCmd *cmd) {
    PlayerData *pd;
    s32 *out;

    pd = PlayerData_Get();
    out = Script_GetArgPtr(cmd, 0);
    if (pd != NULL) {
        *out = pd->summary.hp_max;
    }
}

void MapCmd_DamagePlayer(ScriptCmd *cmd) {
    Player_ApplyDamage(cmd->args[0].v.i, cmd->args[1].v.i, cmd->args[2].v.i, cmd->args[3].v.i);
}

void MapCmd_AddPlayerStatus(ScriptCmd *cmd) {
    Player_AddStatus(cmd->args[0].v.i, cmd->args[1].v.i, cmd->args[2].v.us);
}

void MapCmd_GetStatusLevel(ScriptCmd *cmd) {
    s32 status = cmd->args[0].v.i;
    s32 *out = Script_GetArgPtr(cmd, 1);

    *out = PlayerData_GetStatusLevel(status);
}

void MapCmd_RollStatusEffect(ScriptCmd *cmd) {
    u32 rates[7];
    s32 status = cmd->args[0].v.i;
    f32 rate = cmd->args[1].v.f;
    s32 mode = cmd->args[2].v.i;

    rates[6] = 0;
    rates[5] = 0;
    rates[4] = 0;
    rates[3] = 0;
    rates[2] = 0;
    rates[1] = 0;
    rates[0] = 0;
    if (status < 0 || status >= 7) {
        return;
    }

    if (mode == 1) {
        rates[status] = 1000000;
    } else {
        rates[status] = rate;
    }

    Player_RollStatusEffect(rates);
}

void MapCmd_PushPlayer(ScriptCmd *cmd) {
    Vec pos;
    f32 y = cmd->args[1].v.f;
    f32 z = cmd->args[2].v.f;

    pos.x = cmd->args[0].v.f;
    pos.y = y;
    pos.z = z;
    pos.w = 1.0f;
    Player_Push(&pos);
}

void MapCmd_RemoveItem(ScriptCmd *cmd) {
    Inventory_ChangeCount((s64)cmd->args[0].v.s, -1, 0);
}

void MapCmd_AddItem(ScriptCmd *cmd) {
    Inventory_ChangeCount((s64)cmd->args[0].v.s, 1, 0);
}

void MapCmd_GetPlayerRotation(ScriptCmd *cmd) {
    ActorCtl *ctl = &player_actor->body->ctl;
    f32 *out_x = Script_GetArgPtr(cmd, 0);
    f32 *out_y = Script_GetArgPtr(cmd, 1);
    f32 *out_z = Script_GetArgPtr(cmd, 2);

    if (ctl != NULL) {
        *out_x = 180.0f * ctl->body->rot.x / PI;
        *out_y = 180.0f * ctl->body->rot.y / PI;
        *out_z = 180.0f * ctl->body->rot.z / PI;
    }
}

void MapCmd_SetPlayerRotation(ScriptCmd *cmd) {
    ActorCtl *ctl = &player_actor->body->ctl;

    if (ctl) {
        ctl->body->rot.x = PI * cmd->args[0].v.f / 180.0f;
        ctl->body->rot.y = PI * cmd->args[1].v.f / 180.0f;
        ctl->body->rot.z = PI * cmd->args[2].v.f / 180.0f;
    }
}

void MapCmd_SetPlayerPos(ScriptCmd *cmd) {
    Vec pos;

    Player_GetHeadPos(&pos);
    pos.x = cmd->args[0].v.f;
    pos.y = cmd->args[1].v.f;
    pos.z = cmd->args[2].v.f;
    pos.w = 1.0f;
    Player_SetPosAndYaw(&pos);
}

void MapCmd_GetDistToObject(ScriptCmd *cmd) {
    Vec player_pos;
    Mtx node_mtx;
    Vec delta;
    f32 *out;
    s32 node;
    MapObjArea *area;
    MapObjState *state;
    MdlFrame *frame;
    ActorCtl *ctl;

    out = Script_GetArgPtr(cmd, 2);
    node = MapObj_FindEntryIndex(cmd->args[0].v.i, cmd->args[1].v.i);
    if (node >= 0) {
        area = MapObj_Find(cmd->args[0].v.i);
        if (area != NULL) {
            state = &area->states[node];
            if (state != NULL) {
                frame = Mdl_GetFrameData(state->model);
                if (frame != NULL) {
                    ctl = &player_actor->body->ctl;
                    if (ctl != NULL) {
                        sceVu0CopyVector(&player_pos, &ctl->pos);
                        sceVu0CopyMatrix(&node_mtx, &frame->bones[1].m);
                        sceVu0SubVector(&delta, &node_mtx.m[3], &player_pos);
                        *out = sqrtf(sceVu0InnerProduct(&delta, &delta));
                    }
                }
            }
        }
    }
}

void MapCmd_IsPlayerRunning(ScriptCmd *cmd) {
    u8 *out = Script_GetArgPtr(cmd, 0);
    ActorCtl *ctl = Player_GetCtl();

    if (ctl) {
        *out = ctl->running;
    } else {
        *out = 0;
    }
}

void MapCmd_GetEquip(ScriptCmd *cmd) {
    s32 *out = Script_GetArgPtr(cmd, 1);

    *out = (s16)Equip_GetSlotItem(cmd->args[0].v.s);
}

void MapCmd_GetItemCount(ScriptCmd *cmd) {
    u8 *out = Script_GetArgPtr(cmd, 1);
    InventoryEntry *entry = Inventory_GetEntry(cmd->args[0].v.s);

    if (entry) {
        *out = entry->count;
    } else {
        *out = 0;
    }
}

void MapCmd_ConvertIntFloat(ScriptCmd *cmd) {
    s32 *int_val = Script_GetArgPtr(cmd, 0);
    f32 *float_val = Script_GetArgPtr(cmd, 1);
    s32 mode = cmd->args[2].v.i;

    if (mode == 0) {
        *int_val = *float_val;
    }

    if (mode == 1) {
        *float_val = *int_val;
    }
}

void MapCmd_GetPlayerYaw(ScriptCmd *cmd) {
    ActorCtl *ctl = &player_actor->body->ctl;
    f32 *out = Script_GetArgPtr(cmd, 0);
    f32 yaw;

    if (ctl != NULL) {
        yaw = PI + ctl->body->rot.y;
        *out = 180.0f *
               ((yaw - TWO_PI * (s32)(INV_TWO_PI * yaw)) + (yaw < 0.0f ? TWO_PI : 0.0f) - PI) / PI;
    }
}

void MapCmd_GetHp(ScriptCmd *cmd) {
    s32 *out;
    PlayerData *pd;

    pd = PlayerData_Get();
    out = Script_GetArgPtr(cmd, 0);
    if (pd != NULL) {
        *out = pd->summary.hp;
    }
}

void MapCmd_GetPlayerPos(ScriptCmd *cmd) {
    f32 *out_x = Script_GetArgPtr(cmd, 0);
    f32 *out_y = Script_GetArgPtr(cmd, 1);
    f32 *out_z = Script_GetArgPtr(cmd, 2);
    Vec pos;

    Player_GetHeadPos(&pos);
    *out_x = pos.x;
    *out_y = pos.y;
    *out_z = pos.z;
}

void MapCmd_SetObjectAlpha(ScriptCmd *cmd) {
    f32 alpha;
    s32 id;
    s32 node;
    MapObjArea *area;
    MapObjState *state;

    alpha = cmd->args[2].v.f;
    id = cmd->args[0].v.i;
    node = MapObj_FindEntryIndex(id, cmd->args[1].v.i);
    if (node >= 0) {
        area = MapObj_Find(id);
        if (area != NULL) {
            state = &area->states[node];
            if (state != NULL) {
                if (alpha < 0.0f || alpha > 255.0f) {
                    return;
                }

                state->alpha = alpha / 255.0f;
            }
        }
    }
}

void MapCmd_SetObjectsAlpha(ScriptCmd *cmd) {
    s32 node;
    MapObjArea *area;
    MapObjState *state;

    node = MapObj_FindEntryIndex(cmd->args[0].v.uc, cmd->args[1].v.us);
    if (node >= 0) {
        area = MapObj_Find(cmd->args[0].v.uc);
        if (area != NULL) {
            state = &area->states[node];
            if (state != NULL) {
                if (cmd->args[2].v.uc == 0) {
                    state->visible = 0;
                    state->finished = 0;
                }

                if (cmd->args[2].v.uc == 1) {
                    state->visible = 1;
                    state->finished = 0;
                }

                if (cmd->args[2].v.uc == 2) {
                    state->visible = 1;
                    state->finished = 1;
                }
            }
        }
    }
}

void MapCmd_RotateObject(ScriptCmd *cmd) {
    f32 mtx[4][4];
    f32 rot[4][4];
    f32 axis[4];
    f32 transform[4][4];
    f32 out_mtx[4][4];
    s32 area_id;
    s32 id;
    f32 angle;
    f32 x, y, z;
    s32 i;
    f32 *src;
    f32 *dst;

    id = cmd->args[1].v.i;
    area_id = cmd->args[0].v.i;
    x = cmd->args[2].v.f;
    y = cmd->args[3].v.f;
    z = cmd->args[4].v.f;
    angle = cmd->args[5].v.f;
    axis[0] = x;
    axis[1] = y;
    axis[2] = z;
    axis[3] = 1.0f;
    MapObj_GetTransform(area_id, id, (Mtx *)transform);
    i = 0;
    src = transform[0];
    dst = mtx[0];
    do {
        i++;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        src += 4;
        dst += 4;
    } while (i < 4);

    Mtx_AxisAngle((Mtx *)rot, (Vec *)axis, angle);
    rot[3][0] = mtx[3][0];
    rot[3][1] = mtx[3][1];
    rot[3][2] = mtx[3][2];
    rot[3][3] = mtx[3][3];
    i = 0;
    src = rot[0];
    dst = out_mtx[0];
    do {
        i++;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        src += 4;
        dst += 4;
    } while (i < 4);

    MapObj_SetTransform(area_id, id, (Mtx *)out_mtx);
}

void MapCmd_RotateObjectRel(ScriptCmd *cmd) {
    f32 mtx[4][4];
    f32 rot[4][4];
    f32 axis[4];
    f32 transform[4][4];
    f32 out_mtx[4][4];
    s32 area_id;
    s32 id;
    f32 angle;
    f32 x, y, z;
    s32 i;
    f32 *src;
    f32 *dst;
    f32 *row;
    s32 j;

    id = cmd->args[1].v.i;
    area_id = cmd->args[0].v.i;
    x = cmd->args[2].v.f;
    y = cmd->args[3].v.f;
    z = cmd->args[4].v.f;
    angle = cmd->args[5].v.f;
    axis[0] = x;
    axis[1] = y;
    axis[2] = z;
    axis[3] = 1.0f;
    MapObj_GetTransform(area_id, id, (Mtx *)transform);
    row = mtx[0];
    i = 0;
    src = transform[0];
    dst = row;
    do {
        i++;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        src += 4;
        dst += 4;
    } while (i < 4);

    Mtx_AxisAngle((Mtx *)rot, (Vec *)axis, angle);
    sceVu0MulMatrix((Mtx *)mtx, (Mtx *)mtx, (Mtx *)rot);
    j = 0;
    dst = out_mtx[0];
    do {
        j++;
        dst[0] = row[0];
        dst[1] = row[1];
        dst[2] = row[2];
        dst[3] = row[3];
        row += 4;
        dst += 4;
    } while (j < 4);

    MapObj_SetTransform(area_id, id, (Mtx *)out_mtx);
}

void MapCmd_MoveObject(ScriptCmd *cmd) {
    f32 mtx[4][4];
    f32 transform[4][4];
    f32 out_mtx[4][4];
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 id = cmd->args[1].v.i;
    f32 x = cmd->args[2].v.f;
    f32 y = cmd->args[3].v.f;
    s32 area_id = cmd->args[0].v.i;
    f32 z = cmd->args[4].v.f;

    MapObj_GetTransform(area_id, id, (Mtx *)transform);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mtx[i][j] = transform[i][j];
        }
    }

    mtx[3][0] += x;
    mtx[3][1] += y;
    mtx[3][2] += z;
    for (k = 0; k < 4; k++) {
        for (l = 0; l < 4; l++) {
            out_mtx[k][l] = mtx[k][l];
        }
    }

    MapObj_SetTransform(area_id, id, (Mtx *)out_mtx);
}

void MapCmd_GetNewGamePlus(ScriptCmd *cmd) {
    s8 *out = Script_GetArgPtr(cmd, 0);

    *out = Save_GetNewGamePlus();
}

void MapCmd_SetObjectPos(ScriptCmd *cmd) {
    f32 mtx[4][4];
    f32 transform[4][4];
    f32 out_mtx[4][4];
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 id = cmd->args[1].v.i;
    f32 x = cmd->args[2].v.f;
    f32 y = cmd->args[3].v.f;
    s32 area_id = cmd->args[0].v.i;
    f32 z = cmd->args[4].v.f;

    MapObj_GetTransform(area_id, id, (Mtx *)transform);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mtx[i][j] = transform[i][j];
        }
    }

    mtx[3][0] = x;
    mtx[3][1] = y;
    mtx[3][2] = z;
    for (k = 0; k < 4; k++) {
        for (l = 0; l < 4; l++) {
            out_mtx[k][l] = mtx[k][l];
        }
    }

    MapObj_SetTransform(area_id, id, (Mtx *)out_mtx);
}

void MapCmd_GetObjectPos(ScriptCmd *cmd) {
    f32 mtx[4][4];
    f32 transform[4][4];
    s32 area_id;
    s32 id;
    f32 *out_x;
    f32 *out_y;
    f32 *out_z;
    s32 i;
    f32 *src;
    f32 *dst;

    area_id = cmd->args[0].v.i;
    id = cmd->args[1].v.i;
    out_x = Script_GetArgPtr(cmd, 2);
    out_y = Script_GetArgPtr(cmd, 3);
    out_z = Script_GetArgPtr(cmd, 4);
    MapObj_GetTransform(area_id, id, (Mtx *)transform);
    i = 0;
    src = transform[0];
    dst = mtx[0];
    do {
        i++;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        src += 4;
        dst += 4;
    } while (i < 4);

    *out_x = mtx[3][0];
    *out_y = mtx[3][1];
    *out_z = mtx[3][2];
}

void MapCmd_ShakeCamera(ScriptCmd *cmd) {
    Camera_StartShake(cmd->args[0].v.f, cmd->args[1].v.f, cmd->args[2].v.f, cmd->args[3].v.f);
}

void MapCmd_Vibrate(ScriptCmd *cmd) {
    s32 mode = cmd->args[5].v.i;
    f32 scale = cmd->args[0].v.f;
    f32 amp = cmd->args[1].v.f;
    f32 base = cmd->args[2].v.f;
    f32 duration = cmd->args[3].v.f;
    f32 rate = cmd->args[4].v.f;

    if (mode == 0) {
        Vibe_StartSmall(scale, amp, base, duration, rate);
    }

    if (mode == 1) {
        Vibe_StartLarge(scale, amp, base, duration, rate);
    }
}

void MapCmd_SpawnSfx(ScriptCmd *cmd) {
    Vec pos;
    Vec rot;
    s16 area_id = cmd->args[0].v.s;
    s16 effect_id = cmd->args[1].v.s;
    f32 pos_x = cmd->args[2].v.f, pos_y = cmd->args[3].v.f, pos_z = cmd->args[4].v.f;
    f32 rot_x = cmd->args[5].v.f, rot_y = cmd->args[6].v.f, rot_z = cmd->args[7].v.f;

    pos.x = pos_x;
    pos.y = pos_y;
    pos.z = pos_z;
    pos.w = 1.0f;
    rot.x = rot_x;
    rot.y = rot_y;
    rot.z = rot_z;
    rot.w = 1.0f;
    MapObj_SpawnSfx(area_id, effect_id, &pos, &rot);
}

void MapCmd_GetFloorPart(ScriptCmd *cmd) {
    s32 *out = Script_GetArgPtr(cmd, 0);
    s32 area_id = cmd->args[1].v.i;
    s32 floor_area_id = -1;

    *out = MapObj_GetFloorPart(&floor_area_id);
    if (floor_area_id != area_id) {
        *out = -1;
    }
}

void MapCmd_GetFloorEntry(ScriptCmd *cmd) {
    s32 *out = Script_GetArgPtr(cmd, 0);
    s32 floor_area_id = cmd->args[1].v.i;

    *out = MapObj_GetFloorEntry(&floor_area_id);
}

void MapCmd_SetObjectFlag(ScriptCmd *cmd) {
    MapObjState *state;
    MapObjArea *area;
    s32 value;
    s32 node;
    s32 area_id;

    area_id = cmd->args[0].v.i;
    value = cmd->args[2].v.i;
    node = MapObj_FindEntryIndex(area_id, cmd->args[1].v.i);
    area = MapObj_Find(area_id);
    if (area != NULL) {
        state = &area->states[node];
        if (state != NULL) {
            state->no_interact = value;
        }
    }
}

void MapCmd_GetBonePos(ScriptCmd *cmd) {
    s32 area_id;
    s32 id;
    s32 mesh;
    f32 *out_x;
    f32 *out_y;
    f32 *out_z;
    Mtx mtx;

    area_id = cmd->args[0].v.i;
    id = cmd->args[1].v.i;
    mesh = cmd->args[2].v.i;
    out_x = Script_GetArgPtr(cmd, 3);
    out_y = Script_GetArgPtr(cmd, 4);
    out_z = Script_GetArgPtr(cmd, 5);
    MapObj_GetBoneMatrix(area_id, id, mesh, &mtx);
    *out_x = mtx.m[3].x;
    *out_y = mtx.m[3].y;
    *out_z = mtx.m[3].z;
}

void MapCmd_SetObjectAnimFrame(ScriptCmd *cmd) {
    s32 area_id = cmd->args[0].v.i;
    MapObjArea *area = MapObj_Find(area_id);

    MapObj_SetAnimFrame(area, MapObj_FindEntryIndex(area_id, cmd->args[1].v.i), cmd->args[2].v.i,
            cmd->args[3].v.i, cmd->args[4].v.f, cmd->args[5].v.f);
}

void MapCmd_TriggerObject(ScriptCmd *cmd) {
    MapObj_TriggerById((u32)cmd->args[0].v.i, (u32)cmd->args[1].v.i);
}

void MapCmd_ResetObject(ScriptCmd *cmd) {
    MapObj_ResetById((u32)cmd->args[0].v.i, (u32)cmd->args[1].v.i);
}

void MapCmd_GetObjectAnimLength(ScriptCmd *cmd) {
    s32 area_id = cmd->args[0].v.i;
    s32 id = cmd->args[1].v.i;
    s32 anim = cmd->args[2].v.i;
    f32 *out = Script_GetArgPtr(cmd, 3);

    *out = MapObj_GetAnimLengthById(area_id, id, anim);
}

void MapCmd_TestOrMoveItem(ScriptCmd *cmd) {
    s32 type;
    f32 dx;
    s32 id;
    f32 dy;
    s32 map_item_id;
    f32 dz;
    s32 *out;
    Vec v;

    type = cmd->args[0].v.i;
    dx = cmd->args[4].v.f;
    id = cmd->args[1].v.i;
    dy = cmd->args[9].v.f;
    map_item_id = cmd->args[2].v.i;
    dz = cmd->args[10].v.f;
    out = Script_GetArgPtr(cmd, 5);
    Script_GetArgPtr(cmd, 6);
    Script_GetArgPtr(cmd, 7);
    Script_GetArgPtr(cmd, 8);
    if (type == 0) {
        *out = Save_TestItemBit(id);
    }

    if (type == 1) {
        *out = 0;
        *out = ItemObj_OffsetAll(id, map_item_id, &v);
        if (*out != 0) {
            v.x += dx;
            v.y += dy;
            v.z += dz;
            v.w = 1.0f;
            *out = ItemMdl_SetTransform(id, map_item_id, &v);
            if (*out == 0) {
                return;
            }
        }
    }
}

void MapCmd_RunAction(ScriptCmd *cmd) {
    s32 mode;
    s32 param_a;
    s32 param_b;
    s32 param_c;

    mode = cmd->args[0].v.i;
    param_a = cmd->args[1].v.i;
    param_b = cmd->args[2].v.i;
    param_c = cmd->args[3].v.i;
    if (mode == 2) {
        PlayerData_ClearStatus(param_a);
    }

    if (mode == 3) {
        Inventory_AddItem(param_a, param_b);
    }

    if (mode == 4) {
        Item_ClearNewFlag(param_a);
    }

    if (mode == 5) {
        Msg_Close();
    }

    if (mode == 6) {
        Script_SetPartsLight(param_a, param_b, param_c);
    }

    if (mode == 7) {
        Snd_PlaySe(param_a, param_b);
    }

    if (mode == 8) {
        SndCh_Stop(param_a);
    }

    if (mode == 9) {
        MapSheet_Open(param_a);
    }
}

static s32 Script_SetPartsLight(s32 area_id, s32 id, s32 light) {
    MapObjArea *area = MapObj_Find(area_id);
    MapPart *part;
    MapPartState *state;
    s32 i;

    if (area == NULL) {
        return 0;
    }

    part = area->parts;
    state = area->part_states;
    if (light < -1 || light > 31) {
        return 0;
    }

    for (i = 0; i < area->part_count; i++, part++, state++) {
        if (part == NULL) {
            return 0;
        }

        if (state == NULL) {
            return 0;
        }

        if (part->id == id) {
            part->light_index = light;
        }
    }

    return 1;
}

void MapCmd_QueryEnemies(ScriptCmd *cmd) {
    if (cmd->args[0].v.i == 1) {
        EnemyScr_BroadcastQuery(0x80, 0);
    }
}

void MapCmd_SetSfxPos(ScriptCmd *cmd) {
    s32 area_id;
    s32 sfx_id;
    s32 mode;
    f32 *in_x;
    f32 *in_y;
    f32 *in_z;
    s32 node_area;
    s32 node;
    Mtx mtx;

    area_id = cmd->args[0].v.i;
    sfx_id = cmd->args[1].v.i;
    mode = cmd->args[2].v.i;
    in_x = Script_GetArgPtr(cmd, 3);
    in_y = Script_GetArgPtr(cmd, 4);
    in_z = Script_GetArgPtr(cmd, 5);
    node_area = cmd->args[6].v.i;
    node = cmd->args[7].v.i;
    MapObj_GetSfxMatrix(area_id, sfx_id, &mtx);
    switch (mode) {
    case SCR_SFX_POS_FROM_ARGS:
        mtx.m[3].x = *in_x;
        mtx.m[3].y = *in_y;
        mtx.m[3].z = *in_z;
        break;
    case SCR_SFX_POS_FROM_NODE:
        MapObj_GetBoneMatrix(area_id, node_area, node, &mtx);
        break;
    }

    MapObj_SetSfxMatrix(area_id, sfx_id, &mtx);
}

void MapCmd_SetSfxVisible(ScriptCmd *cmd) {
    MapObj_SetSfxVisible(cmd->args[0].v.i, cmd->args[1].v.i, cmd->args[2].v.i);
}

#define DEG(d) (PI * (d) / 180.0f)

void MapCmd_SetSfxTransform(ScriptCmd *cmd) {
    Mtx mtx;

    sceVu0CopyMatrix(&mtx, &mtx_identity);
    sceVu0RotMatrixZ(&mtx, &mtx, WRAP(DEG(cmd->args[5].v.f)));
    sceVu0RotMatrixX(&mtx, &mtx, WRAP(DEG(cmd->args[6].v.f)));
    sceVu0RotMatrixY(&mtx, &mtx, WRAP(DEG(cmd->args[7].v.f)));
    mtx.m[3].x = cmd->args[2].v.f;
    mtx.m[3].y = cmd->args[3].v.f;
    mtx.m[3].z = cmd->args[4].v.f;
    MapObj_SetSfxMatrix(cmd->args[0].v.uc, cmd->args[1].v.us, &mtx);
    MapObj_SetSfxVisible(cmd->args[0].v.uc, cmd->args[1].v.us, 1);
}

static inline s32 MapObj_IsActiveInline(MapObjArea **area_ref) {
    s32 active;

    if (area_ref != 0) {
        active = ((*area_ref)->flags.f.active) != 0;
    } else {
        active = 0;
    }

    return active;
}

static inline MapObjArea *MapObj_FindInline(s32 id) {
    MapObjArea *area = 0;

    if (MapObj_IsActiveInline(((MapObjArea ***)&map_areas)[0]) &&
            (*((MapObjArea ***)&map_areas)[0])->id == id) {
        area = *((MapObjArea ***)&map_areas)[0];
    }

    if (MapObj_IsActiveInline(((MapObjArea ***)&map_areas)[1]) &&
            (*((MapObjArea ***)&map_areas)[1])->id == id) {
        area = *((MapObjArea ***)&map_areas)[1];
    }

    return area;
}

static inline s32 MapObj_FindSfxInline(MapObjArea *area, s32 key) {
    s32 i;
    MapSfxEntry *unused;

    if (area == 0) {
        return -1;
    }

    for (i = 0; i < area->sfx_count; i++) {
        if (key == area->sfx_entries[i].id % 100) {
            return i;
        }
    }

    return -1;
}

void MapCmd_SetSfxAlpha(ScriptCmd *cmd) {
    s32 id = cmd->args[0].v.i;
    s32 key = cmd->args[1].v.i;
    f32 alpha = cmd->args[2].v.f;
    MapObjArea *area = MapObj_FindInline(id);
    s32 idx = MapObj_FindSfxInline(MapObj_FindInline(id), key);

    if (area != 0 && idx != -1) {
        Sfx_SetAlpha(area->sfx_slots[idx].effect, alpha);
    }
}

static inline MapObjArea *MapObj_FindInlineB(s32 id) {
    MapObjArea *area = 0;
    MapObjArea **area_ref;

    area_ref = ((MapObjArea ***)&map_areas)[0];
    if (MapObj_IsActiveInline(area_ref) && (*area_ref)->id == id) {
        area = *area_ref;
    }

    if (MapObj_IsActiveInline(((MapObjArea ***)&map_areas)[1]) &&
            (*((MapObjArea ***)&map_areas)[1])->id == id) {
        area = *((MapObjArea ***)&map_areas)[1];
    }

    return area;
}

static inline s32 MapObj_FindSfxInlineB(MapObjArea *area, s32 key) {
    s32 i;

    if (area == 0) {
        return -1;
    }

    for (i = 0; i < area->sfx_count; i++) {
        if (key == area->sfx_entries[i].id % 100) {
            return i;
        }
    }

    return -1;
}

void MapCmd_GetSfxAlpha(ScriptCmd *cmd) {
    s32 id = cmd->args[0].v.i;
    s32 key = cmd->args[1].v.i;
    f32 *out = Script_GetArgPtr(cmd, 2);
    MapObjArea *area = MapObj_FindInlineB(id);
    s32 idx = MapObj_FindSfxInlineB(MapObj_FindInlineB(id), key);

    if (area == 0) {
        *out = -1.0f;
    } else if (idx == -1) {
        *out = -1.0f;
    } else {
        *out = Sfx_GetAlpha(area->sfx_slots[idx].effect);
    }
}

void MapCmd_SetSfxScale(ScriptCmd *cmd) {
    s32 id = cmd->args[0].v.i;
    s32 key = cmd->args[1].v.i;
    f32 scale = cmd->args[2].v.f;
    MapObjArea *area = MapObj_FindInline(id);
    s32 idx = MapObj_FindSfxInline(MapObj_FindInline(id), key);

    if (area != 0 && idx != -1) {
        Sfx_SetScale(area->sfx_slots[idx].effect, scale);
    }
}

void MapCmd_GetSfxScale(ScriptCmd *cmd) {
    s32 id = cmd->args[0].v.i;
    s32 key = cmd->args[1].v.i;
    f32 *out = Script_GetArgPtr(cmd, 2);
    MapObjArea *area = MapObj_FindInlineB(id);
    s32 idx = MapObj_FindSfxInlineB(MapObj_FindInlineB(id), key);

    if (area == 0) {
        *out = -1.0f;
    } else if (idx == -1) {
        *out = -1.0f;
    } else {
        *out = Sfx_GetScale(area->sfx_slots[idx].effect);
    }
}

s8 *script_map_ptrs[32] = { (s8 *)script_map_vars_a, (s8 *)script_map_vars_b,
    (s8 *)&input_ports[0].right_x, (s8 *)&input_ports[0].pressed, (s8 *)&input_ports[0].buttons,
    (s8 *)trigger_item };

ScriptOpFn map_cmd_table[] = { MapCmd_ShowMapMessage, MapCmd_ShowMessage, MapCmd_GetSfxScale,
    MapCmd_SetSfxScale, MapCmd_SetSfxAlpha, MapCmd_SetSfxTransform, MapCmd_SetSfxPos,
    MapCmd_SetSfxVisible, MapCmd_GetSfxAlpha, MapCmd_QueryEnemies, MapCmd_RunAction,
    MapCmd_GetObjectAnimLength, MapCmd_ResetObject, MapCmd_TriggerObject, MapCmd_SetObjectAnimFrame,
    MapCmd_GetBonePos, MapCmd_SetObjectFlag, MapCmd_GetFloorEntry, MapCmd_GetFloorPart,
    MapCmd_SpawnSfx, MapCmd_Vibrate, MapCmd_ShakeCamera, MapCmd_GetObjectPos, MapCmd_SetObjectPos,
    MapCmd_GetNewGamePlus, MapCmd_MoveObject, MapCmd_RotateObjectRel, MapCmd_RotateObject,
    MapCmd_SetObjectsAlpha, MapCmd_SetObjectAlpha, MapCmd_GetPlayerPos, MapCmd_GetHp,
    MapCmd_GetPlayerYaw, MapCmd_ConvertIntFloat, MapCmd_GetItemCount, MapCmd_GetEquip,
    MapCmd_IsPlayerRunning, MapCmd_GetDistToObject, MapCmd_SetPlayerPos, MapCmd_SetPlayerRotation,
    MapCmd_NopC, MapCmd_GetPlayerRotation, MapCmd_AddItem, MapCmd_RemoveItem, MapCmd_PushPlayer,
    MapCmd_RollStatusEffect, MapCmd_GetStatusLevel, MapCmd_AddPlayerStatus, MapCmd_DamagePlayer,
    MapCmd_GetMaxHp, MapCmd_DropItem, MapCmd_AccessWaterWarpColor, MapCmd_Random, MapCmd_SpawnItem,
    MapCmd_SetTexScroll, MapCmd_Sqrt, MapCmd_IsBusy, MapCmd_SetRespawn, MapCmd_RequestEvent,
    MapCmd_LerpLight, MapCmd_SetPartLight, MapCmd_GetEnemyPosition, MapCmd_GetEnemyRotation,
    MapCmd_GetBgColor, MapCmd_SetBgColor, MapCmd_AdjustBusy, MapCmd_GetTimer, MapCmd_SetFog,
    MapCmd_GetFog, MapCmd_LerpFog, MapCmd_PlaySeOnObjectB, MapCmd_PlaySeAtXYZ,
    MapCmd_PlaySeOnObject, MapCmd_PlaySeAt, MapCmd_StopSe, (ScriptOpFn)MapCmd_RequestMapBgmBank,
    MapCmd_SetPartFlag, MapCmd_SetObjectIdleAnim, MapCmd_SetObjectAnimLoop, MapCmd_GetPlayerAreaId,
    MapCmd_SetObjectLight, MapCmd_GetObjectLight, MapCmd_SetLightDefB, MapCmd_LerpLightDef,
    MapCmd_SetGlow, (ScriptOpFn)MapCmd_GetGlow, MapCmd_SetLight, MapCmd_GetLight, MapCmd_NopB,
    MapCmd_NopA, MapCmd_GetLightDef, MapCmd_SetLightDef, MapCmd_GetButtonPressed,
    MapCmd_TestOrMoveItem, MapCmd_SetFlagByte, MapCmd_GetFlagByte, MapCmd_SetGroupOverride,
    MapCmd_NotifyEnemies, MapCmd_FadeTo, MapCmd_SetUnusedByte };
