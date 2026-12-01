/* Models. Mdl_LoadChunk makes a MdlRes from a STAM chunk,
 * Mdl_CreateInstance an instance of it; both are used through handles. */
#ifndef GAME_MDL_H
#define GAME_MDL_H

#include "common.h"

/* What a file handle points at. */
typedef struct {
    s32 data;
    s32 x4;
} MdlFile;

/* One mesh of a model: offsets from MdlRes.base. */
typedef struct {
    s32 geom;
    s32 material;
    s32 worldMtx; /* 0 is none */
    s32 localMtx;
} MdlMesh;

/* Motion list entries and their tracks (after the meshes). */
typedef struct {
    s32 data;
    u16 firstTrack;
    u16 trackCount;
} MdlMotion;

typedef struct {
    Vec center; /* 0x00 Mdl_SetLayerForMesh depth-sorts the model at this point */
    union {
        u8 **base;
        MdlFile *file;
        s32 *base_w;
        s32 base_i;
    }; /* 0x10 handle of the file */
    u16 mesh_count; /* 0x14 */
    u16 motion_count; /* 0x16 */
    u16 unk_18;
    u16 unk_1A;
    u16 unk_1C;
    u16 unk_1E;
    u16 unk_20;
    s16 ref_count; /* 0x22 instances */
    s32 materials; /* 0x24 offset */
    s32 unk_28;
    s32 **textures; /* 0x2C the archive Mdl_BindTexture looks textures up in, if any */
    u8 pad_30[0xC];
    union { /* 0x3C */
        u32 flags;
        struct {
            u8 kind : 3;
            u8 b3 : 1;
            u8 b4 : 1;
            u8 b5 : 1;
            u8 b6 : 1;
            u8 b7 : 1;
        };
    };
    MdlMesh meshes[1]; /* 0x40 */
} MdlRes;

typedef struct {
    Mtx m; /* 0x000 */
    Mtx x40;
    Mtx base; /* 0x080 */
    Mtx xC0;
    Vec x100;
    Vec x110;
    Vec x120;
    u8 index; /* 0x130 its own number, 0xFF for the root */
    u8 parent; /* 0x131 0 is the root */
    u8 x132;
    u8 x133;
    f32 scale; /* 0x134 */
    union {
        u64 x138;
        struct {
            u8 f0 : 1;
            u8 f1 : 1;
            u8 f2 : 1;
            u8 f3 : 1;
            u8 f4 : 1;
            u8 f5 : 1;
            u8 f6 : 1;
            u8 f7 : 1;
        };
        struct {
            u8 f03 : 3;
            u8 f031 : 1;
            u8 f041 : 1;
            u8 f051 : 1;
            u8 f062 : 2;
        };
    };
} MdlBone;

/* The light set Mdl_DrawLit lights a model with: an ambient colour, four directional lights and
 * their colours. Each frame carries a copy (the area's, or glow_init_bss_0030D0E0). */
typedef struct {
    f32 amb[4] __attribute__((aligned(16))); /* 0x00 */
    f32 dir[4][4]; /* 0x10 */
    f32 col[4][4]; /* 0x50 */
    f32 unk_90[4];
} MdlLights;

extern MdlLights glow_init_bss_0030D0E0;
extern Mtx mtx_identity_001F2340;

/* One of an instance's two frames; bone 0 is the root. */
/* One of an instance's two frames: its lights and its bones, bone 0 the root, bone i + 1 the
 * instance's mesh first_mesh + i. Mdl_GetFrameData returns the current one. */
typedef struct {
    s32 kind; /* 0x00 MdlRes.kind, copied by Mdl_CreateInstance */
    s32 unk_4;
    u8 pad_8[8];
    MdlLights lights; /* 0x10 */
    s32 unk_B0;
    u8 pad_B4[0xC];
    MdlBone bones[1]; /* 0xC0 bone_count + 1 */
} MdlFrame;

/* An instance of a model: its motion state and two frames (MdlFrame) of boneCount + 1 bones,
 * one built while the other is drawn. */
typedef struct {
    MdlRes **res; /* 0x00 */
    u16 first_mesh; /* 0x04 */
    u16 bone_count; /* 0x06 */
    union {
        struct {
            u16 motion; /* 0x08 */
            u16 unk_A;
        };
        u32 motion_w;
    };
    f32 frame; /* 0x0C */
    f32 prev_frame; /* 0x10 */
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 blend_frames; /* 0x20 Mdl_Animate blends in from the old pose while frame < 0 */
    union { /* 0x24 */
        u32 flags;
        struct {
            u8 b0 : 1;
            u8 b1 : 1;
            u8 b2 : 1;
            u8 b3 : 1;
            u8 b4 : 1;
            u8 b5 : 1;
            u8 b6 : 2;
            u8 c0 : 1;
            u8 blend_normalize : 1; /* Mdl_Animate: Mtx_LerpNormalizeB, else Mtx_LerpScaledB */
            u8 blend_curve : 3; /* Mdl_Animate: the easing of the blend */
            u8 c5 : 3;
        };
    };
    u8 pad_28[8];
    Vec unk_30;
    u8 data[1]; /* 0x40 two MdlFrame */
} MdlInst;

/* What an instance handle points at: the pool block (core.h's Blk_Pool_Alloc) that holds it. */
typedef struct {
    MdlInst *inst;
    u8 *cur;
} MdlInstBlock;

MdlInst **Mdl_CreateInstance(s32 *pool, MdlRes **res, s32 first_mesh, s32 count);
f32 Mdl_GetMotionLength(MdlRes *res, u16 motion);
MdlFrame *Mdl_GetFrameData(MdlInstBlock *blk);
void Mdl_DrawLit(MdlFrame *o, MdlLights *lights, Vec *center, Mtx *at, s32 t0, s32 t1, s32 t2);
void Mdl_DrawLitWrap(MdlFrame *o, MdlLights *lights, Vec *center, Mtx *at, s32 t0, s32 t1);
#endif
