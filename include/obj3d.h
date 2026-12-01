/* 0xD0-byte item objects (models of items in the world), kept in three pools:
 * item_object_bss_004AE370 (2x64, pool 0), item_object_bss_004AC970 (2x16, pool 1) and
 * item_object_spawn_bss_004AC630 (4, pool 2). */
#ifndef OBJ3D_H
#define OBJ3D_H

#include "common.h"
#include "game/fx.h"
#include "game/mdl.h"
#include "game/model.h"

typedef struct Obj3D {
    Mtx m; /* world matrix; m.m[3] is the position */
    Vec pos; /* Mtx_Compose's translate, rotate and scale */
    Vec rot;
    Vec scale;
    Vec offset; /* added to the position (ItemObj_OffsetAll, ItemMdl_SetTransform) */
    MdlDrawMode draw_mode;
    MdlInst **mdl;
    s8 *unk_88;
    struct MapObjArea **area;
    s32 tex_anim;
    u8 pad_94[8];
    s16 item_id; /* -1 = slot free */
    s16 pool; /* set by ItemObj_ClearTables */
    f32 unk_A0;
    u8 unk_A4;
    s8 unk_A5;
    s8 unk_A6;
    s8 unk_A7; /* -1 after init */
    union {
        struct {
            Flags8 unk_A8;
            Flags8 unk_A9; /* b1 = no parent transform, b2 = hidden */
        };
        u16 flags;
    };
    u16 unk_AA;
    s16 unk_AC;
    s16 unk_AE; /* -1 after init */
    f32 unk_B0;
    f32 alpha;
    FxInstance *sfx;
    FxInstance *sfx_weapon;
    FxInstance *sfx_armour[2][2];
} Obj3D;

extern Obj3D item_object_spawn_bss_004AC630[4];
extern Obj3D item_object_bss_004AC970[2][16];
extern Obj3D item_object_bss_004AE370[2][64];
#endif
