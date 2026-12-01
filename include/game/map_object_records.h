#ifndef GAME_MAP_OBJECT_RECORDS_H
#define GAME_MAP_OBJECT_RECORDS_H

#include "common.h"
#include "game/mdl.h"
#include "game/fx.h"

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

/* The runtime state of a placed object (MapObjArea.states, parallel to MapObjArea.entries). */
typedef struct {
    Mtx transform;
    MdlInst **model;
    MdlInst **alternate_model;
    s32 unk_48;
    s32 unk_4C;
    u32 status : 2;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 unk_9 : 2;
    u32 light_index : 8; /* 0xFF: MapObjEntry.unk_21 */
    u32 b19 : 1;
    u32 b20 : 1;
    u32 b21 : 1;
    u32 b22 : 1;
    u32 b23 : 1;
    u32 drawn : 1;
    u32 b25 : 1;
    u32 b26 : 1;
    u32 b27 : 1;
    u32 b28 : 1;
    u32 b29 : 1;
    u32 b30 : 1;
    u32 b31 : 1;
    FxInstance *sfx;
    f32 alpha;
    f32 timer;
    f32 unk_60;
    u8 pad_64[0xC];
    Vec unk_70;
} MapObjState;

typedef struct {
    MdlRes **res;
    u32 count;
    u8 *motion_ids;
    s32 motion_offset;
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

/* A loaded map area (MapObj_Find). The chunk offsets and counts are what Map_FindChunk reads
   from the area's STAM chunks, named for the chunk tag. */
typedef struct MapObjArea {
    s32 id;
    MdlRes **res;
    s8 **work;
    s32 *script;
    Vec offset;
    s32 unk_20;
    s32 unk_24;
    s32 par_offset;
    s32 obj_offset;
    s32 chr_offset;
    s32 ite_offset;
    s32 ltd_offset;
    s32 ltp_offset;
    s32 se_offset;
    s32 unk_44;
    s32 sfx_offset;
    s32 grp_offset;
    s32 sys_offset;
    s32 fog_offset;
    s32 eff_offset;
    s32 node_offset;
    s32 rout_offset;
    s32 scr_offset;
    s32 msg_offset;
    u16 part_count;
    u16 entry_count;
    u16 spawn_count;
    u16 ite_count;
    u16 ltd_count;
    u16 ltp_count;
    u16 sfx_count;
    u16 se_count;
    u16 fog_count;
    u16 eff_count;
    u16 animation_count;
    u16 enemy_count;
    u16 unk_84;
    u16 unk_86;
    u16 unk_88;
    u16 unk_8A;
    s16 unk_8C;
    s16 unk_8E;
    u32 unk_90[2];
    u32 unk_98[2];
    u32 unk_A0[2];
    u32 unk_A8;
    s8 *unk_AC;
    s8 *unk_B0;
    s8 *sfx_list[32];
    s8 *parts;
    MapObjEntry *entries;
    MapSpawn *spawns;
    s8 *items;
    s8 *ltd;
    s8 *ltp;
    s8 *se;
    s8 *sfx_entries;
    s32 *grp;
    s8 *sys;
    s8 *unk_15C;
    s8 *scr;
    s8 *msg;
    s8 *fog;
    s8 *eff;
    MapObjNode *nodes;
    s8 *rout;
    s8 *part_states;
    s8 *spawn_states;
    MapObjState *states;
    s8 *item_states;
    MdlLights *lights;
    s32 *unk_18C;
    s8 *sfx_slots;
    MapObjAnimationMap *animations;
    s32 enemies[16];
    Flags8 flags;
} MapObjArea;
#endif
