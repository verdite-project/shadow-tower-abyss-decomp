/* Actors: the player (id 0) and the enemies. EnemyData_Alloc allocates
 * one (0x750) and puts its handle in a slot of enemy_list_bss_004A4570; the player's
 * is also player_sbss_002022E4. Members named by offset are not understood. */
#ifndef ACTOR_H
#define ACTOR_H

#include "common.h"
#include "game/mdl.h"
#include "game/combat.h"
#include "game/ui.h"
#include "game/script.h"
#include "game/map_object_records.h"
#include "game/collision_mesh.h"

struct ActorBody;
struct ActorPart;
struct ActorDef;
struct Obj3D;
struct PlayerData;

typedef union {
    u8 b;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
        u8 b3 : 1;
        u8 b4 : 2;
        u8 b6 : 1;
        u8 b7 : 1;
    } f;
} ActorFlags5B5;

typedef struct {
    u16 unk_0 : 5;
    u16 unk_5 : 5;
    u16 unk_A : 6;
} ActorMotionBits;

/* One entry of an actor's motion table (Actor.motions). */
typedef struct {
    u8 motion; /* passed to Mdl_GetMotionLength, compared with MdlInst.motion */
    u8 unk_1;
    ActorMotionBits unk_2;
} ActorMotion;

/* Motion/collision state inside ActorBody. The player's goes on from 0x360. */
typedef struct {
    f32 scale[3]; /* 0x000 Enemy_UpdateModelMatrix puts them on the matrix diagonal */
    MdlRes **model; /* 0x00C the actor's unk_4 */
    struct ActorBody *base; /* 0x010 */
    struct ActorPart *parts;
    struct ActorBody *body; /* 0x018 the same as base */
    struct ActorDef *def;
    ActorMotion *motions; /* the actor's motion table */
    MdlInst **inst_handle;
    MdlInst *inst;
    s8 *frame; /* 0x02C */
    u8 pad_30[0x10];
    Vec pos; /* 0x040 */
    Vec unk_50;
    Mtx unk_60;
    Vec unk_A0;
    Rec20D unk_B0;
    CollHit unk_D0;
    Vec unk_110;
    Vec unk_120;
    Vec unk_130;
    Vec unk_140;
    u8 pad_150[0x4];
    s32 unk_154;
    u8 pad_158[0x4];
    s8 *unk_15C;
    u8 pad_160[0x120];
    Vec unk_280;
    u8 pad_290[0xD4];
    s32 unk_364;
    u8 pad_368[0x8];
    f32 unk_370;
    f32 unk_374;
    s8 *unk_378;
    f32 unk_37C;
    f32 unk_380;
    f32 unk_384;
    f32 unk_388;
    u32 unk_38C;
    struct PlayerData *status; /* 0x390 the player data (PlayerData_Get) */
    s8 attack_gauge_max; /* 0x394 HUD pips: 1-3 by weapon weight + Vitality / 300, or the magazine */
    s8 magic_gauge_max; /* 0x395 1-3 by the ring's MP cost + Mind / 300 */
    s8 attack_gauge; /* 0x396 filled at a rate from the weapon weight and Dexterity */
    s8 magic_gauge; /* 0x397 filled at a rate from the ring's MP cost and Concentration */
    s16 attack_gauge_timer;
    s16 magic_gauge_timer;
    union { /* 0x39C */
        struct {
            u8 unk_39C;
            union {
                struct {
                    u8 d0 : 4;
                    u8 d4 : 1;
                    u8 d5 : 3;
                };
                u8 unk_39D;
            };
            union {
                struct {
                    u16 e0 : 6;
                    u16 e6 : 6;
                    u16 e12 : 1;
                    u16 e13 : 3;
                };
                struct {
                    u8 unk_39E;
                    u8 f0 : 4;
                    u8 f4 : 1;
                    u8 f5 : 3;
                };
            };
        };
        struct {
            u32 w0 : 8;
            u32 w8 : 5;
            u32 w13 : 1;
            u32 w14 : 4;
            u32 w18 : 4;
            u32 w22 : 6;
            u32 w28 : 4;
        };
    };
    union { /* 0x3A0 */
        struct {
            u16 g0 : 7;
            u16 g7 : 6;
            u16 g13 : 3;
        };
        struct {
            Flags8 unk_3A0;
            union {
                Flags8 unk_3A1;
                struct {
                    u8 h0 : 5;
                    u8 h5 : 1;
                    u8 h6 : 1;
                    u8 h7 : 1;
                };
                struct {
                    u8 hlo : 5;
                    u8 hmid : 1;
                    u8 hhi : 2;
                };
                struct {
                    u8 h06 : 7;
                    u8 h067 : 1;
                };
            };
        };
    };
    union { /* 0x3A2 */
        Flags8 unk_3A2;
        struct {
            u8 i0 : 5;
            u8 i5 : 2;
            u8 i7 : 1;
        };
    };
    u8 unk_3A3;
    f32 unk_3A4;
    s32 **unk_3A8; /* the texture archive Player_LoadModel loads */
    u8 unk_3AC;
    s8 unk_3AD;
    s8 unk_3AE;
    u8 unk_3AF;
    void *unk_3B0;
    void *unk_3B4;
    s16 unk_3B8;
    s16 unk_3BA;
    s16 unk_3BC;
    u8 unk_3BE;
    u8 unk_3BF;
    struct Obj3D *unk_3C0;
    struct Obj3D *unk_3C4;
    struct Obj3D *unk_3C8;
    s8 unk_3CC;
    s8 unk_3CD;
    s8 unk_3CE;
    s8 unk_3CF;
    f32 unk_3D0;
    u8 unk_3D4;
    u8 unk_3D5;
    union {
        Flags8 unk_3D6;
        struct {
            u8 unk_3D6_lo : 4;
            u8 unk_3D6_hi : 4;
        };
    };
    union {
        Flags8 unk_3D7;
        struct {
            u8 k0 : 1;
            u8 k1 : 2;
            u8 k3 : 5;
        };
    };
    u8 pad_3D8[0x8];
    u16 unk_3E0[8];
    Vec unk_3F0;
    u8 pad_400[0x10];
    s32 unk_410;
    struct Obj3D *unk_414;
    u16 weight; /* 0x418 carried, in tenths */
    u16 weight_limit;
    u8 pad_41C[0x2];
    u16 unk_41E;
    s8 worst_status; /* 0x420 Player_GetWorstStatus: the status effect to show, -1 none */
    s8 worst_status_level;
    u16 unk_422;
    u8 pad_424[0x4];
    f32 unk_428;
    f32 unk_42C;
    f32 unk_430;
    f32 unk_434;
    f32 unk_438[4];
    GsTex0 *tex[2]; /* 0x448 Player_LoadModel's Tex_Find results */
    void *unk_450;
    f32 unk_454;
    u8 pad_458[0x8];
    u16 stats[8]; /* 0x460 the base stats with the equipment's added */
    u16 attack[8]; /* 0x470 Slash, Break, Pierce, Element, Solvent, Spirit (Stats_CalcDefense) */
    u32 inflict[8]; /* 0x480 the status the weapons inflict */
    u32 resist[8]; /* 0x4A0 the armour's status resist, percent */
} ActorCtl;

typedef struct ActorBody {
    Vec pos; /* 0x000 */
    Vec unk_10;
    Vec rot; /* 0x020 .y is the yaw */
    Vec unk_30;
    Vec unk_40;
    Vec scale; /* 0x050 */
    Mtx m; /* 0x060 */
    Vec unk_A0;
    MdlInst **inst; /* 0x0B0 handle */
    u8 unk_B4;
    u8 unk_B5;
    u8 unk_B6;
    u8 unk_B7;
    u8 pad_B8[0x8];
    MapObjArea *area; /* 0x0C0 the area MapObj_FindCollider found it in */
    MapPart *floor_part; /* 0x0C4 the area part the ground ray (ctl.unk_D0) hit, */
    MapObjEntry *floor_entry; /* 0x0C8 or the placed object */
    MapObjState *floor_state; /* 0x0CC and its state (Actor_ProcessHitEvents) */
    u8 pad_D0[0x30];
    Vec unk_100;
    s32 unk_110;
    s32 unk_114;
    u8 pad_118[0x8];
    union {
        Flags8 unk_120;
        struct {
            u16 unk_120_lo : 2;
            u16 unk_120_mid : 8;
        };
        struct {
            u8 : 2;
            u8 unk_120_hi : 6;
        };
    };
    u8 pad_122[0x2];
    struct FxInstance *effects[8]; /* 0x124 ActorDef.effects spawned (Enemy_LoadSfx) */
    u8 unk_144[0x28];
    s32 unk_16C; /* the def's unk_0 at the start */
    f32 height; /* 0x170 between bones unk_B5 and unk_B4 */
    u8 pad_174[0xC];
    ActorCtl ctl; /* 0x180 */
} ActorBody;

/* One body part; the table follows the body. */
typedef struct ActorPart {
    Vec unk_0;
    Vec unk_10;
    Mtx unk_20;
    Vec unk_60;
    Vec unk_70;
    u8 pad_80[0xC];
    s32 unk_8C;
    u8 unk_90[0xC];
    s32 unk_9C;
    Vec unk_A0;
    Vec unk_B0;
    Vec unk_C0;
    Vec unk_D0;
    Mtx unk_E0;
    Vec unk_120;
    Vec unk_130;
    s16 id;
    u8 unk_142[0x2];
    f32 unk_144;
    f32 unk_148;
    u8 unk_14C[0x4];
    f32 unk_150;
    u8 pad_154[0x8];
    u16 value; /* 0x15C starts as the def's value */
    u8 unk_15E[0x2];
    Flags8 unk_160;
    u8 unk_161[0x3];
    struct FxInstance *sfx; /* 0x164 the part definition's effect (Enemy_LoadSfx) */
    u8 unk_168[0x8];
} ActorPart;

typedef union {
    u32 w;
    f32 f;
    Flags8 f8;
    struct {
        u8 r, g, b, a;
    } c;
} ActorColor;

/* One record of the enemy type table (EnemyType_Get; GAME.md, Files: 0x03F114AF, 64 bytes each):
 * the attack that spell and projectile effects started from it carry. */
typedef struct EnemyType {
    u32 unk_0;
    u32 flags; /* copied to Attack.flags */
    f32 unk_8; /* Sfx_AimMatrix's two angles */
    f32 unk_C;
    AttackDamage hit; /* 0x010 */
} EnemyType;

/* An actor's or a part's eight stats (GAME.md, Stats) as a defender: Enemy_ScaleStats scales
 * them and Combat_SumResist / Combat_RandomizeDamage take them as the resistance. */
typedef struct ActorStats {
    u16 stats[8]; /* 0-3 times the script's physical factor, 4-7 times the magic one */
    u16 bonus[8]; /* added to them while Actor.unk_5B3 bit 7 is set (Enemy_ScaleStats) */
    u8 unk_20[4];
    u8 status_resist[4]; /* percent against inflict[0], [2], [3], [5]; 100 or more is immune */
    u8 unk_28[8];
} ActorStats;

/* When the actor notices the player (Combat_* through Enemy_GetSenses). */
typedef struct ActorSenses {
    u16 sight_range; /* with sight_angle, sight_height and a clear ray to the player */
    u16 sight_angle; /* degrees either side of the forward vector */
    u16 sight_height;
    u16 unk_6;
    u16 active_range; /* while the player crouches or moves */
    u8 unk_A[6];
    u16 unk_10; /* Enemy_GetParamAngles' first value */
    u16 unk_12; /* degrees: Enemy_GetParamAngles returns its cosine */
    u16 near_range; /* always noticed within it */
    u8 unk_16[0xA];
} ActorSenses;

/* How the actor moves (Enemy_GetMoveParams). */
typedef struct ActorMoveParams {
    f32 unk_0; /* Enemy_CalcSpeedScale */
    f32 fade_time; /* seconds to fade out (Enemy_UpdateFade); 0 vanishes at once */
    f32 unk_8; /* Enemy_GetParam298 */
    u8 unk_C[4];
    f32 turn_rate; /* degrees (Enemy_GetTurnRateRad) */
    u8 unk_14[4];
    f32 unk_18; /* added to the attachment height (actor_attachments.c) */
    u8 unk_1C_0 : 2;
    u8 unk_1C_2 : 2;
    u8 unk_1C_4 : 1;
    u8 unk_1C_5 : 1;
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
    u16 unk_0;
    u8 unk_2[8];
    u16 radius; /* 0x00A */
    u8 unk_C_0 : 3; /* Equip_WearArmor's wear factor: 0 doubles it, 1 keeps it, others x4 */
    u8 unk_C_3 : 3;
    u8 has_effects : 1; /* effects[] are spawned, placed and released */
    u8 unk_C_7 : 1;
    u8 unk_D;
    u16 height; /* 0x00E */
    Attack attacks[8]; /* 0x010 */
    ActorStats stats; /* 0x210 */
    ActorColor unk_240;
    u16 unk_244;
    u16 unk_246;
    u16 unk_248;
    u8 unk_24A[6];
    ActorReward reward; /* 0x250 */
    ActorSenses senses; /* 0x270 */
    ActorMoveParams move; /* 0x290 */
    ActorEffectDef effects[8]; /* 0x2B0, used while has_effects */
} ActorDef;

typedef struct {
    Vec unk_0;
    Vec unk_10;
    u16 value; /* 0x20 */
    u16 unk_22;
    s16 unk_24;
    u16 unk_26;
    u8 unk_28[2];
    u8 unk_2A;
    u8 unk_2B;
    union {
        struct {
            union {
                u8 unk_2C;
                struct {
                    u8 kind : 3;
                    u8 k3 : 3;
                    u8 k6 : 2;
                };
                struct {
                    u8 kindB : 3;
                    u8 k3B : 5;
                };
            };
            union {
                Flags8 unk_2D;
                struct {
                    u8 l0 : 5;
                    u8 l5 : 1;
                    u8 l6 : 2;
                };
            };
        };
        struct {
            u32 y0 : 14;
            u32 sfxId : 10;
            u32 y24 : 8;
        };
    };
    ActorStats stats; /* 0x030 */
    ActorColor unk_60;
    u8 unk_64[0x3C];
    Vec unk_A0;
} ActorPartDef;

typedef void (*ActorProc)(struct Actor *, f32);

typedef struct Actor {
    u16 id; /* 0x000 0 is the player */
    u16 slot;
    MdlRes **model; /* 0x004 handle of its model data */
    ActorBody **body_handle; /* 0x008 */
    u8 **data_handle;
    s32 unk_10; /* offsets into the data, from here */
    s32 unk_14;
    s32 unk_18[24];
    s32 unk_78;
    s32 part_count; /* 0x07C */
    u8 unk_80;
    u8 unk_81; /* count; 0 means none (Enemy_GetCollider) */
    u8 unk_82[0x18]; /* indexed by u8 into the parts table */
    u8 unk_9A[4][0x100];
    u8 pad_49A[0x2];
    s32 unk_49C;
    s32 unk_4A0;
    ScriptMgr **script; /* 0x4A4 handle of its script context */
    MapObjArea **area;
    u16 unk_4AC;
    s16 unk_4AE;
    ActorDef *def; /* 0x4B0 */
    ActorPartDef *part_defs[24];
    ActorMotion *motions; /* 0x514 */
    ActorBody *body;
    ActorPart *parts; /* 0x51C */
    u8 pad_520[0x18];
    ActorProc animate; /* 0x538 callbacks; the player's are PlayerProc_* */
    ActorProc collide;
    ActorProc update;
    ActorProc update_move;
    void *attack;
    u8 pad_54C[0x4];
    Vec unk_550;
    Vec unk_560;
    f32 unk_570[4];
    u8 unk_580[0x20];
    union { /* 0x5A0 */
        struct {
            u16 h0 : 1;
            u16 h1 : 1;
            u16 h2 : 1;
            u16 data_slot : 8;
        };
        struct {
            Flags8 unk_5A0;
            Flags8 unk_5A1;
        };
    };
    u8 pad_5A2[0xE];
    union {
        Flags8 unk_5B0;
        struct {
            u8 a0 : 3;
            u8 a3 : 3;
            u8 a6 : 2;
        };
    };
    Flags8 unk_5B1;
    union {
        Flags8_6x2 unk_5B2;
        struct {
            u8 c0 : 2;
            u8 c2 : 4;
            u8 c6 : 2;
        };
    };
    union {
        Flags8 unk_5B3;
        struct {
            u8 d0 : 2;
            u8 d2 : 2;
            u8 d4 : 2;
            u8 d6 : 2;
        };
    };
    union {
        Flags8 unk_5B4;
        struct {
            u8 e0 : 7;
            u8 e7 : 1;
        };
    };
    union {
        ActorFlags5B5 unk_5B5;
        struct {
            u8 f0 : 4;
            u8 f4 : 2;
            u8 f6 : 2;
        };
    };
    Flags8 unk_5B6;
    Flags8 unk_5B7;
    f32 unk_5B8[9];
    f32 unk_5DC;
    f32 unk_5E0[7];
    u8 unk_5FC[7];
    u8 unk_603;
    u16 unk_604;
    u8 pad_606[0x2];
    s8 unk_608;
    s8 unk_609;
    s8 unk_60A;
    s8 unk_60B;
    u8 pad_60C[0x4];
    u8 unk_610;
    s8 unk_611;
    u8 unk_612;
    u8 unk_613;
    f32 unk_614;
    u8 pad_618[0x8];
    Vec unk_620[8];
    Vec unk_6A0;
    u16 unk_6B0;
    u16 unk_6B2;
    u16 unk_6B4[2]; /* indexed by unk_5B0.f.b0 */
    u8 unk_6B8;
    u8 unk_6B9;
    s16 unk_6BA;
    f32 unk_6BC;
    u8 unk_6C0;
    u8 unk_6C1;
    u8 pad_6C2[0xE];
    s16 unk_6D0;
    s16 unk_6D2;
    s8 unk_6D4;
    s8 unk_6D5;
    u8 unk_6D6;
    u8 pad_6D7[0x9];
    Vec unk_6E0[3];
    u16 unk_710;
    u16 unk_712;
    u8 pad_714[0x3C];
} Actor;

extern Actor *player_sbss_002022E4;

static inline ActorCtl *Player_GetCtl(void) {
    if (player_sbss_002022E4 == 0) {
        return 0;
    }
    if (player_sbss_002022E4->body == 0) {
        return 0;
    }
    return &player_sbss_002022E4->body->ctl;
}
#endif
