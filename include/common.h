#ifndef COMMON_H
#define COMMON_H

#include "types.h"

/* Types shared across the game code (from KiskarFisk's shadow-tower-abyss). */
typedef struct {
    f32 x, y, z, w;
} Vec;

typedef struct {
    Vec m[4];
} Mtx;

typedef Vec CollisionVector[1] __attribute__((aligned(16)));

/* A quadword in pieces: GS packets, VU data. */
typedef union {
    u128 q;
    u64 d[2];
    u32 w[4];
    f32 f[4];
} Qword;

typedef union {
    u128 q[2];
    u32 w[8];
} Qword2;

typedef struct {
    f32 x, y;
} Vec2;

typedef struct {
    f32 v[4];
} Float4;

typedef struct {
    u8 r, g, b, a;
} Color;

typedef union {
    u32 w;
    u8 b[4];
} ColorWord;

/* One flag byte; bN is the bitfield declared after N bits. */
typedef union {
    u8 b;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
        u8 b3 : 1;
        u8 b4 : 1;
        u8 b5 : 1;
        u8 b6 : 1;
        u8 b7 : 1;
    } f;
} Flags8;

typedef union {
    u8 b;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
        u8 b3 : 1;
        u8 b4 : 1;
        u8 b5 : 1;
        u8 b6 : 2;
    } f;
} Flags8_6x2;

/* One byte of single-bit flags (Flags8 is the same in a union with the byte). */
typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
} Bits8;

/* Angles in float: PI, a full turn, 1/TWO_PI. WRAP(x) folds x into [-PI, PI). */
#define PI 3.1415927f
#define TWO_PI 6.2831855f
#define INV_TWO_PI 0.15915494f
#define WRAP(x)                                                \
    ((((PI + (x)) - TWO_PI * (s32)(INV_TWO_PI * (PI + (x)))) + \
             ((PI + (x)) < 0.0f ? TWO_PI : 0.0f)) -            \
            PI)

static inline f32 u2f(u32 x) {
    return x;
}

static inline u32 umin(u32 a, u32 b) {
    return a > b ? b : a;
}

static inline s32 isZero(s32 x) {
    return !(x != 0);
}

static inline s32 clamp(s32 v, s32 hi) {
    if (v < 0) {
        v = 0;
    }
    if (hi < v) {
        v = hi;
    }
    return v;
}

static inline f32 u2fScale(u32 x, f32 k) {
    f32 f = x;

    return f * k;
}

/* Plain records the units spelled alike, named by their shape (rename when the use is clear). */
typedef struct {
    s32 x0;
    s32 x4;
} Word2;

typedef struct {
    s32 a;
    s32 b;
    s32 c8;
    s32 c;
} Word4;

typedef struct {
    s32 a, b;
} Rec8;

typedef struct {
    Vec p;
    Vec d;
} Rec20;

typedef struct {
    u128 q[4];
} Quad4;

typedef struct {
    u128 a, b;
} Rec20B;

typedef struct {
    s32 w[16];
} Word16;

typedef struct {
    unsigned char : 2;
    unsigned char f : 1;
    char pad[15];
} Rec10;

typedef struct {
    unsigned char f : 1;
    char pad[15];
} Rec10B;

typedef union {
    u128 q;
    Vec v;
} Rec10C;

typedef struct {
    s32 a, b, c, d;
} Rec10D;

typedef struct {
    u64 a;
    u64 b;
} Dword2;

typedef struct {
    Vec m[2];
} Rec20C;

typedef struct {
    Vec s;
    Vec e;
} Rec20D;

typedef struct {
    s32 *p;
} Rec4;

typedef struct {
    s32 v[12];
} Word12;

typedef struct {
    s16 x, y;
} Rec4B;

typedef struct {
    unsigned char : 4;
    unsigned char f : 1;
    char pad[15];
} Rec10G;

typedef struct {
    unsigned char : 1;
    unsigned char f : 1;
    char pad[15];
} Rec10H;

typedef struct {
    unsigned char : 3;
    unsigned char f : 1;
    char pad[3];
} Rec4C;

typedef struct {
    unsigned char : 2;
    unsigned char f : 1;
    char pad[3];
} Rec4D;

typedef struct {
    s32 a;
    s32 b;
} Word2B;

typedef struct {
    Qword a;
    Qword b;
} Rec20E;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
} Word4B;

typedef struct {
    unsigned char : 1;
    unsigned char f : 1;
} Rec1;

typedef struct {
    s32 st;
    s32 pad[3];
} Word4C;

/* Plain records the units spelled alike, named by their shape (rename when the use is clear). */
typedef struct {
    u8 pad[0x140];
} Byte320;

typedef struct {
    f32 a[4];
    f32 b[4];
} Float8;

typedef struct {
    u8 b[4];
} Byte4;

typedef struct {
    u8 pad[8];
    u16 x8;
} Reca;

typedef struct {
    u8 a, b, c, d;
} Rec4a;

/* One inventory entry (PlayerData.inventory[item id]; GAME.md, Equipment and items). */
typedef struct {
    u8 durability;
    u8 wear; /* the wear remainder */
    u8 count;
    u8 rounds; /* rounds loaded */
} InventoryEntry;

typedef struct {
    f32 x, y, z;
    s32 w;
} Word1a;

typedef struct {
    u8 pad[0x30];
    f32 v[4];
} Rec40a;

typedef struct {
    u8 p : 1;
    u8 v : 1;
} Rec1a;

typedef struct {
    u8 pad[0x22];
    s16 x22;
} Rec24;

typedef struct {
    u8 pad[0x16];
    u16 x16;
} Rec18;

typedef struct {
    u8 pad[0x10];
    s32 x10;
} Rec14;

typedef struct {
    u8 pad[2];
    u8 x2;
} Byte3;

typedef struct {
    f32 a;
    f32 b;
} Float2;

typedef struct {
    u8 pad[0xE];
    u16 xE;
} Rec10a;

typedef struct {
    f32 v[8];
} Float8a;

/* The damage part of an attack (GAME.md, Damage): copied in two rows (head, tail). */
typedef struct AttackDamage {
    union {
        struct {
            u16 damage[6]; /* Slash, Break, Pierce, Element, Solvent, Spirit */
            f32 scale; /* Combat_RandomizeDamage multiplies physical damage by it */
        };
        Float4 head;
    };
    union {
        u32 inflict[8]; /* status effect chances, percent (Player_RollStatusEffect) */
        Float8a tail;
    };
} AttackDamage;

/* What a hit does: ActorDef.attacks[8], FxInstance.attack, the player's (Player_CalcAttack),
 * and the EnemyType records' damage part. */
typedef struct Attack {
    AttackDamage hit;
    union { /* 0x030 */
        u32 flags;
        struct {
            u8 part : 4; /* the body part the armour wear goes to, 4 = any (Equip_DamageArmor) */
            u8 kind : 3; /* the main damage type (Equip_CheckAmmo for the player's weapon) */
            u8 unk_30_7 : 1;
            u8 unk_31_0 : 1;
            u8 magic : 1; /* Player_TakeMagicHit, not Player_TakePhysicalHit */
            u8 hp_percent : 1; /* takes the player's HP down to 1% of the maximum */
            u8 no_damage : 1;
            u8 unk_31_4 : 4;
        };
    };
    u16 unk_34; /* EnemyCmd_FindSpawnPoint: the script's argument must be in [unk_34, unk_36) */
    u16 unk_36;
    u8 angle; /* degrees: the cone the script's cosine is tested against */
    u8 priority; /* the lowest of the attacks that pass is chosen */
    u8 chance; /* percent */
    u8 cooldown; /* tenths, before the attack can be chosen again */
    u8 pad_3C[4];
} Attack;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 r : 6;
} Rec1b;

typedef union {
    u128 q[4];
    f32 f[16];
} Rec40c;

typedef struct {
    u8 b0 : 1;
} Rec1c;

typedef struct {
    u8 b[0x40];
} Byte64;

typedef struct {
    Vec a;
    f32 x10;
    f32 x14;
    f32 x18;
    u8 b1C;
    u8 b1D;
    u8 b1E;
    u8 b1F;
    u16 h20;
    u8 b22;
    u8 used;
    u8 pad[0xC];
} Rec30;

typedef struct {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
    u8 x4;
    u8 x5;
} Byte6;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
} Rec1d;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
} Rec1e;

typedef struct {
    u8 p : 2;
    u8 v : 1;
} Rec1f;

typedef struct {
    u16 v[8];
} Half8;

typedef struct {
    u8 pad[8];
    u8 x8;
} Byte9;

typedef struct {
    s32 *p;
    s32 n;
    f32 f;
    void *fn;
    s32 a;
    s32 b;
    void *cb;
} Rec1ca;

typedef union {
    u32 w;
    struct {
        u8 r, g, b, a;
    } c;
} Word1b;

typedef struct {
    f32 x, z;
} Rec8b;
#endif
