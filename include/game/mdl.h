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
    union {
        Vec v;
        struct {
            s32 xI0, xI4, xI8, xIC;
        };
    };
    union {
        u8 **base;
        s8 **bases;
        s32 basei;
        s32 *basep;
        MdlFile *file;
    }; /* 0x10 handle of the file */
    u16 meshCount; /* 0x14 */
    u16 motionCount; /* 0x16 */
    u16 x18;
    u16 x1A;
    u16 x1C;
    u16 x1E;
    u16 x20;
    union {
        s16 refCount;
        u16 refCountu;
    }; /* 0x22 instances */
    s32 materials; /* 0x24 offset */
    s32 x28;
    union {
        s32 x2C;
        void *x2Cp;
    };
    u8 x30[0xC];
    union { /* 0x3C */
        s32 flags;
        Flags8 x3C;
        u8 x3Cb;
        struct {
            u8 kind : 3;
            u8 b3 : 1;
            u8 b4 : 1;
            u8 b5 : 1;
            u8 b6 : 1;
            u8 b7 : 1;
        };
        struct {
            u8 lo : 6;
            u8 hi : 1;
            u8 hi7 : 1;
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

/* One of an instance's two frames; bone 0 is the root. */
typedef struct {
    s32 x0;
    s32 x4;
    u8 x8[0xB8];
    MdlBone bones[1]; /* 0xC0 */
} MdlFrame;

typedef struct {
    union {
        MdlRes **res;
        struct {
            u16 x0, x2;
        };
    };
    union {
        u16 firstMesh;
        s16 firstMeshs;
        u8 x4b;
    };
    u16 boneCount; /* 0x06 */
    union {
        struct {
            u16 motion;
            u16 xA;
        };
        u32 x8;
        s32 x8i;
    };
    union {
        f32 frame;
        s32 xCi;
    }; /* 0x0C */
    union {
        f32 prevFrame;
        s32 x10i;
    };
    f32 x14;
    union {
        f32 x18;
        s32 x18i;
    };
    union {
        f32 x1C;
        s32 x1Ci;
    };
    f32 x20;
    union { /* 0x24 */
        s32 flags;
        Flags8 x24;
        struct {
            u8 x24lo : 6;
            u8 x24hi : 2;
        };
        struct {
            u8 g0 : 1;
            u8 g1 : 1;
            u8 g2 : 1;
            u8 g3 : 1;
            u8 g4 : 2;
            u8 g6 : 2;
            u8 h0 : 1;
            u8 h1 : 7;
        };
        struct {
            u8 x24b;
            u8 k0 : 2;
            u8 k2 : 3;
            u8 k5 : 3;
        };
        struct {
            u8 x24c;
            u8 k0_0 : 1;
            u8 lerpB : 1;
            u8 curve : 3;
            u8 k5_ : 3;
        }; /* blend-in (Mdl_Animate) */
    };
    u8 x28[8];
    Vec x30;
    union {
        u8 data[1];
        s8 datas[1];
    }; /* 0x40 two MdlFrame, boneCount + 1 bones each */
} MdlInst;
#endif
