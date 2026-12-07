/* Effects: instances (sfx_instances, 0x100 of 0xED0 bytes), the nodes of
 * their data (24 of 0x80 in each) and the particles of all of them (the pool
 * fx_particles, 0x120 each; Fx_SpawnParticle fills one). */
#ifndef GAME_FX_H
#define GAME_FX_H

#include "common.h"
#include "game/collision.h"
#include "game/combat.h"
#include "game/mdl.h"

#define FX_INSTANCE_MAX 256 /* slots in sfx_instances */

typedef struct Actor Actor;
typedef struct Texture Texture;

/* Effect ids the code names directly. The rest come from the item, enemy and map data. The
   textures named are the ones each effect's chunk uses in the effect system file. */
typedef enum FxId {
    FX_CAMERA_SHAKE = 0x1D4, /* Combat_UpdateProjectile: shake and vibration, no instance */
    FX_LAND_SURFACE_1 = 0x1DB, /* Player_OnLand on surface 1; KEMU_02 smoke */
    FX_WATER_SPLASH = 0x1DD, /* Player_OnLand on surfaces 6 and 14, Player_SplashInline; SIBU_04 */
    FX_LAND_SURFACE_5 = 0x1DE, /* Player_OnLand on surface 5; SIBU_04 */
    FX_FOOTSTEP = 0x1E0, /* Combat_UpdateProjectile: dust by floor; KEMU_02 */
    FX_RECOVER_HP = 0x1EA, /* a healing item or script restore, bit 0 */
    FX_RECOVER_MP = 0x1EB, /* bit 1 */
    FX_RECOVER_STATUS = 0x1EC, /* bit 2 */
    FX_BUFF = 0x1ED, /* a buff item */
    FX_REPAIR = 0x1EE, /* a repair item */
    FX_WATER_BUBBLE = 0x1F0, /* Player_CheckInWater; SUIT_02 */
    FX_SPLATTER_A = 0x1F2, /* splatter_sfx_a_by_attack + kind * 10 */
    FX_SPLATTER_B = 0x1F3, /* splatter_sfx_b_by_attack + kind * 10 */
    FX_SPLATTER_LAST = 0x24B /* the last splatter id (Game_IsSplatterEnabled) */
} FxId;

/* Curve headers: a constant, or n keys (at keys, in words, after the modifiers)
 * and the modifier to apply (low 4 bits, 0xF none). */
typedef struct {
    f32 v[3];
    u16 keys;
    u8 n;
    u8 mod;
} FxCurveVec;

typedef struct {
    f32 v;
    u16 keys;
    u8 n;
    u8 mod;
} FxCurve;

/* A curve's keys, in time order. */
typedef struct {
    f32 t;
    f32 v;
} FxKey;

typedef struct {
    f32 t;
    f32 v[3];
} FxKeyVec;

/* FxMod.f: how the noise is sampled and applied (Fx_EvalCurve, Fx_EvalCurveVec). */
typedef struct {
    u8 fbm : 1; /* Noise.fbm: fractal noise instead of one octave */
    u8 per_component : 1; /* a different noise index per vector component */
    u8 animated : 1; /* sample at t + one frame */
    u8 random_seed : 1; /* the seed comes from Rand_Next, else x0 */
    u8 absolute : 1; /* take the absolute value */
    u8 multiply : 1; /* multiply the curve's value by the noise */
    u8 add : 1; /* add the noise to the curve's value */
    u8 unk_7 : 1;
} FxModFlags;

/* Noise modifier. */
typedef struct {
    u8 x0;
    FxModFlags f;
    u8 x2[2];
    f32 x4, x8, xC, x10;
} FxMod;

/* Set of curve results, one per bit of FxEmitter.curveMask. */
/* Set of curve results, one per bit of FxEmitter.curveMask. */
typedef struct {
    Vec v[2];
    f32 rate;
    f32 values[3];
} FxSample;

/* FxHeader.shape: where particles start. */
typedef enum FxShapeKind {
    FX_SHAPE_SPHERE = 0, /* a sphere at p0 */
    FX_SHAPE_LINE = 1, /* p0 to p1 */
    FX_SHAPE_BOX = 2 /* the box in r[] */
} FxShapeKind;

/* The first record of an effect's file data. */
typedef struct {
    u16 period; /* in frames */
    u8 x2[2];
    u8 shape; /* FxShapeKind */
    u8 x5;
    u8 modCount;
    u8 x7;
    u16 x8;
    u16 curveMask;
    FxCurveVec vecs[6]; /* FxShape's, bits 0..5 */
    FxCurve values[5]; /* FxShape's x60.., bits 6..10 */
    union {
        struct {
            u8 loop : 1;
            u8 aim : 1;
            u8 on_camera : 1;
            u8 front_layer
                    : 1; /* drawn in layer 5's fixed front slot, with the first-person item model (Sfx_SetDrawLayer) */
            u8 b4 : 4;
        };
        u8 flags;
    };
    u8 x95[3];
    FxMod mods[1];
} FxHeader;

/* Where particles start. */
typedef struct {
    union {
        Vec v[6];
        struct {
            Vec r[4];
            Vec p0;
            Vec p1;
        };
    };
    f32 radius0, radius1, exp0, exp1, x70, x74;
    u8 x78[8];
} FxShape;

/* FxDraw.type: how the emitter draws. */
typedef enum FxDrawType {
    FX_DRAW_SPRITE = 0, /* an untextured sprite */
    FX_DRAW_TEXTURED_SPRITE = 1, /* a sprite with the node's texture */
    FX_DRAW_MODEL = 2 /* the model in draw.model */
} FxDrawType;

/* How an emitter's particles are drawn (FxEmitter.draw, handed to the drawers on its own): what
 * they are, a billboard's GS alpha blend and texture size, and the draw mode of a model's (its
 * depth_sort also sorts billboards, its depth bits set a billboard's TEST and ZBUF). */
typedef struct {
    u32 type : 3; /* FxDrawType */
    u32 unk_0_3 : 1;
    u32 alpha_a : 2; /* the GS ALPHA register's fields */
    u32 alpha_b : 2;
    u32 alpha_c : 2;
    u32 alpha_d : 2;
    u32 alpha_fix : 8;
    u32 pabe : 1; /* the GS PABE register */
    u32 tex_anim : 2; /* Fx_UpdateParticle: how the texture cells are stepped, 0 none */
    u32 tex_w_log2 : 4; /* the texture's width, log2 */
    u32 tex_h_log2 : 4;
    u32 unk_3_7 : 1;
    MdlDrawMode mode;
    union {
        u64 tex; /* a textured sprite's texture name (Tex_Find) */
        u16 model; /* a model's index in the effect's model list */
    };
    union {
        struct {
            u16 u0, v0, u1, v1;
        } uv; /* a textured sprite's texture rectangle */
        struct {
            u16 w, h; /* tex_anim: the size of a cell of the texture */
            u16 count; /* and the number of cells */
            u16 pad_16;
        } cells;
    };
} FxDraw;

/* Emitter record in the effect's file data. */
typedef struct {
    u16 period; /* in frames */
    u8 x2[2];
    u8 mod_count, x5, x6;
    union {
        u8 x7;
        struct {
            u8 loop : 1;
            u8 attack
                    : 1; /* its particles trace hits, and it has eight hit rules instead of four (the event offset skips the four extra) */
            u8 events
                    : 1; /* raises its events (Attack_TriggerSfxEvent): four FxEvents follow the hit rules */
            u8 face_motion : 1;
            u8 local : 1;
            u8 die_with_parent : 1;
            u8 at_origin : 1;
            u8 raised
                    : 1; /* billboards drawn raised: the billboard's VU1 constant vector gets z = 200 */
        };
    };
    u16 proc; /* FxTable index */
    union {
        u16 xA;
        struct {
            u8 no_fog : 1; /* not faded with the distance to the player */
            u8 unk_A_1 : 7;
        };
    };
    u8 xC[4];
    FxDraw draw;
    u16 curveMask;
    u16 particle_curves;
    FxCurve rate; /* its emission rate (FxSample.rate); the curves follow in Fx_EvalEmitterCurves's order */
    FxCurveVec start_pos;
    FxCurve life; /* its particles' life (FxSample.values[0]); 0: one particle at a time */
    FxCurveVec start_vel;
    FxCurve spread;
    FxCurve spread_exp;
    FxCurve inherit_vel;
    FxCurveVec scale;
    FxCurveVec spin_axis;
    FxCurve spin_speed;
    FxCurveVec color;
    FxCurve alpha;
    FxCurve drag;
    FxCurve frame;
    FxCurveVec accel;
    FxCurveVec param_vec;
    FxCurve param_0;
    FxCurve param_1;
    FxCurve param_2;
    FxCurve param_3;
    u8 x104[4];
    FxMod mods[1]; /* x4 of them, then x7's tables and the keys */
} FxEmitter;

/* How an emitter's particles react to a hit: four of these follow its modifiers and the tables
 * x5 and x6 count (Attack_GetHitRules). */
typedef struct FxHitRule {
    f32 chance; /* percent that the particle ends at the hit */
    f32 bounce; /* Attack_Ricochet: percent of the speed it bounces off a map vertex with */
    u8 pad_8[4];
    union {
        u32 flags; /* 0: unused */
        struct {
            u8 player : 1; /* hits the player */
            u8 enemy_1 : 1; /* hits enemies (Attack_SpawnHitEffect) */
            u8 enemy_2 : 1;
            u8 enemy_3 : 1; /* hits enemies whose ActorMoveParams.unk_1D.b2 is set */
            u8 kind_1 : 1; /* kind_n: map vertices whose CollMeshVertex.kind is n */
            u8 kind_2 : 1;
            u8 kind_3 : 1;
            u8 kind_4 : 1;
            u8 kind_5 : 1;
            u8 kind_6 : 1;
            u8 kind_7 : 1;
            u8 all_modes : 1; /* Attack_SpawnHitEffect: applies whatever its mode */
            u8 unk_D_4 : 4;
        };
    };
} FxHitRule;

/* An emitter's event, four after its hit rules (eight while FxEmitter.attack, the first four
 * skipped): raised by id (Attack_TriggerSfxEvent, Attack_Ricochet, Attack_SpawnHitEffect), it
 * plays its sounds at the particle and does one of FxEventKind. */
typedef enum FxEventKind {
    FX_EVENT_NONE = 0,
    FX_EVENT_SPAWN_EFFECT = 1, /* args[0] effect, args[1] FxEventPlace */
    FX_EVENT_HIT = 2 /* args[0] enemy type whose attack the hit uses */
} FxEventKind;

/* FX_EVENT_SPAWN_EFFECT's args[1]: how the spawned effect is placed (Attack_HandleSfxEvent; any
   other value is reported as an abnormal sfxevent parameter). */
typedef enum FxEventPlace {
    FX_EVENT_PLACE_MATRIX = 0, /* at the particle's matrix */
    FX_EVENT_PLACE_YAW = 1 /* at its position, turned only about Y toward its forward axis */
} FxEventPlace;

typedef struct FxEvent {
    u16 id;
    u16 rule; /* the hit rule whose hit raises it */
    u16 kind; /* FxEventKind */
    u16 unk_6;
    s32 args[4]; /* the enemy type whose attack a hit uses: [0] for kind 2, [3] if above 0 */
    struct {
        u16 id;
        u16 volume;
    } se[4];
} FxEvent;

/* What a particle draws: two per particle in fx_prims, the one
 * gs_dbuff_index picks drawn while the other is built. Sfx_DrawBillboard sends a sprite's
 * to VU1 as three quadwords; a model particle keeps its instance in it. */
typedef struct {
    f32 x, y, z;
    union {
        f32 angle; /* a sprite's rotation */
        MdlInst **inst; /* a model's instance */
    };
    Vec uv; /* the texture rectangle: u0, v0, u1, v1 */
    union {
        f32 size[2]; /* a sprite's width and height */
        u16 scale[3]; /* a model's */
    };
    union {
        u32 rgba;
        struct {
            u8 r, g, b, a;
        };
    };
    union {
        u16 prim : 11; /* GS PRIM: primitive, shading, texture, fog, blending, uv */
        struct {
            u16 prim_lo : 10; /* Fx_SpawnParticle clears the fog bit of a model's */
            u16 has_instance : 1; /* Fx_SpawnParticle/Fx_EndParticle: the model instance exists */
            u16 b11 : 1;
            u16 even_half_turn
                    : 1; /* Fx_UpdateParticle: angle is in an even half turn, so the cosine is not negated (VU1 upload) */
            u16 b13 : 1;
            u16 b14 : 2;
        };
    };
    u8 c0 : 1;
    u8 c1 : 1;
    u8 c2 : 6;
    u8 pad_2F;
} FxPrim;

/* One node of an instance's effect (FxInstance.nodes): the emitter of the same index, the list of
 * its live particles and the record they start from. */
typedef struct {
    s32 off; /* of its record in the file data */
    f32 emitted;
    u16 head; /* first particle, 0xFFFF none */
    u16 count; /* live particles */
    s8 child; /* node index */
    s8 next; /* node index */
    u8 pad_E[2];
    union { /* what its particles draw */
        Texture *tex; /* a billboard's (Sfx_Create: Tex_Find) */
        MdlRes **model; /* a model emitter's, from the effect's model list */
    };
    u8 pad_14[0xC];
    FxPrim prim; /* what its particles start from */
    FxSample sample;
} FxNode;

/* A running effect: one of the 0x100 in sfx_instances, made by Sfx_Create from an
 * effect in a file. Node 0 is the header, nodes 1.. the emitters. */
typedef struct FxInstance {
    Mtx m;
    u8 pad_40[0x110];
    CollSegment line; /* Sfx_SetLine: where particles start instead of shape, while b15 */
    Actor **owner; /* an actor's list slot */
    f32 time;
    f32 unk_178;
    f32 alpha; /* multiplies its particles' alpha */
    f32 scale; /* multiplies its sprites' size and its models' scale */
    f32 rate_scale;
    union {
        struct {
            u8 active : 1;
            u8 visible : 1;
            u8 enabled : 1;
            u8 stop : 1;
            u8 released : 1;
            u8 b5 : 1;
            u8 b6 : 1;
            u8 b7 : 1;
            u8 b8 : 1;
            u8 b9 : 1;
            u8 b10 : 1;
            u8 b11 : 1;
            u8 b12 : 1;
            u8 b13 : 1;
            u8 b14 : 1;
            u8 use_line : 1;
            u8 in_range : 1;
            u8 has_attack : 1; /* attack is set (Sfx_SetAttack) */
            u8 b18 : 1;
            u8 b19 : 1;
            u8 b20 : 1;
            u8 b21 : 1;
            u8 b22 : 1;
            u8 b23 : 1;
        };
        struct {
            u16 h0 : 1;
            u16 h1 : 1;
            u16 h2 : 1;
            u16 h3 : 1;
            u16 h4 : 1;
            u16 on_camera : 1;
            u16 h6 : 1;
            u16 node_count : 8;
            u16 h15 : 1;
            u16 g0 : 1;
            u16 g1 : 1;
            u16 g2 : 10;
            u16 g12 : 4;
        };
        u32 flags;
    };
    u8 pad_18C[4];
    FxShape shape;
    union { /* by node; [0] is the header */
        FxHeader *header;
        FxEmitter *emitters[24];
    };
    FxNode nodes[24];
    MemPoolBlock *file; /* the file holding the effect */
    MemPoolBlock *textures; /* the archive Sfx_Create looks its textures up in */
    s32 unk_E78;
    s32 offset; /* of the effect in the file */
    Attack attack; /* what its hits do, while b17 (FxProc_AreaDamage) */
    Vec unk_EC0;
} FxInstance;

/* A particle's own state word (FxParticle.state), as its FxProc uses it. */
typedef union {
    u32 w;
    FxInstance *child; /* an effect it started (FxProc_UpdateBeam; FxProc_ReleaseChild stops it) */
    f32 timer; /* FxProc_AreaDamage: time since the last hit */
    struct {
        u16 target; /* the enemy's Enemy_GetAreaSpawnId, 0 none */
        u8 to_point; /* no enemy: it flies at work */
        u8 unk_3;
    } seek; /* FxProc_InitSeekCone, FxProc_SeekEnemyInCone */
    struct {
        u8 phase : 3; /* stepped when a phase is done */
        u8 unk_0_3 : 5;
    } chase; /* FxProc_ChaseEnemy */
} FxProcState;

/* One particle of the pool fx_particles (Fx_SpawnParticle fills one). 0x20..0x87 are
 * its emitter's curves, which Fx_UpdateParticle evaluates every frame; the FxTable procs read
 * param_vec and params as their parameters and keep their own state in state and work. */
typedef struct {
    Vec pos;
    Vec vel;
    Vec accel; /* added to vel every frame */
    union {
        f32 spin[4]; /* xyz the axis of angle, w its speed */
        Vec spin_vec;
    };
    Vec color; /* r, g, b, a: the draw record's colour */
    Vec param_vec;
    f32 params[4];
    Vec scale; /* a sprite's width and height, a model's scale */
    f32 drag; /* vel loses this percentage of itself every frame */
    f32 frame; /* the sprite sheet cell, a model's motion frame */
    f32 life; /* 0 ends it */
    f32 time;
    FxInstance *inst;
    u16 node; /* index into inst->nodes and emitters */
    u8 emitted[8]; /* per child node */
    u16 id; /* own index in the pool */
    u16 parent; /* index, 0xFFFF none */
    u8 pad_A2[2];
    f32 angle; /* about spin */
    FxProcState state;
    u8 pad_AC[4];
    union {
        Vec work;
        u16 hit_ids[8]; /* FxProc_AreaDamage: enemies already hit, 0xFFFF free */
    };
    Mtx m;
    Vec prev_pos;
    s32 sound; /* channel, -1 none */
    u8 active : 1;
    u8 b1 : 1;
    u8 dead : 1;
    u8 force_color : 1;
    u8 endless : 1;
    u8 local : 1;
    u8 die_with_parent : 1;
    u8 at_origin : 1;
    u8 pad_115[0xB];
} FxParticle;

/* What a particle does (FxEmitter.proc picks one): init when Fx_SpawnParticle makes it, update
 * every frame from Fx_UpdateParticle, end when Fx_EndParticle lets it go. */
typedef struct {
    void (*init)(FxParticle *o);
    void (*update)(FxParticle *o, f32 dt);
    void (*end)(FxParticle *o);
} FxProc;

/* Per proc, which of Fx_UpdateParticle's own steps the proc does instead. */
typedef union {
    u16 bits;
    struct {
        u8 moves : 1; /* spin and the velocity, acceleration and drag step */
        u8 sizes : 1; /* the draw record's size from the particle's scale */
        u8 faces : 1; /* turning the particle to its direction of travel */
    };
} FxProcFlags;

/* The particle pool's lists (fx_links), by particle index; 0xFFFF ends one. */
typedef struct {
    u16 prev;
    u16 next;
    u16 sibling;
} FxLink;

extern u16 fx_free_count;
extern u8 fx_freeze;
extern s32 fx_freeze_buf;
extern FxLink *fx_links;
extern u16 fx_live_head, fx_free_head, fx_sorted_head;
extern u16 fx_model_count;
extern u32 fx_particle_max;
extern FxParticle *fx_particles;

extern FxPrim (*fx_prims)[2];

extern FxProcFlags fx_proc_flags[32];
extern FxProc fx_proc_table[29];
extern s32 light_tex_calls;
extern s32 light_tex_tbp;
extern Texture *light_tex_vram;
extern s32 sfx_chunk_tag;
extern FxInstance sfx_instances[FX_INSTANCE_MAX];
extern s32 sfx_live_count;
extern s32 sfx_range_cull;
/* The system effect file (Sfx_InitSystem) and the models Sfx_LoadStam loaded from it. */
extern MemPoolBlock *sfx_system_file;
extern MdlRes **sfx_system_models[64];
extern s32 sfx_system_offsets[1024];
extern s32 sfx_tag_effect;
extern s32 sfx_tag_emitter;
extern s32 sfx_tag_list;

s32 FxTable_CallEnd(u16 proc, FxParticle *part);
s32 FxTable_CallInit(u16 proc, FxParticle *part);
s32 FxTable_CallUpdate(u16 proc, FxParticle *part, f32 dt);
FxProcFlags FxTable_GetFlags(u16 proc);

static inline void Sfx_RelocEmitters(FxInstance *inst) {
    if (inst != NULL) {
        s32 n;
        s8 *base;
        s32 j;

        n = inst->node_count;
        base = (s8 *)inst->file->addr + inst->offset;
        for (j = 0; j < n; j++) {
            inst->emitters[j] = (FxEmitter *)(base + inst->nodes[j].off);
        }
    }
}

static inline FxEmitter *Attack_EmitterInline(FxInstance **inst, u16 *node) {
    return (*inst)->emitters[*node];
}

/* Attack_ActorMaskInline's mask: the actors an FxHitRule hits, one bit per flag. */
#define FX_HIT_PLAYER 0x1 /* FxHitRule.player */
#define FX_HIT_ENEMY_1 0x2 /* FxHitRule.enemy_1 */
#define FX_HIT_ENEMY_2 0x4 /* FxHitRule.enemy_2 */
#define FX_HIT_ENEMY_3 0x8 /* FxHitRule.enemy_3 */

static inline u8 Attack_ActorMaskInline(FxHitRule *rule) {
    u8 mask = 0;

    if (rule->flags == 0) {
        return 0;
    }

    if (rule->player) {
        mask |= FX_HIT_PLAYER;
    }

    if (rule->enemy_1) {
        mask |= FX_HIT_ENEMY_1;
    }

    if (rule->enemy_2) {
        mask |= FX_HIT_ENEMY_2;
    }

    if (rule->enemy_3) {
        mask |= FX_HIT_ENEMY_3;
    }

    return mask;
}
#endif
