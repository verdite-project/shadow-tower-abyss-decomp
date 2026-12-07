/* Models. Mdl_LoadChunk makes a MdlRes from a STAM chunk,
 * Mdl_CreateInstance an instance of it; both are used through handles. */
#ifndef GAME_MDL_H
#define GAME_MDL_H

#include "common.h"
#include "game/core.h"
#include "game/libvu0.h"

/* The Texture a material slot holds. */
#define MDL_TEXTURE(slot) ((Texture *)(uptr)(slot))

/* An MdlInst holds two frames back to back after its header, each of bone_count + 1 bones. */
#define MDL_FRAME_SIZE(n) ((n) * sizeof(MdlBone) + sizeof(MdlFrame))
#define MDL_FRAME(inst, i) \
    ((MdlFrame *)((sptr)(inst)->data + (i) * MDL_FRAME_SIZE((inst)->bone_count)))

typedef struct Texture Texture;

/* One mesh of a model: offsets into the model's file. */
typedef struct {
    s32 geom;
    s32 verts;
    s32 world_mtx; /* 0 is none */
    s32 local_mtx;
} MdlMesh;

/* Motion list entries and their tracks (after the meshes). */
typedef struct {
    s32 data;
    u16 first_track;
    u16 track_count;
} MdlMotion;

/* A mesh's geometry header (at MdlMesh.geom). Its bounds follow if has_bounds is set, then its
 * batch_count batches (MdlBatch, or MdlBoundedBatch if batch_bounds is set). */
typedef struct {
    u16 batch_count;
    u8 parent; /* the parent mesh, 0xFF for none */
    u8 unk_3;
    u8 unk_4;
    u8 bone; /* the bone whose matrix and morph weights the mesh is drawn with */
    u8 bones[4]; /* the bones a skinned mesh blends, bone_count of them */
    u16 material; /* 0xFFFF for none */
    u8 unk_C;
    u8 unk_D;
    u8 morph_count : 3; /* the morph weights sent with the mesh */
    u8 unk_E_3 : 3;
    u8 bone_count : 2;
    u8 has_bounds : 1;
    u8 batch_bounds : 1;
    u8 unk_F_2 : 6;
    Vec bounds; /* centre and radius, if has_bounds */
} MdlMeshHeader;

/* One draw batch of a mesh: a material and a run of vertex data. */
typedef struct {
    u16 material; /* 0xFFFF for none */
    u16 nloop;
    u16 vertex_offset; /* in quadwords from the mesh's vertex data */
    u16 unk_6;
    u16 vertex_qwc; /* quadword count of its vertex data */
    u16 unk_A;
    u16 unk_C;
    u16 unk_E;
} MdlBatch;

/* A batch with its bounding sphere (MdlMeshHeader.batch_bounds). */
typedef struct {
    MdlBatch batch;
    Vec bounds; /* centre and radius */
} MdlBoundedBatch;

/* A model's material (0x40; MdlRes.materials, material_count of them). Mdl_BindMaterial sends its
 * first quadwords to VU1 as they are, then sets the GS state and texture from the rest. */
typedef struct MdlMaterial {
    /* Three colours as 4.12 fixed point (1.0 is 0x1000), unpacked V4-16 to VU1 0x54..0x56 with
       light_tex_r..unk_1E as the fourth; their roles are in the VU1 microcode. On the disc's
       4563 materials all three are grey with w 0: the first is usually 0.5, the second 0.5 or 0,
       the third 0 except in 163 materials where it is 1.0. Mdl_InitMaterial sets all to 1.0. */
    s16 unk_0[12];
    s16 light_tex_r; /* the light texture's colour (LightTex_Bind), 1/4096 units */
    s16 light_tex_g;
    s16 light_tex_b;
    s16 unk_1E;
    f32 unk_20; /* on the disc 4, 8 (most), 16, 22.6, 32 or inf: an exponent-like value */
    union {
        u32 flags;
        struct {
            u32 unk_24_0 : 1;
            u32 gouraud : 1;
            u32 blend : 1; /* sets the GS ALPHA register from the alpha fields */
            u32 pabe : 1; /* the GS PABE register */
            u32 alpha_a : 2;
            u32 alpha_b : 2;
            u32 alpha_c : 2;
            u32 alpha_d : 2;
            u32 alpha_fix : 8;
            u32 unk_24_20 : 12;
        };
    };
    u64 texture_hash; /* -1 for none */
    u64 light_tex_name; /* "TXFN" and four digits, the light texture's parameters; -1 for none */
    /* The materials are records of the model file (res->materials is an offset into it), 0x40
       bytes each, and Mdl_BindMaterial writes the texture it finds into texture in place: the
       slots hold a Texture's address in 32 bits on every platform (MDL_TEXTURE). */
    u32 texture; /* found on first use */
    u32 unk_3C;
} MdlMaterial;

/* MdlRes.kind: how Mdl_Animate scales the track key values. */
typedef enum MdlKind {
    MDL_KIND_SCALE_0 = 0, /* the key values x0 */
    MDL_KIND_SCALE_1 = 1, /* the key values x1; allows noclip */
    MDL_KIND_SCALE_1_16 = 2 /* the key values x1/16 */
} MdlKind;

typedef struct MdlRes {
    Vec center; /* Mdl_SetLayer depth-sorts the model at this point */
    MemPoolBlock *file; /* the STAM file the model was made from */
    u16 mesh_count;
    u16 motion_count;
    u16 track_count; /* TRK_ */
    u16 material_count;
    u16 hitg_count; /* HITG */
    u16 kagg_count; /* KAGG */
    u16 tex_anim_count; /* MXTa */
    s16 ref_count; /* instances */
    s32 materials; /* offset */
    s32 key_values;
    MemPoolBlock *textures; /* the archive Mdl_BindMaterial looks textures up in, if any */
    u8 pad_30[0xC];
    union {
        u32 flags;
        struct {
            u8 kind : 3; /* MdlKind */
            u8 owns_textures : 1;
            u8 has_tex_dict : 1;
            u8 shared_file : 1;
            u8 allow_noclip : 1;
            u8 b7 : 1;
        };
    };
    MdlMesh meshes[1];
} MdlRes;

/* A model pool (Mdl_InitPool): the memory pool its models and instances are allocated from,
 * and the lists (rings of pool blocks) of the MdlRes and MdlInst handles made in it. */
typedef struct MdlPool {
    MemPool *pool;
    MemPoolBlock models;
    MemPoolBlock instances;
    u8 pad_64[0xC];
} MdlPool;

/* A model's hit group (HITG and HBBX chunks, 0x50): offsets into the model's file that
 * Mdl_Relocate fills from the chunks. */
typedef struct {
    s32 hitg_offset;
    s32 verts_offset;
    s32 hbbx_offset;
    s32 unk_C;
    s32 hitg_offsets[8];
    s32 hbbx_offsets[8];
} MdlHitGroup;

/* A model's texture animation (MXTa chunk; MdlSections.tex_anims, tex_anim_count of them):
 * Mdl_RegisterTexAnims registers it as animation id. */
typedef struct {
    s32 frames; /* offset of its TexAnimFrame records in the model's file */
    u16 id;
    u16 frame_count;
} MdlTexAnim;

/* The record tables after a MdlRes's meshes (Mdl_GetSectionPtrs), in Mdl_Relocate's order. */
typedef struct {
    MdlMesh *meshes; /* mesh_count */
    MdlMotion *motions; /* motion_count */
    s32 *tracks; /* track_count */
    MdlHitGroup *hitgs; /* hitg_count */
    s32 *kaggs; /* kagg_count */
    MdlTexAnim *tex_anims; /* tex_anim_count */
} MdlSections;

/* The third byte of a draw mode: mostly how the model blends. */
typedef struct {
    u8 unk_0_0 : 1;
    u8 alpha_ref : 2; /* index of Mdl_SetTestMode's alpha test reference */
    u8 skip_mesh_0 : 1; /* mesh 0 is neither drawn nor collided with */
    u8 translucent : 1; /* Mdl_DrawMeshesB: no alpha reference, no depth write */
    u8 no_light_tex : 1;
    u8 unk_0_6 : 2;
} MdlBlend;

/* How a model is drawn (Obj3D.draw_mode, from ItemDefinition.draw_mode, MapPart.draw_mode,
 * MapObjNode.draw_mode, ActorDef.draw_mode, ActorPartDef.draw_mode), passed by value to the mesh
 * drawers and the layer filters. The 4-bit field at bit 7 and the two bits after it are read as
 * halfword bitfields. */
typedef union MdlDrawMode {
    u32 w;
    struct {
        u8 layer : 2; /* added to the caller's layer base (Mdl_SetLayer) */
        u8 pass0 : 1; /* drawn in the layer-0 pass (the pass filters, Enemy_Draw) */
        u8 no_pass3 : 1; /* left out of the layer-3 pass */
        u8 depth_sort : 1; /* layer from the depth of the model's centre (Mdl_SetLayerByDepth) */
        u8 no_depth_test : 1; /* Mdl_SetTestMode: ZTST always */
        u8 no_depth_write : 1; /* Mdl_SetTestMode: alpha test fails to the frame buffer only */
        u8 : 1;
        u8 : 5;
        u8 ungrouped
                : 1; /* drawn even outside any draw group (Map_DrawArea, Enemy_Draw's floor part) */
        u8 unk_1_6 : 1;
        u8 unk_1_7 : 1; /* Mdl_DrawMeshes, else Mdl_DrawMeshesB */
        MdlBlend blend;
        u8 unk_3;
    };
    struct {
        u16 : 7;
        u16 unk_0_7
                : 4; /* with unk_1_3 and unk_1_4: VU1 mode-word bits; any set needs the clipping microcode */
        u16 unk_1_3 : 1;
        u16 unk_1_4 : 1;
        u16 : 3;
        u16 : 16;
    };
} MdlDrawMode;

/* A bone's flag word. Mdl_UpdateBoneMatrices recomputes unk_0_2 and tree_hidden from the bit
 * before each and the parent's copy; the drawers skip a hidden or tree_hidden bone's mesh. */
typedef union {
    u64 w;
    struct {
        u8 unk_0_0 : 1;
        u8 unk_0_1 : 1;
        u8 unk_0_2 : 1; /* unk_0_1, or the parent's unk_0_2 */
        u8 hidden : 1;
        u8 hide_tree : 1; /* hides the bone and all its children */
        u8 tree_hidden : 1; /* hide_tree, or the parent's tree_hidden */
        u8 detached : 1; /* parented to detached_parent, not to the parent bone */
        u8 unk_0_7 : 1;
    };
} MdlBoneFlags;

typedef struct {
    Mtx m;
    Mtx detached_parent;
    Mtx base;
    Mtx blend_pose; /* Mdl_Animate blends from this pose while the instance's frame < 0 */
    Vec default_light; /* default_light_bone, uploaded with the mesh */
    f32 morph_weights[8]; /* the base shape's weight, then one per morph target */
    u8 index; /* its own number, 0xFF for the root */
    u8 parent; /* 0 is the root */
    u8 coll_mesh; /* the mesh the collision tests use, 0xFF for none */
    u8 unk_133;
    f32 scale;
    MdlBoneFlags flags;
} MdlBone;

/* The light set Mdl_UploadLights sends with a model: an ambient colour, four directional lights
 * and their colours. Each frame carries a copy (the area's, or default_lights). */
typedef struct MdlLights {
    Vec amb;
    Vec dir[4];
    Vec col[4];
    Vec extra_col; /* a fifth colour with no direction; scaled and blended with col[] */
} MdlLights;

/* One of an instance's two frames: its lights and its bones, bone 0 the root, bone i + 1 the
 * instance's mesh first_mesh + i. Mdl_GetFrameData returns the current one. */
typedef struct {
    s32 kind; /* MdlKind, copied by Mdl_CreateInstance */
    s32 glow_count;
    u8 pad_8[8];
    MdlLights lights;
    s32 dma_offset;
    u8 pad_B4[0xC];
    MdlBone bones[1]; /* bone_count + 1 */
} MdlFrame;

/* MdlInst.blend_curve: the easing Mdl_Animate applies to the blend while frame < 0. */
typedef enum MdlBlendCurve {
    MDL_BLEND_LINEAR = 0,
    MDL_BLEND_EASE_OUT_QUAD = 1, /* b * (2 - b) */
    MDL_BLEND_EASE_IN_QUAD = 2, /* b * b */
    MDL_BLEND_SMOOTH = 3, /* b * (3 + b * (b - 3)) */
    MDL_BLEND_EASE_IN_CUBIC = 4 /* b * b * b */
} MdlBlendCurve;

/* An instance of a model: its motion state and two frames (MdlFrame) of bone_count + 1 bones,
 * one built while the other is drawn. */
typedef struct {
    MdlRes **res;
    u16 first_mesh;
    u16 bone_count;
    union {
        struct {
            u16 motion;
            u16 unk_A;
        };
        u32 motion_w;
    };
    f32 frame;
    f32 prev_frame;
    f32 speed;
    f32 blend_in;
    f32 blend_out;
    f32 blend_frames; /* Mdl_Animate blends in from the old pose while frame < 0 */
    union {
        u32 flags;
        struct {
            u8 b0 : 1;
            u8 visible : 1;
            u8 b2 : 1;
            u8 batch_materials : 1;
            u8 textured : 1;
            u8 skinned : 1;
            u8 hide_frames : 2;
            u8 no_cull : 1;
            u8 blend_normalize : 1; /* Mdl_Animate: Mtx_LerpNormalizeB, else Mtx_LerpScaledB */
            u8 blend_curve : 3; /* MdlBlendCurve */
            u8 c5 : 3;
        };
    };
    u8 pad_28[8];
    Vec root_offset;
    u8 data[0]; /* two frames, MDL_FRAME_SIZE(bone_count) bytes each */
} MdlInst;

/* MdlMotionEvent.kind: what an animation event does. */
typedef enum MdlMotionEventKind {
    MDL_EVENT_SOUND = 0, /* Attack_PlaySe */
    MDL_EVENT_EFFECT = 1, /* Attack_SpawnSfx */
    MDL_EVENT_ATTACK = 2, /* Combat_UpdateAttack */
    MDL_EVENT_FLAGS = 3 /* Combat_DispatchAttack: un/hittable and invulnerable */
} MdlMotionEventKind;

/* One event of a motion: fires while the frame (in 1/2400 s) passes [start, end). Its values
 * are words of the motion's parameter table, which follows the events. */
typedef struct {
    s32 start;
    s32 end;
    u16 kind; /* MdlMotionEventKind */
    u16 id; /* sound, effect or enemy type */
    u8 offset; /* of the transform within the event's values */
    u8 pad_D;
    u16 param; /* index of the event's values in the parameter table */
} MdlMotionEvent;

typedef union {
    s32 i;
    f32 f;
} MdlMotionParam;

/* Called by Mdl_RunMotionEvents for each event the frame is inside; starting is set on the
 * frame its start was crossed. */
typedef void (*MdlMotionEventFn)(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev, f32 t,
        MdlMotionParam *params, u8 starting);

extern MdlLights default_lights;
extern Mtx mdl_mtx_identity;
/* Mdl_BindMaterial draws with it instead of a model's material while
 * game_settings.use_override_material is set; Mdl_InitMaterial fills it with the defaults. */
extern MdlMaterial mdl_override_material;

MdlInst **Mdl_CreateInstance(MdlPool *mp, MdlRes **res_handle, s32 first_mesh, s32 count);
void Mdl_DestroyInstance(MdlPool *mp, MdlInst **inst);
void Mdl_Free(MdlPool *mp, MdlRes **handle);
MdlFrame *Mdl_GetFrameData(MdlInst **handle);
f32 Mdl_GetMotionLength(MdlRes *res, u16 motion);
s32 Mdl_InitPool(MdlPool *mp, MemPool *pool);
MdlRes **Mdl_LoadChunk(MdlPool *mp, MemPoolBlock *file, StamChunk *chunk);
void Mdl_UploadLights(MdlFrame *frame, MdlLights *lights, Vec *center, Mtx *mtx, s32 point_lights,
        s32 glow_lights, s32 flags);
void Mdl_UploadLightsCopy(MdlFrame *frame, MdlLights *lights, Vec *center, Mtx *mtx,
        s32 point_lights, s32 glow_lights);
#endif
