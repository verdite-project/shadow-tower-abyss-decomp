/* 0xD0-byte item objects (models of items in the world), kept in three pools:
 * item_objs_map (2x64, pool 0), item_objs_dropped (2x16, pool 1) and
 * item_mdl_objs (4, pool 2). */
#ifndef OBJ3D_H
#define OBJ3D_H

#include "common.h"
#include "game/fx.h"
#include "game/mdl.h"
#include "game/model.h"

typedef struct MapObjArea MapObjArea;

/* Obj3D.pool: which table the object comes from. */
typedef enum ItemObjPool {
    ITEM_OBJ_POOL_MAP = 0, /* item_objs_map[2][64], the map's placed items */
    ITEM_OBJ_POOL_DROPPED = 1, /* item_objs_dropped[2][16], items dropped in the world */
    ITEM_OBJ_POOL_MODEL = 2 /* item_mdl_objs[4], first-person and equipment models */
} ItemObjPool;

/* Obj3D.state: the model's load and animation state. */
typedef union {
    u8 b;
    struct {
        u8 loaded : 1; /* ItemMdl_Spawn made the model; it can draw and animate */
        u8 loading : 1; /* ItemMdl_Update started reading the model file */
        u8 first_person
                : 1; /* a view object (ItemObj_SpawnAt, the hands): front layer, never picked */
        u8 motion_loop : 1; /* ItemObj_SetRotation's motion: wraps at the end */
        u8 motion_once : 1; /* ItemObj_SetAnim's motion: stops at the end */
        u8 motion_done : 1; /* the frame no longer advances */
        u8 falling : 1; /* drops to ground_y (ItemObj_Drop, ItemObj_DropToGround) */
        u8 visible : 1; /* drawn, and its motion events run */
    } f;
} Obj3DState;

/* Obj3D.opts */
typedef union {
    u8 b;
    struct {
        u8 skip_bones : 1; /* ItemObj_Animate leaves the bone matrices alone (the off hand) */
        u8 own_transform : 1; /* no ItemDefinition model offset (MapItem.own_transform) */
        u8 spawned
                : 1; /* made at run time (a corpse's drop, ItemObj_SpawnFromMap), not a placed map item */
        u8 hand_bank : 1; /* Snd_RequestHandBank has been asked for its sounds */
        u8 b4 : 1;
        u8 b5 : 1;
        u8 b6 : 1;
        u8 b7 : 1;
    } f;
} Obj3DOpts;

/* The CAPS chunk of an item's model: the weapon capsule at 0x00, the pickup ray's second
 * point at 0x40, and the effect line at 0x60. */
typedef struct {
    CollSegment capsule; /* 0x00: p's w is the radius, d's w the length */
    u8 pad_20[0x20];
    Vec pick_b; /* 0x40 */
    u8 pad_50[0x10];
    CollSegment line; /* 0x60 */
} Obj3DCaps;

typedef struct Obj3D {
    Mtx m; /* world matrix; m.m[3] is the position */
    Vec pos; /* Mtx_Compose's translate, rotate and scale */
    Vec rot;
    Vec scale;
    Vec offset; /* added to the position (ItemObj_OffsetAll, ItemMdl_SetTransform) */
    MdlDrawMode draw_mode;
    MdlInst **mdl;
    Obj3DCaps *caps;
    MapObjArea **area;
    s32 tex_anim;
    u8 pad_94[8];
    s16 item_id; /* -1 = slot free */
    s16 pool; /* ItemObjPool */
    f32 fall_speed;
    u8 pick_delay;
    s8 unk_A5;
    s8 light_index;
    s8 fog_id; /* -1 after init */
    union {
        struct {
            Obj3DState state;
            Obj3DOpts opts;
        };
        u16 flags;
    };
    u16 map_item_id;
    s16 slot;
    s16 visibility_bit; /* -1 after init */
    f32 ground_y;
    f32 alpha;
    FxInstance *sfx;
    FxInstance *sfx_weapon;
    FxInstance *sfx_armour[2][2];
} Obj3D;

extern Obj3D item_mdl_objs[4];
extern Obj3D item_objs_dropped[2][16];
extern Obj3D item_objs_map[2][64];
#endif
