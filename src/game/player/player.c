#include "game/input_port.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/item.h"
#include "game/player.h"
#include "game/sound.h"
#include "game/map.h"
#include "game/map_object.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/entity.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "sdk/stdlib.h"
#include "game/item_id.h"
#include "game/file_hash.h"
#include "game/math.h"

PlayerData player_data_storage;
Vec player_climb_normal;
Vec player_climb_point;
Vec player_light_dir;

/* ActorCtl.arm_state: where the arms are in the weapon's motion cycle (Player_UpdateGunState,
   Player_UpdateBowState, Player_UpdateMeleeState). */
typedef enum PlayerArmState {
    PLAYER_ARM_IDLE = 0,
    PLAYER_ARM_RAISE = 1, /* a gun raised, a bow drawn */
    PLAYER_ARM_DRAW_CANCEL = 2, /* a bow let go before fully drawn, returning */
    PLAYER_ARM_READY = 3, /* a gun aimed, a bow held drawn */
    PLAYER_ARM_ATTACK = 4, /* firing, releasing, swinging: ActorCtl.attacking */
    PLAYER_ARM_RELOAD = 5, /* ActorCtl.reloading */
    PLAYER_ARM_LOWER = 6,
    PLAYER_ARM_INTERRUPTED = 7, /* a gun's raise cut short, returning from where it was */
    PLAYER_ARM_RECOIL = 8 /* a melee swing that bounced off a wall */
} PlayerArmState;

/* Player_StartGunMotion's motion. */
typedef enum PlayerGunMotion {
    PLAYER_GUN_MOTION_IDLE = 0,
    PLAYER_GUN_MOTION_RAISE = 1,
    PLAYER_GUN_MOTION_SWITCH_CANCEL = 2, /* the raise cut short by a hand switch */
    PLAYER_GUN_MOTION_AIM = 3,
    PLAYER_GUN_MOTION_FIRE = 4,
    PLAYER_GUN_MOTION_RELOAD = 5,
    PLAYER_GUN_MOTION_LOWER = 6,
    PLAYER_GUN_MOTION_HIT_CANCEL = 7, /* the raise cut short by a hit */
    PLAYER_GUN_MOTION_HIT_RESET =
            8 /* a panzerfaust hit while raised or aimed: back to idle at once */
} PlayerGunMotion;

/* Player_StartBowMotion's motion. */
typedef enum PlayerBowMotion {
    PLAYER_BOW_MOTION_IDLE = 0,
    PLAYER_BOW_MOTION_DRAW = 1,
    PLAYER_BOW_MOTION_DRAW_CANCEL = 2, /* the button let go before fully drawn */
    PLAYER_BOW_MOTION_HOLD = 3,
    PLAYER_BOW_MOTION_RELEASE = 4, /* shoots: consumes the arrow or bolt */
    PLAYER_BOW_MOTION_LOWER = 5,
    PLAYER_BOW_MOTION_6 = 6 /* no caller: a quick lower into PLAYER_ARM_INTERRUPTED */
} PlayerBowMotion;

/* Player_StartMeleeMotion's motion: a swing in an attack direction (Player_HandleMeleeInput), the
   recoil, idle. */
typedef enum PlayerMeleeMotion {
    PLAYER_MELEE_MOTION_IDLE = 0, /* idle */
    PLAYER_MELEE_MOTION_SWING_UP = 1, /* attack direction up (PLAYER_AXIS_ATTACK_UP) */
    PLAYER_MELEE_MOTION_SWING_RIGHT = 2,
    PLAYER_MELEE_MOTION_SWING_DOWN = 3,
    PLAYER_MELEE_MOTION_SWING_LEFT = 4,
    PLAYER_MELEE_MOTION_RECOIL = 5 /* the recoil after hitting a wall (arm_state 8) */
} PlayerMeleeMotion;

/* Not in item.h: its callers disagree on the id's type (s16 in two units, s32 elsewhere). */
void Inventory_ChangeCount(s32 id, s32 n, s32 durability);
static void Player_UpdateHandObjects(Actor *actor);
static s32 Player_SpawnHandObjects(Actor *actor);
static void Player_UpdatePickup(Actor *actor, PlayerInput *input);
static void Player_HandleAction(Actor *actor, PlayerInput *input);
static s32 Player_CheckFrontWall(void);
static s32 Player_CheckLedge(void);
static void Player_UpdateWeaponInput(Actor *actor, PlayerInput *input);
static void Player_HandleGunInput(Actor *actor, PlayerInput *input);
static void Player_HandleBowInput(Actor *actor, PlayerInput *input);
static void Player_HandleMeleeInput(Actor *actor, PlayerInput *input);
static void Player_UpdatePitch(Actor *actor, PlayerInput *input);
static void Player_UpdateWalk(Actor *actor, PlayerInput *input);
static void Player_UpdateAir(Actor *actor, PlayerInput *input);
static void Player_UpdateFreeMove(Actor *actor, PlayerInput *input, f32 dt);
static void Player_UpdateClimb(Actor *actor, PlayerInput *input, f32 dt);
static void Player_MapControls(Actor *actor, PlayerInput *input);
static void Player_UpdateGunState(Actor *actor);
static void Player_UpdateBowState(Actor *actor);
static void Player_UpdateMeleeState(Actor *actor);
static void Player_StartGunMotion(u8 motion);
static void Player_StartBowMotion(u8 motion);
static void Player_StartMeleeMotion(u8 motion);
static void Player_SetArmMotion(f32 frame, f32 blend, u16 motion_idx, s32 flags, f32 speed);
static void Camera_LookAt(Vec *target, f32 speed);
/* As this unit's calls were compiled: s32 ids the definitions take as s16, u8 arguments. */
u8 Enemy_GetAttachMatrix(Actor *, ActorCtl *, Mtx *);
s32 Item_GetType(s32);
Obj3D *ItemObj_Spawn(s32);
s16 Player_UseItem(s32);
s32 Player_PlayFootstepSe(u8, u8);

typedef struct {
    u8 c[2];
} B2;

PlayerData *cur_player_data = &player_data_storage;
u8 player_light_level = 0x80;
B2 hud_dark_alpha = { { 0x40, 0x60 } };
s32 player_pickup_frames;
f32 player_climb_dist;
Actor *player_actor;
s32 hud_letterbox;
f32 player_area_time;
s32 player_area_slot;

static void Hud_DrawStatusTint(u32 status, s32 level, s32 time) {
    u8 alpha_lo;
    s32 alpha;
    ActorCtl *ctl;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 alpha_hi;
    s32 period;

    if (player_actor == 0) {
        ctl = 0;
    } else if (player_actor->body == 0) {
        ctl = 0;
    } else {
        ctl = &player_actor->body->ctl;
    }

    if (ctl == 0) {
        return;
    }

    if (level <= 0 || level > 2) {
        return;
    }

    switch (status) {
    case STATUS_PARALYZE:
        period = (u8)((level == 1) ? 60 : 20);
        alpha_lo = 0x40;
        alpha_hi = 0x80;
        r = 100;
        g = 100;
        b = 100;
        a = 0x30;
        break;
    case STATUS_POISON:
        period = (u8)((level == 1) ? 60 : 20);
        alpha_lo = 0;
        alpha_hi = 0x80;
        r = 0x32;
        g = 0x20;
        b = 0x50;
        a = 0x30;
        break;
    case STATUS_CURSE:
        period = (u8)((level == 1) ? 60 : 20);
        alpha_lo = 0x40;
        alpha_hi = 0x80;
        r = 0;
        g = 0x10;
        b = 0x40;
        a = 0x30;
        break;
    case STATUS_SEAL:
        period = (u8)((level == 1) ? 60 : 20);
        alpha_lo = 0;
        alpha_hi = 0x80;
        r = 0x30;
        g = 0x30;
        b = 0x12;
        a = 0x30;
        break;
    case STATUS_GRAVITY:
    case STATUS_OVERWEIGHT:
        period = (u8)((level == 1) ? 60 : 20);
        alpha_lo = 0x40;
        alpha_hi = 0x80;
        r = 0x48;
        g = 0x2A;
        b = 0x20;
        a = 0x2B;
        break;
    default:
        return;
    }

    alpha = (u8)((alpha_hi - alpha_lo) / 2);
    alpha = (u8)((f32)(alpha_lo + (u8)alpha) +
                 u2f(alpha) * sinf(TWO_PI * (f32)(time % (u8)period) / u2f(period)));
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_Flush();
    Hud_DrawQuad(-320, -224.0f + hud_letterbox, 320, 224.0f - hud_letterbox,
            a << 24 | b << 16 | g << 8 | r, 1, 0);
    Hud_DrawQuad(-320, -224.0f + hud_letterbox, 320, 224.0f - hud_letterbox,
            (u8)alpha << 24 | b << 16 | g << 8 | r, 1, ctl->status_tex);
}

void Hud_DrawOverlay(void) {
    ActorCtl *ctl;
    ActorCtl *ctl2;
    u32 color;
    u8 flash;
    u8 alpha;
    s32 i;
    B2 alphas;

    ctl = Player_GetCtlInline();
    if (ctl == 0) {
        return;
    }

    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, gs_dbuff.draw0.scissor1);
    GsPkt_SetReg(0x41, gs_dbuff.draw0.scissor1);
    GsPkt_Flush();
    hud_letterbox = (Option_GetScreenRatio() == 2) ? 0x2C : 0;
    Hud_DrawSplatter();
    if (ctl->ranged_kind == 1) {
        ctl2 = Player_GetCtlInline();
        if (ctl2 != 0 &&
                (ctl2->arm_state == PLAYER_ARM_READY || ctl2->arm_state == PLAYER_ARM_ATTACK) &&
                game_settings.draw_crosshair) {
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x48);
            GsPkt_Flush();
            Hud_DrawQuad(-8, -8, 8, 8, -0x8000, 1, ctl2->crosshair_tex);
        }
    } else if (ctl->ranged_kind == 2) {
        ctl2 = Player_GetCtlInline();
        if (ctl2 != 0) {
            color = (u32)(128.0f * (-1.0f * (ctl2->scope_zoom / -0.17453293f))) << 24;
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x44);
            GsPkt_Flush();
            Hud_DrawQuad(-0x140, -0xE0, 0x140, 0xE0, color, 1, ctl2->scope_tex);
        }
    }

    i = ctl->hurt_flash;
    if (i != 0) {
        flash = i;
        if (flash > 12) {
            alpha = (f32)(abs(flash - 15) * 96) / 3.0f;
        } else {
            alpha = (f32)(flash * 96) / 12.0f;
        }

        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x48);
        GsPkt_Flush();
        Hud_DrawQuad(-0x140, -224.0f + (f32)hud_letterbox, 0x140, 224.0f - (f32)hud_letterbox,
                (alpha << 24) | 0x80, 1, 0);
    }

    i = PlayerData_GetStatusLevel(STATUS_DARK);
    if (i != 0) {
        alphas = hud_dark_alpha;
        color = alphas.c[i - 1] << 24;
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_Flush();
        Hud_DrawQuad(-0x140, -224.0f + (f32)hud_letterbox, 0x140, 224.0f - (f32)hud_letterbox,
                color, 1, 0);
    }

    Hud_DrawStatusTint(ctl->worst_status, ctl->worst_status_level, ctl->status_time);
}

void Player_DrawArms(Actor *actor) {
    u32 saved_flag;
    MdlInst **inst;
    MdlRes *res;
    MdlFrame *frame;
    s32 i;
    ActorPart *part;
    ActorPartDef *part_def;
    u8 part_idx;
    u8 def_idx;
    MdlDrawMode mode;
    MdlDrawMode part_mode;
    CollSegment seg;

    saved_flag = game_settings.no_frustum_cull;
    if (actor == NULL) {
        return;
    }

    if (!actor->spawned || !actor->active) {
        return;
    }

    inst = actor->body->inst;
    res = *(*inst)->res;
    frame = Mdl_GetFrameData(inst);
    actor->drawn = 1;
    if (!(*inst)->visible) {
        return;
    }

    game_settings.no_frustum_cull = 1;
    frame->lights = player_lights;
    mode = actor->def->draw_mode;
    game_settings.antialias = 1;
    Mdl_SetLayerSlot(inst, mode, 5, 0);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, gs_dbuff.draw0.scissor1);
    GsPkt_SetReg(0x41, gs_dbuff.draw0.scissor1);
    GsPkt_Flush();
    Mdl_UploadLightsCopy(frame, NULL, &res->center, &frame->bones[1].base, 0, 2);
    Fog_ApplyDefault();
    for (i = 0; i < actor->mesh_count; i++) {
        def_idx = actor->bone_draw_parts[i];
        part_def = actor->part_defs[def_idx];
        if ((u32)i <= 1 || i == 15 || i == 29) {
            continue;
        }

        if (def_idx == 0xFF) {
            part_mode = actor->def->draw_mode;
        } else {
            part_mode = part_def->draw_mode;
        }

        if (!part_mode.no_pass3) {
            Mdl_DrawMesh(*(*inst)->res, *inst, frame, i, part_mode, 0);
        }

        part_idx = actor->bone_hit_parts[i];
        part_def = actor->part_defs[part_idx];
        part = &actor->parts[part_idx];
        if (part_idx == 0xFF) {
            continue;
        }

        if (part->sfx == NULL) {
            continue;
        }

        if (part->part_flags.f.hidden) {
            continue;
        }

        Seg_Init(&seg, &part_def->hit_pos, &part_def->hit_axis, part_def->hit_pos.w);
        Sfx_SetLine(part->sfx, &seg);
        Sfx_SetTransform(part->sfx, &frame->bones[i + 1].m);
    }

    game_settings.antialias = 0;
    GsPkt_CloseChain();
    game_settings.no_frustum_cull = saved_flag;
    Mdl_FlushLayer();
}

s32 Player_IsArmMeshShown(s32 mesh) {
    ActorCtl *ctl;
    Obj3D *arms;
    s32 item_id;

    ctl = Player_GetCtlInline();
    if (ctl == NULL) {
        return 1;
    }

    arms = ctl->arms_obj;
    if (arms == NULL) {
        return 1;
    }

    if (!arms->state.f.loaded || !arms->state.f.visible) {
        return 1;
    }

    item_id = (s16)Equip_GetSlotItem(EQUIP_ARMS);
    if ((item_id >= ITEM_HIDE_GLOVES_FIRST && item_id <= ITEM_LAMELLAR_GLOVES_LAST) ||
            (item_id >= ITEM_TACTICAL_GLOVES_FIRST && item_id <= ITEM_FLIGHT_GLOVES_LAST)) {
        if ((mesh >= 4 && mesh <= 14) || (mesh >= 18 && mesh < 29)) {
            return 0;
        }
    }

    if (item_id == ITEM_SCARLET_CORD_GAUNTLETS || item_id == ITEM_BLUE_CORD_GAUNTLETS) {
        if (mesh == 3 || mesh == 17) {
            return 0;
        }
    }

    if (item_id == ITEM_RADIANT_ARM || item_id == ITEM_DISMAL_ARM) {
        if (mesh != 4 && mesh != 18) {
            return 0;
        }
    }

    return 1;
}

void Player_UpdateArea(Actor *actor) {
    ActorCtl *ctl;
    MapPart *collider;
    CollMeshVertex *floor;
    MapObjArea *area;
    MapObjArea *floor_area;
    MapAreaLink *link;
    MdlLights *lights;
    MapLightDef *light_def;
    f32 blend;
    UiColor color;
    Mtx mtx;
    Vec dir;

    ctl = &actor->body->ctl;
    collider = 0;
    if (actor->body->ctl.ground_hit.group_counts == 0) {
        return;
    }

    floor = ctl->ground_hit.vertex;
    player_map_area = 0;
    if (map_areas[0] != 0) {
        collider = MapObj_FindCollider(*map_areas[0], &ctl->ground_hit);
        if (collider != 0) {
            player_map_area = map_areas[0];
        }
    }

    if (map_areas[1] != 0 && collider == 0) {
        collider = MapObj_FindCollider(*map_areas[1], &ctl->ground_hit);
        if (collider != 0) {
            player_map_area = map_areas[1];
        }
    }

    if (collider != 0) {
        MapObjArea **h;

        link = 0;
        h = player_map_area;
        if (collider->area_link != -1) {
            link = &(*h)->sys->links[collider->area_link];
        }

        if (link != 0) {
            Map_LoadArea(*h, link, collider->flags.f.install_area);
        }
    } else if (ctl->base->floor_entry != 0) {
        floor_area = ctl->base->area;
        link = 0;
        player_map_area = Map_FindLoaded(floor_area);
        if (ctl->base->floor_entry->area_link != -1) {
            link = &floor_area->sys->links[ctl->base->floor_entry->area_link];
        }

        if (link != 0) {
            Map_LoadArea(floor_area, link, 0);
        }
    }

    if (player_map_area != 0 && (area = *player_map_area) != 0) {
        if (player_area_id != area->id) {
            if (map_areas[0] != 0 && *map_areas[0] != 0 && map_areas[0] != player_map_area) {
                MapObj_SendEvent(*map_areas[0], 0);
            }

            if (map_areas[1] != 0 && *map_areas[1] != 0 && map_areas[1] != player_map_area) {
                MapObj_SendEvent(*map_areas[1], 0);
            }

            MapObj_SendEvent(area, 1);
            MapState_SetVisited(area->id);
            player_area_time = 0.0f;
        }

        player_area_id = area->id;
        if (player_area_time >= 60.0f) {
            blend = 1.0f;
        } else {
            blend = 1.0f / (60.0f - player_area_time);
        }

        color.w = gs_clear_color;
        color.c.r = Lerpf(u2f(color.c.r), u2f(area->sys->bg_color[0]), blend);
        color.c.g = Lerpf(u2f(color.c.g), u2f(area->sys->bg_color[1]), blend);
        color.c.b = Lerpf(u2f(color.c.b), u2f(area->sys->bg_color[2]), blend);
        color.c.a = Lerpf(u2f(color.c.a), u2f(area->sys->bg_color[3]), blend);
        gs_clear_color = color.w;
        light_def = Map_GetLightDef(area, 0);
        default_light_dirs[0].x = Lerpf(default_light_dirs[0].x, light_def->v[0].x, blend);
        default_light_dirs[0].y = Lerpf(default_light_dirs[0].y, light_def->v[0].y, blend);
        default_light_dirs[0].w = Lerpf(default_light_dirs[0].w, light_def->v[0].w, blend);
        default_light_dirs[1].x = Lerpf(default_light_dirs[1].x, light_def->v[2].x, blend);
        default_light_dirs[1].y = Lerpf(default_light_dirs[1].y, light_def->v[2].y, blend);
        default_light_dirs[1].w = Lerpf(default_light_dirs[1].w, light_def->v[2].w, blend);
        default_light_colors[0].x = Lerpf(default_light_colors[0].x, light_def->v[1].x, blend);
        default_light_colors[0].y = Lerpf(default_light_colors[0].y, light_def->v[1].y, blend);
        default_light_colors[0].z = Lerpf(default_light_colors[0].z, light_def->v[1].z, blend);
        default_light_colors[1].x = Lerpf(default_light_colors[1].x, light_def->v[1].x, blend);
        default_light_colors[1].y = Lerpf(default_light_colors[1].y, light_def->v[1].y, blend);
        default_light_colors[1].z = Lerpf(default_light_colors[1].z, light_def->v[1].z, blend);
        sceVu0InterVector(default_light_ambient, &light_def->v[5], default_light_ambient, blend);
        sceVu0InterVector(&default_light_param, &light_def->v[4], &default_light_param, blend);
        default_light_param.w = 127.9f;
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir.z = 1.0f;
        dir.w = 1.0f;
        sceVu0RotMatrixX(
                &mtx, &mtx_identity, WRAP(-(PI * (f32)(u32)area->sys->light_pitch / 180.0f)));
        sceVu0RotMatrixY(&mtx, &mtx, WRAP(PI * (f32)(u32)area->sys->light_yaw / 180.0f));
        sceVu0ApplyMatrix(&dir, &mtx, &dir);
        sceVu0InterVector(&player_light_dir, &dir, &player_light_dir, blend);
        player_light_dir.w = 1.0f;
        player_light_level = Lerpf(u2f(player_light_level), u2f(area->sys->light_level), blend);
        player_area_time += 1.0f;
        if (collider != 0) {
            if (collider->light_index_override != -1) {
                lights = &area->lights[collider->light_index_override];
            } else if (collider->light_index != -1) {
                lights = &area->lights[collider->light_index];
            } else {
                lights = &default_lights;
            }

            sceVu0InterVector(&player_lights.amb, &lights->amb, &player_lights.amb, 0.2f);
            sceVu0InterVector(&player_lights.dir[0], &lights->dir[0], &player_lights.dir[0], 0.2f);
            sceVu0InterVector(&player_lights.dir[1], &lights->dir[1], &player_lights.dir[1], 0.2f);
            sceVu0InterVector(&player_lights.dir[2], &lights->dir[2], &player_lights.dir[2], 0.2f);
            sceVu0InterVector(&player_lights.dir[3], &lights->dir[3], &player_lights.dir[3], 0.2f);
            sceVu0InterVector(&player_lights.col[0], &lights->col[0], &player_lights.col[0], 0.2f);
            sceVu0InterVector(&player_lights.col[1], &lights->col[1], &player_lights.col[1], 0.2f);
            sceVu0InterVector(&player_lights.col[2], &lights->col[2], &player_lights.col[2], 0.2f);
            sceVu0InterVector(&player_lights.col[3], &lights->col[3], &player_lights.col[3], 0.2f);
            sceVu0InterVector(
                    &player_lights.extra_col, &lights->extra_col, &player_lights.extra_col, 0.2f);
            player_lights.extra_col.w = 127.9f;
        }
    }

    if (floor->kind == COLL_VERTEX_FLOOR) {
        ctl->surface = floor->type;
    }
}

static inline void Player_SplashInline(ActorCtl *ctl, CollHit *hit, Mtx *mtx) {
    FxInstance *sfx;

    if (!ctl->in_water && ctl->air_time > 10) {
        sfx = Sfx_Spawn(FX_WATER_SPLASH, 0, 0, 0);
        if (sfx != 0) {
            sceVu0RotMatrixY(mtx, &mtx_identity, WRAP(ctl->body->rot.y));
            sceVu0CopyVector(&mtx->m[3], &hit->contact[0]);
            Sfx_SetTransform(sfx, (Mtx *)mtx);
            Player_PlayLandingSe(SURFACE_WATER);
        }
    }
}

s32 Player_CheckInWater(Actor *actor) {
    ActorCtl *ctl;
    s32 i;
    s32 j;
    MapObjArea *area;
    MapObjArea ***area_it;
    MapObjArea ***area_it2;
    s32 i2;
    Vec seg[2];
    CollHit coll_hit;
    Mtx mtx;

    ctl = &actor->body->ctl;
    sceVu0CopyVector(&seg[0], &ctl->pos);
    seg[0].w = 1.0f;
    sceVu0CopyVector(&seg[1], &ctl->pos);
    seg[1].w = 1.0f;
    seg[0].y = -29000.0f;
    memset(&coll_hit, 0, sizeof(coll_hit));
    for (i = 0, area_it = map_areas; i < 2; i++, area_it++) {
        if (*area_it != 0 && **area_it != 0 &&
                MapColl_CapsuleCastAll(**area_it, &coll_hit, seg, 0x80, 1)) {
            Player_SplashInline(ctl, &coll_hit, &mtx);

            return 1;
        }
    }

    for (i2 = 0, area_it2 = map_areas; i2 < 2; i2++, area_it2++) {
        if (*area_it2 != 0 && (area = **area_it2) != 0) {
            for (j = 0; j < area->entry_count; j++) {
                if ((!MapColl_CapsuleCast(area, &coll_hit, seg, j, 0x80, 1)) == 0) {
                    Player_SplashInline(ctl, &coll_hit, &mtx);

                    return 1;
                }
            }
        }
    }

    return 0;
}

s32 Player_CheckCeiling(Actor *actor) {
    Vec ray[2];
    CollHit coll_hit;
    s32 j;
    MapObjArea *area;
    s32 i;
    MapObjArea ***area_it;
    MapObjArea ***area_it2;
    ActorCtl *ctl;

    ctl = &actor->body->ctl;
    sceVu0CopyVector(&ray[0], &ctl->pos);
    ray[0].w = 1.0f;
    sceVu0CopyVector(&ray[1], &ctl->pos);
    ray[1].w = 1.0f;
    ray[0].y = ctl->base->prev_pos.y;
    ray[1].y += 220.0f;
    memset(&coll_hit, 0, sizeof(coll_hit));
    for (i = 0, area_it2 = map_areas; i < 2; i++, area_it2++) {
        if (*area_it2 != 0 && **area_it2 != 0 &&
                MapColl_CapsuleCastAll(**area_it2, &coll_hit, ray, 8, 1) != 0) {
            return 1;
        }
    }

    for (i = 0, area_it = map_areas; i < 2; i++, area_it++) {
        if (*area_it != 0) {
            area = **area_it;
            if (area != 0) {
                for (j = 0; j < area->entry_count; j++) {
                    if ((!MapColl_CapsuleCast(area, &coll_hit, ray, j, 8, 1)) == 0) {
                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}

void Player_OnLand(Actor *actor) {
    ActorCtl *ctl;
    s32 damage;
    FxInstance *fx;
    Mtx mtx;
    ActorCtl *ctl2;
    f32 fall_speed, fall_k, divisor;

    ctl = &actor->body->ctl;
    if (actor->body->ctl.air_time > 8) {
        fx = NULL;
        switch (ctl->surface) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 15:
            break;
        case 1:
            fx = Sfx_Spawn(FX_LAND_SURFACE_1, 0, 0, 0);
            break;
        case 5:
            fx = Sfx_Spawn(FX_LAND_SURFACE_5, 0, 0, 0);
            break;
        case 6:
            fx = Sfx_Spawn(FX_WATER_SPLASH, 0, 0, 0);
            break;
        case 14:
            fx = Sfx_Spawn(FX_WATER_SPLASH, 0, 0, 0);
            break;
        }

        if (fx != NULL) {
            sceVu0RotMatrixY(&mtx, &mtx_identity, WRAP(ctl->body->rot.y));
            ctl2 = Player_GetCtlInline();
            if (ctl2 != 0) {
                sceVu0CopyVector(&mtx.m[3], &ctl2->pos);
            }

            mtx.m[3].y += 220.0f;
            Sfx_SetTransform(fx, &mtx);
        }

        Player_PlayLandingSe(ctl->surface);
    }

    if (ctl->air_time >= 20) {
        fall_speed = 30.0f * ctl->velocity.y;
        fall_k = fall_speed / 1000.0f;
        divisor = fall_k / 2.0f - 9.0f;
        if (divisor == 0.0f) {
            divisor = 1.0f;
        }

        damage = (s32)((fall_k * fall_k) / (1800.0f / divisor));
        if (damage > 0) {
            Player_ApplyDamage(damage, 1, 1, 1);
            ctl->status->status[STATUS_HOBBLED] = 60;
        }
    }
}

static inline void Player_StandOnInline(Actor *actor, ActorCtl *ctl, Vec *ground) {
    Mtx attach;
    Vec rel;
    Vec rotated;

    if (ctl->base->floor_entry != 0) {
        Enemy_GetAttachMatrix(actor, ctl, &attach);
        sceVu0SubVector(&rel, ground, &ctl->base->floor_matrix.m[3]);
        rel.w = 1.0f;
        sceVu0ApplyMatrix(&rotated, &attach, &rel);
        sceVu0AddVector(ground, &ctl->base->floor_matrix.m[3], &rotated);
        Player_GetForwardVector(&rel);
        rel.w = 0.0f;
        sceVu0ApplyMatrix(&rotated, &attach, &rel);
        actor->body->rot.y = Vec_YawAngle(&rotated);
    }

    ground->y -= 220.0f;
    ctl->pos.x = ground->x;
    ctl->pos.z = ground->z;
    if (!(fabsf(ctl->pos.y - ground->y) <= 100.0f)) {
        ctl->pos.y = ground->y;
    } else {
        ctl->pos.y = Lerpf(ctl->pos.y, ground->y, 0.5f);
    }

    Player_UpdateArea(actor);
    ctl->fall_pitch *= 0.8f;
    if (!(ctl->fall_pitch <= -0.002f)) {
        ctl->fall_pitch = 0.0f;
    }

    Player_OnLand(actor);
    ctl->velocity.y = 0.0f;
    ctl->on_ground = 1;
    ctl->air_time = 0;
}

static inline void Player_ClimbPushInline(ActorCtl *ctl) {
    Vec pull;

    if (!ctl->wall_climb) {
        sceVu0SubVector(&pull, &player_climb_point, &ctl->body->pos);
        pull.w = 0.0f;
        sceVu0Normalize(&pull, &pull);
        sceVu0ScaleVector(&pull, &pull, 200.0f);
        sceVu0AddVector(&ctl->velocity, &ctl->velocity, &pull);
        ctl->velocity.y -= 196.0f;
        if (ctl->probe_hit.group_counts != 0 && ctl->probe_hit.vertex->kind == COLL_VERTEX_WALL &&
                (ctl->probe_hit.vertex->type == 12 || ctl->probe_hit.vertex->type == 13)) {
            ctl->climb_time += 3;
        }
    }
}

void PlayerProc_UpdateMove(Actor *actor) {
    ActorCtl *ctl;
    u16 climb;
    ActorBody *body;
    Vec ground;

    body = actor->body;
    body->ctl.on_ground = 0;
    ctl = &body->ctl;
    if (ctl->probe_hit.group_counts != 0 && ctl->ground_hit.group_counts != 0) {
        sceVu0ScaleVector(&ground, &ctl->probe_hit.contact[1], 100.0f);
        sceVu0AddVector(&ground, &ground, &ctl->probe_hit.contact[0]);
        ground.y = ctl->ground_hit.contact[0].y;
        Player_StandOnInline(actor, ctl, &ground);
    } else if (ctl->ground_hit.group_counts != 0) {
        sceVu0CopyVector(&ground, &ctl->ground_hit.contact[0]);
        Player_StandOnInline(actor, ctl, &ground);
    } else if (ctl->probe_hit.group_counts != 0) {
        sceVu0ScaleVector(&ctl->pos, &ctl->probe_hit.contact[1], 100.0f);
        sceVu0AddVector(&ctl->pos, &ctl->pos, &ctl->probe_hit.contact[0]);
        ctl->pos.y -= 120.0f;
    }

    if ((climb = ctl->climb_time) != 0) {
        if (climb < 15) {
            Player_ClimbPushInline(ctl);
        } else if (!ctl->wall_climb) {
            if (ctl->ground_hit.group_counts != 0) {
                ctl->climb_time = 0;
            } else if (ctl->probe_hit.group_counts != 0) {
                if (ctl->probe_hit.vertex->kind == COLL_VERTEX_WALL &&
                        ctl->probe_hit.vertex->type != 12 && ctl->probe_hit.vertex->type != 13) {
                    ctl->climb_off_time++;
                }
            } else {
                ctl->climb_off_time++;
            }

            if (ctl->climb_off_time > 5) {
                ctl->climb_time = 0;
            }
        }
    }

    if (Player_CheckInWater(actor)) {
        ScreenFx_EnableWaterWarp(1);
        ctl->in_water = 1;
        if (ctl->bubble_timer == 0) {
            Sfx_Spawn(FX_WATER_BUBBLE, 0, 1, 0);
            ctl->bubble_timer = rand() % 30 + 30;
        } else {
            ctl->bubble_timer--;
        }
    } else {
        ScreenFx_EnableWaterWarp(0);
        ctl->in_water = 0;
    }

    if (!(ctl->pos.x <= 29000.0f)) {
        ctl->pos.x = 29000.0f;
    }

    if (ctl->pos.x < -29000.0f) {
        ctl->pos.x = -29000.0f;
    }

    if (!(ctl->pos.y <= 18000.0f)) {
        ctl->pos.y = 18000.0f;
    }

    if (ctl->pos.y < -29000.0f) {
        ctl->pos.y = -29000.0f;
    }

    if (!(ctl->pos.z <= 29000.0f)) {
        ctl->pos.z = 29000.0f;
    }

    if (ctl->pos.z < -29000.0f) {
        ctl->pos.z = -29000.0f;
    }

    if (!(ctl->pos.y < 18000.0f) || Player_CheckCeiling(actor)) {
        Player_AddHp(-9999);
    }
}

static inline void Player_ResetArmInline(void) {
    ActorCtl *ctl;
    ActorBody *base;

    if (player_actor == NULL) {
        ctl = NULL;
    } else if ((base = player_actor->body) == NULL) {
        ctl = NULL;
    } else {
        ctl = &base->ctl;
    }

    if (ctl != NULL) {
        Player_SetArmMotion(0.0f, 0.0f, 0, 0, 1.0f);
        ctl->attack_input = 0;
        ctl->attack_kind = 0;
        ctl->last_attack_kind = 0;
        ctl->motion_row = 0;
        ctl->arm_state = PLAYER_ARM_IDLE;
        ctl->aim_timer = 0;
        ctl->bounced = 0;
    }
}

static inline s32 Player_PickupReachInline(void) {
    ActorCtl *ctl = Player_GetCtlInline();

    if (ctl == 0) {
        return 0;
    }

    return ctl->pickup_reach;
}

static inline s32 Player_ReloadingInline(void) {
    ActorCtl *ctl = Player_GetCtlInline();

    if (ctl == 0) {
        return 0;
    }

    return ctl->reloading;
}

void PlayerProc_Update(Actor *actor, f32 dt) {
    ActorCtl *ctl2;
    ActorCtl *ctl;
    s32 old_attack_max;
    MdlFrame *frame;
    s32 i;
    s32 old_magic_max;
    PlayerInput input;
    s32 ranged;

    ctl = &actor->body->ctl;
    old_attack_max = ctl->attack_gauge_max;
    old_magic_max = ctl->magic_gauge_max;
    ctl->running = 0;
    ctl->spell_cast = 0;
    ctl->recoil_x = 0;
    ctl->recoil_y = 0;
    if (game_settings.death_enabled && ctl->dead) {
        ctl2 = &actor->body->ctl;
        sceVu0CopyVector(&ctl2->velocity, &vec_zero);
        ctl2->velocity.y -= 3920.0f * dt;
        Player_ResetArmInline();
        ctl2->body->rot.x = Lerpf(ctl2->body->rot.x, HALF_PI,
                (u2f(ctl2->death_time) / 90.0f) * (u2f(ctl2->death_time) / 90.0f));
        if (ctl2->death_time > 0x2D) {
            Game_TryRequestEvent(MENU_GAME_OVER);
        } else {
            ctl2->death_time++;
        }

        return;
    }

    Player_SpawnHandObjects(actor);
    ctl2 = Player_GetCtlInline();
    if (ctl2 != 0) {
        if (ctl2->shake[3] <= 0.0f) {
            ctl2->shake_x = ctl2->shake_y = 0.0f;
        } else {
            ctl2->shake_x = ctl2->shake[0] * sinf(ctl2->shake[3]);
            ctl2->shake_y = ctl2->shake[1] * sinf(ctl2->shake[3]);
            ctl2->shake[0] = ctl2->shake[0] * ctl2->shake[2];
            ctl2->shake[1] = ctl2->shake[1] * ctl2->shake[2];
            ctl2->shake[3] -= 1.0f;
        }
    }

    if (!Game_GetBusy() && !Player_PickupReachInline()) {
        PlayerData_TickStatus();
        Player_UpdateStatusDamage();
        PlayerData_TickBuffs();
        Player_UpdateEquipEffects();
    }

    ctl->worst_status = -1;
    ctl->worst_status_level = -1;
    if (Player_GetWorstStatus(&ctl->worst_status, &ctl->worst_status_level)) {
        ctl->status_time++;
    } else {
        ctl->status_time = 0;
    }

    Player_UpdateStatusSounds();
    Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
    Player_SetupGauges(0);
    memset(&input, 0, sizeof(input));
    if (!Game_GetBusy()) {
        if (!game_settings.unk_42_2 || game_settings.camera_mode != CAMERA_MODE_FIXED) {
            Player_MapControls(actor, &input);
        }
    }

    if (ctl->spawn_time < 0x2D) {
        memset(&input, 0, sizeof(input));
        ctl->spawn_time++;
    }

    if (ctl->look_at_pending) {
        Camera_LookAt(&ctl->look_at, ctl->look_at_speed);
    }

    if (!Game_GetBusy() && !Player_PickupReachInline()) {
        if (ctl->climb_time) {
            Player_UpdateClimb(actor, &input, dt);
        } else if (ctl->free_move) {
            Player_UpdateFreeMove(actor, &input, dt);
        } else if (!ctl->on_ground) {
            Player_UpdateAir(actor, &input);
        } else {
            Player_UpdateWalk(actor, &input);
        }

        Player_UpdatePitch(actor, &input);
        Player_UpdateWeaponInput(actor, &input);
    } else {
        sceVu0CopyVector(&ctl->velocity, &vec_zero);
        ctl->velocity.y -= 3920.0f * dt;
    }

    if (ctl->body->rot.x < -PI_OVER_3) {
        ctl->body->rot.x = -PI_OVER_3;
    }

    if (!(ctl->body->rot.x <= 0.6108653f)) {
        ctl->body->rot.x = 0.6108653f;
    }

    if (ctl->pickup_reach || ctl->pickup_return) {
        Player_UpdatePickup(actor, &input);
    } else {
        Player_HandleAction(actor, &input);
    }

    Player_UpdateHandObjects(actor);
    if (actor != 0 && actor->spawned && actor->active) {
        frame = Mdl_GetFrameData(actor->body->inst);
        for (i = 0; i < actor->mesh_count; i++) {
            frame->bones[i + 1].flags.hidden = !Player_IsArmMeshShown(i);
        }
    }

    if (!Game_GetBusy() && !Player_PickupReachInline()) {
        if (ctl->motion_row != 1) {
            Player_FillAttackGauge(ctl);
        }

        Player_FillMagicGauge(ctl);
        if (!(ctl->cast_delay <= 0.0f)) {
            ctl->cast_delay -= 1.0f;
        }
    }

    if (ctl->aim_timer && ItemType_IsSniperRifle(ctl->weapon_type) && !Player_ReloadingInline()) {
        ctl->scope_zoom = ctl->scope_zoom + 0.1f * (0.17453294f - ctl->scope_zoom);
    } else {
        ctl->scope_zoom = ctl->scope_zoom + 0.1f * -ctl->scope_zoom;
    }

    if (!Game_GetBusy() && !Player_PickupReachInline()) {
        sceVu0AddVector(&ctl->velocity, &ctl->velocity, &ctl->impulse);
    }

    sceVu0CopyVector(&ctl->impulse, &vec_zero);
    if (ctl->hurt_flash) {
        ctl->hurt_flash--;
    }

    ctl->hurt = 0;
    if (ItemType_GetRangedKind(ctl->weapon_type)) {
        ranged = ItemType_IsSniperRifle(ctl->weapon_type) ? 2 : 1;
    } else {
        ranged = 0;
    }

    ctl->ranged_kind = ranged;
    if (old_attack_max != ctl->attack_gauge_max || old_magic_max != ctl->magic_gauge_max) {
        Hud_ClearPipFades();
    }
}

static void Player_UpdateHandObjects(Actor *actor) {
    ActorCtl *ctl = &actor->body->ctl;
    Obj3D *active_obj;
    Obj3D *other_obj;

    if (ctl->status->flags.f.left_hand) {
        other_obj = ctl->weapon_r_obj;
    } else {
        other_obj = ctl->weapon_l_obj;
    }

    if (other_obj != NULL) {
        other_obj->state.f.visible = 0;
        other_obj->state.f.first_person = 1;
        other_obj->opts.f.hand_bank = 0;
    }

    if (ctl->status->flags.f.left_hand) {
        active_obj = ctl->weapon_l_obj;
    } else {
        active_obj = ctl->weapon_r_obj;
    }

    if (active_obj != NULL && active_obj->state.f.loaded) {
        if (ctl->arm_state == PLAYER_ARM_IDLE) {
            active_obj->state.f.visible = 0;
        } else {
            active_obj->state.f.visible = 1;
        }

        active_obj->state.f.first_person = 1;
        if (!active_obj->opts.f.hand_bank && !Snd_RequestHandBank()) {
            active_obj->opts.f.hand_bank = 1;
        }
    }

    other_obj = ctl->arms_obj;
    if (other_obj != NULL) {
        other_obj->state.f.visible = 1;
        other_obj->state.f.first_person = 1;
        other_obj->opts.f.skip_bones = 1;
        other_obj->opts.f.hand_bank = 0;
    }

    ctl->weapon_type = Item_GetType(Equip_GetSlotItem(ctl->status->flags.f.left_hand));
    if (ItemType_GetRangedKind(ctl->weapon_type)) {
        ctl->attack_gauge = PlayerData_GetEquipEntry()->rounds;
    }
}

static inline ActorCtl *Player_GetCtlInlineB(void) {
    ActorCtl *ctl;
    ActorBody *base;

    if (player_actor == NULL) {
        ctl = NULL;
    } else if ((base = player_actor->body) == NULL) {
        ctl = NULL;
    } else {
        ctl = &base->ctl;
    }

    return ctl;
}

static s32 Player_SpawnHandObjects(Actor *actor) {
    ActorCtl *ctl = &actor->body->ctl;
    s32 item_id;
    s16 left_id;

    item_id = ctl->status->equip[EQUIP_WEAPON_R];
    if (item_id != ctl->weapon_r_id || ctl->weapon_r_obj == NULL) {
        if (ctl->weapon_r_obj != NULL) {
            if (!ctl->status->flags.f.left_hand) {
                Snd_CancelHandBank();
            }

            ItemObj_Free(ctl->weapon_r_obj);
            ctl->weapon_r_obj = NULL;
        }

        if (item_id != -1) {
            ctl->weapon_r_obj = ItemObj_Spawn(item_id);
        } else {
            ctl->weapon_r_obj = ItemObj_Spawn(ITEM_BARE_HAND);
        }

        ctl->weapon_r_id = item_id;
        if (!ctl->status->flags.f.left_hand) {
            Player_ResetArmInline();
        }
    }

    item_id = ctl->status->equip[EQUIP_WEAPON_L];
    if (ItemType_IsTwoHanded(Item_GetType(ctl->status->equip[EQUIP_WEAPON_R]))) {
        if (ctl->weapon_l_obj != NULL) {
            Snd_CancelHandBank();
            ItemObj_Free(ctl->weapon_l_obj);
            ctl->weapon_l_obj = NULL;
            if (ctl->status->flags.f.left_hand) {
                Player_ResetArmInline();
            }
        }

        ctl->weapon_l_id = item_id;
        ctl->status->flags.f.left_hand = 0;
    } else {
        left_id = item_id;
        if (left_id != ctl->weapon_l_id || ctl->weapon_l_obj == NULL) {
            if (ctl->weapon_l_obj != NULL) {
                if (ctl->status->flags.f.left_hand) {
                    Snd_CancelHandBank();
                }

                ItemObj_Free(ctl->weapon_l_obj);
                ctl->weapon_l_obj = NULL;
            }

            if (left_id != -1) {
                ctl->weapon_l_obj = ItemObj_Spawn(item_id);
            } else {
                ctl->weapon_l_obj = ItemObj_Spawn(ITEM_BARE_HAND);
            }

            ctl->weapon_l_id = item_id;
            if (ctl->status->flags.f.left_hand) {
                Player_ResetArmInline();
            }
        }
    }

    item_id = ctl->status->equip[EQUIP_ARMS];
    if (item_id != -1) {
        if (item_id != ctl->arms_id || ctl->arms_obj == NULL) {
            if (ctl->arms_obj != NULL) {
                ItemObj_Free(ctl->arms_obj);
            }

            ctl->arms_obj = ItemObj_Spawn(item_id);
            Player_ResetArmInline();
        }

        ctl->arms_id = item_id;
    } else {
        if (ctl->arms_obj != NULL) {
            ItemObj_Free(ctl->arms_obj);
            ctl->arms_obj = NULL;
        }

        ctl->arms_id = -1;
    }

    return 0;
}

void Player_CastSpell(Actor *actor) {
    Attack attack;
    Mtx mtx;
    ActorCtl *ctl;
    ItemDefinition *items;
    s32 ring;
    s32 ring_row;
    u16 *mp_cost;

    ctl = &actor->body->ctl;
    items = Item_GetTable();
    ring_row = ring = (s16)Equip_GetSlotItem(EQUIP_RING);
    if (ring != -1 && ctl->magic_gauge > 0) {
        mp_cost = &((u16(*)[0x48]) & items->armour_ex.mp_cost)[ring_row][0];
        if (*mp_cost <= ctl->status->summary.mp && ctl->cast_delay <= 0.0f) {
            ctl->spell_sfx = Sfx_Spawn(items[ring_row].armour_ex.spell, 0, 0, 0);
            if (ctl->spell_sfx != NULL) {
                Equip_WearRing(ctl->stats[STAT_CONCENTRATION]);
                ctl->status->summary.mp -= *mp_cost;
                ctl->magic_gauge--;
                ctl->magic_gauge_timer = 0;
                ctl->cast_delay = u2f(items[ring].armour_ex.cast_delay);
                sceVu0CopyMatrix(&mtx, &mtx_identity);
                sceVu0RotMatrixX(&mtx, &mtx, WRAP(-WRAP(ctl->body->rot.x)));
                sceVu0RotMatrixY(&mtx, &mtx, WRAP(WRAP(ctl->body->rot.y)));
                sceVu0CopyVector(&mtx.m[3], &ctl->body->pos);
                mtx.m[3].w = 1.0f;
                Sfx_SetTransform(ctl->spell_sfx, &mtx);
                Sfx_SetOwner(ctl->spell_sfx, actor);
                memset(&attack, 0, sizeof(attack));
                attack.hit.damage[0] = ctl->attack[0] / items[ring].armour_ex.spell_damage_div;
                attack.hit.damage[1] = ctl->attack[1] / items[ring].armour_ex.spell_damage_div;
                attack.hit.damage[2] = ctl->attack[2] / items[ring].armour_ex.spell_damage_div;
                attack.hit.damage[3] = ctl->attack[3] / items[ring].armour_ex.spell_damage_div;
                attack.hit.damage[4] = ctl->attack[4] / items[ring].armour_ex.spell_damage_div;
                attack.hit.damage[5] = ctl->attack[5] / items[ring].armour_ex.spell_damage_div;
                attack.hit.inflict[0] = items[ring].armour_ex.spell_inflict[0];
                attack.hit.inflict[1] = items[ring].armour_ex.spell_inflict[1];
                attack.hit.inflict[2] = items[ring].armour_ex.spell_inflict[2];
                attack.hit.inflict[3] = items[ring].armour_ex.spell_inflict[4];
                attack.hit.inflict[4] = items[ring].armour_ex.spell_inflict[3];
                attack.hit.inflict[5] = items[ring].armour_ex.spell_inflict[5];
                attack.magic = 1;
                Sfx_SetAttack(ctl->spell_sfx, &attack);
                ctl->spell_cast = 1;
            }
        }
    }
}

s32 Player_TryPickup(Actor *actor) {
    ActorCtl *ctl;
    Obj3D *target;

    ctl = &actor->body->ctl;
    ctl->pickup_target = NULL;
    target = ItemObj_FindPickTarget();
    if (target) {
        if (Inventory_CanCarry(target->item_id)) {
            ctl->pickup_reach = 1;
            ctl->pickup_return = 0;
            ctl->pickup_target = target;
        } else {
            Msg_ShowById(MSG_CANT_CARRY);
        }

        return 1;
    }

    target = MapObj_SearchFacingCorpse();
    if (target) {
        ctl->pickup_reach = 1;
        ctl->pickup_return = 0;
        ctl->pickup_target = target;

        return 1;
    }

    return 0;
}

void Player_GetHandMatrix(Mtx *out, Obj3D *obj, s32 flag, u32 frame) {
    Mtx item_mtx;
    Mtx view_inv;
    Vec offset;
    Vec scale;
    f32 angle;

    angle = -12.0f * (PI * frame) / 180.0f;
    sceVu0InversMatrix(&view_inv, &view_matrix);
    sceVu0CopyVector(&offset, &vec_zero);
    offset.z = 180.0f;
    offset.y = 30.0f;
    sceVu0ApplyMatrix(&offset, &view_inv, &offset);
    sceVu0AddVector(&view_inv.m[3], &view_inv.m[3], &offset);
    sceVu0CopyMatrix(&item_mtx, &mtx_identity);
    ItemObj_GetScale(obj, &scale);
    item_mtx.m[0].x = scale.x;
    item_mtx.m[1].y = scale.y;
    item_mtx.m[2].z = scale.z;
    sceVu0RotMatrixY(&item_mtx, &item_mtx, WRAP(angle));
    view_inv.m[3].w = 1.0f;
    if (flag != 0) {
        item_mtx.m[3].z -= 150.0f;
        item_mtx.m[3].x += 70.0f;
        item_mtx.m[3].y += 150.0f;
    }

    sceVu0MulMatrix(out, &view_inv, &item_mtx);
}

void Player_BlendHandMatrix(Mtx *out, Obj3D *obj, s32 frame, s32 flag, f32 t) {
    Mtx mtx;
    Vec from_pos;
    Vec to_pos;
    Vec from_rot;
    Vec to_rot;
    Vec scale;
    Vec rot;
    Vec pos;

    if (flag == 0) {
        ItemObj_GetMatrix(obj, &mtx);
        sceVu0CopyVector(&from_pos, &mtx.m[3]);
        Mtx_ToQuat(&from_rot, &mtx);
        Player_GetHandMatrix(&mtx, obj, 0, frame);
        sceVu0CopyVector(&to_pos, &mtx.m[3]);
        Mtx_ToQuat(&to_rot, &mtx);
        sceVu0InterVector(&pos, &to_pos, &from_pos, t);
        pos.w = 1.0f;
        ItemObj_GetScale(obj, &scale);
        sceVu0CopyMatrix(&mtx, &mtx_identity);
        mtx.m[0].x = scale.x;
        mtx.m[1].y = scale.y;
        mtx.m[2].z = scale.z;
        Quat_Slerp(&rot, &from_rot, &to_rot, t);
        Quat_ToMatrix(out, &rot);
        sceVu0MulMatrix(out, &mtx, out);
        sceVu0CopyVector(&out->m[3], &pos);
    } else {
        Player_GetHandMatrix(&mtx, obj, 0, frame);
        sceVu0CopyVector(&from_pos, &mtx.m[3]);
        Player_GetHandMatrix(&mtx, obj, 1, frame);
        sceVu0CopyVector(&to_pos, &mtx.m[3]);
        sceVu0InterVector(&pos, &to_pos, &from_pos, t);
        pos.w = 1.0f;
        sceVu0CopyMatrix(out, &mtx);
        sceVu0CopyVector(&out->m[3], &pos);
    }
}

static void Player_UpdatePickup(Actor *actor, PlayerInput *input) {
    ActorCtl *ctl = &actor->body->ctl;
    Obj3D *target = ctl->pickup_target;
    u8 frames;
    f32 q;
    s32 *area_id;
    u16 map_item_id;
    MapObjMsg msg;

    if (target == NULL) {
        return;
    }

    if (target->state.f.loading) {
        goto ret;
    }

    if (target->state.f.loaded) {
        goto go;
    }

ret:

    return;
go:
    frames = ctl->pickup_return;
    if (frames != 0) {
        if (ctl->pickup_put_back) {
            q = 1.0f - frames / 15.0f;
            Player_BlendHandMatrix((Mtx *)target, target, 0, 0, q * q);
        } else {
            q = frames / 15.0f;
            Player_BlendHandMatrix((Mtx *)target, target, player_pickup_frames, 1, q * (2.0f - q));
        }

        ctl->pickup_return = ctl->pickup_return + 1;
        if (ctl->pickup_return < 15) {
            return;
        }

        if (target->pool == ITEM_OBJ_POOL_MODEL && target->opts.f.spawned) {
            if (!ctl->pickup_put_back) {
                area_id = &(*target->area)->id;
                MapState_SetField(
                        *area_id, target->slot, MapState_GetField(*area_id, target->slot) | 2);
            }

            ItemObj_Free(target);
        } else if (!ctl->pickup_put_back) {
            if (target->pool == ITEM_OBJ_POOL_MAP && (map_item_id = target->map_item_id) != 0 &&
                    player_map_area != NULL && *player_map_area != NULL) {
                memset(&msg, 0, sizeof(msg));
                msg.type = TRIGGER_PICKUP;
                msg.a = map_item_id;
                msg.b = (*player_map_area)->id;
                Event_CheckTrigger(&msg);
            }

            ItemObj_PickUp(target);
        }

        ctl->pickup_return = 0;
        ctl->pickup_reach = 0;
        ctl->pickup_target = NULL;

        return;
    }

    player_pickup_frames++;
    if (ctl->pickup_reach < 15) {
        ctl->pickup_reach = ctl->pickup_reach + 1;
        player_pickup_frames = 0;
    }

    q = ctl->pickup_reach / 15.0f;
    Player_BlendHandMatrix((Mtx *)target, target, player_pickup_frames, 0, q * (2.0f - q));
    if (input->pressed & PAD_CIRCLE) {
        Inventory_Give(target->item_id);
        ctl->pickup_put_back = 0;
        ctl->pickup_return = 1;
        ctl->pickup_reach = 0;
    } else if (input->pressed & PAD_CROSS) {
        ctl->pickup_put_back = 1;
        ctl->pickup_return = 1;
        ctl->pickup_reach = 0;
    }
}

static inline ActorCtl *Player_GetCtlInlineF(void) {
    ActorCtl *ctl;
    ActorBody *base;
    s32 unused;

    if (player_actor == NULL) {
        ctl = NULL;
    } else if ((base = player_actor->body) == NULL) {
        ctl = NULL;
    } else {
        ctl = &base->ctl;
    }

    return ctl;
}

static inline s32 Player_AttackingInline(void) {
    ActorCtl *ctl;
    ActorBody *base;
    s32 value;

    if (player_actor == NULL) {
        ctl = NULL;
    } else if ((base = player_actor->body) == NULL) {
        ctl = NULL;
    } else {
        ctl = &base->ctl;
    }

    if (ctl == NULL) {
        value = 0;
    } else {
        value = ctl->attacking;
    }

    return value;
}

static inline s32 Player_ReloadingInlineB(void) {
    ActorCtl *ctl;
    ActorBody *base;
    s32 value;

    if (player_actor == NULL) {
        ctl = NULL;
    } else if ((base = player_actor->body) == NULL) {
        ctl = NULL;
    } else {
        ctl = &base->ctl;
    }

    if (ctl == NULL) {
        value = 0;
    } else {
        value = ctl->reloading;
    }

    return value;
}

static void Player_HandleAction(Actor *actor, PlayerInput *input) {
    s32 pressed = input->pressed;
    ActorCtl *ctl = &actor->body->ctl;
    ActorCtl *ctl2;

    if (pressed & PAD_SELECT) {
        Game_TryRequestEvent(MENU_PAUSE);

        return;
    }

    if (ctl->climb_time && (pressed & PAD_CROSS)) {
        ctl->climb_time = 0;

        return;
    }

    if (ctl->arm_state == PLAYER_ARM_RECOIL) {
        return;
    }

    if (!Player_AttackingInline() && !Player_ReloadingInlineB()) {
        if ((pressed & PAD_CROSS) && status_menu_blocked != 1) {
            Game_TryRequestEvent(MENU_STATUS);

            return;
        }

        if (pressed & PAD_TRIANGLE) {
            if (!ctl->hand_switch) {
                if (ItemType_IsTwoHanded(ctl->weapon_type)) {
                    ctl->status->flags.f.left_hand = 0;
                    ctl->hand_switch = 0;
                } else {
                    ctl->hand_switch = 1;
                }
            }

            return;
        }
    }

    if (pressed & PAD_SQUARE) {
        Player_CastSpell(actor);

        return;
    }

    if (pressed & PAD_START) {
        Player_UseItem(Equip_GetSlotItem(EQUIP_SHORTCUT));

        return;
    }

    if (ctl->on_ground && (pressed & PAD_CIRCLE)) {
        if (!Player_TryPickup(actor)) {
            Event_CheckTalk();
            MapObj_Interact();
            ctl2 = Player_GetCtlInlineF();
            if (ctl2 && !ctl2->climb_time) {
                if (!Player_CheckLedge()) {
                    Player_CheckFrontWall();
                }
            }
        }
    }
}

static s32 Player_CheckFrontWall(void) {
    CollHit coll_hit;
    CollSegment ray;
    Vec bottom;
    Vec top;
    s32 i;
    ActorCtl *ctl;
    MapObjArea ***area_it;
    s32 type;

    ctl = (ActorCtl *)Player_GetCtlInline();
    if (ctl->surface != 0xC && ctl->surface != 0xD) {
        return 0;
    }

    sceVu0CopyVector(&bottom, &ctl->body->m.m[2]);
    bottom.y = 0.0f;
    sceVu0Normalize(&bottom, &bottom);
    sceVu0ScaleVector(&bottom, &bottom, -125.0f);
    sceVu0CopyVector(&top, &bottom);
    bottom.y -= 10.0f;
    top.y += 300.0f;
    sceVu0AddVector(&bottom, &bottom, &ctl->body->m.m[3]);
    sceVu0AddVector(&top, &top, &ctl->body->m.m[3]);
    Seg_Init(&ray, &bottom, &top, 50.0f);
    for (i = 0, area_it = map_areas; i < 2; i++, area_it++) {
        if (*area_it != 0 && **area_it != 0) {
            memset(&coll_hit, 0, sizeof(coll_hit));
            MapColl_QueryHit(**area_it, &coll_hit, &ray, 2, -2);
            if (coll_hit.group_counts != 0) {
                type = coll_hit.vertex->type;
                if (type == 0xC || type == 0xD) {
                    player_climb_normal.x = coll_hit.vertex->normal.x;
                    player_climb_normal.y = coll_hit.vertex->normal.y;
                    player_climb_normal.z = coll_hit.vertex->normal.z;
                    player_climb_normal.w = 1.0f;
                    sceVu0CopyVector(&player_climb_point, &coll_hit.contact[0]);
                    ctl->climb_time = 1;
                    ctl->wall_climb = 1;
                    ctl->climb_off_time = 0;

                    return 1;
                }
            }
        }
    }

    return 0;
}

static s32 Player_CheckLedge(void) {
    MapObjArea ***area_it;
    ActorCtl *ctl;
    s32 i;
    CollMeshVertex *unused;
    CollHit hit;
    Vec seg[2];
    Mtx mtx;
    Vec delta;

    ctl = Player_GetCtlInline();
    sceVu0RotMatrixX(&mtx, &mtx_identity, WRAP(ctl->fall_pitch + WRAP(ctl->body->prev_rot.x)));
    sceVu0RotMatrixY(&mtx, &mtx, WRAP(WRAP(PI + ctl->body->prev_rot.y)));
    sceVu0CopyVector(&seg[1], &mtx.m[2]);
    sceVu0ScaleVector(&seg[1], &seg[1], 650.0f);
    sceVu0AddVector(&seg[1], &seg[1], &ctl->body->pos);
    sceVu0CopyVector(&seg[0], &ctl->body->pos);
    memset(&hit, 0, sizeof(hit));
    for (i = 0, area_it = map_areas; i < 2; i++, area_it++) {
        if (*area_it != 0 && **area_it != 0) {
            MapColl_CapsuleCastAll(**area_it, &hit, seg, 2, 0);
        }
    }

    if (hit.group_counts == 0) {
        return 0;
    }

    if (hit.vertex->type == 12 || hit.vertex->type == 13) {
        seg[1].x = hit.vertex->normal.x;
        seg[1].y = hit.vertex->normal.y;
        seg[1].z = hit.vertex->normal.z;
        seg[1].w = 1.0f;
        sceVu0CopyVector(&seg[0], &ctl->body->m.m[2]);
        seg[0].y = 0.0f;
        sceVu0Normalize(&seg[0], &seg[0]);
        if (sceVu0InnerProduct(&seg[1], &seg[0]) > 0.8f) {
            if (hit.contact[0].y < ctl->body->pos.y + 234.99998f) {
                sceVu0SubVector(&delta, &hit.contact[0], &ctl->body->pos);
                if (!(sqrtf(sceVu0InnerProduct(&delta, &delta)) <= 200.0f)) {
                    return 0;
                }

                hit.contact[0].y = ctl->body->pos.y - 20.0f;
            }

            ctl->climb_time = 1;
            ctl->wall_climb = 0;
            ctl->climb_off_time = 0;
            sceVu0CopyVector(&player_climb_normal, &seg[1]);
            sceVu0CopyVector(&player_climb_point, &hit.contact[0]);

            return 1;
        }
    }

    return 0;
}

static void Player_UpdateWeaponInput(Actor *actor, PlayerInput *input) {
    ActorBody *body;
    ActorCtl *ctl;
    Obj3D *hand_obj;

    body = actor->body;
    ctl = &body->ctl;
    if (ctl->hand_switch == 0) {
        if (ctl->status->flags.f.left_hand) {
            hand_obj = ctl->weapon_l_obj;
        } else {
            hand_obj = ctl->weapon_r_obj;
        }

        if (hand_obj->state.f.loading) {
            goto ret;
        }

        if (hand_obj->state.f.loaded) {
            goto go;
        }

ret:

        return;
go: {
    if (Snd_IsBankLoaded(3) != 0) {
        if (ItemType_GetRangedKind(ctl->weapon_type) != 0) {
            if (ItemType_IsBow(ctl->weapon_type) != 0) {
                Player_HandleBowInput(actor, input);
            } else {
                Player_HandleGunInput(actor, input);
            }
        } else {
            Player_HandleMeleeInput(actor, input);
        }
    }
}
    }
}

static void Player_HandleGunInput(Actor *actor, PlayerInput *input) {
    ActorCtl *ctl;
    u32 raise_mask;
    ItemDefinition *item;
    s16 rounds;
    u32 fire_mask;
    s16 ammo;
    s32 loaded;
    s32 sfx_id;
    s8 *sfx;
    ActorCtl *ctl2;
    Attack attack;
    Mtx mtx;

    ctl = &actor->body->ctl;
    if (Option_GetControlType() < CONTROL_TYPE_3) {
        raise_mask = PAD_R3;
    } else {
        raise_mask = PAD_R1;
    }

    if (Option_GetControlType() < CONTROL_TYPE_3) {
        fire_mask = PAD_R3;
    } else {
        fire_mask = PAD_R1;
    }

    if (ctl->in_water) {
        if (ctl->arm_state == PLAYER_ARM_READY) {
            Player_StartGunMotion(PLAYER_GUN_MOTION_LOWER);
        }

        return;
    }

    item = Item_GetData(Equip_GetSlotItem(ctl->status->flags.f.left_hand));
    ammo = item->weapon_ex.ammo_id;
    rounds = Inventory_CountRounds(ammo);
    if (ctl->arm_state == PLAYER_ARM_IDLE) {
        if (PlayerData_GetEquipEntry()->rounds > 0 || rounds > 0) {
            if (input->pressed & raise_mask) {
                Player_StartGunMotion(PLAYER_GUN_MOTION_RAISE);
                ctl->aim_timer = 10;
                Player_PlayRaiseGunSe();
            }
        }
    } else if (ctl->arm_state == PLAYER_ARM_READY) {
        if (PlayerData_GetEquipEntry()->rounds <= 0) {
            if (rounds <= 0) {
                Player_StartGunMotion(PLAYER_GUN_MOTION_LOWER);
            } else {
                Player_StartGunMotion(PLAYER_GUN_MOTION_RELOAD);
                ctl->aim_timer = 10;
                loaded = ctl->attack_gauge_max;
                loaded = (loaded < rounds) ? loaded : rounds;
                PlayerData_GetEquipEntry()->rounds = loaded;
                Inventory_Consume(ammo, PlayerData_GetEquipEntry()->rounds);
                Player_PlayReloadSe();
            }

            return;
        }

        if (ItemType_IsSniperRifle(ctl->weapon_type) && ctl->scope_zoom <= 0.17f) {
            fire_mask = 0;
        }

        if ((input->pressed & fire_mask) ||
                (ItemType_IsFullAuto(ctl->weapon_type) && (input->held & fire_mask))) {
            sfx_id = item->weapon_ex.shot_sfx;
            if (sfx_id != 0) {
                sfx = (s8 *)(Sfx_Spawn((s16)sfx_id, 0, 1, 0));
                if (sfx != 0) {
                    sceVu0CopyMatrix(&mtx, &mtx_identity);
                    sceVu0RotMatrixX(&mtx, &mtx, WRAP(-WRAP(ctl->body->rot.x)));
                    sceVu0RotMatrixY(&mtx, &mtx, WRAP(WRAP(ctl->body->rot.y)));
                    sceVu0CopyVector(&mtx.m[3], &ctl->body->pos);
                    mtx.m[3].w = 1.0f;
                    Sfx_SetTransform((FxInstance *)sfx, &mtx);
                    Sfx_SetOwner(sfx, actor);
                    ctl2 = Player_GetCtlInline();
                    if (ctl2 != 0) {
                        memset(&attack, 0, sizeof(attack));
                        Player_CalcAttack(&attack, attack.hit.inflict, ctl2->attack_kind);
                        attack.kind = Equip_GetMainDamageType(
                                Equip_GetSlotItem(ctl2->status->flags.f.left_hand));
                    }

                    if (ctl->weapon_type == WEAPON_SHOTGUN) {
                        attack.hit.damage[0] >>= 2;
                        attack.hit.damage[1] >>= 2;
                        attack.hit.damage[2] >>= 2;
                        attack.hit.damage[3] >>= 2;
                        attack.hit.damage[4] >>= 2;
                        attack.hit.damage[5] >>= 2;
                    }

                    Sfx_SetAttack((FxInstance *)sfx, &attack);
                }
            }

            Player_StartGunMotion(PLAYER_GUN_MOTION_FIRE);
            ctl->aim_timer = 10;
            PlayerData_GetEquipEntry()->rounds--;
            ctl2 = Player_GetCtlInline();
            if (ctl2 != 0) {
                ctl2->hit_slots[0] = 0xFFFF;
                ctl2->hit_slots[1] = 0xFFFF;
                ctl2->hit_slots[2] = 0xFFFF;
                ctl2->hit_slots[3] = 0xFFFF;
                ctl2->hit_slots[4] = 0xFFFF;
                ctl2->hit_slots[5] = 0xFFFF;
                ctl2->hit_slots[6] = 0xFFFF;
                ctl2->hit_slots[7] = 0xFFFF;
            }

            Player_PlayGunshotSe();
        } else {
            if (Option_GetControlType() < CONTROL_TYPE_3) {
                if (!(input->axis[PLAYER_AXIS_ATTACK_DOWN] <= 0.5f)) {
                    ctl->aim_timer--;
                } else {
                    ctl->aim_timer = 10;
                }
            } else {
                ctl->aim_timer = 10;
                if (input->pressed & PAD_L1) {
                    ctl->aim_timer = 0;
                }
            }

            if (ctl->aim_timer <= 0) {
                Player_StartGunMotion(PLAYER_GUN_MOTION_LOWER);
            }
        }
    }
}

static void Player_HandleBowInput(Actor *actor, PlayerInput *input) {
    ActorCtl *ctl;
    u32 mask;
    ActorCtl *ctl2;

    ctl = &actor->body->ctl;
    mask = (Option_GetControlType() < CONTROL_TYPE_3) ? PAD_R3 : PAD_R1;
    if (ctl->weapon_type == WEAPON_BOW) {
        if (Inventory_CountRounds(ITEM_ARROWS) <= 0) {
            if (ctl->arm_state == PLAYER_ARM_READY) {
                Player_StartBowMotion(PLAYER_BOW_MOTION_LOWER);
            }

            return;
        }
    } else {
        if (Inventory_CountRounds(ITEM_BOLTS) <= 0) {
            if (ctl->arm_state == PLAYER_ARM_READY) {
                Player_StartBowMotion(PLAYER_BOW_MOTION_LOWER);
            }

            return;
        }
    }

    if (ctl->arm_state == PLAYER_ARM_IDLE) {
        if (input->pressed & mask) {
            Player_StartBowMotion(PLAYER_BOW_MOTION_DRAW);
            PlayerData_GetEquipEntry()->rounds = 1;
            Player_PlayDrawBowSe();
        }
    } else if (ctl->arm_state == PLAYER_ARM_RAISE) {
        if (!(input->held & mask)) {
            Player_StartBowMotion(PLAYER_BOW_MOTION_DRAW_CANCEL);
            PlayerData_GetEquipEntry()->rounds = 0;
        }
    } else if (ctl->arm_state == PLAYER_ARM_READY) {
        if (!(input->held & mask)) {
            Player_StartBowMotion(PLAYER_BOW_MOTION_RELEASE);
            PlayerData_GetEquipEntry()->rounds = 0;
            if (ctl->weapon_type == WEAPON_BOW) {
                Inventory_Consume(ITEM_ARROWS, 1);
            } else {
                Inventory_Consume(ITEM_BOLTS, 1);
            }

            ctl2 = (ActorCtl *)Player_GetCtlInline();
            if (ctl2 != NULL) {
                ctl2->hit_slots[0] = 0xFFFF;
                ctl2->hit_slots[1] = 0xFFFF;
                ctl2->hit_slots[2] = 0xFFFF;
                ctl2->hit_slots[3] = 0xFFFF;
                ctl2->hit_slots[4] = 0xFFFF;
                ctl2->hit_slots[5] = 0xFFFF;
                ctl2->hit_slots[6] = 0xFFFF;
                ctl2->hit_slots[7] = 0xFFFF;
            }

            Player_PlayBowReleaseSe();
        } else if (Option_GetControlType() >= CONTROL_TYPE_3 && (input->pressed & PAD_L1)) {
            Player_StartBowMotion(PLAYER_BOW_MOTION_LOWER);
            PlayerData_GetEquipEntry()->rounds = 0;
        }
    }
}

static inline ActorCtl *Player_ActorCtlInline(void) {
    Actor *actor = player_actor;

    if (actor == NULL) {
        return NULL;
    }

    if (actor->body == NULL) {
        return NULL;
    }

    return &actor->body->ctl;
}

static void Player_HandleMeleeInput(Actor *actor, PlayerInput *input) {
    ActorBody *body = actor->body;
    ActorCtl *ctl = &body->ctl;
    u8 dir = 0;
    f32 amount;

    if (body->ctl.attack_gauge > 0 && ctl->arm_state == PLAYER_ARM_IDLE) {
        amount = input->axis[PLAYER_AXIS_ATTACK_UP];
        if (!(amount <= 0.5f)) {
            dir = PLAYER_MELEE_MOTION_SWING_UP;
            if (!(input->axis[PLAYER_AXIS_ATTACK_RIGHT] <= amount)) {
                dir = PLAYER_MELEE_MOTION_SWING_RIGHT;
            }

            if (!(input->axis[PLAYER_AXIS_ATTACK_LEFT] <= amount)) {
                dir = PLAYER_MELEE_MOTION_SWING_LEFT;
            }
        } else {
            amount = input->axis[PLAYER_AXIS_ATTACK_DOWN];
            if (!(amount <= 0.5f)) {
                dir = PLAYER_MELEE_MOTION_SWING_DOWN;
                if (!(input->axis[PLAYER_AXIS_ATTACK_RIGHT] <= amount)) {
                    dir = PLAYER_MELEE_MOTION_SWING_RIGHT;
                }

                if (!(input->axis[PLAYER_AXIS_ATTACK_LEFT] <= amount)) {
                    dir = PLAYER_MELEE_MOTION_SWING_LEFT;
                }
            } else {
                if (!(input->axis[PLAYER_AXIS_ATTACK_RIGHT] <= 0.5f)) {
                    dir = PLAYER_MELEE_MOTION_SWING_RIGHT;
                }

                if (!(input->axis[PLAYER_AXIS_ATTACK_LEFT] <= 0.5f)) {
                    dir = PLAYER_MELEE_MOTION_SWING_LEFT;
                }
            }
        }

        if ((u8)dir == 0) {
            ctl->attack_input = dir;
            ctl->attack_held = 0;
            ctl->attack_input_guard = 0;

            return;
        }

        if (ctl->attack_input_guard == 0 && (u8)dir != ctl->attack_input) {
            ctl->attack_input = dir;
            ctl->attack_held = 0;
        } else {
            ctl->attack_input = dir;
            ctl->attack_held = 1;
            ctl->attack_input_guard = 0;
        }

        if (ctl->attack_held == 0) {
            ActorCtl *ctl2 = Player_ActorCtlInline();

            if (ctl2 != NULL) {
                ctl2->hit_slots[0] = 0xFFFF;
                ctl2->hit_slots[1] = 0xFFFF;
                ctl2->hit_slots[2] = 0xFFFF;
                ctl2->hit_slots[3] = 0xFFFF;
                ctl2->hit_slots[4] = 0xFFFF;
                ctl2->hit_slots[5] = 0xFFFF;
                ctl2->hit_slots[6] = 0xFFFF;
                ctl2->hit_slots[7] = 0xFFFF;
            }

            Player_PlayMeleeSwingSe(dir);
            ctl->attack_gauge_timer = 0;
            ctl->attack_gauge--;
            Player_StartMeleeMotion(dir);
        }
    }
}

f32 Player_CalcMoveSpeed(Actor *actor) {
    f32 speed;
    s32 overweight;
    s32 gravity;
    ActorBody *body;
    ActorCtl *ctl;

    body = actor->body;
    ctl = &body->ctl;
    speed = 1.0f;
    if (body->ctl.in_water && (Player_GetEquipEffect(EFFECT_WATER, NULL, 0, 1) == 0)) {
        speed = 0.5f;
    }

    if ((ctl->surface == 7) && !(speed <= 0.5f)) {
        speed = 0.5f;
    }

    if (!game_settings.no_overweight) {
        overweight = Player_GetOverweightStage();
        if (overweight >= 2) {
            if (!(speed <= 0.33333334f)) {
                speed = 0.33333334f;
            }
        } else if ((overweight == 1) && !(speed <= 0.6666667f)) {
            speed = 0.6666667f;
        }
    }

    gravity = PlayerData_GetStatusLevel(STATUS_GRAVITY);
    if (gravity >= 2) {
        if (!(speed <= 0.33333334f)) {
            speed = 0.33333334f;
        }
    } else if ((gravity == 1) && !(speed <= 0.6666667f)) {
        speed = 0.6666667f;
    }

    return speed;
}

static inline f32 Player_PitchStepInline(ActorCtl *ctl) {
    f32 scale;

    if (ctl->status->status[STATUS_HOBBLED] != 0) {
        scale = 0.5f;
    } else {
        scale = 1.0f;
    }

    return 0.06981317f * scale;
}

static void Player_UpdatePitch(Actor *actor, PlayerInput *input) {
    f32 mag;
    f32 delta;
    ActorCtl *ctl;
    s32 held;
    f32 sign;

    held = 0;
    ctl = &actor->body->ctl;
    delta = 0.0f;
    mag = 1.0f;
    if ((Option_GetControlType() & 0xFF) >= CONTROL_TYPE_3) {
        if (input->held & PAD_R3) {
            mag = 0.64000005f;
            held = 1;
        }
    } else if (input->axis[PLAYER_AXIS_LOOK_DOWN] > delta &&
               input->axis[PLAYER_AXIS_LOOK_UP] > delta) {
        f32 t;

        mag = input->axis[PLAYER_AXIS_LOOK_DOWN] * input->axis[PLAYER_AXIS_LOOK_DOWN];
        t = input->axis[PLAYER_AXIS_LOOK_UP] * input->axis[PLAYER_AXIS_LOOK_UP];
        held = 1;
        mag = (t < mag) ? mag : t;
    }

    if (held != 0) {
        if (!ctl->free_move) {
            sign = 1.0f;
            if (ctl->body->rot.x > 0.0f) {
                sign = -1.0f;
            }

            delta += mag * sign * Player_PitchStepInline(ctl);
            ctl->body->rot.x += delta * ctl->turn_speed;
            if (ctl->body->rot.x * sign > 0.0f) {
                ctl->body->rot.x = 0.0f;
            }
        }
    } else {
        if (input->axis[PLAYER_AXIS_LOOK_DOWN] > 0.1f) {
            delta -= 0.4f * Player_PitchStepInline(ctl);
        }

        if (input->axis[PLAYER_AXIS_LOOK_UP] > 0.1f) {
            delta += 0.4f * Player_PitchStepInline(ctl);
        }

        ctl->body->rot.x += delta * ctl->turn_speed;
    }
}

void Player_UpdateHeadBob(Actor *actor) {
    ActorCtl *ctl;
    Vec vel;
    f32 x;

    ctl = &actor->body->ctl;
    sceVu0CopyVector(&vel, &ctl->velocity);
    vel.y = 0.0f;
    x = sqrtf(sceVu0InnerProduct(&vel, &vel));
    ctl->prev_bob = ctl->bob;
    if (x <= 100.0f && fabsf(ctl->bob) < 0.2f) {
        ctl->bob_pos = 0.0f;
        ctl->bob_vel = 0.0f;
        ctl->bob = 0.0f;
        ctl->bob_phase = 0;
        ctl->step_se_played = 0;

        return;
    }

    ctl->bob_pos *= 0.5f;
    ctl->bob_vel *= 0.5f;
    if (ctl->running) {
        x = WRAP(0.3f * ctl->bob_phase);
    } else {
        x = WRAP(0.2f * ctl->bob_phase);
    }

    ctl->bob_vel += 0.5f * sinf(x);
    ctl->bob_pos += ctl->bob_vel;
    ctl->bob_phase++;
    ctl->bob = Option_GetMoveEffect() ? ctl->bob_pos : 0.0f;
    if (!(ctl->bob_pos <= 1.5f)) {
        if (!ctl->step_se_played) {
            Player_PlayFootstepSe(ctl->in_water ? SURFACE_WATER : ctl->surface, ctl->running);
        }

        ctl->step_se_played = 1;
    } else {
        ctl->step_se_played = 0;
    }
}

static void Player_UpdateWalk(Actor *actor, PlayerInput *input) {
    Vec fwd_slow;
    Vec fwd_fast;
    Vec side_slow;
    Vec side_fast;
    ActorCtl *ctl;
    s32 step;
    f32 speed;
    f32 vel_y;
    f32 scale;
    f32 yaw;
    f32 pitch;
    f32 max_speed;
    f32 base_speed;
    ActorBody *body;

    yaw = 0.0f;
    ctl = &actor->body->ctl;
    pitch = 0.0f;
    if (!(input->axis[PLAYER_AXIS_FORWARD] <= 0.2f) || !(input->axis[PLAYER_AXIS_BACK] <= 0.2f)) {
        step = 0;
        if (!(input->axis[PLAYER_AXIS_FORWARD] < 1.0f) && ctl->attack_kind == 0) {
            step -= 2;
        } else if (!(input->axis[PLAYER_AXIS_FORWARD] <= 0.2f)) {
            step -= 1;
        }

        if (!(input->axis[PLAYER_AXIS_BACK] < 1.0f) && ctl->attack_kind == 0) {
            step += 2;
        } else if (!(input->axis[PLAYER_AXIS_BACK] <= 0.2f)) {
            step += 1;
        }

        switch (abs(step)) {
        case 0:
            input->axis[PLAYER_AXIS_BACK] = 0.0f;
            input->axis[PLAYER_AXIS_FORWARD] = 0.0f;
            break;
        case 1:
            sceVu0ScaleVector(&fwd_slow, &ctl->body->m.m[2], step > 0 ? 60.000004f : -75.0f);
            sceVu0AddVector(&ctl->velocity, &fwd_slow, &ctl->velocity);
            break;
        case 2:
            sceVu0ScaleVector(&fwd_fast, &ctl->body->m.m[2], step > 0 ? 100.0f : -250.0f);
            sceVu0AddVector(&ctl->velocity, &fwd_fast, &ctl->velocity);
            ctl->running = 1;
            break;
        }
    }

    if (!(input->axis[PLAYER_AXIS_STRAFE_RIGHT] <= 0.2f) ||
            !(input->axis[PLAYER_AXIS_STRAFE_LEFT] <= 0.2f)) {
        step = 0;
        if (!(input->axis[PLAYER_AXIS_STRAFE_RIGHT] <= 0.4f) && ctl->attack_kind == 0) {
            step -= 2;
        } else if (!(input->axis[PLAYER_AXIS_STRAFE_RIGHT] <= 0.2f)) {
            step -= 1;
        }

        if (!(input->axis[PLAYER_AXIS_STRAFE_LEFT] <= 0.4f) && ctl->attack_kind == 0) {
            step += 2;
        } else if (!(input->axis[PLAYER_AXIS_STRAFE_LEFT] <= 0.2f)) {
            step += 1;
        }

        scale = step >= 0 ? 1.0f : -1.0f;
        switch (abs(step)) {
        case 0:
            input->axis[PLAYER_AXIS_STRAFE_LEFT] = 0.0f;
            input->axis[PLAYER_AXIS_STRAFE_RIGHT] = 0.0f;
            break;
        case 1:
            sceVu0ScaleVector(&side_slow, &ctl->body->m.m[0],
                    scale * (0.6f * (100.0f *
                                            (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f))));
            sceVu0AddVector(&ctl->velocity, &side_slow, &ctl->velocity);
            break;
        case 2:
            sceVu0ScaleVector(&side_fast, &ctl->body->m.m[0],
                    scale * (100.0f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f)));
            sceVu0AddVector(&ctl->velocity, &side_fast, &ctl->velocity);
            ctl->running = 1;
            break;
        }
    }

    if (!(input->axis[PLAYER_AXIS_TURN_RIGHT] <= 0.2f) &&
            input->axis[PLAYER_AXIS_TURN_LEFT] <= 0.2f) {
        yaw += input->axis[PLAYER_AXIS_TURN_RIGHT] *
               (0.0488692187f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f));
    }

    if (!(input->axis[PLAYER_AXIS_TURN_LEFT] <= 0.2f) &&
            input->axis[PLAYER_AXIS_TURN_RIGHT] <= 0.2f) {
        yaw -= input->axis[PLAYER_AXIS_TURN_LEFT] *
               (0.0488692187f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f));
    }

    scale = Player_CalcMoveSpeed(actor);
    vel_y = ctl->velocity.y;
    ctl->velocity.y = 0.0f;
    speed = sqrtf(sceVu0InnerProduct(&ctl->velocity, &ctl->velocity));
    if (speed < 40.0f) {
        sceVu0CopyVector(&ctl->velocity, &vec_zero);
    }

    ctl->move_speed = Lerpf(ctl->move_speed, ctl->running ? 0.8f * scale : 0.5f * scale, 0.2f);
    base_speed = 600.0f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f);
    max_speed = ctl->move_speed * base_speed;
    if (!(speed <= max_speed)) {
        sceVu0ScaleVector(&ctl->velocity, &ctl->velocity, max_speed / speed);
    }

    if (input->axis[PLAYER_AXIS_FORWARD] <= 0.05f && input->axis[PLAYER_AXIS_BACK] <= 0.05f &&
            input->axis[PLAYER_AXIS_STRAFE_RIGHT] <= 0.05f &&
            input->axis[PLAYER_AXIS_STRAFE_LEFT] <= 0.05f) {
        sceVu0ScaleVector(&ctl->velocity, &ctl->velocity, 0.64000005f);
    }

    ctl->velocity.y = vel_y;
    scale = (ctl->attack_kind == 0) ? scale : 0.5f * scale;
    ctl->turn_speed = Lerpf(ctl->turn_speed, scale, 0.2f);
    body = ctl->body;
    body->rot.x += pitch * ctl->turn_speed;
    body = ctl->body;
    body->rot.y += yaw * ctl->turn_speed;
    Player_UpdateHeadBob(actor);
    ctl->unk_39D_4 = 1;
    ctl->air_time = 0;
    ctl->air_level_time = 0;
}

static inline f32 Player_MulInline(f32 a, f32 b) {
    return a * b;
}

static void Player_UpdateAir(Actor *actor, PlayerInput *input) {
    Vec push_fwd;
    Vec push_back;
    Vec push_right;
    Vec push_left;
    ActorCtl *ctl;
    f32 scale;
    f32 vel_y;
    f32 speed;
    f32 amount;
    f32 rate;

    ctl = &actor->body->ctl;
    if (ctl->air_time < 0x3F) {
        ctl->air_time++;
    }

    if (ctl->air_time == 10) {
        Player_PlayFallSe();
    }

    if (ctl->air_time < 4) {
        if (input->axis[PLAYER_AXIS_FORWARD] > 0.0f) {
            sceVu0ScaleVector(&push_fwd, &ctl->body->m.m[2],
                    0.2f * (250.0f * -input->axis[PLAYER_AXIS_FORWARD]));
            sceVu0AddVector(&ctl->velocity, &push_fwd, &ctl->velocity);
        }

        if (input->axis[PLAYER_AXIS_BACK] > 0.0f) {
            sceVu0ScaleVector(&push_back, &ctl->body->m.m[2],
                    0.2f * (100.0f * input->axis[PLAYER_AXIS_BACK]));
            sceVu0AddVector(&ctl->velocity, &push_back, &ctl->velocity);
        }

        if (input->axis[PLAYER_AXIS_STRAFE_RIGHT] > 0.0f) {
            scale = ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f;
            sceVu0ScaleVector(&push_right, &ctl->body->m.m[0],
                    0.2f * (-input->axis[PLAYER_AXIS_STRAFE_RIGHT] * (100.0f * scale)));
            sceVu0AddVector(&ctl->velocity, &push_right, &ctl->velocity);
        }

        if (input->axis[PLAYER_AXIS_STRAFE_LEFT] > 0.0f) {
            scale = ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f;
            sceVu0ScaleVector(&push_left, &ctl->body->m.m[0],
                    0.2f * (input->axis[PLAYER_AXIS_STRAFE_LEFT] * (100.0f * scale)));
            sceVu0AddVector(&ctl->velocity, &push_left, &ctl->velocity);
        }
    }

    if (input->axis[PLAYER_AXIS_TURN_RIGHT] > 0.0f) {
        scale = ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f;
        ctl->body->rot.y = ctl->body->rot.y +
                           0.3f * (input->axis[PLAYER_AXIS_TURN_RIGHT] * (0.0488692187f * scale));
    }

    if (input->axis[PLAYER_AXIS_TURN_LEFT] > 0.0f) {
        scale = ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f;
        ctl->body->rot.y = ctl->body->rot.y -
                           0.3f * (input->axis[PLAYER_AXIS_TURN_LEFT] * (0.0488692187f * scale));
    }

    vel_y = ctl->velocity.y;
    ctl->velocity.y = 0.0f;
    sceVu0ScaleVector(&ctl->velocity, &ctl->velocity, 0.640000045f);
    speed = sceVu0InnerProduct(&ctl->velocity, &ctl->velocity);
    ctl->velocity.y = vel_y;
    speed = sqrtf(speed);
    if (fabsf(ctl->body->rot.x) < 0.0872664675f) {
        if (ctl->air_level_time > 3) {
            amount = speed / 1000.0f;
            amount = amount > 1.0f ? 1.0f : amount;
            rate = ctl->velocity.y > 0.0f ? 0.05f : 0.01f;
            ctl->fall_pitch = ctl->fall_pitch +
                              Player_MulInline((-0.7853982f - ctl->fall_pitch) * rate, amount);
            ctl->air_level_time = 5;
        }

        ctl->air_level_time++;
    } else {
        ctl->fall_pitch *= 0.8f;
        ctl->air_level_time = 0;
    }

    ctl->unk_39D_4 = 0;
}

static void Player_UpdateFreeMove(Actor *actor, PlayerInput *input, f32 dt) {
    ActorCtl *ctl;
    Vec undo_step;
    Vec step;
    Vec push_fwd;
    Vec push_back;
    Vec push_right;
    Vec push_right_slow;
    Vec push_left;
    Vec push_left_slow;
    f32 amount;

    ctl = &actor->body->ctl;
    sceVu0ScaleVector(&undo_step, &ctl->velocity, -dt);
    sceVu0AddVector(&ctl->pos, &undo_step, &ctl->pos);
    ctl->velocity.y = ctl->velocity.y - 3920.0f * dt;
    sceVu0ScaleVector(&ctl->velocity, &ctl->velocity, 0.9f);
    if (sqrtf(sceVu0InnerProduct(&ctl->velocity, &ctl->velocity)) < 50.0f) {
        sceVu0CopyVector(&ctl->velocity, &vec_zero);
    }

    sceVu0ScaleVector(&step, &ctl->velocity, dt);
    sceVu0AddVector(&ctl->pos, &step, &ctl->pos);
    if (input->axis[PLAYER_AXIS_FORWARD] > 0.0f) {
        sceVu0ScaleVector(
                &push_fwd, &ctl->body->m.m[2], 250.0f * -input->axis[PLAYER_AXIS_FORWARD]);
        sceVu0AddVector(&ctl->velocity, &push_fwd, &ctl->velocity);
    }

    if (input->axis[PLAYER_AXIS_BACK] > 0.0f) {
        sceVu0ScaleVector(&push_back, &ctl->body->m.m[2], 100.0f * input->axis[PLAYER_AXIS_BACK]);
        sceVu0AddVector(&ctl->velocity, &push_back, &ctl->velocity);
    }

    if (input->axis[PLAYER_AXIS_TURN_RIGHT] > 0.0f) {
        ctl->body->rot.y += input->axis[PLAYER_AXIS_TURN_RIGHT] *
                            (0.048869219f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f));
    }

    if (input->axis[PLAYER_AXIS_TURN_LEFT] > 0.0f) {
        ctl->body->rot.y -= input->axis[PLAYER_AXIS_TURN_LEFT] *
                            (0.048869219f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f));
    }

    if (input->axis[PLAYER_AXIS_STRAFE_RIGHT] > 0.0f) {
        if (input->axis[PLAYER_AXIS_STRAFE_RIGHT] > 0.4f) {
            sceVu0ScaleVector(&push_right, &ctl->body->m.m[0],
                    -1.0f * (100.0f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f)));
            sceVu0AddVector(&ctl->velocity, &push_right, &ctl->velocity);
        } else {
            sceVu0ScaleVector(&push_right_slow, &ctl->body->m.m[0],
                    -0.5f * (100.0f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f)));
            sceVu0AddVector(&ctl->velocity, &push_right_slow, &ctl->velocity);
        }
    }

    if (input->axis[PLAYER_AXIS_STRAFE_LEFT] > 0.0f) {
        if (input->axis[PLAYER_AXIS_STRAFE_LEFT] > 0.4f) {
            sceVu0ScaleVector(&push_left, &ctl->body->m.m[0],
                    100.0f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f));
            sceVu0AddVector(&ctl->velocity, &push_left, &ctl->velocity);
        } else {
            sceVu0ScaleVector(&push_left_slow, &ctl->body->m.m[0],
                    0.5f * (100.0f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f)));
            sceVu0AddVector(&ctl->velocity, &push_left_slow, &ctl->velocity);
        }
    }

    ctl->fall_pitch *= 0.5f;
    if (input->axis[PLAYER_AXIS_LOOK_DOWN] > 0.0f && input->axis[PLAYER_AXIS_LOOK_UP] > 0.0f) {
        amount = input->axis[PLAYER_AXIS_LOOK_UP] < input->axis[PLAYER_AXIS_LOOK_DOWN]
                         ? input->axis[PLAYER_AXIS_LOOK_UP]
                         : input->axis[PLAYER_AXIS_LOOK_DOWN];
        ctl->velocity.y += 200.0f * amount;
    }

    if (input->axis[PLAYER_AXIS_STRAFE_RIGHT] > 0.0f &&
            input->axis[PLAYER_AXIS_STRAFE_LEFT] > 0.0f) {
        amount = input->axis[PLAYER_AXIS_STRAFE_LEFT] < input->axis[PLAYER_AXIS_STRAFE_RIGHT]
                         ? input->axis[PLAYER_AXIS_STRAFE_LEFT]
                         : input->axis[PLAYER_AXIS_STRAFE_RIGHT];
        ctl->velocity.y += -200.0f * amount;
    }

    ctl->air_time = 0;
}

static void Player_UpdateClimb(Actor *actor, PlayerInput *input, f32 dt) {
    Vec cross;
    Vec fwd;
    Vec undo_step;
    Vec step;
    Vec push_off;
    Vec push_up;
    Vec push_in;
    Vec push_up_slow;
    Vec push_in_slow;
    Vec push_hold;
    Vec push_right;
    Vec push_left;
    Vec push_right_turn;
    Vec push_left_turn;
    ActorCtl *ctl;
    u8 type;

    ctl = &actor->body->ctl;
    if (ctl->climb_time < 0x3F) {
        ctl->climb_time++;
    }

    if (!(ctl->climb_time < 15)) {
        sceVu0ScaleVector(&undo_step, &ctl->velocity, -dt);
        sceVu0AddVector(&ctl->pos, &undo_step, &ctl->pos);
        ctl->velocity.y = ctl->velocity.y - 3920.0f * dt;
        sceVu0ScaleVector(&ctl->velocity, &ctl->velocity, 0.5f);
        sceVu0ScaleVector(&step, &ctl->velocity, dt);
        sceVu0AddVector(&ctl->pos, &step, &ctl->pos);
    }

    if (ctl->wall_climb) {
        if (ctl->climb_time < 10) {
            sceVu0ScaleVector(&push_off, &player_climb_normal, 120.0f);
            sceVu0AddVector(&ctl->velocity, &push_off, &ctl->velocity);
            sceVu0ScaleVector(&push_up, &axis_y, 150.0f);
            sceVu0AddVector(&ctl->velocity, &push_up, &ctl->velocity);
        } else if (ctl->climb_time < 0x30) {
            sceVu0ScaleVector(&push_in, &player_climb_normal, -200.0f);
            sceVu0AddVector(&ctl->velocity, &push_in, &ctl->velocity);
            sceVu0ScaleVector(&push_up_slow, &axis_y, 100.0f);
            sceVu0AddVector(&ctl->velocity, &push_up_slow, &ctl->velocity);
        } else {
            sceVu0ScaleVector(&push_in_slow, &player_climb_normal, -50.0f);
            sceVu0AddVector(&ctl->velocity, &push_in_slow, &ctl->velocity);
            if (ctl->climb_time > 0x3C) {
                ctl->wall_climb = 0;
            }
        }

        sceVu0CopyVector(&fwd, &ctl->body->m.m[2]);
        fwd.y = 0.0f;
        sceVu0Normalize(&fwd, &fwd);
        sceVu0OuterProduct(&cross, &player_climb_normal, &fwd);
        if (sceVu0InnerProduct(&player_climb_normal, &fwd) < -0.9f) {
            ctl->body->rot.y +=
                    2.0f * (0.048869219f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f));
        } else {
            if (cross.y < -0.05f) {
                ctl->body->rot.y -=
                        2.5f *
                        (cross.y * (0.048869219f *
                                           (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f)));
            }

            if (cross.y > 0.05f) {
                ctl->body->rot.y -=
                        2.5f *
                        (cross.y * (0.048869219f *
                                           (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f)));
            }
        }
    } else {
        sceVu0OuterProduct(&cross, &player_climb_normal, &ctl->body->m.m[2]);
        if (cross.y > 0.05f) {
            ctl->body->rot.y -=
                    2.0f * (cross.y * (0.048869219f *
                                              (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f)));
        }

        if (cross.y < -0.05f) {
            ctl->body->rot.y -=
                    2.0f * (cross.y * (0.048869219f *
                                              (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f)));
        }

        if (!(ctl->climb_time < 15)) {
            sceVu0ScaleVector(&push_hold, &player_climb_normal, -400.0f);
            sceVu0AddVector(&ctl->velocity, &push_hold, &ctl->velocity);
            if (input->axis[PLAYER_AXIS_FORWARD] > 0.0f) {
                ctl->velocity.y = ctl->velocity.y + 300.0f * -input->axis[PLAYER_AXIS_FORWARD];
            }

            if (input->axis[PLAYER_AXIS_BACK] > 0.0f) {
                ctl->velocity.y = ctl->velocity.y + 300.0f * input->axis[PLAYER_AXIS_BACK];
            }

            if (input->axis[PLAYER_AXIS_STRAFE_RIGHT] > 0.4f) {
                sceVu0ScaleVector(&push_right, &ctl->body->m.m[0],
                        -0.5f * (100.0f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f)));
                sceVu0AddVector(&ctl->velocity, &push_right, &ctl->velocity);
            }

            if (input->axis[PLAYER_AXIS_STRAFE_LEFT] > 0.4f) {
                sceVu0ScaleVector(&push_left, &ctl->body->m.m[0],
                        0.5f * (100.0f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f)));
                sceVu0AddVector(&ctl->velocity, &push_left, &ctl->velocity);
            }

            if (input->axis[PLAYER_AXIS_TURN_RIGHT] > 0.4f) {
                sceVu0ScaleVector(&push_right_turn, &ctl->body->m.m[0],
                        -0.5f * (100.0f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f)));
                sceVu0AddVector(&ctl->velocity, &push_right_turn, &ctl->velocity);
            }

            if (input->axis[PLAYER_AXIS_TURN_LEFT] > 0.4f) {
                sceVu0ScaleVector(&push_left_turn, &ctl->body->m.m[0],
                        0.5f * (100.0f * (ctl->status->status[STATUS_HOBBLED] ? 0.5f : 1.0f)));
                sceVu0AddVector(&ctl->velocity, &push_left_turn, &ctl->velocity);
            }
        }
    }

    if (ctl->probe_hit.group_counts != 0 && ctl->probe_hit.vertex->kind == COLL_VERTEX_WALL) {
        type = ctl->probe_hit.vertex->type;
        if (type == 12 || type == 13) {
            player_climb_dist = player_climb_dist + fabsf(ctl->velocity.y);
            if (player_climb_dist > 10000.0f) {
                player_climb_dist -= 10000.0f;
                if (fabsf(ctl->velocity.y) > 100.0f) {
                    Player_PlayFootstepSe(type, 1);
                }
            }
        }
    }

    ctl->air_time = 0;
}

static void Player_MapControls(Actor *actor, PlayerInput *input) {
    ActorCtl *ctl;
    u8 control_type;
    u16 bt;
    u32 mask;
    f32 v;

    ctl = &actor->body->ctl;
    control_type = Option_GetControlType();
#define CL(x)       \
    if ((x) > 1.0f) \
    (x) = 1.0f
#define AX(g, n, p)    \
    v = (g);           \
    if (v < 0.0f)      \
        (n) = -v;      \
    else if (v > 0.0f) \
    (p) = v
#define BT(a, b, c, d)           \
    bt = input_ports[0].buttons; \
    if (bt & PAD_L1)             \
        (a) = 1.0f;              \
    else if (bt & PAD_R1)        \
        (b) = 1.0f;              \
    bt = input_ports[0].buttons; \
    if (bt & PAD_L2)             \
        (c) = 1.0f;              \
    else if (bt & PAD_R2)        \
    (d) = 1.0f
    switch (control_type % CONTROL_TYPE_COUNT) {
    case CONTROL_TYPE_1:
        input->axis[PLAYER_AXIS_FORWARD] = 7.0f * input_ports[0].pressure[2];
        input->axis[PLAYER_AXIS_BACK] = 7.0f * input_ports[0].pressure[3];
        CL(input->axis[PLAYER_AXIS_FORWARD]);
        CL(input->axis[PLAYER_AXIS_BACK]);
        AX(input_ports[0].left_y, input->axis[PLAYER_AXIS_FORWARD], input->axis[PLAYER_AXIS_BACK]);
        input->axis[PLAYER_AXIS_TURN_LEFT] = 5.0f * input_ports[0].pressure[1];
        input->axis[PLAYER_AXIS_TURN_RIGHT] = 5.0f * input_ports[0].pressure[0];
        CL(input->axis[PLAYER_AXIS_TURN_LEFT]);
        CL(input->axis[PLAYER_AXIS_TURN_RIGHT]);
        AX(input_ports[0].left_x, input->axis[PLAYER_AXIS_TURN_LEFT],
                input->axis[PLAYER_AXIS_TURN_RIGHT]);
        input->axis[PLAYER_AXIS_STRAFE_LEFT] = input_ports[0].pressure[8];
        input->axis[PLAYER_AXIS_STRAFE_RIGHT] = input_ports[0].pressure[9];
        input->axis[PLAYER_AXIS_LOOK_UP] = input_ports[0].pressure[10];
        input->axis[PLAYER_AXIS_LOOK_DOWN] = input_ports[0].pressure[11];
        AX(input_ports[0].right_x, input->axis[PLAYER_AXIS_ATTACK_LEFT],
                input->axis[PLAYER_AXIS_ATTACK_RIGHT]);
        AX(input_ports[0].right_y, input->axis[PLAYER_AXIS_ATTACK_UP],
                input->axis[PLAYER_AXIS_ATTACK_DOWN]);
        break;
    case CONTROL_TYPE_2:
        input->axis[PLAYER_AXIS_FORWARD] = 7.0f * input_ports[0].pressure[2];
        input->axis[PLAYER_AXIS_BACK] = 7.0f * input_ports[0].pressure[3];
        CL(input->axis[PLAYER_AXIS_FORWARD]);
        CL(input->axis[PLAYER_AXIS_BACK]);
        AX(input_ports[0].left_y, input->axis[PLAYER_AXIS_FORWARD], input->axis[PLAYER_AXIS_BACK]);
        input->axis[PLAYER_AXIS_TURN_LEFT] = 3.0f * input_ports[0].pressure[8];
        input->axis[PLAYER_AXIS_TURN_RIGHT] = 3.0f * input_ports[0].pressure[9];
        CL(input->axis[PLAYER_AXIS_TURN_LEFT]);
        CL(input->axis[PLAYER_AXIS_TURN_RIGHT]);
        input->axis[PLAYER_AXIS_STRAFE_LEFT] = 3.0f * input_ports[0].pressure[1];
        input->axis[PLAYER_AXIS_STRAFE_RIGHT] = 3.0f * input_ports[0].pressure[0];
        CL(input->axis[PLAYER_AXIS_STRAFE_LEFT]);
        CL(input->axis[PLAYER_AXIS_STRAFE_RIGHT]);
        AX(input_ports[0].left_x, input->axis[PLAYER_AXIS_STRAFE_LEFT],
                input->axis[PLAYER_AXIS_STRAFE_RIGHT]);
        input->axis[PLAYER_AXIS_LOOK_UP] = input_ports[0].pressure[10];
        input->axis[PLAYER_AXIS_LOOK_DOWN] = input_ports[0].pressure[11];
        AX(input_ports[0].right_x, input->axis[PLAYER_AXIS_ATTACK_LEFT],
                input->axis[PLAYER_AXIS_ATTACK_RIGHT]);
        AX(input_ports[0].right_y, input->axis[PLAYER_AXIS_ATTACK_UP],
                input->axis[PLAYER_AXIS_ATTACK_DOWN]);
        break;
    case CONTROL_TYPE_3:
    case CONTROL_TYPE_3_REVERSE:
        input->axis[PLAYER_AXIS_FORWARD] = 7.0f * input_ports[0].pressure[2];
        input->axis[PLAYER_AXIS_BACK] = 7.0f * input_ports[0].pressure[3];
        CL(input->axis[PLAYER_AXIS_FORWARD]);
        CL(input->axis[PLAYER_AXIS_BACK]);
        AX(input_ports[0].left_y, input->axis[PLAYER_AXIS_FORWARD], input->axis[PLAYER_AXIS_BACK]);
        input->axis[PLAYER_AXIS_TURN_LEFT] = 5.0f * input_ports[0].pressure[1];
        input->axis[PLAYER_AXIS_TURN_RIGHT] = 5.0f * input_ports[0].pressure[0];
        CL(input->axis[PLAYER_AXIS_TURN_LEFT]);
        CL(input->axis[PLAYER_AXIS_TURN_RIGHT]);
        AX(input_ports[0].left_x, input->axis[PLAYER_AXIS_TURN_LEFT],
                input->axis[PLAYER_AXIS_TURN_RIGHT]);
        AX(input_ports[0].right_x, input->axis[PLAYER_AXIS_STRAFE_LEFT],
                input->axis[PLAYER_AXIS_STRAFE_RIGHT]);
        if (control_type == 2) {
            AX(input_ports[0].right_y, input->axis[PLAYER_AXIS_LOOK_UP],
                    input->axis[PLAYER_AXIS_LOOK_DOWN]);
        } else {
            AX(input_ports[0].right_y, input->axis[PLAYER_AXIS_LOOK_DOWN],
                    input->axis[PLAYER_AXIS_LOOK_UP]);
        }

        BT(input->axis[PLAYER_AXIS_ATTACK_RIGHT], input->axis[PLAYER_AXIS_ATTACK_LEFT],
                input->axis[PLAYER_AXIS_ATTACK_UP], input->axis[PLAYER_AXIS_ATTACK_DOWN]);
        break;
    case CONTROL_TYPE_4:
    case CONTROL_TYPE_4_REVERSE:
        input->axis[PLAYER_AXIS_FORWARD] = 7.0f * input_ports[0].pressure[2];
        input->axis[PLAYER_AXIS_BACK] = 7.0f * input_ports[0].pressure[3];
        CL(input->axis[PLAYER_AXIS_FORWARD]);
        CL(input->axis[PLAYER_AXIS_BACK]);
        AX(input_ports[0].left_y, input->axis[PLAYER_AXIS_FORWARD], input->axis[PLAYER_AXIS_BACK]);
        AX(input_ports[0].right_x, input->axis[PLAYER_AXIS_TURN_LEFT],
                input->axis[PLAYER_AXIS_TURN_RIGHT]);
        input->axis[PLAYER_AXIS_STRAFE_LEFT] = 3.0f * input_ports[0].pressure[1];
        input->axis[PLAYER_AXIS_STRAFE_RIGHT] = 3.0f * input_ports[0].pressure[0];
        CL(input->axis[PLAYER_AXIS_STRAFE_LEFT]);
        CL(input->axis[PLAYER_AXIS_STRAFE_RIGHT]);
        AX(input_ports[0].left_x, input->axis[PLAYER_AXIS_STRAFE_LEFT],
                input->axis[PLAYER_AXIS_STRAFE_RIGHT]);
        if (control_type == 4) {
            AX(input_ports[0].right_y, input->axis[PLAYER_AXIS_LOOK_UP],
                    input->axis[PLAYER_AXIS_LOOK_DOWN]);
        } else {
            AX(input_ports[0].right_y, input->axis[PLAYER_AXIS_LOOK_DOWN],
                    input->axis[PLAYER_AXIS_LOOK_UP]);
        }

        BT(input->axis[PLAYER_AXIS_ATTACK_RIGHT], input->axis[PLAYER_AXIS_ATTACK_LEFT],
                input->axis[PLAYER_AXIS_ATTACK_UP], input->axis[PLAYER_AXIS_ATTACK_DOWN]);
        break;
    }

    input->pressed = input_ports[0].pressed;
    input->held = input_ports[0].buttons;
    if (PlayerData_GetStatusLevel(STATUS_PARALYZE)) {
        memset(input->axis, 0, sizeof(input->axis));
        mask = PAD_TRIANGLE | PAD_SQUARE;
        if (ctl->pickup_reach == 0) {
            mask |= PAD_CIRCLE;
        }

        input->pressed &= ~mask;
        input->held &= ~mask;
    }

    if (PlayerData_GetStatusLevel(STATUS_SEAL)) {
        input->pressed &= ~PAD_SQUARE;
        input->held &= ~PAD_SQUARE;
    }
}

void PlayerProc_Collide(Actor *actor) {
    ActorCtl *ctl;
    s32 close;
    s32 hit;
    s32 i1;
    MapObjArea ***q1;
    s32 j2;
    MapObjArea *n2;
    MapObjArea ***q2;
    s32 i2;
    MapObjArea ***q3;
    s32 i3;
    MapObjArea *n4;
    MapObjArea ***q4;
    s32 i4;
    s32 j4;
    f32 dist;
    f32 step;
    f32 end;
    Vec offset;
    Vec dir;

    ctl = &actor->body->ctl;
    if (player_map_area == map_areas[0]) {
        player_area_slot = 0;
    }

    if (player_map_area == map_areas[1]) {
        player_area_slot = 1;
    }

    memset(&ctl->probe_hit, 0, sizeof(ctl->probe_hit));
    close = 0;
    sceVu0SubVector(&dir, &ctl->pos, &ctl->body->prev_pos);
    sceVu0Normalize(&dir, &dir);
    if (Vec_DistXZ(&ctl->pos, &ctl->body->prev_pos) < 20.0f && !ctl->on_ground) {
        close = 1;
    }

    dist = Vec_DistB(&ctl->pos, &ctl->body->prev_pos);
    if (close) {
        step = dist;
    } else {
        step = 20.0f;
    }

    for (end = 20.0f + dist; step < end; step += 20.0f) {
        if (!(step <= dist)) {
            step = dist;
        }

        sceVu0ScaleVector(&offset, &dir, step);
        sceVu0AddVector(&ctl->probe, &ctl->body->prev_pos, &offset);
        ctl->probe.y = ctl->probe.y + 220.0f;
        ctl->probe.y = ctl->probe.y - 100.0f;
        ctl->probe.w = 100.0f;
        hit = 0;
        for (i1 = 0, q1 = map_areas; i1 < 2; i1++, q1++) {
            if (*q1 != 0 && **q1 != 0 &&
                    MapColl_SphereCastAll(**q1, &ctl->probe_hit, &ctl->probe, 3, 0)) {
                hit = 1;
            }
        }

        for (i2 = 0, q2 = map_areas; i2 < 2; i2++, q2++) {
            if (*q2 != 0 && (n2 = **q2) != 0) {
                for (j2 = 0; j2 < n2->entry_count; j2++) {
                    if (MapColl_SphereCast(n2, &ctl->probe_hit, &ctl->probe, j2, 3, 0)) {
                        hit = 1;
                    }
                }
            }
        }

        if (hit) {
            break;
        }
    }

    if (ctl->probe_hit.group_counts) {
        sceVu0ScaleVector(&ctl->ground_ray.start, &ctl->probe_hit.contact[1], 100.0f);
        sceVu0AddVector(&ctl->ground_ray.start, &ctl->ground_ray.start, &ctl->probe_hit.contact[0]);
        ctl->ground_ray.start.w = 1.0f;
        sceVu0CopyVector(&ctl->ground_ray.end, &ctl->ground_ray.start);
        ctl->ground_ray.start.y = ctl->base->prev_pos.y;
        ctl->ground_ray.start.y = ctl->ground_ray.start.y + 220.0f;
        ctl->ground_ray.start.y = ctl->ground_ray.start.y - 80.0f;
        ctl->ground_ray.end.y = ctl->ground_ray.end.y + 103.0f;
    } else {
        sceVu0CopyVector(&ctl->ground_ray.start, &ctl->pos);
        ctl->ground_ray.start.w = 1.0f;
        sceVu0CopyVector(&ctl->ground_ray.end, &ctl->pos);
        ctl->ground_ray.end.w = 1.0f;
        ctl->ground_ray.start.y = ctl->base->prev_pos.y;
        ctl->ground_ray.start.y = ctl->ground_ray.start.y + 220.0f;
        ctl->ground_ray.start.y = ctl->ground_ray.start.y - 80.0f;
        ctl->ground_ray.end.y = ctl->ground_ray.end.y + 223.0f;
    }

    memset(&ctl->ground_hit, 0, sizeof(ctl->ground_hit));
    for (i3 = 0, q3 = map_areas; i3 < 2; i3++, q3++) {
        if (*q3 != 0 && **q3 != 0) {
            MapColl_CapsuleCastAll(**q3, &ctl->ground_hit, &ctl->ground_ray.start, 4, 0);
        }
    }

    for (i4 = 0, q4 = map_areas; i4 < 2; i4++, q4++) {
        if (*q4 != 0 && (n4 = **q4) != 0) {
            for (j4 = 0; j4 < n4->entry_count; j4++) {
                MapColl_CapsuleCast(n4, &ctl->ground_hit, &ctl->ground_ray.start, j4, 4, 0);
            }
        }
    }
}

void PlayerProc_MotionEvent(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev, f32 t,
        MdlMotionParam *params, s32 starting) {
    ActorCtl *ctl = Player_ActorCtlInline();
    s8 *sfx;
    Vec pos;

    if (ctl != NULL) {
        switch (ev->kind) {
        case MDL_EVENT_SOUND:
            if (starting != 0) {
                Attack_PlaySe(inst, bone, ev, params, starting);
            }

            break;
        case MDL_EVENT_EFFECT:
            if (starting != 0) {
                sfx = Attack_SpawnSfx(inst, (MdlRes **)player_actor->sfx_list, motion, t, bone, ev,
                        params, starting);
                if (sfx != 0) {
                    Sfx_SetOwner(sfx, player_actor);
                }
            }

            break;
        case MDL_EVENT_ATTACK:
            Combat_UpdateAttackWrap(inst, motion, bone, ev, params, starting);
            if (ctl->weapon_type != WEAPON_NONE) {
                ActorCtl *ctl2 = Player_ActorCtlInline();

                if (ctl2 != NULL) {
                    sceVu0CopyVector(&pos, &ctl2->pos);
                }

                pos.y += 220.0f;
                MapObj_TriggerBySwing(&pos.x, &ctl->body->rot.x, 300.0f, 500.0f);
            }

            ctl->hit_event = 1;
            break;
        case MDL_EVENT_FLAGS:
            break;
        }
    }
}

void PlayerProc_Animate(Actor *actor, f32 dt) {
    Mtx pitch_mtx;
    Mtx bob_mtx;
    ActorCtl *ctl;
    s32 coin;
    f32 lim;
    MdlRes **model;

    ctl = &actor->body->ctl;
    model = ctl->model;
    ctl->attacking = 0;
    ctl->reloading = 0;
    ctl->hit_event = 0;
    if (ctl->motion_ended < 2) {
        lim = Mdl_GetMotionLength(*model, ctl->inst->motion);
        ctl->inst->prev_frame = ctl->inst->frame;
        if (ctl->motion_reverse) {
            ctl->inst->frame -= dt * ctl->inst->speed;
            if (ctl->motion_loop) {
                if (ctl->inst->frame < 0.0f) {
                    do {
                        ctl->inst->frame += lim;
                    } while (ctl->inst->frame < 0.0f);
                }
            } else if (ctl->inst->frame < 0.0f) {
                ctl->inst->frame = 0.0f;
                ctl->motion_ended++;
            }
        } else {
            ctl->inst->frame += dt * ctl->inst->speed;
            if (ctl->motion_loop) {
                while (ctl->inst->frame > lim) {
                    ctl->inst->frame -= lim;
                }
            } else if (!(ctl->inst->frame <= lim)) {
                ctl->inst->frame = lim;
                ctl->motion_ended++;
            }
        }
    }

    if (ItemType_IsFullAuto(ctl->weapon_type) && ctl->arm_state == PLAYER_ARM_ATTACK) {
        coin = rand() % 2;
        ctl->recoil_x = coin * -(rand() % 2);
        coin = rand() % 2;
        ctl->recoil_y = coin * -(rand() % 2);
    }

    Mdl_AnimateAll(ctl->inst, ctl->inst->motion, ctl->inst->frame);
    ctl->frame->bones[2].base.m[3].y += 25.0f;
    ctl->frame->bones[2].base.m[3].z += -5.0f;
    ctl->frame->bones[2].base.m[3].x += ctl->recoil_x;
    ctl->frame->bones[2].base.m[3].y += ctl->recoil_y;
    sceVu0RotMatrixX(&pitch_mtx, &mtx_identity, WRAP(WRAP(-1.0f * ctl->body->prev_rot.x)));
    pitch_mtx.m[3].w = 1.0f;
    sceVu0CopyMatrix(&bob_mtx, &mtx_identity);
    if (Option_GetMoveEffect()) {
        if (ctl->running) {
            bob_mtx.m[3].y += 2.0f * ctl->bob;
        } else {
            bob_mtx.m[3].y += ctl->bob;
        }
    }

    if (ctl->status->flags.f.left_hand) {
        ctl->frame->bones[2].base.m[0].x *= -1.0f;
    }

    sceVu0MulMatrix(&ctl->frame->bones[2].base, &pitch_mtx, &ctl->frame->bones[2].base);
    sceVu0MulMatrix(&ctl->frame->bones[2].base, &bob_mtx, &ctl->frame->bones[2].base);
    sceVu0CopyMatrix(&ctl->frame->bones[1].base, &ctl->body->m);
    Mdl_UpdateBoneMatricesCur(ctl->inst, &mtx_identity);
    if (ItemType_GetRangedKind(ctl->weapon_type)) {
        if (ItemType_IsBow(ctl->weapon_type)) {
            Player_UpdateBowState(actor);
        } else {
            Player_UpdateGunState(actor);
        }
    } else {
        Player_UpdateMeleeState(actor);
    }

    if (ctl->hand_switch && ctl->arm_state == PLAYER_ARM_IDLE) {
        ctl->status->flags.f.left_hand ^= 1;
        ctl->hand_switch = 0;
        ctl->attack_input_guard = 1;
        ctl->aim_timer = 0;
        ctl->attack_input = 0;
        ctl->attack_kind = 0;
        ctl->last_attack_kind = 0;
        ctl->motion_row = 0;
        Player_PlayNullSe();
        Snd_CancelHandBank();
        Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
        Player_SetupAttackGauge(ctl, 1);
        Hud_ClearPipFades();
    }
}

void Player_UpdateArmBones(Actor *actor) {
    ActorCtl *ctl;
    s32 i;
    MdlFrame *frame;
    MdlInst *inst;
    Obj3D *obj;
    MdlInst **mdl;
    s32 zero;
    Mtx mirror;

    ctl = &actor->body->ctl;
    obj = actor->body->ctl.weapon_r_obj;
    if (obj != NULL) {
        if (Item_GetType(obj->item_id) == WEAPON_BOW ||
                Item_GetType(obj->item_id) == WEAPON_SNIPER_RIFLE) {
            sceVu0CopyMatrix(&obj->m, &ctl->frame->bones[16].m);
        } else {
            sceVu0CopyMatrix(&obj->m, &ctl->frame->bones[30].m);
        }
    }

    obj = ctl->weapon_l_obj;
    if (obj != NULL) {
        if (ctl->weapon_type == WEAPON_PISTOL || ctl->weapon_type == WEAPON_FLINTLOCK) {
            sceVu0CopyMatrix(&mirror, &mtx_identity);
            mirror.m[0].x = -1.0f;
            sceVu0MulMatrix(&obj->m, &ctl->frame->bones[30].m, &mirror);
        } else {
            sceVu0CopyMatrix(&obj->m, &ctl->frame->bones[30].m);
        }
    }

    obj = ctl->arms_obj;
    if (obj != NULL) {
        mdl = obj->mdl;
        if (mdl != NULL) {
            inst = *mdl;
            frame = Mdl_GetFrameData(mdl);
            zero = 0;
            i = 0;
            if (i < (*inst->res)->mesh_count) {
                do {
                    sceVu0CopyMatrix(&frame->bones[i].m, &ctl->frame->bones[i].m);
                    frame->bones[i].flags.tree_hidden = zero;
                    frame->bones[i].flags.unk_0_2 = zero;
                    i++;
                } while (i < (*inst->res)->mesh_count);
            }

            inst->no_cull = 1;
        }
    }
}

static void Player_UpdateGunState(Actor *actor) {
    ActorCtl *ctl = Player_GetCtlInline();

    if (ctl == NULL) {
        return;
    }

    switch (ctl->arm_state) {
    case PLAYER_ARM_IDLE:
        break;
    case PLAYER_ARM_RAISE:
        if (ctl->hurt) {
            {
                if (ctl->weapon_type == WEAPON_PANZERFAUST) {
                    Player_StartGunMotion(PLAYER_GUN_MOTION_HIT_RESET);
                } else {
                    Player_StartGunMotion(PLAYER_GUN_MOTION_HIT_CANCEL);
                }
            }
            if (ctl && ctl) {
            } /* scheduling barrier: keeps the b-to-b hop */

        } else if (ctl->hand_switch) {
            Player_StartGunMotion(PLAYER_GUN_MOTION_SWITCH_CANCEL);
        } else if (ctl->motion_ended) {
            Player_StartGunMotion(PLAYER_GUN_MOTION_AIM);
        }

        break;
    case PLAYER_ARM_DRAW_CANCEL:
        break;
    case PLAYER_ARM_READY:
        if (Game_GetBusy()) {
            Player_StartGunMotion(PLAYER_GUN_MOTION_LOWER);
        } else if (ctl->hurt) {
            {
                if (ctl->weapon_type == WEAPON_PANZERFAUST) {
                    Player_StartGunMotion(PLAYER_GUN_MOTION_HIT_RESET);
                } else {
                    Player_StartGunMotion(PLAYER_GUN_MOTION_LOWER);
                }
            }
            if (ctl && ctl) {
            } /* scheduling barrier: keeps the b-to-b hop */

        } else if (ctl->hand_switch) {
            Player_StartGunMotion(PLAYER_GUN_MOTION_LOWER);
        }

        break;
    case PLAYER_ARM_ATTACK:
        ctl->attacking = 1;
        if (ctl->motion_ended) {
            Equip_WearActiveWeapon();
            if (ctl->weapon_type == WEAPON_PANZERFAUST) {
                Player_StartGunMotion(PLAYER_GUN_MOTION_IDLE);
                ctl->aim_timer = 0;
            } else {
                Player_StartGunMotion(PLAYER_GUN_MOTION_AIM);
            }
        }

        break;
    case PLAYER_ARM_RELOAD:
        ctl->reloading = 1;
        if (ctl->motion_ended) {
            Player_StartGunMotion(PLAYER_GUN_MOTION_AIM);
        }

        break;
    case PLAYER_ARM_LOWER:
        if (ctl->motion_ended) {
            Player_StartGunMotion(PLAYER_GUN_MOTION_IDLE);
        }

        break;
    case PLAYER_ARM_INTERRUPTED:
        if (ctl->motion_ended) {
            Player_StartGunMotion(PLAYER_GUN_MOTION_IDLE);
        }

        break;
    }
}

static void Player_UpdateBowState(Actor *actor) {
    ActorCtl *ctl = Player_GetCtlInline();

    if (ctl != NULL) {
        switch (ctl->arm_state) {
        case PLAYER_ARM_IDLE:
            break;
        case PLAYER_ARM_RAISE:
            if (ctl->hurt) {
                Player_StartBowMotion(PLAYER_BOW_MOTION_DRAW_CANCEL);
            } else if (ctl->hand_switch) {
                Player_StartBowMotion(PLAYER_BOW_MOTION_DRAW_CANCEL);
            } else if (ctl->motion_ended) {
                Player_StartBowMotion(PLAYER_BOW_MOTION_HOLD);
            }

            break;
        case PLAYER_ARM_DRAW_CANCEL:
            if (ctl->motion_ended) {
                Player_StartBowMotion(PLAYER_BOW_MOTION_IDLE);
            }

            break;
        case PLAYER_ARM_READY:
            if (Game_GetBusy()) {
                Player_StartBowMotion(PLAYER_BOW_MOTION_LOWER);
            } else if (ctl->hurt) {
                Player_StartBowMotion(PLAYER_BOW_MOTION_LOWER);
            } else if (ctl->hand_switch) {
                Player_StartBowMotion(PLAYER_BOW_MOTION_LOWER);
            }

            break;
        case PLAYER_ARM_ATTACK:
            ctl->attacking = 1;
            if (ctl->motion_ended) {
                Equip_WearActiveWeapon();
                Player_StartBowMotion(PLAYER_BOW_MOTION_IDLE);
            }

            break;
        case PLAYER_ARM_RELOAD:
            break;
        case PLAYER_ARM_LOWER:
            if (ctl->motion_ended) {
                Player_StartBowMotion(PLAYER_BOW_MOTION_IDLE);
            }

            break;
        case PLAYER_ARM_INTERRUPTED:
            if (ctl->motion_ended) {
                Player_StartBowMotion(PLAYER_BOW_MOTION_IDLE);
            }

            break;
        }
    }
}

static void Player_UpdateMeleeState(Actor *actor) {
    ActorBody *body;
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        body = player_actor->body;
        if (body == 0) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl != NULL) {
        switch (ctl->arm_state) {
        case PLAYER_ARM_ATTACK:
            if (ctl->bounced) {
                Player_StartMeleeMotion(PLAYER_MELEE_MOTION_RECOIL);
                ctl->bounced = 0;

                return;
            }

            ctl->last_attack_kind = ctl->attack_kind;
            ctl->attacking = 1;
            if (ctl->motion_ended) {
                Player_StartMeleeMotion(PLAYER_MELEE_MOTION_IDLE);
            }

            break;
        case PLAYER_ARM_RECOIL:
            if (ctl->motion_ended) {
                Player_StartMeleeMotion(PLAYER_MELEE_MOTION_IDLE);
            }

            break;
        }
    }
}

#define SEL(p) ((p)->status->flags.f.left_hand ? (p)->weapon_l_obj : (p)->weapon_r_obj)

static void Player_StartGunMotion(u8 motion) {
    ActorCtl *ctl;
    u16 motion_id;
    s32 flags;
    f32 blend;
    f32 frame;
    f32 speed;
    Obj3D *obj;

    ctl = Player_GetCtlInline();
    flags = 0;
    blend = 0.0f;
    frame = blend;
    speed = 1.0f;
    if (ctl != NULL) {
        motion_id = ctl->weapon_type * 100;
        switch (motion) {
        case PLAYER_GUN_MOTION_IDLE:
            ctl->motion_row = 0;
            ctl->attack_kind = 0;
            motion_id = 0;
            ctl->arm_state = PLAYER_ARM_IDLE;
            ctl->aim_timer = 0;
            flags = 2;
            ItemObj_SetRotation(SEL(ctl), 0);
            break;
        case PLAYER_GUN_MOTION_RAISE:
            ctl->motion_row = 2;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_RAISE;
            ItemObj_SetAnim(SEL(ctl), 2);
            break;
        case PLAYER_GUN_MOTION_SWITCH_CANCEL:
            ctl->motion_row = 2;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_INTERRUPTED;
            ctl->aim_timer = 0;
            flags = 4;
            frame = ctl->inst->frame;
            ItemObj_SetRotation(SEL(ctl), 0);
            break;
        case PLAYER_GUN_MOTION_AIM:
            ctl->motion_row = 0;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_READY;
            flags = 2;
            ItemObj_SetRotation(SEL(ctl), 0);
            break;
        case PLAYER_GUN_MOTION_FIRE:
            ctl->motion_row = 1;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_ATTACK;
            ItemObj_SetAnim(SEL(ctl), 1);
            break;
        case PLAYER_GUN_MOTION_RELOAD:
            ctl->motion_row = 4;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_RELOAD;
            if (ctl->status->flags.f.left_hand) {
                if (ctl->weapon_type == WEAPON_PISTOL) {
                    ItemObj_SetAnim(ctl->weapon_l_obj, 5);
                } else {
                    ItemObj_SetAnim(ctl->weapon_l_obj, 4);
                }
            } else {
                ItemObj_SetAnim(ctl->weapon_r_obj, 4);
            }

            break;
        case PLAYER_GUN_MOTION_LOWER:
            ctl->motion_row = 3;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_LOWER;
            ctl->aim_timer = 0;
            ItemObj_SetAnim(SEL(ctl), 3);
            break;
        case PLAYER_GUN_MOTION_HIT_CANCEL:
            ctl->motion_row = 2;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_INTERRUPTED;
            ctl->aim_timer = 0;
            flags = 4;
            frame = ctl->inst->frame;
            ItemObj_SetRotation(SEL(ctl), 0);
            break;
        case PLAYER_GUN_MOTION_HIT_RESET:
            ctl->motion_row = 0;
            frame = -1.0f;
            ctl->attack_kind = 0;
            ctl->arm_state = PLAYER_ARM_IDLE;
            ctl->aim_timer = 0;
            motion_id = 0;
            blend = 30.0f;
            speed = 2.0f;
            obj = ctl->weapon_r_obj;
            if (obj != NULL) {
                Obj3DState *obj_flags = &obj->state;

                if (!obj_flags->f.motion_done) {
                    obj_flags->f.motion_done = 1;
                }
            }

            break;
        }

        motion_id += (u16)(ctl->attack_kind + ctl->motion_row * 10);
        Player_SetArmMotion(frame, blend, motion_id, flags, speed);
    }
}

#define SEL(p) ((p)->status->flags.f.left_hand ? (p)->weapon_l_obj : (p)->weapon_r_obj)

static void Player_StartBowMotion(u8 motion) {
    ActorCtl *ctl;
    f32 blend;
    f32 frame;
    f32 speed;
    s32 item_id;
    s32 weight;
    u16 motion_id;
    f32 per_weight = 0.01f;
    s32 flags;

    ctl = Player_GetCtlInline();
    flags = 0;
    frame = blend = 0.0f;
    speed = 1.0f;
    if (ctl != NULL) {
        item_id = (s16)Equip_GetSlotItem(ctl->status->flags.f.left_hand);
        if (item_id != -1) {
            weight = Item_GetWeight(item_id);
        } else {
            weight = 0;
        }

        if (weight > 3) {
            weight += 25;
        }

        motion_id = ctl->weapon_type * 100;
        switch (motion) {
        case PLAYER_BOW_MOTION_IDLE:
            ctl->motion_row = 0;
            ctl->attack_kind = 0;
            motion_id = 0;
            ctl->arm_state = PLAYER_ARM_IDLE;
            flags = 2;
            ItemObj_SetRotation(SEL(ctl), 0);
            break;
        case PLAYER_BOW_MOTION_DRAW:
            ctl->motion_row = 2;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_RAISE;
            speed -= weight * per_weight;
            ItemObj_SetAnim(SEL(ctl), 2);
            break;
        case PLAYER_BOW_MOTION_DRAW_CANCEL:
            ctl->motion_row = 2;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_DRAW_CANCEL;
            flags = 4;
            frame = ctl->inst->frame;
            ItemObj_SetRotation(SEL(ctl), 3);
            break;
        case PLAYER_BOW_MOTION_HOLD:
            ctl->motion_row = 0;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_READY;
            flags = 2;
            ItemObj_SetRotation(SEL(ctl), 0);
            break;
        case PLAYER_BOW_MOTION_RELEASE:
            ctl->motion_row = 1;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_ATTACK;
            ItemObj_SetAnim(SEL(ctl), 1);
            break;
        case PLAYER_BOW_MOTION_LOWER:
            ctl->motion_row = 3;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_LOWER;
            ItemObj_SetAnim(SEL(ctl), 3);
            break;
        case PLAYER_BOW_MOTION_6:
            ctl->motion_row = 3;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_INTERRUPTED;
            blend = 5.0f;
            flags = 1;
            ItemObj_SetRotation(SEL(ctl), 0);
            break;
        }

        if (speed < 0.25f) {
            speed = 0.25f;
        }

        motion_id += (u16)(ctl->attack_kind + ctl->motion_row * 10);
        Player_SetArmMotion(frame, blend, motion_id, flags, speed);
    }
}

static void Player_StartMeleeMotion(u8 motion) {
    ActorCtl *ctl;
    s32 flags;
    f32 frame;
    f32 speed;
    s32 item_id;
    s32 weight;
    f32 per_weight = 0.01f;
    u16 motion_id;

    ctl = Player_GetCtlInline();
    flags = 0;
    frame = 0.0f;
    speed = 1.0f;
    if (ctl != NULL) {
        item_id = (s16)Equip_GetSlotItem(ctl->status->flags.f.left_hand);
        if (item_id != -1) {
            weight = Item_GetWeight(item_id);
        } else {
            weight = 0;
        }

        if (weight > 3) {
            weight += 25;
        }

        motion_id = ctl->weapon_type * 100;
        switch (motion) {
        case PLAYER_MELEE_MOTION_IDLE:
            ctl->motion_row = 0;
            ctl->attack_kind = 0;
            motion_id = 0;
            ctl->arm_state = PLAYER_ARM_IDLE;
            flags = 2;
            break;
        case PLAYER_MELEE_MOTION_SWING_UP:
            ctl->motion_row = 1;
            ctl->attack_kind = 3;
            ctl->arm_state = PLAYER_ARM_ATTACK;
            speed -= weight * per_weight;
            break;
        case PLAYER_MELEE_MOTION_SWING_RIGHT:
            ctl->motion_row = 1;
            if (ctl->status->flags.f.left_hand) {
                ctl->attack_kind = 2;
            } else {
                ctl->attack_kind = 4;
            }

            ctl->arm_state = PLAYER_ARM_ATTACK;
            speed -= weight * per_weight;
            break;
        case PLAYER_MELEE_MOTION_SWING_DOWN:
            ctl->motion_row = 1;
            ctl->attack_kind = 1;
            ctl->arm_state = PLAYER_ARM_ATTACK;
            speed -= weight * per_weight;
            break;
        case PLAYER_MELEE_MOTION_SWING_LEFT:
            ctl->motion_row = 1;
            if (ctl->status->flags.f.left_hand) {
                ctl->attack_kind = 4;
            } else {
                ctl->attack_kind = 2;
            }

            ctl->arm_state = PLAYER_ARM_ATTACK;
            speed -= weight * per_weight;
            break;
        case PLAYER_MELEE_MOTION_RECOIL:
            ctl->arm_state = PLAYER_ARM_RECOIL;
            flags = 4;
            frame = ctl->inst->frame;
            break;
        }

        if (speed < 0.25f) {
            speed = 0.25f;
        }

        motion_id += (u16)(ctl->attack_kind + ctl->motion_row * 10);
        Player_SetArmMotion(frame, 0.0f, motion_id, flags, speed);
    }
}

static void Player_SetArmMotion(f32 frame, f32 blend, u16 motion_idx, s32 flags, f32 speed) {
    MdlRes **model;
    ActorCtl *ctl;
    ActorMotionBits *bits;
    u8 motion;
    ActorMotion *entry;
    f32 length;

    if (player_actor == NULL) {
        ctl = NULL;
    } else if (player_actor->body == NULL) {
        ctl = NULL;
    } else {
        ctl = &player_actor->body->ctl;
    }

    if (ctl == NULL) {
        return;
    }

    model = ctl->model;
    if (model == NULL || *model == NULL) {
        return;
    }

    if ((*model)->motion_count <= 0) {
        return;
    }

    entry = &ctl->motions[motion_idx];
    motion = entry->motion;
    if (motion == 0xFF) {
        return;
    }

    bits = &entry->blend_adjust;
    Mdl_StartMotion(ctl->inst, motion, speed * (FIX7_SCALE * u2f(entry->speed_scale)),
            0.033333335f * (blend + u2f(bits->blend_in)), 0.033333335f * u2f(bits->blend_out));
    sceVu0CopyVector(&ctl->body->prev_root_pos, &vec_zero);
    if (flags & 2) {
        ctl->motion_loop = 1;
    } else {
        ctl->motion_loop = 0;
    }

    if (flags & 4) {
        ctl->motion_reverse = 1;
    } else {
        ctl->motion_reverse = 0;
    }

    length = Mdl_GetMotionLength(*model, ctl->motions[motion_idx].motion);
    if (!(flags & 1)) {
        ctl->inst->frame = frame;
        ctl->inst->prev_frame = ctl->inst->frame;
        ctl->inst->blend_frames = ctl->inst->frame;
    } else {
        ctl->inst->frame = length - frame;
        if (ctl->inst->frame < 0.0f) {
            ctl->inst->frame = 0.0f;
        }

        ctl->inst->prev_frame = ctl->inst->frame;
        ctl->inst->blend_frames = ctl->inst->frame;
    }

    ctl->motion_ended = 0;
}

u8 Player_IsHitTarget(u16 *actor) {
    ActorCtl *ctl;
    s32 i;

    ctl = Player_GetCtlInline();
    if (ctl == 0) {
        return 0;
    }

    for (i = 0; i < 8; i++) {
        if (ctl->hit_slots[i] == actor[1]) {
            return 1;
        }
    }

    return 0;
}

void Player_Nop(s8 *unused0, s32 unused1, s32 unused2, u8 unused3) {}

static inline f32 Enemy_GetMaxHpInline(Actor *actor) {
    return Enemy_GetMaxHp(actor);
}

void Player_OnHitEnemy(Actor *target, u32 damage, s32 part, u8 flag) {
    ActorCtl *ctl;
    PlayerData *pd;
    s16 *value;
    f32 unused;
    u8 effect_value;
    s32 wear;
    f32 hit_pct;
    s32 i;
    ActorBody *base;
    ActorPartDef **part_def;

    if (player_actor == NULL) {
        ctl = NULL;
    } else if ((base = player_actor->body) == NULL) {
        ctl = NULL;
    } else {
        ctl = &base->ctl;
    }

    if (ctl == NULL) {
        return;
    }

    if (ctl->weapon_type == WEAPON_NONE) {
        pd = ctl->status;
        if ((f32)pd->summary.hp / (f32)pd->summary.hp_max > 0.01f) {
            Player_ApplyDamage((s32)(0.01f * (f32)pd->summary.hp_max), 0, 0, 0);
        }
    }

    if (Player_GetEquipEffect(EFFECT_HP_ABSORB, &effect_value, 1, 1)) {
        ctl->status->summary.hp += (s16)((damage * effect_value) / 100);
        pd = ctl->status;
        value = &pd->summary.hp;
        if (pd->summary.hp_max < *value) {
            *value = pd->summary.hp_max;
        }
    }

    if (Player_GetEquipEffect(EFFECT_MP_ABSORB, &effect_value, 1, 1)) {
        ctl->status->summary.mp += (s16)((damage * effect_value) / 100);
        pd = ctl->status;
        value = &pd->summary.mp;
        if (pd->summary.mp_max < *value) {
            *value = pd->summary.mp_max;
        }
    }

    if (ItemType_GetRangedKind(ctl->weapon_type) == WEAPON_RANGED_NONE) {
        if (Enemy_IsDead(target)) {
            wear = 1;
        } else {
            hit_pct = 100.0f * u2f(damage) / Enemy_GetMaxHpInline(target);
            if (!(hit_pct < 30.0f)) {
                wear = 2;
            } else {
                wear = 4;
            }
        }

        if (flag) {
            wear = 8;
        }

        part_def = (ActorPartDef **)((u8 *)target + 0x4B4) + (u8)part;
        Equip_WearWeaponOnHit(wear, (*part_def)->material);
        Player_PlayHitEnemySe(ctl->attack_kind, (*part_def)->material);
    }

    ctl = Player_GetCtlInlineB();
    if (ctl == NULL) {
        return;
    }

    for (i = 0; i < 8; i++) {
        if (ctl->hit_slots[i] == 0xFFFF) {
            ctl->hit_slots[i] = target->slot;

            return;
        }
    }
}

void Player_OnHitObject(CollHit *coll_hit, Attack *attack) {
    s32 material;
    ActorBody *body;
    s32 wear;
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        body = player_actor->body;
        if (body == 0) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl != NULL) {
        ctl->bounced = 1;
        if (coll_hit->entry != 0) {
            if (MapObj_Hit(attack, coll_hit) != 0) {
                wear = 1;
                ctl->bounced = 0;
            } else {
                wear = 8;
            }

            material = MapObj_GetMaterial(coll_hit->object, coll_hit->entry);
            Equip_WearWeaponOnHit(wear, material);
        } else {
            material = 2;
        }

        if (ctl->bounced) {
            Player_PlayHitObjectSe(ctl->attack_kind, material);
        }
    }
}

s32 Player_TraceAttack(ActorPart *part, Attack *attack) {
    CollHit coll_hit;
    CollSegment ray;
    MapObjArea *area;
    s32 j;
    s32 i;
    MapObjArea ***area_it;
    MapObjArea ***area_it2;

    Coll_ClosestPointB(&ray.p, &part->prev_attack_seg[0], &part->attack_seg[0]);
    for (i = 0, area_it = map_areas; i < 2; i++, area_it++) {
        if (*area_it != 0) {
            area = **area_it;
            if (area != 0) {
                for (j = 0; j < area->entry_count; j++) {
                    if (MapColl_RayCast(area, &coll_hit, &ray, j, 2, 1) != 0) {
                        Player_OnHitObject(&coll_hit, attack);
                    }
                }
            }
        }
    }

    ray = *(CollSegment *)&part->attack_seg[0];
    for (i = 0, area_it2 = map_areas; i < 2; i++, area_it2++) {
        if (*area_it2 != 0 && **area_it2 != 0 &&
                MapColl_RayCastAll(**area_it2, &coll_hit, &ray, 2, 1) != 0) {
            Player_OnHitObject(&coll_hit, attack);

            return 1;
        }
    }

    return 0;
}

void Player_InitAttack(Attack *attack) {
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        ActorBody *body = player_actor->body;

        if (body == NULL) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl != 0) {
        memset(attack, 0, sizeof(*attack));
        Player_CalcAttack(attack, attack->hit.inflict, ctl->attack_kind);
        attack->kind = Equip_GetMainDamageType(Equip_GetSlotItem(ctl->status->flags.f.left_hand));
    }
}

s32 Player_GetWeaponSegment(CollSegment *out) {
    CollSegment seg;
    Vec start;
    Vec end;
    ActorCtl *ctl;
    Obj3D *obj;
    Obj3DCaps *caps;
    f32 *radius_ptr;
    f32 radius;
    f32 max_pitch;
    f32 pitch;

    ctl = Player_GetCtlInline();
    if (ctl == NULL) {
        return 0;
    }

    if ((s16)Equip_GetSlotItem(ctl->status->flags.f.left_hand) == -1) {
        return 0;
    }

    if (ctl->status->flags.f.left_hand) {
        obj = ctl->weapon_l_obj;
    } else {
        obj = ctl->weapon_r_obj;
    }

    if (obj != NULL && obj->mdl != NULL) {
        caps = obj->caps;
        if (caps != NULL) {
            sceVu0CopyVector(&start, &caps->capsule.p);
            sceVu0CopyVector(&end, &caps->capsule.d);
            Seg_Init(&seg, &end, &start, start.w);
            radius_ptr = &seg.d.w;
            radius = *radius_ptr;
            ctl = Player_GetCtlInline();
            if (ctl != NULL) {
                max_pitch = fabsf(-PI_OVER_3);
                pitch = fabsf(WRAP(ctl->body->prev_rot.x));
                if (!(pitch <= max_pitch)) {
                    pitch = max_pitch;
                }

                radius *= 1.0f + pitch / max_pitch;
            }

            *radius_ptr = radius;
            *out = seg;

            return 1;
        }
    }

    return 0;
}

f32 Player_ScaleByPitch(f32 value) {
    ActorCtl *ctl;
    f32 max_pitch;
    f32 pitch;

    if (player_actor == NULL) {
        ctl = NULL;
    } else if (player_actor->body == NULL) {
        ctl = NULL;
    } else {
        ctl = &player_actor->body->ctl;
    }

    if (ctl) {
        max_pitch = fabsf(-PI_OVER_3);
        pitch = fabsf(WRAP(ctl->body->prev_rot.x));
        if (!(pitch <= max_pitch)) {
            pitch = max_pitch;
        }

        value *= 1.0f + pitch / max_pitch;
    }

    return value;
}

static inline s32 Player_CalcHitDamageInline(Attack *attack, s32 hp_percent) {
    ActorCtl *ctl;
    s32 damage;
    PlayerData *pd;
    u16 stats[8];
    ActorBody *base;

    if (player_actor == NULL) {
        ctl = NULL;
    } else if ((base = player_actor->body) == NULL) {
        ctl = NULL;
    } else {
        ctl = &base->ctl;
    }

    damage = 0;
    if (ctl == NULL) {
        return damage;
    }

    if (hp_percent) {
        pd = ctl->status;
        damage = pd->summary.hp_max / 100;
        if (damage < pd->summary.hp) {
            damage = pd->summary.hp - damage;
        }

        return damage;
    }

    stats[1] = ctl->stats[1] / 5;
    stats[2] = ctl->stats[2] / 5;
    stats[3] = ctl->stats[3] / 5;
    stats[5] = ctl->stats[5] / 5;
    stats[6] = ctl->stats[6] / 5;
    stats[7] = ctl->stats[7] / 5;

    return Combat_SumDamage(attack->hit.damage, stats);
}

s32 Player_TakeMagicHit(Attack *attack) {
    ActorCtl *unused_ctl;
    s32 damage;
    PlayerData *unused_pd;
    u16 unused_buf[8];
    u8 reduction;
    s32 hp_percent;

    if (Player_GetCtlInlineB() == NULL) {
        return 0;
    }

    if (!attack->no_damage) {
        hp_percent = attack->hp_percent;
        damage = Player_CalcHitDamageInline(attack, hp_percent);
        if (!attack->hp_percent && Player_GetEquipEffect(EFFECT_MAGIC_GUARD, &reduction, 0, 1)) {
            damage -= damage * reduction / 100;
            if (damage < 0) {
                damage = 0;
            }
        }
    } else {
        damage = 9999;
    }

    Equip_WearArmor(damage, attack->hit.damage[4], 0, attack->part);
    Player_RollStatusEffect(attack->hit.inflict);
    Player_ApplyDamage(damage, 1, 1, 1);

    return damage;
}

static inline s32 Player_CalcHitDamageInlineB(Attack *attack, s32 hp_percent) {
    ActorCtl *ctl;
    s32 damage;
    u16 stats[8];
    PlayerData *pd;
    ActorBody *base;

    if (player_actor == NULL) {
        ctl = NULL;
    } else if ((base = player_actor->body) == NULL) {
        ctl = NULL;
    } else {
        ctl = &base->ctl;
    }

    damage = 0;
    if (ctl == NULL) {
        return damage;
    }

    if (hp_percent) {
        pd = ctl->status;
        damage = pd->summary.hp_max / 100;
        if (damage < pd->summary.hp) {
            damage = pd->summary.hp - damage;
        }

        return damage;
    }

    stats[1] = ctl->stats[1] / 5;
    stats[2] = ctl->stats[2] / 5;
    stats[3] = ctl->stats[3] / 5;
    stats[5] = ctl->stats[5] / 5;
    stats[6] = ctl->stats[6] / 5;
    stats[7] = ctl->stats[7] / 5;
    damage = Combat_SumDamage(attack->hit.damage, stats);

    return damage;
}

s32 Player_TakePhysicalHit(Attack *attack, Actor *by) {
    s32 damage;
    u8 reduction;

    if (Player_GetCtlInlineB() == NULL) {
        return 1;
    }

    if (by == NULL) {
        return 1;
    }

    damage = Player_CalcHitDamageInlineB(attack, attack->hp_percent);
    if (!attack->hp_percent && Player_GetEquipEffect(EFFECT_PHYSICAL_GUARD, &reduction, 0, 1)) {
        damage -= damage * reduction / 100;
        if (damage < 0) {
            damage = 0;
        }
    }

    Equip_WearArmor(damage, attack->hit.damage[4], by->def->material, attack->part);
    Player_RollStatusEffect(attack->hit.inflict);
    Player_ApplyDamage(damage, 1, 1, 1);

    return 1;
}

s32 Player_ApplyDamage(s32 damage, s32 flash, s32 vibrate, s32 hurt_se) {
    ActorCtl *ctl;
    ActorCtl *ctl2;

    ctl = Player_GetCtlInlineB();
    if (ctl == NULL) {
        return 0;
    }

    if (ctl->status->summary.hp <= 0) {
        return 0;
    }

    if (Game_GetBusy()) {
        return 0;
    }

    Player_AddHp(-damage);
    ctl->hurt = 1;
    ctl->last_damage = damage;
    if (flash) {
        ctl->hurt_flash = 15;
    }

    if (vibrate) {
        Vibe_StartSmall(1.0f, damage / 100.0f, 0.0f, 1.0f, 16.0f);
        Vibe_StartLarge(1.0f, damage / 10.0f, 0.0f, 1.0f, 16.0f);
    }

    if (hurt_se) {
        Player_PlayHurtSe(damage);
    }

    if (damage * 100 / ctl->status->summary.hp_max >= 30) {
        ctl2 = Player_GetCtlInlineB();
        if (ctl2 != NULL) {
            ctl2->shake[0] = 10.0f;
            ctl2->shake[1] = 30.0f;
            ctl2->shake[2] = 0.9f;
            ctl2->shake[3] = 10.0f;
            ctl2->shake_y = 0.0f;
            ctl2->shake_x = 0.0f;
        }
    }

    ctl->wall_climb = 0;
    ctl->climb_time = 0;

    return ctl->status->summary.hp;
}

s32 Player_RollStatusEffect(u32 *inflict) {
    ActorCtl *ctl;
    s32 inflicted;
    PlayerData *pd;
    u32 *status;
    s32 *immunity;
    s32 i;
    u32 level;
    f32 frames;
    f32 chance;
    ActorBody *base;

    if (player_actor == NULL) {
        ctl = NULL;
    } else if ((base = player_actor->body) == NULL) {
        ctl = NULL;
    } else {
        ctl = &base->ctl;
    }

    inflicted = 0;
    if (ctl == NULL) {
        return 0;
    }

    if (game_settings.no_status_effects) {
        return 0;
    }

    if (Player_GetEquipEffect(EFFECT_STATUS_IMMUNE, NULL, 0, 1) != 0) {
        return 0;
    }

    pd = ctl->status;
    status = pd->status;
    immunity = pd->immunity;
    for (i = 0; i <= 5; i++) {
        if (inflict[i] != 0 && immunity[i] == 0) {
            chance = (1.0f - 0.01f * (f32)ctl->resist[i]) *
                     ((1.0f - 0.0005f * (f32)(u32)ctl->stats[6]) * (f32)inflict[i]);
            if (100.0f * (RAND16_UNIT * (f32)(u32)(Rand_Next() & 0xFFFF)) <= chance) {
                level = status[i] >> 24;
                if (level < 2) {
                    frames = (1.0f - 0.0005f * (f32)(u32)ctl->stats[7]) *
                             (f32)status_durations[level][i];
                    status[i] = (u32)frames | ((level + 1) << 24);
                    inflicted = 1;
                }
            }
        }
    }

    return inflicted;
}

void Player_AddStatus(s32 status, u32 level, s32 unused) {
    PlayerData *pd;
    u32 value;

    pd = cur_player_data;
    if (status < 0 || status > 5) {
        return;
    }

    if (level == 1 || level == 2) {
        if (!game_settings.no_status_effects &&
                !Player_GetEquipEffect(EFFECT_STATUS_IMMUNE, 0, 0, 1) &&
                !Equip_IsStatusImmune(status)) {
            value = pd->status[status] >> 24;
            if (value < 2 && value < level) {
                value = status_durations[level - 1][status];
                pd->status[status] = value | (level << 24);
                pd->immunity[status] = 0;
            }
        }
    }
}

static void Camera_LookAt(Vec *target, f32 speed) {
    Vec to;
    ActorCtl *ctl;
    ActorCtl *ctl2;
    f32 angle;
    f32 delta;
    f32 dy;
    f32 *unused;

    ctl = Player_GetCtlInline();
    if (ctl == NULL) {
        return;
    }

    ctl2 = Player_GetCtlInline();
    if (ctl2 != NULL) {
        sceVu0CopyVector(&to, &ctl2->pos);
    }

    sceVu0SubVector(&to, target, &to);
    angle = Vec_YawAngle(&to);
    angle = WRAP(angle);
    ctl->body->rot.y = WRAP(ctl->body->rot.y);
    delta = ctl->body->rot.y - angle;
    if (delta > PI) {
        delta -= TWO_PI;
    }

    if (delta < -PI) {
        delta += TWO_PI;
    }

    ctl->body->rot.y = angle + delta * speed;
    ctl->body->rot.y = WRAP(ctl->body->rot.y);
    dy = to.y;
    to.y = 0.0f;
    angle = -atan2f(dy, sqrtf(sceVu0InnerProduct(&to, &to)));
    angle = WRAP(angle);
    ctl->body->rot.x = WRAP(ctl->body->rot.x);
    delta = ctl->body->rot.x - angle;
    if (delta > PI) {
        delta -= TWO_PI;
    }

    if (delta < -PI) {
        delta += TWO_PI;
    }

    ctl->body->rot.x = angle + delta * speed;
    ctl->body->rot.x = WRAP(ctl->body->rot.x);
    ctl->look_at_pending = 0;
}

void Camera_SetLookAt(Vec *target, f32 speed) {
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        ActorBody *body = player_actor->body;

        if (body == NULL) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl != NULL) {
        sceVu0CopyVector(&ctl->look_at, target);
        ctl->look_at_speed = speed;
        ctl->look_at_pending = 1;
    }
}

void Camera_StartShake(f32 amp_x, f32 amp_y, f32 decay, f32 frames) {
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        ActorBody *body = player_actor->body;

        if (body == NULL) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl != NULL) {
        ctl->shake[0] = amp_x;
        ctl->shake[1] = amp_y;
        ctl->shake[2] = decay;
        ctl->shake[3] = frames;
        ctl->shake_y = 0;
        ctl->shake_x = 0;
    }
}

void Camera_Update(Mtx *view) {
    ActorCtl *ctl;
    Mtx rot;
    Vec eye;
    Vec shake;

    ctl = Player_GetCtlInline();
    if (ctl == 0) {
        return;
    }

    sceVu0CopyMatrix(&rot, &mtx_identity);
    sceVu0RotMatrixX(&rot, &rot, ctl->fall_pitch + WRAP(ctl->body->prev_rot.x));
    sceVu0RotMatrixZ(&rot, &rot, WRAP(ctl->body->prev_rot.z));
    sceVu0RotMatrixY(&rot, &rot, WRAP(PI + ctl->body->prev_rot.y));
    sceVu0ScaleVector(&eye, &axis_y, ctl->eye_offset);
    sceVu0SubVector(&eye, &ctl->body->pos, &eye);
    if (ctl->running) {
        eye.y += 4.0f * ctl->prev_bob;
    } else {
        eye.y += 2.0f * ctl->prev_bob;
    }

    shake.x = ctl->shake_x;
    shake.y = ctl->shake_y;
    shake.w = 1.0f;
    shake.z = 0.0f;
    sceVu0ApplyMatrix(&shake, &rot, &shake);
    sceVu0AddVector(&eye, &eye, &shake);
    sceVu0CameraMatrix(view, &eye, &rot.m[2], &rot.m[1]);
    if (ItemType_IsSniperRifle(ctl->weapon_type)) {
        game_settings.fov = 75.0f * (1.0f - -0.6f * (ctl->scope_zoom / -0.17453294f));
    } else {
        game_settings.fov = 75.0f;
    }
}

void Player_Push(Vec *impulse) {
    ActorBody *body;
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = 0;
    } else {
        body = player_actor->body;
        if (body == 0) {
            ctl = 0;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl != 0) {
        sceVu0CopyVector(&ctl->impulse, impulse);
    }
}

void Player_GetPrevFootPos(Vec *out) {
    ActorCtl *ctl = Player_GetCtlInline();

    if (ctl != NULL) {
        sceVu0CopyVector(out, &ctl->body->prev_pos);
    }

    out->y += 220.0f;
}

void Player_GetPrevHeadPos(Vec *out) {
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        ActorBody *body = player_actor->body;

        if (body == NULL) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl != NULL) {
        sceVu0CopyVector(out, &ctl->body->prev_pos);
    }
}

void Player_GetFootPos(Vec *out) {
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        ActorBody *body = player_actor->body;

        if (body == NULL) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl != NULL) {
        sceVu0CopyVector(out, &ctl->pos);
    }

    out->y += 220.0f;
}

void Player_GetHeadPos(Vec *out) {
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        ActorBody *body = player_actor->body;

        if (body == NULL) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl != NULL) {
        sceVu0CopyVector(out, &ctl->pos);
    }
}

void Player_SetPosAndYaw(Vec *pos) {
    ActorCtl *ctl;
    Vec rot;

    ctl = Player_GetCtlInline();
    if (ctl == 0) {
        return;
    }

    rot.x = 0.0f;
    rot.y = WRAP(pos->w);
    rot.z = rot.w = 0.0f;
    sceVu0CopyVector(&ctl->body->pos, pos);
    sceVu0CopyVector(&ctl->body->prev_pos, pos);
    sceVu0CopyVector(&ctl->body->rot, &rot);
    sceVu0CopyVector(&ctl->body->prev_rot, &rot);
    sceVu0CopyVector(&ctl->body->velocity, &vec_zero);
}

void Player_SetStartPos(Vec *pos, Vec *rot) {
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        ActorBody *body = player_actor->body;

        if (body == NULL) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl != NULL) {
        sceVu0CopyVector(&ctl->body->pos, pos);
        sceVu0CopyVector(&ctl->body->prev_pos, pos);
        sceVu0CopyVector(&ctl->body->rot, rot);
        sceVu0CopyVector(&ctl->body->prev_rot, rot);
        sceVu0CopyVector(&ctl->body->velocity, &vec_zero);
    }
}

void Player_LoadStartPos(MapObjArea *area) {
    Vec *start;
    ActorCtl *ctl;
    Vec rot;

    if (area != NULL) {
        start = &area->sys->start_pos;
        ctl = Player_GetCtlInline();
        if (ctl != NULL) {
            rot.x = 0.0f;
            rot.y = WRAP(start->w);
            rot.w = 0.0f;
            rot.z = 0.0f;
            sceVu0CopyVector(&ctl->body->pos, start);
            sceVu0CopyVector(&ctl->body->prev_pos, start);
            sceVu0CopyVector(&ctl->body->rot, &rot);
            sceVu0CopyVector(&ctl->body->prev_rot, &rot);
            sceVu0CopyVector(&ctl->body->velocity, (&vec_zero));
        }
    }
}

void Player_StorePosition(void) {
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else if (player_actor->body == 0) {
        ctl = NULL;
    } else {
        ctl = &player_actor->body->ctl;
    }

    if (ctl != NULL) {
        cur_player_data->summary.location = player_area_id;
        if (player_map_area != NULL && *player_map_area != NULL) {
            cur_player_data->pos[0] = (s32)(ctl->pos.x - (*player_map_area)->offset.x);
            cur_player_data->pos[1] = (s32)(ctl->pos.y - (*player_map_area)->offset.y);
            cur_player_data->pos[2] = (s32)(ctl->pos.z - (*player_map_area)->offset.z);
        } else {
            cur_player_data->pos[0] = (s32)ctl->pos.x;
            cur_player_data->pos[1] = (s32)ctl->pos.y;
            cur_player_data->pos[2] = (s32)ctl->pos.z;
        }

        cur_player_data->rot[0] = (s32)(4096.0f * ctl->body->rot.x);
        cur_player_data->rot[1] = (s32)(4096.0f * ctl->body->rot.y);
    }
}

s32 Player_IsBusy(void) {
    return Game_GetBusy() != 0;
}

s16 Player_GetHp(void) {
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        ActorBody *body = player_actor->body;

        if (body == NULL) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl == NULL) {
        return 0;
    }

    return (ctl->status)->summary.hp;
}

s32 Player_IsAttacking(void) {
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        ActorBody *body = player_actor->body;

        if (body == NULL) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl == NULL) {
        return 0;
    }

    return ctl->attacking;
}

s32 Player_IsCasting(void) {
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        ActorBody *body = player_actor->body;

        if (body == NULL) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl == NULL) {
        return 0;
    }

    return ctl->spell_cast;
}

u32 Player_IsActionLocked(void) {
    ActorCtl *ctl;

    if (player_actor == NULL) {
        ctl = NULL;
    } else {
        ActorBody *body = player_actor->body;

        if (body == NULL) {
            ctl = NULL;
        } else {
            ctl = &body->ctl;
        }
    }

    if (ctl == NULL) {
        return 0;
    }

    return ctl->pickup_reach;
}

MdlLights *Player_GetLights(void) {
    return &player_lights;
}

s32 Player_GetAreaSlot(void) {
    return player_area_slot;
}

ActorCtl *Player_GetCtl(void) {
    ActorBody *body;

    if (player_actor == NULL) {
        return 0;
    }

    body = player_actor->body;
    if (body == 0) {
        return 0;
    }

    return &body->ctl;
}

PlayerData *PlayerData_Get(void) {
    return cur_player_data;
}

void PlayerData_Load(PlayerData *src) {
    memcpy(cur_player_data, src, sizeof(PlayerData));
    Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
    Player_SetupGauges(0);
}

s32 Player_Exists(void) {
    return player_actor != 0;
}

u8 Player_CopyLightPos(Vec *v) {
    if (v) {
        sceVu0CopyVector(v, &player_light_dir);
    }

    return player_light_level;
}

void Player_Destroy(void) {
    ActorCtl *ctl;

    if (player_actor != NULL) {
        ctl = &player_actor->body->ctl;
        memset(hud_splats, 0, sizeof(hud_splats));
        Tex_Release(ctl->tex[0]);
        Tex_Release(ctl->tex[1]);
        Tex_Release(ctl->scope_tex);
        Tex_Release(ctl->status_tex);
        Tex_Release(ctl->crosshair_tex);
        Pool_Free(enemy_pool, ctl->textures);
        Enemy_Destroy(Actor_GetHandle(player_actor));
        player_actor = NULL;
    }

    Player_ReleaseHeldItem();
}

void Player_InitActor(Actor *actor, f32 dt) {
    ActorCtl *ctl;
    s32 size;

    ctl = &actor->body->ctl;
    player_actor = actor;
    Enemy_UpdateModelMatrix(actor);
    actor->animate = PlayerProc_Animate;
    actor->collide = (ActorProc)PlayerProc_Collide;
    actor->update = PlayerProc_Update;
    actor->update_move = (ActorProc)PlayerProc_UpdateMove;
    actor->motion_event = (MdlMotionEventFn)PlayerProc_MotionEvent;
    actor->light_index = -1;
    ctl->body->ctl.eye_offset = 0;
    ctl->body->ctl.status = cur_player_data;
    ctl->body->ctl.weapon_r_id = -1;
    ctl->body->ctl.weapon_l_id = -1;
    ctl->weapon_type = WEAPON_NONE;
    Arc_LoadFile(FILE_PLAYER_TEX, enemy_pool, &ctl->textures, (u32 *)&size);
    ctl->scope_tex = Tex_Find(Tex_HashName("RIFLE01"), ctl->textures);
    ctl->status_tex = Tex_Find(Tex_HashName("JYO"), ctl->textures);
    ctl->tex[0] = Tex_Find(Tex_HashName("DM_09"), ctl->textures);
    ctl->tex[1] = Tex_Find(Tex_HashName("DM_10"), ctl->textures);
    ctl->crosshair_tex = Tex_Find(Tex_HashName("TEN"), ctl->textures);
    memset(hud_splats, 0, sizeof(hud_splats));
}

void Player_Respawn(void) {
    MdlInst **handle;
    MdlInst *inst;

    Enemy_Respawn(player_actor);
    handle = player_actor->body->inst;
    if ((handle != NULL) || (*handle != NULL)) {
        inst = *handle;
        inst->blend_normalize = 1;
    }

    Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
    Player_SetupGauges(1);
}

void PlayerData_InitNew(void) {
    s32 i;

    memset(cur_player_data, 0, sizeof(PlayerData));
    cur_player_data->stats[0] = 15;
    cur_player_data->stats[1] = 12;
    cur_player_data->stats[2] = 12;
    cur_player_data->stats[3] = 10;
    cur_player_data->stats[4] = 12;
    cur_player_data->stats[5] = 8;
    cur_player_data->stats[6] = 8;
    cur_player_data->stats[7] = 8;
    cur_player_data->summary.hp = 9999;
    cur_player_data->summary.mp = 9999;
    for (i = 0; i < EQUIP_SLOT_COUNT; i++) {
        cur_player_data->equip[i] = -1;
    }

    Inventory_ChangeCount(ITEM_AMMO_M1911, 4, 0);
    Inventory_Give(ITEM_M1911);
    Equip_SetSlot(EQUIP_WEAPON_R, ITEM_M1911);
}

MdlLights player_lights;
