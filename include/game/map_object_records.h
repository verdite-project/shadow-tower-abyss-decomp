#ifndef GAME_MAP_OBJECT_RECORDS_H
#define GAME_MAP_OBJECT_RECORDS_H

#include "common.h"
#include "game/mdl.h"

/* One placed object of an area (MapObjArea.entries). */
/* One placed object of an area (MapObjArea.entries). */
/* One placed object of an area (MapObjArea.entries). */
/* One placed object of an area (MapObjArea.entries). */
typedef struct {
    u8 pad_00[0xC];
    s16 unk_0C;
    s16 unk_0E;
    s16 unk_10;
    u16 scale_x;
    u16 scale_y;
    u16 scale_z;
    u16 node_index;
    u16 id;
    u8 pad_1C[4];
    u8 unk_20;
    s8 unk_21;
    s8 unk_22;
    u8 pad_23;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 mode : 2;
        u8 b4 : 1;
        u8 b5 : 1;
        u8 b6 : 2;
    } flags;
    Flags8 unk_25;
    u8 pad_26[2];
    s16 item_id;
    u16 unk_2A;
    u8 pad_2C[4];
} MapObjEntry;

/* The definition a placed object refers to (MapObjArea.nodes, by MapObjEntry.node_index). */
typedef struct {
    u16 id;
    u8 unk_02;
    u8 pad_03;
    u16 type;
    u16 alternate_node_index;
    u16 unk_08;
    u8 pad_0A[2];
    u16 unk_0C;
    u16 unk_0E;
    u8 pad_10[2];
    Flags8 flags;
    Flags8 unk_13;
    u16 threshold;
    u8 resistance[6];
    union {
        u32 w;
        struct {
            Flags8 a, b, c, d;
        } f;
    } unk_1C; /* passed on as the draw key (MapObj_DrawAll) */
    Vec unk_20;
    u8 pad_30[0x10];
} MapObjNode;

typedef struct {
    Mtx transform;
    MdlInst **model;
    MdlInst **alternateModel;
    u8 pad48[8];
    union {
        u8 b;
        Bits8 f;
        struct {
            u8 value : 2;
        } status;
    } flags;
    struct {
        u8 b0 : 1;
        u8 value : 2;
    } flags51;
    Flags8 flags52;
    u8 pad53[9];
    f32 timer;
    u8 pad60[0x20];
} MapObjState;

typedef struct {
    u8 pad0[4];
    u32 count;
    u8 *motionIds;
    u8 padC[4];
} MapObjAnimationMap;

/* An actor to place. */
typedef struct {
    u8 x0[0x1A];
    u16 target; /* 0x1A */
    u8 x1C[6];
    u16 width, height; /* 0x22 on screen */
    u8 x26[7];
    s8 partModel; /* 0x2D */
    u8 x2E[0x26];
} MapSpawn;

typedef struct MapObjArea {
    s32 id;
    union {
        MdlRes **res;
        s8 *x4;
    }; /* 0x04 handle of its model */
    union {
        s8 *x8;
        s32 x8i;
    };
    union {
        s32 *xC;
        s32 xCi;
    };
    Vec offset; /* 0x10 */
    s32 x20;
    s32 x24;
    union {
        s32 x28[16];
        struct {
            s32 x28i, x2C, x30, x34, x38, x3C, x40, x44, x48, x4C, x50, x54, x58, x5C, x60, x64;
        };
    };
    s32 x68;
    union {
        u16 x6C;
        s16 x6Cs;
    };
    union {
        u16 entryCount;
        s16 x6Es;
    }; /* 0x6E */
    union {
        u16 x70;
        s16 x70s;
    };
    union {
        u16 x72;
        s16 x72s;
    };
    union {
        u16 x74;
        s16 x74s;
    };
    union {
        u16 x76;
        s16 x76s;
    };
    union {
        u16 x78;
        s16 x78s;
    };
    union {
        u16 x7A;
        s16 x7As;
    };
    union {
        u16 x7C;
        s16 x7Cs;
    };
    union {
        u16 x7E;
        s16 x7Es;
    };
    union {
        u16 x80;
        s16 x80s;
    };
    union {
        u16 x82;
        s16 x82s;
    };
    union {
        u16 x84;
        s16 x84s;
    };
    union {
        u16 x86;
        s16 x86s;
    };
    union {
        u16 x88;
        s16 x88s;
    };
    union {
        u16 x8A;
        s16 x8As;
    };
    union {
        u16 x8C;
        s16 x8Cs;
    };
    union {
        u16 x8E;
        s16 x8Es;
    };
    u32 x90[2];
    u32 x98[2];
    u32 xA0[2];
    u32 xA8;
    s8 *xAC;
    s8 *xB0;
    s8 *xB4[32];
    s8 *x134;
    MapObjEntry *entries; /* 0x138 */
    MapSpawn *spawns; /* 0x13C Actor.unk4AC indexes it */
    s8 *x140;
    s8 *x144;
    s8 *x148;
    s8 *x14C;
    s8 *x150;
    s32 *x154;
    s8 *x158;
    s8 *x15C;
    s8 *x160;
    s8 *x164;
    s8 *x168;
    s8 *x16C;
    MapObjNode *nodes; /* 0x170 */
    s8 *x174;
    s8 *x178;
    s8 *x17C;
    MapObjState *states; /* 0x180 */
    s8 *x184;
    s8 *x188;
    s32 *x18C;
    s8 *x190;
    MapObjAnimationMap *animations; /* 0x194 */
    s8 *x198[16];
    union {
        Bits8 x1D8;
        Flags8 x1D8g;
        u8 x1D8b;
    };
} MapObjArea;
#endif
