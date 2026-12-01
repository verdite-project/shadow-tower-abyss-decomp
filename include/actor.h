/* Actors: the player (id 0) and the enemies. EnemyData_Alloc allocates
 * one (0x750) and puts its handle in a slot of enemy_list_bss_004A4570; the player's
 * is also player_sbss_002022E4. Members named by offset are not understood. */
#ifndef ACTOR_H
#define ACTOR_H

#include "common.h"
#include "game/mdl.h"
#include "game/map_object_records.h"

struct ActorBody;
struct ActorPart;
struct ActorDef;
struct Obj3D;

/* The player's stats in the save data. */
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
    s16 x0, x2, x4, x6;
    u8 x8[0x28];
    union {
        u32 x30[8];
        struct {
            u8 x30b[0x18];
            s32 x48;
            s32 x4C;
        };
    };
    u32 x50[6];
    u8 x68[0x18];
    s16 x80, x82;
    u8 x84[4];
    s16 x88;
    u8 x8A[0xA];
    union {
        u8 x94;
        struct {
            u8 p0 : 1;
            u8 p1 : 1;
            u8 p2 : 1;
            u8 p3 : 1;
            u8 p4 : 1;
            u8 p5 : 1;
            u8 p6 : 1;
            u8 p7 : 1;
        };
    };
} PlayerStatus;

/* Motion/collision state inside ActorBody. The player's goes on from 0x360. */
typedef struct {
    f32 x0, x4, x8; /* scale */
    s8 *model; /* 0x0C the actor's x4; Enemy_UpdateModelMatrix sets up to x2C */
    struct ActorBody *base; /* 0x10 */
    struct ActorPart *parts;
    struct ActorBody *body; /* 0x18 the same as base */
    struct ActorDef *def;
    union {
        s8 *x20;
        s32 x20i;
    }; /* the actor's x514 */
    MdlInst **instHandle;
    MdlInst *inst;
    s8 *frame; /* 0x2C */
    u8 x30[0x10];
    Vec pos; /* 0x40 */
    union {
        Vec x50;
        s32 x50i[4];
    };
    Mtx x60;
    Vec xA0;
    Vec xB0;
    Vec xC0;
    union {
        Mtx xD0;
        f32 xD0f[4][4];
        struct {
            Vec xD0v;
            Vec xE0v;
            s32 xF0;
            s32 hit;
            s32 xF8;
            s8 *hitTri;
            Vec x100v;
        }; /* a collision hit */
    };
    Vec x110;
    Vec x120;
    Vec x130;
    Vec x140;
    u8 x150[4];
    s32 x154;
    u8 x158[4];
    s8 *x15C;
    u8 x160[0x120];
    Vec x280;
    u8 x290[0xD4];
    s32 x364;
    u8 x368[8];
    union {
        u8 x370b[0x10];
        struct {
            f32 x370;
            f32 x374;
            s8 *x378;
            f32 x37C;
        };
    };
    union {
        u8 x380b[0x10];
        struct {
            f32 x380;
            f32 x384;
            f32 x388;
            u32 x38C;
        };
    };
    PlayerStatus *status; /* 0x390 */
    s8 x394;
    s8 x395;
    union {
        s8 x396;
        u8 x396u;
    };
    s8 x397;
    s16 x398;
    s16 x39A;
    union { /* 0x39C */
        struct {
            u8 x39C;
            union {
                struct {
                    u8 d0 : 4;
                    u8 d4 : 1;
                    u8 d5 : 3;
                };
                u8 x39D;
            };
            union {
                struct {
                    u16 e0 : 6;
                    u16 e6 : 6;
                    u16 e12 : 1;
                    u16 e13 : 3;
                };
                struct {
                    u8 x39E;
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
            Flags8 x3A0;
            union {
                Flags8 x3A1;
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
        Flags8 x3A2;
        struct {
            u8 i0 : 5;
            u8 i5 : 2;
            u8 i7 : 1;
        };
    };
    u8 x3A3;
    f32 x3A4;
    u8 x3A8[4];
    union {
        u8 x3AC;
        s8 x3ACs;
    };
    union {
        u8 x3AD;
        s8 x3ADs;
    };
    union {
        u8 x3AE;
        s8 x3AEs;
    };
    u8 x3AF;
    void *x3B0;
    void *x3B4;
    s16 x3B8;
    s16 x3BA;
    s16 x3BC;
    u8 x3BE;
    u8 x3BF;
    struct Obj3D *x3C0;
    struct Obj3D *x3C4;
    struct Obj3D *x3C8;
    union {
        s8 x3CC;
        u8 x3CCu;
    };
    union {
        s8 x3CD;
        u8 x3CDu;
    };
    union {
        s8 x3CE;
        u8 x3CEu;
    };
    union {
        s8 x3CF;
        u8 x3CFu;
    };
    f32 x3D0;
    union {
        u8 x3D4;
        s8 x3D4s;
    };
    union {
        u8 x3D5;
        s8 x3D5s;
    };
    union {
        Flags8 x3D6;
        struct {
            u8 x3D6lo : 4;
            u8 x3D6hi : 4;
        };
    };
    union {
        Flags8 x3D7;
        struct {
            u8 k0 : 1;
            u8 k1 : 2;
            u8 k3 : 5;
        };
    };
    u8 x3D8[8];
    u16 x3E0[8];
    union {
        Vec v3F0;
        struct {
            f32 x3F0;
            f32 x3F4;
            f32 x3F8;
            f32 x3FC;
        };
    };
    u8 x400[0x10];
    s32 x410;
    struct Obj3D *x414;
    u16 x418;
    u16 x41A;
    u8 x41C[2];
    u16 x41E;
    s8 x420;
    s8 x421;
    u16 x422;
    u8 x424[4];
    f32 x428;
    f32 x42C;
    union {
        f32 x430;
        s32 x430i;
    };
    union {
        f32 x434;
        s32 x434i;
    };
    union {
        f32 x438v[4];
        struct {
            f32 x438, x43C, x440, x444;
        };
    };
    s8 *x448[2];
    void *x450;
    f32 x454;
    u8 x458[8];
    union {
        u16 x460[8];
        struct {
            u16 x460a;
            u16 x462[7];
        };
    };
    u16 x470[8];
    u8 x480[0x20];
    u32 x4A0[8];
} ActorCtl;

typedef struct ActorBody {
    Vec pos; /* 0x000 */
    Vec x10;
    Vec rot; /* 0x020 .y is the yaw */
    Vec x30;
    Vec x40;
    Vec scale; /* 0x050 */
    Mtx m; /* 0x060 */
    u8 xA0[0x10];
    MdlInst **inst; /* 0x0B0 handle */
    u8 xB4, xB5, xB6, xB7;
    u8 xB8[8];
    s8 *xC0;
    s8 *xC4;
    s8 *xC8;
    u8 xCC[0x34];
    Vec x100;
    u8 x110[0x10];
    union {
        struct {
            u16 x120lo : 2;
            u16 x120m : 8;
        };
        u8 x120;
        struct {
            u8 m0 : 1;
            u8 m1 : 1;
            u8 m2 : 6;
        };
    };
    s32 x124[8];
    u8 x144[0x28];
    s32 x16C; /* 0x16C the def's x0 at the start */
    f32 height; /* 0x170 between bones xB5 and xB4 */
    u8 x174[0xC];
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
    s32 sfx;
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

/* File data of an actor and of a part. */
typedef struct ActorDef {
    u16 unk_0;
    u8 unk_2[8];
    u16 radius; /* 0x00A */
    union {
        u16 unk_C;
        struct {
            u8 unk_C_lo : 3;
            u8 unk_C_hi : 5;
        };
        Bits8 unk_C_bits;
    };
    u16 height; /* 0x00E */
    u8 unk_10[0x230];
    ActorColor unk_240;
    u16 unk_244;
    u16 unk_246;
    u16 unk_248;
    u8 unk_24A[6];
    u16 stat_gain[8]; /* 0x250 added to the base stats on a kill */
    u16 drop_item[4]; /* 0x260 */
    u8 unk_268[0x28];
    f32 unk_290;
    f32 unk_294;
    u8 unk_298[0x14];
    Flags8 unk_2AC;
    Bits8 unk_2AD;
    u8 unk_2AE[0x32];
    u16 id;
    u8 unk_2E2;
    u8 pad_2E3[0x3D];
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
    u8 unk_30[0x30];
    ActorColor unk_60;
    u8 unk_64[0x3C];
    Vec unk_A0;
} ActorPartDef;

typedef void (*ActorProc)(struct Actor *, f32);

typedef struct Actor {
    union {
        u16 id;
        s16 ids;
    }; /* 0x000 0 is the player */
    u16 slot;
    union {
        s8 *x4;
        s32 x4i;
    }; /* 0x004 handle of its model data */
    union {
        s8 *x8;
        s32 x8i;
        ActorBody **bodyHandle;
    }; /* 0x008 handle of its body */
    union {
        u8 **dataHandle;
        s32 xCi;
    };
    s32 x10; /* offsets into the data, from here */
    s32 x14;
    s32 x18[24];
    s32 x78;
    s32 partCount; /* 0x07C */
    u8 x80;
    u8 unk81; /* count; 0 means none (Enemy_GetCollider) */
    u8 unk82[0x18]; /* indexed by u8 into the unk51C table */
    u8 x9A[4][0x100];
    u8 x49A[2];
    s32 x49C;
    s32 x4A0;
    union {
        s32 x4A4;
        s32 *scripti;
        void **script;
    }; /* handle of its ScriptMgr */
    union {
        s32 unk4A8;
        MapObjArea **area;
    };
    u16 unk4AC;
    s16 x4AE;
    union {
        s8 *unk4B0;
        ActorDef *def;
    };
    union {
        s8 *unk4B4;
        ActorPartDef *partDefs[24];
        s32 partDefi[24];
    };
    s32 x514;
    union {
        s8 *unk518;
        ActorBody *body;
    };
    union {
        s32 unk51C;
        s8 *x51C;
        ActorPart *parts;
    };
    u8 x520[0x18];
    union {
        s32 x538;
        void *animate;
    };
    ActorProc collide; /* 0x53C callbacks; the player's are PlayerProc_* */
    ActorProc update;
    ActorProc updateMove;
    void *attack;
    u8 x54C[4];
    Vec x550;
    Vec x560;
    u8 x570[0x10];
    u8 x580[0x20];
    union { /* 0x5A0 */
        struct {
            u16 h0 : 1;
            u16 h1 : 1;
            u16 h2 : 1;
            u16 dataSlot : 8;
        };
        struct {
            Flags8 x5A0;
            Flags8 flags5A1;
        };
    };
    u8 x5A2[0xE];
    union {
        Flags8 flags5B0;
        struct {
            u8 a0 : 3;
            u8 a3 : 3;
            u8 a6 : 2;
        };
    };
    Flags8 flags5B1;
    union {
        Flags8_6x2 flags5B2;
        struct {
            u8 c0 : 2;
            u8 c2 : 4;
            u8 c6 : 2;
        };
    };
    union {
        Flags8 flags5B3;
        struct {
            u8 d0 : 2;
            u8 d2 : 2;
            u8 d4 : 2;
            u8 d6 : 2;
        };
    };
    union {
        Flags8 flags5B4;
        struct {
            u8 e0 : 7;
            u8 e7 : 1;
        };
    };
    union {
        ActorFlags5B5 flags5B5;
        struct {
            u8 f0 : 4;
            u8 f4 : 2;
            u8 f6 : 2;
        };
        Flags8 x5B5;
    };
    Flags8 flags5B6;
    Flags8 flags5B7;
    f32 unk5B8;
    f32 unk5BC;
    f32 unk5C0;
    f32 unk5C4;
    f32 unk5C8;
    f32 unk5CC;
    f32 unk5D0;
    f32 unk5D4;
    f32 unk5D8;
    f32 unk5DC;
    f32 x5E0[7];
    u8 x5FC[7];
    u8 x603;
    u16 x604;
    u8 x606[2];
    s8 unk608;
    s8 unk609;
    s8 unk60A;
    s8 unk60B;
    u8 x60C[4];
    s8 x610;
    s8 x611;
    union {
        s8 x612;
        u8 x612u;
    };
    union {
        s8 x613;
        u8 x613u;
    };
    union {
        f32 x614;
        s32 x614i;
    };
    u8 x618[0x28];
    Vec x640;
    u8 x650[0x10];
    Vec x660;
    Vec x670;
    Vec x680;
    u8 x690[0x10];
    Vec x6A0;
    u16 x6B0;
    u16 x6B2;
    union {
        s16 unk6B4[2];
        u16 x6B4[2];
    }; /* indexed by flags5B0.f.b0 */
    u8 unk6B8;
    u8 unk6B9;
    s16 unk6BA;
    f32 unk6BC;
    u8 x6C0;
    u8 x6C1;
    u8 x6C2[0xE];
    s16 x6D0;
    s16 x6D2;
    s8 x6D4;
    s8 x6D5;
    union {
        s8 x6D6;
        u8 x6D6u;
    };
    u8 x6D7[9];
    Vec x6E0;
    Vec x6F0;
    Vec x700;
    u16 unk710;
    u16 unk712;
    u8 x714[0x3C];
} Actor;

extern Actor *player_sbss_002022E4;

static inline ActorCtl *Player_GetCtl(void) {
    if (player_sbss_002022E4 == 0) {
        return 0;
    }
    if (player_sbss_002022E4->unk518 == 0) {
        return 0;
    }
    return &player_sbss_002022E4->body->ctl;
}
#endif
