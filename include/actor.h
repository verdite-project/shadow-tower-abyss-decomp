/* Actors: the player (id 0) and the enemies. EnemyData_Alloc allocates
 * one (0x750) and puts its handle in a slot of actor_list; the player's
 * is also player_actor. */
#ifndef ACTOR_H
#define ACTOR_H

#include "common.h"
#include "game/collision_mesh.h"
#include "game/combat.h"
#include "game/map_object_records.h"
#include "game/mdl.h"
#include "game/script.h"
#include "game/ui.h"

struct ActorBody;
struct ActorDef;
struct ActorPart;
struct Obj3D;
struct PlayerData;

typedef struct {
    u16 blend_in : 5;
    u16 blend_out : 5;
    u16 unk_A : 6;
} ActorMotionBits;

/* One entry of an actor's motion table (Actor.motions). */
typedef struct {
    u8 motion; /* passed to Mdl_GetMotionLength, compared with MdlInst.motion */
    u8 speed_scale;
    ActorMotionBits blend_adjust;
} ActorMotion;

/* Motion/collision state inside ActorBody. The player's goes on from 0x360. */
typedef struct ActorCtl {
    f32 scale[3]; /* Enemy_UpdateModelMatrix puts them on the matrix diagonal */
    MdlRes **model; /* the actor's model */
    struct ActorBody *base;
    struct ActorPart *parts;
    struct ActorBody *body; /* the same as base */
    struct ActorDef *def;
    ActorMotion *motions; /* the actor's motion table */
    MdlInst **inst_handle;
    MdlInst *inst;
    MdlFrame *frame; /* the current frame (Mdl_GetFrameData) */
    u8 pad_30[0x10];
    Vec pos;
    Vec velocity;
    Mtx orient;
    Vec root_motion;
    CollLine ground_ray;
    CollHit ground_hit;
    Vec probe; /* a sphere (w: radius) cast against the map while moving */
    Vec unk_120;
    CollHit probe_hit;
    u8 pad_170[0x110];
    Vec unk_280;
    u8 pad_290[0xD4];
    s32 unk_364;
    u8 pad_368[0x8];
    f32 eye_offset; /* Camera_Update puts the eye this far below pos along its up axis */
    f32 cast_delay;
    struct FxInstance *spell_sfx;
    f32 look_at_speed;
    f32 bob;
    f32 bob_pos;
    f32 bob_vel;
    u32 bob_phase;
    struct PlayerData *status; /* the player data (PlayerData_Get) */
    s8 attack_gauge_max; /* HUD pips: 1-3 by weapon weight + Vitality / 300, or the magazine */
    s8 magic_gauge_max; /* 1-3 by the ring's MP cost + Mind / 300 */
    s8 attack_gauge; /* filled at a rate from the weapon weight and Dexterity */
    s8 magic_gauge; /* filled at a rate from the ring's MP cost and Concentration */
    s16 attack_gauge_timer;
    s16 magic_gauge_timer;
    u32 weapon_type : 8; /* Item_GetType of the weapon in hand */
    u32 air_level_time : 4;
    u32 unk_39D_4 : 1;
    u32 pickup_put_back : 1; /* the picked item is put back, not taken */
    u32 pickup_reach : 4; /* frames of the hand moving to the item, up to 15 */
    u32 pickup_return : 4; /* frames of the hand coming back */
    u32 climb_time : 6; /* Player_UpdateClimb runs while it is non-zero */
    u32 wall_climb : 1; /* pushed up a climbable wall (types 0xC, 0xD; Player_CheckFrontWall) */
    u32 climb_off_time : 3;
    u16 free_move : 1; /* Player_UpdateFreeMove runs while it is set */
    u16 unk_3A0_1 : 6;
    u16 air_time : 6; /* frames since the ground was touched, up to 63 */
    u16 running : 1;
    u16 hurt : 1;
    u16 in_water : 1;
    u8 on_ground : 1;
    u8 look_at_pending : 1; /* Camera_SetLookAt's look_at waits for Camera_LookAt */
    u8 step_se_played : 1;
    u8 spell_cast : 1;
    u8 dead : 1;
    u8 ranged_kind : 2; /* 0 none, 1 ranged weapon, 2 sniper rifle */
    u8 unk_3A2_7 : 1;
    u8 unk_3A3;
    f32 fall_pitch;
    struct MemPoolBlock *textures; /* the texture archive Player_InitActor loads */
    u8 bubble_timer;
    s8 recoil_x;
    s8 recoil_y;
    u8 spawn_time;
    struct Texture *scope_tex;
    struct Texture *status_tex;
    s16 weapon_r_id;
    s16 weapon_l_id;
    s16 arms_id;
    u8 hurt_flash;
    u8 surface;
    struct Obj3D *weapon_r_obj;
    struct Obj3D *weapon_l_obj;
    struct Obj3D *arms_obj;
    s8 attack_input;
    s8 attack_kind;
    s8 last_attack_kind;
    s8 motion_row;
    f32 scope_zoom;
    u8 aim_timer;
    u8 arm_state;
    u8 attacking : 1;
    u8 reloading : 1;
    u8 hit_event : 1;
    u8 hand_switch : 1;
    u8 attack_input_guard
            : 1; /* set after a hand switch: the next attack press is not taken (Player_HandleMeleeInput) */
    u8 bounced : 1;
    u8 attack_held : 1;
    u8 motion_loop : 1;
    u8 motion_reverse : 1;
    u8 motion_ended : 2;
    u8 unk_3D7_3 : 5;
    u8 pad_3D8[0x8];
    u16 hit_slots[8];
    Vec impulse;
    Vec look_at;
    s32 last_damage;
    struct Obj3D *pickup_target;
    u16 weight; /* carried, in tenths */
    u16 weight_limit;
    u8 pad_41C[0x2];
    u16 death_time;
    s8 worst_status; /* Player_GetWorstStatus: the status effect to show, -1 none */
    s8 worst_status_level;
    u16 status_time;
    u8 pad_424[0x4];
    f32 move_speed;
    f32 turn_speed;
    f32 shake_x;
    f32 shake_y;
    f32 shake[4];
    struct Texture *tex[2]; /* Player_InitActor's Tex_Find results */
    struct Texture *crosshair_tex;
    f32 prev_bob;
    u8 pad_458[0x8];
    u16 stats[8]; /* the base stats with the equipment's added */
    u16 attack[8]; /* Slash, Break, Pierce, Element, Solvent, Spirit (Stats_CalcHandsAttack) */
    u32 inflict[8]; /* the status the weapons inflict */
    u32 resist[8]; /* the armour's status resist, percent */
} ActorCtl;

typedef struct ActorBody {
    Vec pos;
    Vec prev_pos;
    Vec rot; /* .y is the yaw */
    Vec prev_rot;
    Vec velocity;
    Vec scale;
    Mtx m;
    Vec prev_root_pos;
    MdlInst **inst; /* handle */
    u8 base_bone;
    u8 body_bone;
    u8 base_part;
    u8 body_part;
    u8 pad_B8[0x8];
    MapObjArea *area; /* the area MapObj_FindCollider found it in */
    MapPart *floor_part; /* the area part the ground ray hit, */
    MapObjEntry *floor_entry; /* or the placed object */
    MapObjState *floor_state; /* and its state (Actor_ProcessHitEvents) */
    Mtx floor_matrix; /* the floor object's bone matrix last frame (Enemy_GetAttachMatrix) */
    s32 prev_floor_stamp; /* floor_state->create_stamp last frame, 0 for none */
    s32 floor_stamp; /* floor_state->create_stamp, 0 for none (Enemy_GetAttachMatrix) */
    u8 pad_118[0x8];
    u16 dead : 1; /* Enemy_Kill sets it, Enemy_IsDead reads it */
    u16 look_blend_rising : 1;
    u16 effects_loaded : 8; /* bit i: effects[i] was spawned from a loaded effect */
    u16 unk_121_2 : 6;
    u8 pad_122[0x2];
    struct FxInstance *effects[8]; /* ActorDef.effects spawned (Enemy_LoadSfx) */
    u8 unk_144[0x28];
    s32 hp; /* starts as, and is kept within, the def's max_hp */
    f32 height; /* between body_bone and base_bone */
    u8 pad_174[0xC];
    ActorCtl ctl;
} ActorBody;

/* One body part; the table follows the body. */
typedef struct ActorPart {
    Vec hit_pos; /* the hit capsule's start this frame (Actor_UpdateTransform); w: its radius */
    Vec hit_axis; /* its unit axis; w: its length */
    Vec prev_hit_pos; /* hit_pos and hit_axis last frame */
    Vec prev_hit_axis;
    Vec attack_seg[2]; /* the attack segment this frame (Combat_CheckAttackHits) */
    Vec prev_attack_seg[2]; /* and last frame */
    Vec collider_start; /* .w is the radius */
    Vec collider_end;
    Vec detach_pos;
    Vec unk_B0;
    Vec detach_scale;
    Vec detach_velocity;
    Mtx detach_rot;
    Vec detach_offset;
    Vec detach_spin;
    s16 id;
    u8 unk_142[0x2];
    f32 motion_frame; /* the detached part's animation frame */
    f32 motion_speed; /* frames per second added to motion_frame */
    u8 unk_14C[0x4];
    f32 motion_weight; /* 1 draws motion_frame, 0 blends it with the part's own motion */
    u8 pad_154[0x8];
    u16 value; /* starts as the def's value */
    u8 unk_15E[0x2];
    union {
        u8 b;
        struct {
            u8 broken : 1; /* Enemy_BreakPart: no collider, no hits (and its child parts) */
            u8 shared_sfx : 1; /* sfx came from the global effect bank, not the enemy's own file */
            u8 hidden : 1; /* not drawn (broken off) */
            u8 b3 : 1;
            u8 b4 : 1;
            u8 b5 : 1;
            u8 b6 : 1;
            u8 b7 : 1;
        } f;
    } part_flags;
    u8 unk_161[0x3];
    struct FxInstance *sfx; /* the part definition's effect (Enemy_LoadSfx) */
    u8 unk_168[0x8];
} ActorPart;

/* One record of the enemy type table (EnemyType_Get; 64 bytes each):
 * the attack that spell and projectile effects started from it carry. */
typedef struct EnemyType {
    u32 unk_0;
    u32 flags; /* copied to Attack.flags */
    f32 aim_max_yaw; /* Sfx_AimMatrix's yaw and pitch limits */
    f32 aim_max_pitch;
    AttackDamage hit;
} EnemyType;

/* An actor's or a part's eight stats as a defender: Enemy_ScaleStats scales
 * them and Combat_SumDamage / Combat_CalcDamage take them as the resistance. */
typedef struct ActorStats {
    u16 stats[8]; /* 0-3 times the script's physical factor, 4-7 times the magic one */
    u16 bonus[8]; /* added to them while Actor.enemy.bonus_stats is set */
    u8 unk_20[4];
    u8 status_resist[4]; /* EnemyStatusResist: percent; 100 or more is immune */
    u8 unk_28[8];
} ActorStats;

/* When the actor notices the player (Combat_* through Enemy_GetSenses). */
typedef struct ActorSenses {
    u16 sight_range; /* with sight_angle, sight_height and a clear ray to the player */
    u16 sight_angle; /* degrees either side of the forward vector */
    u16 sight_height;
    u16 unk_6;
    u16 active_range; /* while the player attacks, casts or runs */
    u8 unk_A[6];
    u16 facing_range; /* Enemy_GetParamAngles' first value */
    u16 unk_12; /* degrees: Enemy_GetParamAngles returns its cosine */
    u16 near_range; /* always noticed within it */
    u8 unk_16[0xA];
} ActorSenses;

/* How the actor moves (Enemy_GetMoveParams). */
typedef struct ActorMoveParams {
    f32 base_visibility; /* Enemy_CalcAlpha's visibility factor with nothing revealed */
    f32 fade_time; /* seconds to fade out (Enemy_UpdateFade); 0 vanishes at once */
    f32 reveal_time; /* Enemy_GetRevealTime */
    u8 unk_C[4];
    f32 turn_rate; /* degrees (Enemy_GetTurnRateRad) */
    u8 unk_14[4];
    f32 ground_height_offset; /* added to the base ground Y (Actor_UpdatePhysics) */
    u8 unk_1C_0 : 2;
    u8 unk_1C_2 : 2;
    u8 ground_collision : 1; /* Actor_ResolveGround returns early unless set */
    u8 wall_collision : 1; /* Actor_ResolveWallCollision pushes out of walls while set */
    u8 unk_1C_6 : 2;
    Bits8 unk_1D;
    u8 pad_1E[2];
} ActorMoveParams;

/* An effect the actor carries on one of its parts (Enemy_LoadSfx spawns it into
 * ActorBody.effects, Enemy_UpdateSfxTransform places it every frame). */
typedef struct ActorEffectDef {
    Vec pos; /* Mtx_Compose's translate, rotate and scale, from the part's bone */
    Vec rot;
    Vec scale;
    u16 sfx_id; /* 0 for none */
    u8 part;
    u8 pad_33[0xD];
} ActorEffectDef;

/* What killing the actor gives: stats added to the base stats, and up to four drops. */
typedef struct {
    u16 stats[8];
    u16 drop_item[4];
    u16 drop_chance[4]; /* percent; the first success drops */
} ActorReward;

/* File data of an actor and of a part. */
typedef struct ActorDef {
    u16 max_hp;
    u8 unk_2[2];
    u16 effect_scale; /* FxProc_InitAtNearestEnemy scales the effect size by it */
    u8 hp_variance; /* Enemy_GetHpVariance */
    u8 unk_7[3];
    u16 radius;
    u8 material : 3; /* Equip_WearArmor's wear factor: 0 doubles it, 1 keeps it, others x4 */
    u8 unk_C_3 : 3;
    u8 has_effects : 1; /* effects[] are spawned, placed and released */
    u8 unk_C_7 : 1;
    u8 unk_D;
    u16 height;
    Attack attacks[8];
    ActorStats stats;
    MdlDrawMode draw_mode;
    u16 scale_x;
    u16 scale_y;
    u16 scale_z;
    u8 unk_24A[6];
    ActorReward reward;
    ActorSenses senses;
    ActorMoveParams move;
    ActorEffectDef effects[8]; /* 0x2B0, used while has_effects */
} ActorDef;

/* ActorPartDef.kind: the role of a part. */
typedef enum ActorPartKind {
    ACTOR_PART_PLAYER = 1, /* the player's hittable part; enemies skip it */
    ACTOR_PART_BODY = 2, /* the body position, not a hit target */
    ACTOR_PART_HEAD = 5 /* the head position and look matrix */
} ActorPartKind;

typedef struct {
    Vec hit_pos; /* the hit capsule in bone space (ActorPart.hit_pos); w: its radius */
    Vec hit_axis; /* its far end in bone space */
    u16 max_value;
    u16 unk_22;
    s16 motion_base;
    u16 unk_26;
    u8 unk_28[2];
    u8 bone;
    u8 bone_count; /* bones from bone that the part's motion moves */
    u32 kind : 3; /* ActorPartKind */
    u32 material : 3;
    u32 unk_2C_6 : 2;
    u32 unk_2D_0 : 1;
    u32 switches_motion_set : 1;
    u32 scatters : 1;
    u32 fatal_when_broken
            : 1; /* the actor dies when this part's HP reaches 0 (Combat_ApplyDamage) */
    u32 own_draw_mode : 1;
    u32 hittable : 1;
    u32 sfx_id : 10; /* the part's effect (Enemy_LoadSfx); 0 for none */
    u32 unk_2F : 8;
    ActorStats stats;
    MdlDrawMode draw_mode;
    u8 unk_64[0x3C];
    Vec collider_end; /* the collider's far end in bone space; .w nonzero marks a collider */
} ActorPartDef;

typedef void (*ActorProc)(struct Actor *, f32);

/* The enemy-only part of an Actor, 0x5B0..0x70F: Enemy_InitState clears and sets it up
 * through a pointer to it. */
typedef struct EnemyState {
    union {
        u32 flag_words[2]; /* Enemy_InitState also clears the flags as two words */
        struct {
            u8 motion_set : 1;
            u8 unk_0_1 : 1;
            u8 unk_0_2 : 1;
            u8 mode : 3;
            u8 attack_active : 1;
            u8 alt_events
                    : 1; /* the ALT script events: Enemy_ExecMoveCmd's move command and EnemyScr_MotionEndAlt's motion end, and the script decides when death starts */
            u8 invulnerable : 1;
            u8 talkable : 1;
            u8 camera_focus : 1;
            u8 unk_1_3 : 1;
            u8 unk_1_4 : 1;
            u8 in_motion : 1;
            u8 immovable : 1;
            u8 no_object_collision : 1;
            u8 no_actor_collision : 1;
            u8 no_wall_collision : 1;
            u8 always_active : 1;
            u8 removed : 1;
            u8 one_hit_kill : 1;
            u8 on_ground : 1;
            u8 air_state : 2; /* EnemyAirState */
            u8 spawn_frames : 2;
            u8 dying : 1;
            u8 remove_pending : 1;
            u8 move_mode : 2;
            u8 no_drops : 1;
            u8 bonus_stats : 1;
            u8 hit_actor : 1;
            u8 hit_wall : 1;
            u8 sight_tick : 1;
            u8 fading_in : 1;
            u8 ignore_player : 1;
            u8 ai_stops_on_death : 1;
            u8 force_visible : 1;
            u8 revealed : 1;
            u8 status : 4;
            u8 status_tint : 2;
            u8 mode_motion : 1;
            u8 end_motion : 1;
            u8 jump_pending : 1;
            u8 no_reward : 1;
            u8 frame_invulnerable : 1;
            u8 frame_unhittable : 1;
            u8 targeting_player : 1;
            u8 out_of_range : 1;
            u8 unk_6_6 : 1;
            u8 unk_6_7 : 1;
            u8 unk_7_0 : 1;
            u8 unk_7_1 : 1;
            u8 innate_poison
                    : 1; /* Combat_RollStatusEffects applies poison on every hit while the actor's poison resistance is below 100 */
            u8 innate_dark : 1; /* as innate_poison, for dark */
            u8 innate_curse : 1; /* as innate_poison, for curse */
            u8 innate_seal : 1; /* as innate_poison, for seal */
            u8 anim_frozen
                    : 1; /* Actor_Animate passes dt 0, so the animation holds; Enemy_InitState clears it */
            u8 flash : 1;
        };
    };
    f32 alpha_target;
    f32 alpha;
    f32 fade;
    f32 status_pulse;
    f32 fade_in_time;
    f32 look_blend;
    f32 poison_timer;
    f32 visibility;
    f32 reveal_timer;
    f32 floor_y;
    f32 attack_cooldown[7];
    u8 attack_flags[7];
    u8 unk_53;
    u16 attack_dist;
    u8 pad_56[0x2];
    s8 floor_type;
    s8 splatter_kind;
    s8 last_attack_kind;
    s8 target_kind; /* EnemyTargetKind */
    u8 pad_5C[0x4];
    u8 move_kind; /* EnemyMoveKind */
    s8 unk_61;
    u8 turn_speed; /* EnemyTurnSpeed */
    u8 move_interval;
    f32 move_timer;
    u8 pad_68[0x8];
    Vec goal_pos;
    Vec goal_rot;
    Vec route_pos;
    Vec route_rot;
    Vec home_pos;
    Vec home_rot;
    Vec target_pos;
    Vec target_rot;
    Vec wall_push;
    u16 near_range;
    u16 far_range;
    u16 action_flags[2]; /* indexed by motion_set */
    u8 hits_taken;
    u8 hits_landed;
    s16 hp_change;
    f32 home_extent;
    u8 waypoint;
    u8 targeting_state; /* EnemyScr_GetTargeting's state (SCRIPT_EVENT_ENEMY_TARGETING arg 5) */
    u8 pad_112[0xE];
    s16 motion;
    s16 next_motion;
    s8 next_blend_adjust; /* next_motion's first blend adjustment (Enemy_SetMotion) */
    s8 next_blend_adjust_b; /* next_motion's second blend adjustment */
    u8 next_motion_flags;
    u8 pad_127[0x9];
    Vec head_pos;
    Vec body_pos;
    Vec camera_target;
} EnemyState;

typedef struct Actor {
    u16 id; /* 0 is the player */
    u16 slot;
    MdlRes **model; /* handle of its model data */
    ActorBody **body_handle;
    MemPoolBlock *data_handle;
    s32 def_offset; /* offsets into the data, from here */
    s32 motions_offset;
    s32 part_def_offsets[24];
    s32 mesh_count; /* the model's (EnemyData_Parse); the drawers and Enemy_BreakPart loop over it */
    s32 part_count;
    u8 detached_count;
    u8 collider_count;
    u8 collider_parts[24]; /* indexes into parts */
    u8 bone_parts[256];
    u8 bone_draw_parts[256];
    u8 bone_hit_parts[256];
    u8 bone_hp_parts[256];
    u8 pad_49A[0x2];
    void *unk_49C;
    s32 script_offset;
    ScriptMgr **script; /* handle of its script context */
    MapObjArea **area;
    u16 spawn_index;
    s16 light_index;
    ActorDef *def;
    ActorPartDef *part_defs[24];
    ActorMotion *motions;
    ActorBody *body;
    ActorPart *parts;
    u8 detached_parts[24];
    ActorProc animate; /* callbacks; the player's are PlayerProc_* */
    ActorProc collide;
    ActorProc update;
    ActorProc update_move;
    MdlMotionEventFn motion_event;
    u8 pad_54C[0x4];
    Vec fog_color; /* the fog Actor_UpdateFog takes from where the actor stands */
    Vec fog_range;
    f32 fog_intensity;
    u8 pad_574[0xC];
    struct MdlRes **sfx_list[8]; /* its effects' models (Sfx_LoadStam) */
    u16 spawned : 1;
    u16 awaiting_data : 1;
    u16 active : 1;
    u16 data_slot : 8; /* its EnemyDataTable entry + 1 (EnemyMgr_RequestData) */
    u16 own_ids : 1;
    u16 respawn_pending
            : 1; /* Enemy_Respawn only raises it when the actor is not spawned yet; the next spawn clears it */
    u16 busy : 1; /* Enemy_IsBusy, and Enemies_DrawAll skips it; set by its script command */
    u16 drawn
            : 1; /* drawn in the current pass: Enemy_Draw and Player_Draw raise it, Enemies_DrawAll clears it */
    u16 unk_5A1_7 : 1;
    u8 pad_5A2[0xE];
    EnemyState enemy;
    u16 spawn_id;
    u16 area_id;
    u8 pad_714[0x3C];
} Actor;
#endif
