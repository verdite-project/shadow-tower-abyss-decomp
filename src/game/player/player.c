#include "actor.h"
#include "m2c.h"
#include "common.h"
#include "game/math.h"
#include "obj3d.h"
#include "game/core.h"
#include "game/data.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/item.h"
#include "game/model.h"
#include "game/player.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/collision.h"
#include "game/map.h"
#include "game/map_object.h"
#include "game/script.h"
#include "game/mdl.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/entity.h"
#include "game/effect.h"

typedef struct {
    MdlInst *h;
} H_Player_DrawWeapon;

typedef struct {
    u128 q[10];
} Big;

typedef struct {
    u8 pad0[0x36];
    u8 x36[0xB6 - 0x36];
    u8 xB6, xB7, xB8, xB9;
    u8 padBA[4];
    u16 xBE;
    u16 xC0;
    u8 xC2;
} T158;

typedef struct {
    u8 pad0[0x1E];
    s16 x1E;
    u8 pad20;
    s8 x21;
    s8 x22;
    u8 pad23[5];
    u8 b0 : 3;
    u8 b3 : 1;
} N;

typedef struct {
    u8 pad0[0x26];
    s16 x26;
} C8;

typedef struct {
    u8 pad0[0xC];
    u8 lo : 4;
    u8 hi : 4;
    u8 m : 3;
} S1;

typedef struct {
    u16 a : 7;
    u16 v : 6;
} BF_Player_DrawWeapon_;

typedef struct {
    u8 pad[0xC];
    u8 xC;
    u8 xD;
} Q15C;

typedef struct {
    u16 h[6];
    u8 padC[4];
    s32 w[6];
    u8 pad28[9];
    Bits8 f31;
    u8 pad32[0xE];
} D;

typedef struct {
    u8 pad[0x9C];
    s16 x9C;
} R_Player_DrawWeapon;

typedef struct {
    s32 w[9];
    s32 hit;
    s32 pad;
    u8 *tri;
    s32 w2[4];
} Res_Player_UpdateEquipSounds;

typedef struct {
    u8 pad[0x18];
    s8 *m18;
    u8 pad1C[0x382];
    u16 lo : 6;
    u16 f6 : 6;
    u16 b12 : 1;
    u16 f13 : 3;
    u8 m3A0[0x1F];
    u8 m3BF;
} P_Player_CheckFrontWall;

typedef struct {
    u8 pad[0xC];
    u8 t : 4;
    u8 r : 4;
    u8 padD[3];
    f32 x, y, z;
} Tri;

typedef struct {
    Vec p;
    u8 pad10[0x14];
    s32 x24;
    u8 pad28[4];
    Tri *x2C;
    u8 pad30[0x10];
} Hit;

typedef struct {
    u8 pad : 3;
    u8 b3 : 1;
    u8 rest : 4;
} BFb;

typedef struct {
    u8 pad[0x54];
    s16 x54;
    s16 x56;
} T;

typedef struct {
    u8 pad[3];
    u8 x3;
} PlayerEquipEntry;

typedef struct {
    u8 pad[0x2C];
    f32 x2C;
    u32 x30;
    u32 x34;
} K;

typedef struct {
    u8 b0 : 4;
    u8 f : 3;
    u8 b7 : 1;
} F30;

typedef struct {
    u16 h[6];
    u8 padC[4];
    u8 y[0x20];
    F30 f30;
    u8 pad31[0xF];
} X_Player_HandleAttackInput;

typedef struct {
    u8 pad0[0xC];
    u8 c0 : 4;
    u8 c4 : 4;
    u8 d0 : 3;
    u8 d3 : 5;
} PlayerSlide;

typedef struct {
    f32 f[12];
    u32 x30;
    u32 x34;
} Out;

typedef struct {
    u8 pad0[0x280];
    Vec v280;
    u8 pad290[0x3C0 - 0x290];
    Vec v3C0;
    u8 pad3D0[0x20];
    f32 x3F0;
    f32 x3F4;
    f32 x3F8;
} PlayerFrame;

typedef struct {
    u8 b0 : 1;
    u8 f1 : 2;
    u8 r : 5;
} B7;

typedef struct {
    u8 pad[0x3A1];
    Bits8 m3A1;
    u8 pad2[0x3D5 - 0x3A2];
    u8 m3D5;
    Bits8 m3D6;
    B7 m3D7;
} S_Player_UpdateMagicState;

typedef struct {
    u8 pad[0x16];
    u16 n;
} H_Player_UpdateArmBones;

typedef struct {
    u16 lo : 5;
    u16 mid : 5;
    u16 rest : 6;
} B_Player_UpdateArmBones__;

typedef struct {
    u8 a;
    u8 b;
    B_Player_UpdateArmBones__ q;
} E;

typedef union {
    u8 b;
    struct {
        u8 b0 : 1;
        u8 b1 : 2;
        u8 b3 : 5;
    } f;
} F3;

typedef struct {
    u16 h[6];
    u8 padC[4];
    u8 y[0x20];
    F30 f30;
    u8 pad31[0xF];
} X_Player_UpdateArmBones__;

typedef union {
    u128 q[2];
    f32 f[8];
} M;

typedef struct {
    s16 p0;
    s16 a[3];
    s16 p8;
    s16 b[3];
} Buf;

typedef struct {
    u8 pad[0x20];
    f32 x20;
    f32 x24;
} R;

typedef struct {
    u8 pad[0xF];
    s8 b;
    s16 h[5];
} PlayerSdata;

typedef struct {
    u8 pad[0x10];
    f32 x, y, z;
} P_Player_UpdateFrame;

typedef struct {
    unsigned int : 3;
    unsigned int f : 1;
} B_Player_IsMoving;

typedef struct {
    unsigned int : 14;
    unsigned int f : 4;
} B_Player_IsActionLocked;

typedef struct {
    char pad[0x25];
    unsigned char : 1;
    unsigned char f : 1;
} BF_25_1_1;

extern Flags8 D_00222A50[];
extern u8 player_bss_004B4C40[0x10];
extern s32 player_sbss_002022BC;
extern u32 sound_sbss_002022B8;
extern s32 gs_packet_sdata_00201C5C;
extern f32 player_data_001F2080[];
extern f32 player_data_001F2084[];
extern f32 player_data_001F208C[];
extern f32 player_data_001F2090[];
extern f32 player_data_001F2094[];
extern f32 player_data_001F209C[];
extern f32 player_data_001F20C0[];
extern f32 player_data_001F20C4[];
extern f32 player_data_001F20C8[];
extern f32 player_data_001F20D0[];
extern f32 player_data_001F20D4[];
extern f32 player_data_001F20D8[];
extern f32 matrix_from_data_001F210C[];
extern Mtx matrix_from_data_001F2170;
extern u8 player_bss_004B4CE0[0x10];
extern f32 player_bss_004B4CEC[];
extern u8 player_bss_004B4CD0[0x10];
extern f32 player_bss_004B4CDC[];
extern u8 glow_init_bss_0030D0E0[0x90];
extern Vec player_bss_004B4CF0;
extern Flags8 D_00222A53[];
extern f32 player_bss_004B4D00[0x4];
extern f32 player_bss_004B4D04[];
extern f32 player_bss_004B4D08[];
extern f32 player_bss_004B4D0C[];
extern u8 D_00222A54[];
extern Vec matrix_from_data_001F2140;
extern u16 menu_bss_00317230[];
extern f32 player_bss_0031723C[];
extern f32 player_bss_00317254[];
extern f32 D_00317258[];
extern f32 player_bss_00317274[];
extern f32 D_00317278[];

typedef union {
    MapObjArea **a;
    s32 b;
} U_gMapSbss_00201E80;

extern U_gMapSbss_00201E80 map_sbss_00201E80;
extern Rec70 *player_sdata_00201E20;
extern u32 player_data_001F3860[][8];
extern s32 hud_marker_bss_004B4BE0[];
extern Vec player_bss_004B4C50[0x1];
extern Vec player_bss_004B4C60[0x1];
extern Vec player_bss_004B4C70[0x1];
extern Vec player_bss_004B4C80[0x1];
extern Vec player_bss_004B4C90[0x1];
extern Vec player_bss_004B4CA0[0x1];
extern Vec player_bss_004B4CB0[0x1];
extern Vec player_bss_004B4CC0[0x1];
extern f32 player_bss_00317240[];
extern f32 player_bss_0031724C[];
extern f32 player_bss_00317250[];
extern f32 player_bss_0031726C[];
extern f32 player_bss_00317270[];

void Player_UpdateEquipSounds(Actor *a0);
s32 Player_UpdateHeldItem(Actor *a0);
void Player_UpdatePickup(Actor *a, Rec34 *p);
void Player_HandleAction(Actor *a, Rec34 *e);
s32 Player_CheckFrontWall(void);
s32 Player_CheckLedge(void);
void Player_UpdateInput(s8 *arg0, s8 *arg1);
void Player_HandleAttackInput(Actor *a0, K *a1);
void Player_HandleMagicInput(Actor *a, Pad *pad);
void Player_HandleWeaponSwitch(Actor *arg0, Arg_Player_DrawWeapon *arg1);
void Player_ReadStick(s8 *arg0, In_Player_ReadStick *in);
void Player_UpdateWalk(Actor *a, f32 *in);
void Player_UpdateTurn(s8 *arg0, f32 *a);
void Player_UpdateFall(Actor *a, In_Player_UpdateFall *in, f32 dt);
void Player_UpdateSlide(Actor *a, In_Player_UpdateFall *in, f32 dt);
void Player_MapControls(Actor *a, Out *o);
void Player_UpdateAttackState(Actor *a);
void Player_UpdateMagicState(Actor *a);
void Player_UpdateSwitchState(Actor *a);
void Player_StartAttackMotion(u8 a0);
void Player_StartMagicMotion(u8 a0);
void Player_StartSwitchMotion(u8 a0);
void Player_SetArmMotion(f32 t, f32 b, u16 idx, s32 flags, f32 c);
s32 Player_ApplyDamage(s32 n, s32 a1, s32 a2, s32 a3);
void Camera_LookAt(Vec *dir, f32 t);
void *Mdl_GetFrameData(void *);
void Mdl_SetLayerTex(s32, ActorColor, s32, s32);
void Mdl_DrawLitWrap(void *, s32, s32, void *, s32, s32);
void Mdl_DrawMeshesC(void *, MdlInst *, s8 *, s32, ActorColor, s32);
void Seg_Init(Float8 *, f32 *, f32 *, f32);
s32 Equip_GetSlotItem(s32);
E *MapObj_FindCollider(MapObjArea *, void *);
void Map_LoadArea(void *, void *, s32);
void sceVu0InterVector(void *, void *, void *, f32);
void sceVu0RotMatrixX(void *, void *, f32);
void sceVu0RotMatrixY(void *, void *, f32);
void sceVu0ApplyMatrix(Vec *, void *, Vec *);
void sceVu0CopyVector(void *, void *);
s32 MapColl_CapsuleCastAll(void *, void *, void *, u8, u8);
s32 MapColl_CapsuleCast(void *, void *, void *, u16, u8, u8);
void sceVu0ScaleVector(void *, void *, f32);
void sceVu0AddVector(void *, void *, void *);
void sceVu0SubVector(Vec *, void *, void *);
void sceVu0Normalize(void *, void *);
u8 Enemy_GetAttachMatrix(u16 *, void *, Mtx *);
void Player_GetForwardVector(Vec *);
s32 rand(void);
void Player_RecalcStats(s32);
s32 Item_GetType(s32);
void ItemObj_Free(void *);
Obj3D *ItemObj_Spawn(s32);
ItemDefinition *Item_GetTable(void);
void sceVu0CopyMatrix(void *, void *);
s32 Sfx_GetState(void *, void *);
R *Chest_CheckOpen(void);
void sceVu0InversMatrix(f32 (*)[4], f32 *);
void ItemObj_GetScale(Obj3D *, Vec *);
void sceVu0MulMatrix(f32 *, f32 (*)[4], f32 (*)[4]);
void ItemObj_GetMatrix(s8 *, s8 *);
s32 Event_CheckTrigger(Q_Event_FindEnemyByMotion *);
void Inventory_Give(s32);
s16 Player_UseItem(s32);
f32 sceVu0InnerProduct(Vec *, Vec *);
E *Item_GetData(s16);
void Player_CalcAttack(void *, u8 *, s8);
s32 Player_PlayMoveSe(u8, u8);
void sceVu0OuterProduct(Vec *, Vec *, Vec *);
s32 MapColl_SphereCastAll(void *, void *, void *, u8, u8);
s32 MapColl_SphereCast(void *, void *, void *, u16, u8, u8);
void Attack_PlaySe(s32, s32, Arg_PlayerProc_Collide *, s32, s32);
s32 Attack_SpawnSfx(s32, s8 *, s32, s32, Arg_PlayerProc_Collide *, s32, s32);
void Combat_UpdateAttackWrap(s32, s32, s32, Arg_PlayerProc_Collide *, s32, s32);
void MapObj_SnapToGround(f32 *, f32 *, f32, f32);
f32 Mdl_GetMotionLength(MdlRes *, u16);
void Mdl_AnimateWrap(MdlInst *, u16, f32);
void Mdl_UpdateBoneMatricesCur(void *, void *);
void Player_UpdateEquipModel(Obj_Player_UpdateEquipModel *, s32);
s32 Enemy_IsDead(Actor *);
u16 Enemy_GetMaxHp(Actor *);
u16 Rand_Next(u32);
void sceVu0RotMatrixZ(MtxF *, MtxF *, f32);
void sceVu0CameraMatrix(void *, Vec *, Vec *, Vec *);
void Pool_Free(void *, void *);
s32 ActorList_FromHandle(u16 *);
void Enemy_UpdateModelMatrix(Actor *);
void Arc_LoadFile(s32, s8 *, s8 ***, u32 *);
u64 Tex_HashName(u8 *);
void *Tex_Find(u64, s32 **);

/* Player_DrawWeapon____ */

/* Player_DrawWeapon___ */

/* Player_DrawWeapon__ */

void Player_DrawWeapon(Actor *o) {
    u32 sv;
    H_Player_DrawWeapon *h;
    s32 x;
    s8 *s1;
    s32 i;
    ActorPart *e;
    ActorPartDef *p;
    u8 k;
    u8 v;
    ActorColor c;
    ActorColor c2;
    Rec20C m;

    sv = D_00222A50[0].f.b3;
    if (o == NULL) {
        return;
    }
    if (!o->x5A0.f.b0 || !o->x5A0.f.b2) {
        return;
    }
    h = *(H_Player_DrawWeapon **)(o->unk518 + 0xB0);
    x = *((s32 *)h->h->res);
    s1 = Mdl_GetFrameData((void *)(h));
    o->flags5A1.f.b6 = 1;
    if (!h->h->x24.f.b1) {
        return;
    }
    D_00222A50[0].f.b3 = 1;
    *(Big *)(s1 + 0x10) = (*(Big *)player_bss_004B4C40);
    c = o->def->unk_240;
    D_00222A50[0].f.b4 = 1;
    Mdl_SetLayerTex((s32)h, c, 5, 0);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, gs_packet_bss_002F1420[0]);
    GsPkt_SetReg(0x41, gs_packet_bss_002F1420[0]);
    GsPkt_Flush();
    Mdl_DrawLitWrap(s1, 0, x, s1 + 0x280, 0, 2);
    Fog_ApplyDefault();
    for (i = 0; i < o->x78; i++) {
        v = o->x9A[1][i];
        p = o->partDefs[v];
        if ((u32)i <= 1 || i == 15 || i == 29) {
            continue;
        }
        if (v == 0xFF) {
            c2 = o->def->unk_240;
        } else {
            c2 = p->unk_60;
        }
        if (!c2.f8.f.b3) {
            Mdl_DrawMeshesC((void *)*((s32 *)h->h->res), h->h, s1, i, c2, 0);
        }
        k = o->x9A[2][i];
        p = o->partDefs[k];
        e = &o->parts[k];
        if (k == 0xFF) {
            continue;
        }
        if (e->sfx == 0) {
            continue;
        }
        if (e->unk_160.f.b2) {
            continue;
        }
        Seg_Init(&m, p, &p->unk_10, p->unk_0.w);
        Sfx_SetColor(e->sfx, &m);
        Sfx_SetTransform((s8 *)(e->sfx), (s8 *)(((s1 + (i + 1) * 0x140) + 0xC0)));
    }
    D_00222A50[0].f.b4 = 0;
    GsPkt_CloseChain();
    D_00222A50[0].f.b3 = sv;
    Mdl_FlushLayer();
}

inline s8 *get_Player_DrawWeapon__(void) {
    if (player_sbss_002022E4 == NULL) {
        return NULL;
    }
    if (player_sbss_002022E4->unk518 == NULL) {
        return NULL;
    }
    return &player_sbss_002022E4->body->ctl;
}

s32 Player_GetEquipSlot(s32 a) {
    s8 *p;
    s8 *q;
    s32 v;

    p = get_Player_DrawWeapon__();
    if (p == NULL) {
        return 1;
    }
    q = *(s8 **)(p + 0x3C8);
    if (q == NULL) {
        return 1;
    }
    if (!((Flags8 *)(q + 0xA8))->f.b0 || !((Flags8 *)(q + 0xA8))->f.b7) {
        return 1;
    }
    v = (s16)Equip_GetSlotItem(4);
    if ((v >= 300 && v <= 311) || (v >= 340 && v < 344)) {
        if ((a >= 4 && a <= 14) || (a >= 18 && a < 29)) {
            return 0;
        }
    }
    if (v == 0x14B || v == 0x14C) {
        if (a == 3 || a == 17) {
            return 0;
        }
    }
    if (v == 0x152 || v == 0x153) {
        if (a != 4 && a != 18) {
            return 0;
        }
    }
    return 1;
}

#define E80 (&map_sbss_00201E80.a)

static inline f32 wrap(f32 x) {
    f32 t = PI + x;

    return ((t - TWO_PI * (s32)(INV_TWO_PI * t)) + (t < 0.0f ? TWO_PI : 0.0f)) - PI;
}

static inline f32 rad(u32 d) {
    f32 f = d;

    return PI * f / 180.0f;
}

void Player_UpdateArea(Actor *a) {
    ActorCtl *p;
    N *n;
    S1 *s1;
    MapObjArea *m;
    MapObjArea *mm;
    u8 *e;
    f32 *k;
    f32 f;
    Word1b col;
    MtxF mt;
    Vec v;

    p = &a->body->ctl;
    n = 0;
    if (*(s32 *)(a->unk518 + 0x274) == 0) {
        return;
    }
    s1 = (S1 *)p->hitTri;
    (*(MapObjArea ***)&player_sbss_002022BC) = 0;
    if (E80[2] != 0) {
        n = (N *)MapObj_FindCollider(*E80[2], &p->xD0);
        if (n != 0) {
            (*(MapObjArea ***)&player_sbss_002022BC) = E80[2];
        }
    }
    if (E80[3] != 0 && n == 0) {
        n = (N *)MapObj_FindCollider(*E80[3], &p->xD0);
        if (n != 0) {
            (*(MapObjArea ***)&player_sbss_002022BC) = E80[3];
        }
    }
    if (n != 0) {
        MapObjArea **h;

        e = 0;
        h = (*(MapObjArea ***)&player_sbss_002022BC);
        if (n->x1E != -1) {
            e = &((T158 *)(*h)->x158)->x36[n->x1E * 8];
        }
        if (e != 0) {
            Map_LoadArea((void *)(*h), (void *)(e), n->b3);
        }
    } else if (((C8 *)p->base->xC8) != 0) {
        mm = (MapObjArea *)p->base->xC0;
        e = 0;
        (*(MapObjArea ***)&player_sbss_002022BC) = (MapObjArea **)Map_FindLoaded((s32)mm);
        if (((C8 *)p->base->xC8)->x26 != -1) {
            e = &((T158 *)mm->x158)->x36[((C8 *)p->base->xC8)->x26 * 8];
        }
        if (e != 0) {
            Map_LoadArea((void *)(mm), (void *)(e), (s32)(0));
        }
    }
    if ((*(MapObjArea ***)&player_sbss_002022BC) != 0 &&
            (m = *(*(MapObjArea ***)&player_sbss_002022BC)) != 0) {
        if (sound_sbss_002022B8 != m->id) {
            if (E80[2] != 0 && *E80[2] != 0 && E80[2] != (*(MapObjArea ***)&player_sbss_002022BC)) {
                MapObj_SendEvent(*E80[2], 0);
            }
            if (E80[3] != 0 && *E80[3] != 0 && E80[3] != (*(MapObjArea ***)&player_sbss_002022BC)) {
                MapObj_SendEvent(*E80[3], 0);
            }
            MapObj_SendEvent(m, 1);
            MapState_SetVisited(m->id);
            player_sbss_002022DC = 0.0f;
        }
        sound_sbss_002022B8 = m->id;
        if (player_sbss_002022DC >= 60.0f) {
            f = 1.0f;
        } else {
            f = 1.0f / (60.0f - player_sbss_002022DC);
        }
        col.w = gs_packet_sdata_00201C5C;
        col.c.r = Lerpf(u2f(col.c.r), u2f(((T158 *)m->x158)->xB6), f);
        col.c.g = Lerpf(u2f(col.c.g), u2f(((T158 *)m->x158)->xB7), f);
        col.c.b = Lerpf(u2f(col.c.b), u2f(((T158 *)m->x158)->xB8), f);
        col.c.a = Lerpf(u2f(col.c.a), u2f(((T158 *)m->x158)->xB9), f);
        gs_packet_sdata_00201C5C = col.w;
        k = (f32 *)Map_GetFogEntry(m, 0);
        player_data_001F2080[0] = Lerpf(player_data_001F2080[0], k[0], f);
        player_data_001F2084[0] = Lerpf(player_data_001F2084[0], k[1], f);
        player_data_001F208C[0] = Lerpf(player_data_001F208C[0], k[3], f);
        player_data_001F2090[0] = Lerpf(player_data_001F2090[0], k[8], f);
        player_data_001F2094[0] = Lerpf(player_data_001F2094[0], k[9], f);
        player_data_001F209C[0] = Lerpf(player_data_001F209C[0], k[11], f);
        player_data_001F20C0[0] = Lerpf(player_data_001F20C0[0], k[4], f);
        player_data_001F20C4[0] = Lerpf(player_data_001F20C4[0], k[5], f);
        player_data_001F20C8[0] = Lerpf(player_data_001F20C8[0], k[6], f);
        player_data_001F20D0[0] = Lerpf(player_data_001F20D0[0], k[4], f);
        player_data_001F20D4[0] = Lerpf(player_data_001F20D4[0], k[5], f);
        player_data_001F20D8[0] = Lerpf(player_data_001F20D8[0], k[6], f);
        sceVu0InterVector(player_data_001F2070, k + 0x14, player_data_001F2070, f);
        sceVu0InterVector(matrix_from_data_001F2100, k + 0x10, matrix_from_data_001F2100, f);
        matrix_from_data_001F210C[0] = 127.9f;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 1.0f;
        v.w = 1.0f;
        sceVu0RotMatrixX(&mt, &matrix_from_data_001F2170,
                WRAP(-(PI * (f32)(u32)((T158 *)m->x158)->xBE / 180.0f)));
        sceVu0RotMatrixY(&mt, &mt, WRAP(PI * (f32)(u32)((T158 *)m->x158)->xC0 / 180.0f));
        sceVu0ApplyMatrix(&v, &mt, &v);
        sceVu0InterVector((Vec *)player_bss_004B4CE0, &v, (Vec *)player_bss_004B4CE0, f);
        player_bss_004B4CEC[0] = 1.0f;
        player_sdata_00201E24 = Lerpf(u2f(player_sdata_00201E24), u2f(((T158 *)m->x158)->xC2), f);
        player_sbss_002022DC += 1.0f;
        if (n != 0) {
            if (n->x22 != -1) {
                e = m->x188 + n->x22 * 0xA0;
            } else if (n->x21 != -1) {
                e = m->x188 + n->x21 * 0xA0;
            } else {
                e = glow_init_bss_0030D0E0;
            }
            sceVu0InterVector((Vec *)player_bss_004B4C40, e, (Vec *)player_bss_004B4C40, 0.2f);
            sceVu0InterVector(player_bss_004B4C50, e + 0x10, player_bss_004B4C50, 0.2f);
            sceVu0InterVector(player_bss_004B4C60, e + 0x20, player_bss_004B4C60, 0.2f);
            sceVu0InterVector(player_bss_004B4C70, e + 0x30, player_bss_004B4C70, 0.2f);
            sceVu0InterVector(player_bss_004B4C80, e + 0x40, player_bss_004B4C80, 0.2f);
            sceVu0InterVector(player_bss_004B4C90, e + 0x50, player_bss_004B4C90, 0.2f);
            sceVu0InterVector(player_bss_004B4CA0, e + 0x60, player_bss_004B4CA0, 0.2f);
            sceVu0InterVector(player_bss_004B4CB0, e + 0x70, player_bss_004B4CB0, 0.2f);
            sceVu0InterVector(player_bss_004B4CC0, e + 0x80, player_bss_004B4CC0, 0.2f);
            sceVu0InterVector(
                    (Vec *)player_bss_004B4CD0, e + 0x90, (Vec *)player_bss_004B4CD0, 0.2f);
            player_bss_004B4CDC[0] = 127.9f;
        }
    }
    if (s1->m == 2) {
        p->x3BF = s1->lo;
    }
}

#undef E80

static inline void hit(ActorCtl *p, MtxF *r, MtxF *mp) {
    s8 *o;

    if (!p->x3A1.f.b7 && p->g7 > 10) {
        o = (void *)Sfx_Spawn(0x1DD, 0, 0, 0);
        if (o != 0) {
            sceVu0RotMatrixY(
                    mp, &matrix_from_data_001F2170, WRAP(*(f32 *)(((s8 *)p->body) + 0x24)));
            sceVu0CopyVector((Vec *)mp->m[3], (Vec *)r);
            Sfx_SetTransform((s8 *)((s32)o), (s8 *)(mp));
            Player_PlayStepSe(0x10);
        }
    }
}

s32 Player_CheckLadder(Actor *a) {
    ActorCtl *p;
    s32 i;
    s32 j;
    s8 *n;
    s8 ***q;
    s8 ***q2;
    s32 i2;
    Vec f;
    Vec e;
    MtxF m;
    MtxF t;

    p = &a->body->ctl;
    sceVu0CopyVector(&e, &p->pos);
    e.w = 1.0f;
    sceVu0CopyVector(&f, &p->pos);
    f.w = 1.0f;
    e.y = -29000.0f;
    memset(&m, 0, 0x40);
    for (i = 0, q = (s8 ***)(&map_sbss_00201E80.a + 2); i < 2; i++, q++) {
        if (*q != 0 && **q != 0 &&
                MapColl_CapsuleCastAll((void *)((**q)), (void *)(&m), (void *)(&e), 0x80, 1)) {
            hit(p, &m, &t);
            return 1;
        }
    }
    for (i2 = 0, q2 = (s8 ***)(&map_sbss_00201E80.a + 2); i2 < 2; i2++, q2++) {
        if (*q2 != 0 && (n = **q2) != 0) {
            for (j = 0; j < *(u16 *)(n + 0x6E); j++) {
                if (!MapColl_CapsuleCast((void *)(n), (void *)(&m), (void *)(&e), j, 0x80, 1) ==
                        0) {
                    hit(p, &m, &t);
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 Player_CheckCeiling(s8 *a0) {
    Float8 ray;
    Word16 res;
    s32 j;
    s8 *o;
    s32 i;
    s8 ***pp;
    s32 **q;
    s8 *p;

    p = *(s8 **)(a0 + 0x518) + 0x180;
    sceVu0CopyVector(ray.a, p + 0x40);
    ray.a[3] = 1.0f;
    sceVu0CopyVector(ray.b, p + 0x40);
    ray.b[3] = 1.0f;
    ray.a[1] = *(f32 *)(*(s8 **)(p + 0x10) + 0x14);
    ray.b[1] += 220.0f;
    memset(&res, 0, 0x40);
    for (i = 0, q = (s32 **)(&map_sbss_00201E80.a + 2); i < 2; i++, q++) {
        if (*q != 0 && **q != 0 &&
                MapColl_CapsuleCastAll(
                        (void *)((void *)(**q)), (void *)(&res), (void *)(&ray), 8, 1) != 0) {
            return 1;
        }
    }
    for (i = 0, pp = (s8 ***)(&map_sbss_00201E80.a + 2); i < 2; i++, pp++) {
        if (*pp != 0) {
            o = **pp;
            if (o != 0) {
                for (j = 0; j < *(u16 *)(o + 0x6E); j++) {
                    if (!MapColl_CapsuleCast(
                                (void *)(o), (void *)(&res), (void *)(&ray), j, 8, 1) == 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

static inline s8 *cur_Player_DrawWeapon(void) {
    if (player_sbss_002022E4 == 0) {
        return 0;
    }
    if (player_sbss_002022E4->unk518 == 0) {
        return 0;
    }
    return &player_sbss_002022E4->body->ctl;
}

void Player_SpawnStepSfx(Actor *a0) {
    s8 *s1;
    s32 s0;
    f32 m[16];
    s8 *c;
    f32 t, h, n;

    s1 = &a0->body->ctl;
    if (((BF_Player_DrawWeapon_ *)(a0->unk518 + 0x520))->v > 8) {
        s0 = 0;
        switch (*(u8 *)(s1 + 0x3BF)) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 15:
            break;
        case 1:
            s0 = (s32)(void *)Sfx_Spawn(0x1DB, 0, 0, 0);
            break;
        case 5:
            s0 = (s32)(void *)Sfx_Spawn(0x1DE, 0, 0, 0);
            break;
        case 6:
            s0 = (s32)(void *)Sfx_Spawn(0x1DD, 0, 0, 0);
            break;
        case 14:
            s0 = (s32)(void *)Sfx_Spawn(0x1DD, 0, 0, 0);
            break;
        }
        if (s0 != 0) {
            sceVu0RotMatrixY(m, (s8 *)&matrix_from_data_001F2170,
                    WRAP(*(f32 *)(*(s8 **)(s1 + 0x18) + 0x24)));
            c = cur_Player_DrawWeapon();
            if (c != 0) {
                sceVu0CopyVector(m + 12, c + 0x40);
            }
            m[13] += 220.0f;
            Sfx_SetTransform((s8 *)(s0), (s8 *)(m));
        }
        Player_PlayStepSe(*(u8 *)(s1 + 0x3BF));
    }
    if (((BF_Player_DrawWeapon_ *)(s1 + 0x3A0))->v >= 20) {
        t = 30.0f * *(f32 *)(s1 + 0x54);
        h = t / 1000.0f;
        n = h / 2.0f - 9.0f;
        if (n == 0.0f) {
            n = 1.0f;
        }
        s0 = (s32)((h * h) / (1800.0f / n));
        if (s0 > 0) {
            Player_ApplyDamage(s0, 1, 1, 1);
            *(s32 *)(*(s8 **)(s1 + 0x390) + 0x48) = 60;
        }
    }
}

#undef E80

static inline void tail(Actor *a0, ActorCtl *s1, Vec *v) {
    Mtx m;
    Vec d;
    Vec r;

    if (((s32)s1->base->xC8) != 0) {
        Enemy_GetAttachMatrix((u16 *)a0, s1, &m);
        sceVu0SubVector(&d, v, &s1->base->x100);
        d.w = 1.0f;
        sceVu0ApplyMatrix(&r, &m, &d);
        sceVu0AddVector(v, &s1->base->x100, &r);
        Player_GetForwardVector(&d);
        d.w = 0.0f;
        sceVu0ApplyMatrix(&r, &m, &d);
        a0->body->rot.y = Vec_YawAngle(&r);
    }
    v->y -= 220.0f;
    s1->pos.x = v->x;
    s1->pos.z = v->z;
    if (!(fabsf(s1->pos.y - v->y) <= 100.0f)) {
        s1->pos.y = v->y;
    } else {
        s1->pos.y = Lerpf(s1->pos.y, v->y, 0.5f);
    }
    Player_UpdateArea(a0);
    s1->x3A4 *= 0.8f;
    if (!(s1->x3A4 <= -0.002f)) {
        s1->x3A4 = 0.0f;
    }
    Player_SpawnStepSfx(a0);
    s1->x50.y = 0.0f;
    s1->x3A2.f.b0 = 1;
    s1->g7 = 0;
}

static inline void push(ActorCtl *s1) {
    Vec w;

    if (!s1->e12) {
        sceVu0SubVector(&w, &player_bss_004B4CF0, &s1->body->pos);
        w.w = 0.0f;
        sceVu0Normalize(&w, &w);
        sceVu0ScaleVector(&w, &w, 200.0f);
        sceVu0AddVector(&s1->x50, &s1->x50, &w);
        s1->x50.y -= 196.0f;
        if (s1->x154 != 0 && (((Q15C *)s1->x15C)->xD & 7) == 1 &&
                ((((Q15C *)s1->x15C)->xC & 0xF) == 12 || (((Q15C *)s1->x15C)->xC & 0xF) == 13)) {
            s1->e6 += 3;
        }
    }
}

void PlayerProc_UpdateMove(Actor *a0) {
    ActorCtl *s1;
    u16 n;
    s8 *t;
    Vec v;

    t = a0->unk518;
    ((Flags8 *)(t + 0x522))->f.b0 = 0;
    s1 = (ActorCtl *)(t + 0x180);
    if (s1->x154 != 0 && s1->hit != 0) {
        sceVu0ScaleVector(&v, &s1->x140, 100.0f);
        sceVu0AddVector(&v, &v, &s1->x130);
        v.y = s1->xD0v.y;
        tail(a0, s1, &v);
    } else if (s1->hit != 0) {
        sceVu0CopyVector(&v, &s1->xD0v);
        tail(a0, s1, &v);
    } else if (s1->x154 != 0) {
        sceVu0ScaleVector(&s1->pos, &s1->x140, 100.0f);
        sceVu0AddVector(&s1->pos, &s1->pos, &s1->x130);
        s1->pos.y -= 120.0f;
    }
    if ((n = s1->e6) != 0) {
        if (n < 15) {
            push(s1);
        } else if (!s1->e12) {
            if (s1->hit != 0) {
                s1->e6 = 0;
            } else if (s1->x154 != 0) {
                if ((((Q15C *)s1->x15C)->xD & 7) == 1 && (((Q15C *)s1->x15C)->xC & 0xF) != 12 &&
                        (((Q15C *)s1->x15C)->xC & 0xF) != 13) {
                    s1->e13++;
                }
            } else {
                s1->e13++;
            }
            if (s1->e13 > 5) {
                s1->e6 = 0;
            }
        }
    }
    if (Player_CheckLadder(a0)) {
        ScreenFx_EnableWeather(1);
        s1->h7 = 1;
        if (s1->x3AC == 0) {
            (void *)Sfx_Spawn(0x1F0, 0, 1, 0);
            s1->x3AC = rand() % 30 + 30;
        } else {
            s1->x3AC--;
        }
    } else {
        ScreenFx_EnableWeather(0);
        s1->h7 = 0;
    }
    if (!(s1->pos.x <= 29000.0f)) {
        s1->pos.x = 29000.0f;
    }
    if (s1->pos.x < -29000.0f) {
        s1->pos.x = -29000.0f;
    }
    if (!(s1->pos.y <= 18000.0f)) {
        s1->pos.y = 18000.0f;
    }
    if (s1->pos.y < -29000.0f) {
        s1->pos.y = -29000.0f;
    }
    if (!(s1->pos.z <= 29000.0f)) {
        s1->pos.z = 29000.0f;
    }
    if (s1->pos.z < -29000.0f) {
        s1->pos.z = -29000.0f;
    }
    if (!(s1->pos.y < 18000.0f) || Player_CheckCeiling(a0)) {
        Player_AddHp(-9999);
    }
}

#undef E80

static inline void reset_Player_DrawWeapon_(void) {
    ActorCtl *p;
    s8 *base;

    if (player_sbss_002022E4 == NULL) {
        p = NULL;
    } else if ((base = player_sbss_002022E4->unk518) == NULL) {
        p = NULL;
    } else {
        p = (ActorCtl *)(base + 0x180);
    }
    if (p != NULL) {
        Player_SetArmMotion(0.0f, 0.0f, 0, 0, 1.0f);
        p->x3CC = 0;
        p->x3CD = 0;
        p->x3CE = 0;
        p->x3CF = 0;
        p->x3D5 = 0;
        p->x3D4 = 0;
        p->x3D6.f.b5 = 0;
    }
}

static inline s32 mode(void) {
    ActorCtl *p = Player_GetCtl();

    if (p == 0) {
        return 0;
    }
    return p->w14;
}

static inline s32 flag1(void) {
    ActorCtl *p = Player_GetCtl();

    if (p == 0) {
        return 0;
    }
    return p->x3D6.f.b1;
}

void PlayerProc_Update(Actor *a0, f32 dt) {
    ActorCtl *q;
    ActorCtl *s;
    s32 o394;
    s8 *t;
    s32 i;
    s32 o395;
    u8 buf[0x38];
    s32 v;

    s = (ActorCtl *)(a0->unk518 + 0x180);
    o394 = s->x394;
    o395 = s->x395;
    s->x3A1.f.b5 = 0;
    s->x3A2.f.b3 = 0;
    s->x3AD = 0;
    s->x3AE = 0;
    if (D_00222A53[0].f.b4 && s->x3A2.f.b4) {
        q = (ActorCtl *)(a0->unk518 + 0x180);
        sceVu0CopyVector(&q->x50, &zero_vec_003139A0);
        q->x50.y -= 3920.0f * dt;
        reset_Player_DrawWeapon_();
        q->body->rot.x =
                Lerpf(q->body->rot.x, 1.5707964f, (u2f(q->x41E) / 90.0f) * (u2f(q->x41E) / 90.0f));
        if (q->x41E > 0x2D) {
            Game_TryRequestEvent(0x28);
        } else {
            q->x41E++;
        }
        return;
    }
    Player_UpdateHeldItem(a0);
    q = Player_GetCtl();
    if (q != 0) {
        if (q->x444 <= 0.0f) {
            q->x430 = q->x434 = 0.0f;
        } else {
            q->x430 = q->x438 * sinf(q->x444);
            q->x434 = q->x43C * sinf(q->x444);
            q->x438 = q->x438 * q->x440;
            q->x43C = q->x43C * q->x440;
            q->x444 -= 1.0f;
        }
    }
    if (!Game_GetBusy() && !mode()) {
        PlayerData_TickStatus();
        Player_UpdateStatusDamage();
        PlayerData_TickBuffs();
        Player_UpdateEquipEffects();
    }
    s->x420 = -1;
    s->x421 = -1;
    if (Player_GetWorstStatus(&s->x420, &s->x421)) {
        s->x422++;
    } else {
        s->x422 = 0;
    }
    Player_UpdateStatusEffects();
    Player_RecalcStats(3);
    Player_RefreshEquipModel(0);
    memset(buf, 0, 0x38);
    if (!Game_GetBusy()) {
        if (!D_00222A52[0].f.b2 || D_00222A11[0] != 0) {
            Player_MapControls(a0, buf);
        }
    }
    if (s->x3AF < 0x2D) {
        memset(buf, 0, 0x38);
        s->x3AF++;
    }
    if (s->x3A2.f.b1) {
        Camera_LookAt(s->x400, s->x37C);
    }
    if (!Game_GetBusy() && !mode()) {
        if (s->w22) {
            Player_UpdateSlide(a0, buf, dt);
        } else if (s->x3A0.f.b0) {
            Player_UpdateFall(a0, buf, dt);
        } else if (!s->x3A2.f.b0) {
            Player_UpdateTurn(a0, buf);
        } else {
            Player_UpdateWalk(a0, buf);
        }
        Player_ReadStick(a0, buf);
        Player_UpdateInput(a0, buf);
    } else {
        sceVu0CopyVector(&s->x50, &zero_vec_003139A0);
        s->x50.y -= 3920.0f * dt;
    }
    if (s->body->rot.x < -1.0471976f) {
        s->body->rot.x = -1.0471976f;
    }
    if (!(s->body->rot.x <= 0.6108653f)) {
        s->body->rot.x = 0.6108653f;
    }
    if (s->w14 || s->w18) {
        Player_UpdatePickup(a0, buf);
    } else {
        Player_HandleAction(a0, buf);
    }
    Player_UpdateEquipSounds(a0);
    if (a0 != 0 && (((Flags8 *)a0)[0x5A0].b & 1) && ((Flags8 *)a0)[0x5A0].f.b2) {
        t = Mdl_GetFrameData((void *)((void *)(*(s32 *)(a0->unk518 + 0xB0))));
        for (i = 0; i < a0->x78; i++) {
            ((Flags8 *)(t + (i + 1) * 0x140))[0x1F8].f.b3 = !Player_GetEquipSlot(i);
        }
    }
    if (!Game_GetBusy() && !mode()) {
        if (s->x3CF != 1) {
            Player_ApplyEquipVisualB(s);
        }
        Player_ApplyEquipVisualA(s);
        if (!(s->x374 <= 0.0f)) {
            s->x374 -= 1.0f;
        }
    }
    if (s->x3D4 && ItemType_IsSniperRifle(s->w0) && !flag1()) {
        s->x3D0 = s->x3D0 + 0.1f * (0.17453294f - s->x3D0);
    } else {
        s->x3D0 = s->x3D0 + 0.1f * -s->x3D0;
    }
    if (!Game_GetBusy() && !mode()) {
        sceVu0AddVector(&s->x50, &s->x50, &s->v3F0);
    }
    sceVu0CopyVector(&s->v3F0, &zero_vec_003139A0);
    if (s->x3BE) {
        s->x3BE--;
    }
    s->x3A1.f.b6 = 0;
    if (ItemType_GetRangedKind(s->w0)) {
        v = ItemType_IsSniperRifle(s->w0) ? 2 : 1;
    } else {
        v = 0;
    }
    s->i5 = v;
    if (o394 != s->x394 || o395 != s->x395) {
        Hud_ClearTimers();
    }
}

#undef E80

void Player_UpdateEquipSounds(Actor *a0) {
    ActorCtl *s = &a0->body->ctl;
    Obj3D *o;
    Obj3D *p;

    if (s->status->p0) {
        p = s->x3C0;
    } else {
        p = s->x3C4;
    }
    if (p != NULL) {
        p->xA8.f.b7 = 0;
        p->xA8.f.b2 = 1;
        p->xA9.f.b3 = 0;
    }
    if (s->status->p0) {
        o = s->x3C4;
    } else {
        o = s->x3C0;
    }
    if (o != NULL && o->xA8.f.b0) {
        if (s->x3D5 == 0) {
            o->xA8.f.b7 = 0;
        } else {
            o->xA8.f.b7 = 1;
        }
        o->xA8.f.b2 = 1;
        if (!o->xA9.f.b3 && !Snd_BindMapSe()) {
            o->xA9.f.b3 = 1;
        }
    }
    p = s->x3C8;
    if (p != NULL) {
        p->xA8.f.b7 = 1;
        p->xA8.f.b2 = 1;
        p->xA9.f.b0 = 1;
        p->xA9.f.b3 = 0;
    }
    s->x39C = Item_GetType(Equip_GetSlotItem(s->status->p0));
    if (ItemType_GetRangedKind(s->x39C)) {
        s->x396u = ((u8 *)PlayerData_GetEquipEntry())[3];
    }
}

static inline ActorCtl *get_Player_UpdateEquipSounds_(void) {
    ActorCtl *r;
    s8 *base;

    if (player_sbss_002022E4 == NULL) {
        r = NULL;
    } else if ((base = player_sbss_002022E4->unk518) == NULL) {
        r = NULL;
    } else {
        r = (ActorCtl *)(base + 0x180);
    }
    return r;
}

static inline void reset_Player_UpdateEquipSounds(void) {
    ActorCtl *p;
    s8 *base;

    if (player_sbss_002022E4 == NULL) {
        p = NULL;
    } else if ((base = player_sbss_002022E4->unk518) == NULL) {
        p = NULL;
    } else {
        p = (ActorCtl *)(base + 0x180);
    }
    if (p != NULL) {
        Player_SetArmMotion(0.0f, 0.0f, 0, 0, 1.0f);
        p->x3CC = 0;
        p->x3CD = 0;
        p->x3CE = 0;
        p->x3CF = 0;
        p->x3D5s = 0;
        p->x3D4s = 0;
        p->x3D6.f.b5 = 0;
    }
}

s32 Player_UpdateHeldItem(Actor *a0) {
    ActorCtl *s = &a0->body->ctl;
    s32 n;
    s16 m;

    n = s->status->x80;
    if (n != s->x3B8 || s->x3C0 == NULL) {
        if (s->x3C0 != NULL) {
            if (!s->status->p0) {
                Snd_StopStream3();
            }
            ItemObj_Free((void *)(s->x3C0));
            s->x3C0 = NULL;
        }
        if (n != -1) {
            s->x3C0 = ItemObj_Spawn(n);
        } else {
            s->x3C0 = ItemObj_Spawn(0x3FF);
        }
        s->x3B8 = n;
        if (!s->status->p0) {
            reset_Player_UpdateEquipSounds();
        }
    }
    n = s->status->x82;
    if (ItemType_IsTwoHanded(Item_GetType(s->status->x80))) {
        if (s->x3C4 != NULL) {
            Snd_StopStream3();
            ItemObj_Free((void *)(s->x3C4));
            s->x3C4 = NULL;
            if (s->status->p0) {
                reset_Player_UpdateEquipSounds();
            }
        }
        s->x3BA = n;
        s->status->p0 = 0;
    } else {
        m = n;
        if (m != s->x3BA || s->x3C4 == NULL) {
            if (s->x3C4 != NULL) {
                if (s->status->p0) {
                    Snd_StopStream3();
                }
                ItemObj_Free((void *)(s->x3C4));
                s->x3C4 = NULL;
            }
            if (m != -1) {
                s->x3C4 = ItemObj_Spawn(n);
            } else {
                s->x3C4 = ItemObj_Spawn(0x3FF);
            }
            s->x3BA = n;
            if (s->status->p0) {
                reset_Player_UpdateEquipSounds();
            }
        }
    }
    n = s->status->x88;
    if (n != -1) {
        if (n != s->x3BC || s->x3C8 == NULL) {
            if (s->x3C8 != NULL) {
                ItemObj_Free((void *)(s->x3C8));
            }
            s->x3C8 = ItemObj_Spawn(n);
            reset_Player_UpdateEquipSounds();
        }
        s->x3BC = n;
    } else {
        if (s->x3C8 != NULL) {
            ItemObj_Free((void *)(s->x3C8));
            s->x3C8 = NULL;
        }
        s->x3BC = -1;
    }
    return 0;
}

void Player_FireWeapon(Actor *a) {
    D d;
    Mtx m;
    ActorCtl *p;
    ItemDefinition *tbl;
    s32 i;
    s32 j;
    u16 *c;

    p = &a->body->ctl;
    tbl = Item_GetTable();
    j = i = (s16)Equip_GetSlotItem(6);
    if (i != -1 && p->x397 > 0) {
        c = &((u16(*)[0x48]) & tbl->x42)[j][0];
        if (*c <= p->status->x6 && p->x374 <= 0.0f) {
            p->x378 = (void *)Sfx_Spawn(tbl[j].x40uh, 0, 0, 0);
            if (p->x378 != NULL) {
                Equip_WearRing(p->x460[5]);
                p->status->x6 -= *c;
                p->x397--;
                p->x39A = 0;
                p->x374 = u2f(tbl[i].x56);
                sceVu0CopyMatrix(&m, &matrix_from_data_001F2170);
                sceVu0RotMatrixX(&m, &m, WRAP(-WRAP(((f32 *)p->body)[8])));
                sceVu0RotMatrixY(&m, &m, WRAP(WRAP(((f32 *)p->body)[9])));
                sceVu0CopyVector(&m.m[3], &p->body->pos.x);
                m.m[3].w = 1.0f;
                Sfx_SetTransform((s8 *)((s32)p->x378), (s8 *)(&m));
                Sfx_SetOwner(p->x378, a);
                memset(&d, 0, 0x40);
                d.h[0] = p->x470[0] / tbl[i].x57;
                d.h[1] = p->x470[1] / tbl[i].x57;
                d.h[2] = p->x470[2] / tbl[i].x57;
                d.h[3] = p->x470[3] / tbl[i].x57;
                d.h[4] = p->x470[4] / tbl[i].x57;
                d.h[5] = p->x470[5] / tbl[i].x57;
                d.w[0] = tbl[i].x44b;
                d.w[1] = tbl[i].x45;
                d.w[2] = tbl[i].x46;
                d.w[3] = tbl[i].x48b;
                d.w[4] = tbl[i].x47;
                d.w[5] = tbl[i].x49;
                d.f31.b1 = 1;
                Sfx_GetState((void *)(p->x378), (void *)(&d));
                p->x3A2.f.b3 = 1;
            }
        }
    }
}

s32 Player_TryPickup(Actor *a0) {
    ActorCtl *s;
    R_Player_DrawWeapon *r;

    s = (ActorCtl *)(a0->unk518 + 0x180);
    ((void *)s->x414) = 0;
    r = ItemObj_FindPickTarget();
    if (r) {
        if (Inventory_CanCarry(r->x9C)) {
            s->w14 = 1;
            s->w18 = 0;
            ((void *)s->x414) = r;
        } else {
            Msg_ShowById(0xCC);
        }
        return 1;
    }
    r = Chest_CheckOpen();
    if (r) {
        s->w14 = 1;
        s->w18 = 0;
        ((void *)s->x414) = r;
        return 1;
    }
    return 0;
}

void Player_GetHandMatrix(f32 *out, s32 a1, s32 flag, u32 n) {
    f32 m2[4][4];
    f32 m1[4][4];
    f32 w[4];
    f32 v[4];
    f32 ang;

    ang = -12.0f * (PI * n) / 180.0f;
    sceVu0InversMatrix(m1, D_00222850);
    sceVu0CopyVector(w, (f32 *)&zero_vec_003139A0);
    w[2] = 180.0f;
    w[1] = 30.0f;
    sceVu0ApplyMatrix(w, m1, w);
    sceVu0AddVector(m1[3], m1[3], w);
    sceVu0CopyMatrix(m2, (f32 *)&matrix_from_data_001F2170);
    ItemObj_GetScale((Obj3D *)(a1), (Vec *)(v));
    m2[0][0] = v[0];
    m2[1][1] = v[1];
    m2[2][2] = v[2];
    sceVu0RotMatrixY(m2, m2, WRAP(ang));
    m1[3][3] = 1.0f;
    if (flag != 0) {
        m2[3][2] -= 150.0f;
        m2[3][0] += 70.0f;
        m2[3][1] += 150.0f;
    }
    sceVu0MulMatrix(out, m1, m2);
}

void Player_BlendHandMatrix(f32 (*out)[4], s32 a1, s32 a2, s32 flag, f32 t) {
    f32 m[4][4];
    f32 c[4];
    f32 b[4];
    f32 q1[4];
    f32 q2[4];
    f32 s[4];
    f32 q[4];
    f32 v[4];

    if (flag == 0) {
        ItemObj_GetMatrix((s8 *)a1, (s8 *)m);
        sceVu0CopyVector(c, m[3]);
        Mtx_ToQuat(q1, m);
        Player_GetHandMatrix(m, a1, 0, a2);
        sceVu0CopyVector(b, m[3]);
        Mtx_ToQuat(q2, m);
        sceVu0InterVector(v, b, c, t);
        v[3] = 1.0f;
        ItemObj_GetScale((Obj3D *)(a1), (Vec *)(s));
        sceVu0CopyMatrix(m, (f32 *)&matrix_from_data_001F2170);
        m[0][0] = s[0];
        m[1][1] = s[1];
        m[2][2] = s[2];
        Quat_Slerp(q, q1, q2, t);
        Quat_ToMatrix(out, q);
        sceVu0MulMatrix(out, m, out);
        sceVu0CopyVector(out[3], v);
    } else {
        Player_GetHandMatrix(m, a1, 0, a2);
        sceVu0CopyVector(c, m[3]);
        Player_GetHandMatrix(m, a1, 1, a2);
        sceVu0CopyVector(b, m[3]);
        sceVu0InterVector(v, b, c, t);
        v[3] = 1.0f;
        sceVu0CopyMatrix(out, m);
        sceVu0CopyVector(out[3], v);
    }
}

void Player_UpdatePickup(Actor *a, Rec34 *p) {
    ActorCtl *s = &a->body->ctl;
    Obj3D *o = s->x414;
    u8 n;
    f32 q;
    s32 *id;
    u16 k;
    MapObjMsg msg;

    if (o == NULL) {
        return;
    }
    if (o->xA8.f.b1) {
        goto ret;
    }
    if (o->xA8.f.b0) {
        goto go;
    }
ret:
    return;
go:
    n = s->w18;
    if (n != 0) {
        if (s->w13) {
            q = 1.0f - n / 15.0f;
            Player_BlendHandMatrix(o, (s32)o, 0, 0, q * q);
        } else {
            q = n / 15.0f;
            Player_BlendHandMatrix(o, (s32)o, player_sbss_002022EC, 1, q * (2.0f - q));
        }
        s->w18 = s->w18 + 1;
        if (s->w18 < 15) {
            return;
        }
        if (o->x9E == 2 && o->xA9.f.b2) {
            if (!s->w13) {
                id = *(s32 **)o->x8C;
                MapState_SetField(*id, o->xAC, MapState_GetField(*id, o->xAC) | 2);
            }
            ItemObj_Free((void *)(o));
        } else if (!s->w13) {
            if (o->x9E == 0 && (k = o->xAA) != 0 &&
                    ((s32 **)(*(MapObjArea ***)&player_sbss_002022BC)) != NULL &&
                    *((s32 **)(*(MapObjArea ***)&player_sbss_002022BC)) != NULL) {
                memset(&msg, 0, 0x30);
                msg.type = 5;
                msg.a = k;
                msg.b = **((s32 **)(*(MapObjArea ***)&player_sbss_002022BC));
                Event_CheckTrigger(&msg);
            }
            ItemObj_PickUp(o);
        }
        s->w18 = 0;
        s->w14 = 0;
        s->x414 = NULL;
        return;
    }
    player_sbss_002022EC++;
    if (s->w14 < 15) {
        s->w14 = s->w14 + 1;
        player_sbss_002022EC = 0;
    }
    q = s->w14 / 15.0f;
    Player_BlendHandMatrix(o, (s32)o, player_sbss_002022EC, 0, q * (2.0f - q));
    if (p->x30 & 0x2000) {
        Inventory_Give(o->x9C);
        s->w13 = 0;
        s->w18 = 1;
        s->w14 = 0;
    } else if (p->x30 & 0x4000) {
        s->w13 = 1;
        s->w18 = 1;
        s->w14 = 0;
    }
}

static inline ActorCtl *get_Player_HandleAction(void) {
    ActorCtl *r;
    s8 *base;
    s32 v;

    if (player_sbss_002022E4 == NULL) {
        r = NULL;
    } else if ((base = player_sbss_002022E4->unk518) == NULL) {
        r = NULL;
    } else {
        r = (ActorCtl *)(base + 0x180);
    }
    return r;
}

static inline s32 fa(void) {
    ActorCtl *r;
    s8 *base;
    s32 v;

    if (player_sbss_002022E4 == NULL) {
        r = NULL;
    } else if ((base = player_sbss_002022E4->unk518) == NULL) {
        r = NULL;
    } else {
        r = (ActorCtl *)(base + 0x180);
    }
    if (r == NULL) {
        v = 0;
    } else {
        v = r->x3D6.f.b0;
    }
    return v;
}

static inline s32 fb(void) {
    ActorCtl *r;
    s8 *base;
    s32 v;

    if (player_sbss_002022E4 == NULL) {
        r = NULL;
    } else if ((base = player_sbss_002022E4->unk518) == NULL) {
        r = NULL;
    } else {
        r = (ActorCtl *)(base + 0x180);
    }
    if (r == NULL) {
        v = 0;
    } else {
        v = r->x3D6.f.b1;
    }
    return v;
}

void Player_HandleAction(Actor *a, Rec34 *e) {
    s32 fl = e->x30;
    ActorCtl *s = &a->body->ctl;
    ActorCtl *p;

    if (fl & 1) {
        Game_TryRequestEvent(0x13);
        return;
    }
    if (s->e6 && (fl & 0x4000)) {
        s->e6 = 0;
        return;
    }
    if (s->x3D5 == 8) {
        return;
    }
    if (!fa() && !fb()) {
        if ((fl & 0x4000) && player_sbss_00201EB0 != 1) {
            Game_TryRequestEvent(0x14);
            return;
        }
        if (fl & 0x1000) {
            if (!s->x3D6.f.b3) {
                if (ItemType_IsTwoHanded(s->x39C)) {
                    s->status->p0 = 0;
                    s->x3D6.f.b3 = 0;
                } else {
                    s->x3D6.f.b3 = 1;
                }
            }
            return;
        }
    }
    if (fl & 0x8000) {
        Player_FireWeapon(a);
        return;
    }
    if (fl & 8) {
        Player_UseItem(Equip_GetSlotItem(9));
        return;
    }
    if (s->x3A2.f.b0 && (fl & 0x2000)) {
        if (!Player_TryPickup(a)) {
            Event_CheckTalk();
            Door_UpdateLocked();
            p = get_Player_HandleAction();
            if (p && !p->e6) {
                if (!Player_CheckLedge()) {
                    Player_CheckFrontWall();
                }
            }
        }
    }
}

inline s8 *get_Player_UpdatePickup_(void) {
    if (player_sbss_002022E4 == NULL) {
        return NULL;
    }
    if (player_sbss_002022E4->unk518 == NULL) {
        return NULL;
    }
    return &player_sbss_002022E4->body->ctl;
}

s32 Player_CheckFrontWall(void) {
    Res_Player_UpdateEquipSounds res;
    Float8 ray;
    f32 a[4];
    f32 b[4];
    s32 i;
    P_Player_CheckFrontWall *p;
    s32 **q;
    s32 t;

    p = (P_Player_CheckFrontWall *)get_Player_UpdatePickup_();
    if (p->m3BF != 0xC && p->m3BF != 0xD) {
        return 0;
    }
    sceVu0CopyVector(a, p->m18 + 0x80);
    a[1] = 0.0f;
    sceVu0Normalize(a, a);
    sceVu0ScaleVector(a, a, -125.0f);
    sceVu0CopyVector(b, (s8 *)a);
    a[1] -= 10.0f;
    b[1] += 300.0f;
    sceVu0AddVector(a, a, p->m18 + 0x90);
    sceVu0AddVector(b, b, p->m18 + 0x90);
    Seg_Init(&ray, a, b, 50.0f);
    for (i = 0, q = (s32 **)(&map_sbss_00201E80.a + 2); i < 2; i++, q++) {
        if (*q != 0 && **q != 0) {
            memset(&res, 0, 0x40);
            MapColl_ClampIndex((void *)(**q), (s32 *)(&res), (s32 *)(&ray), 2, (s32)(-2));
            if (res.hit != 0) {
                t = res.tri[0xC] & 0xF;
                if (t == 0xC || t == 0xD) {
                    player_bss_004B4D00[0] = *(f32 *)(res.tri + 0x10);
                    player_bss_004B4D04[0] = *(f32 *)(res.tri + 0x14);
                    player_bss_004B4D08[0] = *(f32 *)(res.tri + 0x18);
                    player_bss_004B4D0C[0] = 1.0f;
                    sceVu0CopyVector((f32 *)&player_bss_004B4CF0, (s8 *)&res);
                    p->f6 = 1;
                    p->b12 = 1;
                    p->f13 = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 Player_CheckLedge(void) {
    s8 ***q;
    ActorCtl *p;
    s32 i;
    Tri *t;
    Hit hit;
    Vec V[2];
    MtxF m;
    Vec d;

    p = Player_GetCtl();
    sceVu0RotMatrixX(&m, &matrix_from_data_001F2170, WRAP(p->x3A4 + WRAP(((Vec *)p->body)[3].x)));
    sceVu0RotMatrixY(&m, &m, WRAP(WRAP(PI + ((Vec *)p->body)[3].y)));
    sceVu0CopyVector(&V[1], (Vec *)m.m[2]);
    sceVu0ScaleVector(&V[1], &V[1], 650.0f);
    sceVu0AddVector(&V[1], &V[1], &p->body->pos);
    sceVu0CopyVector(&V[0], &p->body->pos);
    memset(&hit, 0, 0x40);
    for (i = 0, q = (s8 ***)(&map_sbss_00201E80.a + 2); i < 2; i++, q++) {
        if (*q != 0 && **q != 0) {
            MapColl_CapsuleCastAll((void *)((**q)), (void *)(&hit), (void *)(&V[0]), 2, 0);
        }
    }
    if (hit.x24 == 0) {
        return 0;
    }
    if (hit.x2C->t == 12 || hit.x2C->t == 13) {
        V[1].x = hit.x2C->x;
        V[1].y = hit.x2C->y;
        V[1].z = hit.x2C->z;
        V[1].w = 1.0f;
        sceVu0CopyVector(&V[0], &((Vec *)p->body)[8]);
        V[0].y = 0.0f;
        sceVu0Normalize(&V[0], &V[0]);
        if (sceVu0InnerProduct(&V[1], &V[0]) > 0.8f) {
            if (hit.p.y < ((Vec *)p->body)->y + 234.99998f) {
                sceVu0SubVector(&d, &hit.p, &p->body->pos);
                if (!(sqrtf(sceVu0InnerProduct(&d, &d)) <= 200.0f)) {
                    return 0;
                }
                hit.p.y = ((Vec *)p->body)->y - 20.0f;
            }
            p->e6 = 1;
            p->e12 = 0;
            p->e13 = 0;
            sceVu0CopyVector(&player_bss_004B4D00, &V[1]);
            sceVu0CopyVector(((s8 *)&player_bss_004B4CF0), &hit.p);
            return 1;
        }
    }
    return 0;
}

void Player_UpdateInput(s8 *arg0, s8 *arg1) {
    s8 *t;
    ActorCtl *s;
    Obj3D *v;

    t = M2C_FIELD(arg0, s8 **, 0x518);
    s = (ActorCtl *)(t + 0x180);
    if (M2C_FIELD(t, BFb *, 0x556).b3 == 0) {
        if (s->status->x94 & 1) {
            v = s->x3C4;
        } else {
            v = s->x3C0;
        }
        if (v->xA8.f.b1) {
            goto ret;
        }
        if (v->xA8.f.b0) {
            goto go;
        }
ret:
        return;
go: {
    if (Snd_GetStreamFlag(3) != 0) {
        if (ItemType_GetRangedKind(s->x39C) != 0) {
            if (ItemType_IsBow(s->x39C) != 0) {
                Player_HandleMagicInput(arg0, arg1);
            } else {
                Player_HandleAttackInput(arg0, arg1);
            }
        } else {
            Player_HandleWeaponSwitch(arg0, arg1);
        }
    }
}
    }
}

void Player_HandleAttackInput(Actor *a0, K *a1) {
    ActorCtl *s3;
    u32 m1;
    T *t;
    s16 r;
    u32 m2;
    s16 idx;
    s32 v;
    s32 k;
    s8 *o;
    ActorCtl *c;
    X_Player_HandleAttackInput x;
    Mtx m;

    s3 = &a0->body->ctl;
    if (Option_GetControlType() < 2) {
        m1 = 4;
    } else {
        m1 = 0x800;
    }
    if (Option_GetControlType() < 2) {
        m2 = 4;
    } else {
        m2 = 0x800;
    }
    if (s3->x3A1.f.b7) {
        if (s3->x3D5 == 3) {
            Player_StartAttackMotion(6);
        }
        return;
    }
    t = Item_GetData(Equip_GetSlotItem(s3->status->x94 & 1));
    idx = t->x54;
    r = Inventory_HasItem(idx);
    if (s3->x3D5 == 0) {
        if (((PlayerEquipEntry *)PlayerData_GetEquipEntry())->x3 > 0 || r > 0) {
            if (a1->x30 & m1) {
                Player_StartAttackMotion(1);
                s3->x3D4 = 10;
                Player_PlaySwingSe();
            }
        }
    } else if (s3->x3D5 == 3) {
        if (((PlayerEquipEntry *)PlayerData_GetEquipEntry())->x3 <= 0) {
            if (r <= 0) {
                Player_StartAttackMotion(6);
            } else {
                Player_StartAttackMotion(5);
                s3->x3D4 = 10;
                v = s3->x394;
                v = (v < r) ? v : r;
                ((PlayerEquipEntry *)PlayerData_GetEquipEntry())->x3 = v;
                Inventory_Consume(idx, ((PlayerEquipEntry *)PlayerData_GetEquipEntry())->x3);
                Player_PlayAttackSe();
            }
            return;
        }
        if (ItemType_IsSniperRifle(s3->x39C) && s3->x3D0 <= 0.17f) {
            m2 = 0;
        }
        if ((a1->x30 & m2) || (ItemType_IsFullAuto(s3->x39C) && (a1->x34 & m2))) {
            k = t->x56;
            if (k != 0) {
                o = (void *)Sfx_Spawn((s16)k, 0, 1, 0);
                if (o != 0) {
                    sceVu0CopyMatrix(&m, &matrix_from_data_001F2170);
                    sceVu0RotMatrixX(&m, &m, WRAP(-WRAP(s3->body->rot.x)));
                    sceVu0RotMatrixY(&m, &m, WRAP(WRAP(s3->body->rot.y)));
                    sceVu0CopyVector(&m.m[3], s3->body);
                    m.m[3].w = 1.0f;
                    Sfx_SetTransform((s8 *)((s32)o), (s8 *)(&m));
                    Sfx_SetOwner(o, a0);
                    c = Player_GetCtl();
                    if (c != 0) {
                        memset(&x, 0, 0x40);
                        Player_CalcAttack(&x, x.y, c->x3CD);
                        x.f30.f = Equip_CheckAmmo(Equip_GetSlotItem(c->status->x94 & 1));
                    }
                    if (s3->x39C == 11) {
                        x.h[0] >>= 2;
                        x.h[1] >>= 2;
                        x.h[2] >>= 2;
                        x.h[3] >>= 2;
                        x.h[4] >>= 2;
                        x.h[5] >>= 2;
                    }
                    Sfx_GetState((void *)(o), (void *)(&x));
                }
            }
            Player_StartAttackMotion(4);
            s3->x3D4 = 10;
            ((PlayerEquipEntry *)PlayerData_GetEquipEntry())->x3--;
            c = Player_GetCtl();
            if (c != 0) {
                c->x3E0[0] = 0xFFFF;
                c->x3E0[1] = 0xFFFF;
                c->x3E0[2] = 0xFFFF;
                c->x3E0[3] = 0xFFFF;
                c->x3E0[4] = 0xFFFF;
                c->x3E0[5] = 0xFFFF;
                c->x3E0[6] = 0xFFFF;
                c->x3E0[7] = 0xFFFF;
            }
            Player_PlaySeA();
        } else {
            if (Option_GetControlType() < 2) {
                if (!(a1->x2C <= 0.5f)) {
                    s3->x3D4--;
                } else {
                    s3->x3D4 = 10;
                }
            } else {
                s3->x3D4 = 10;
                if (a1->x30 & 0x400) {
                    s3->x3D4 = 0;
                }
            }
            if (s3->x3D4 <= 0) {
                Player_StartAttackMotion(6);
            }
        }
    }
}

static inline s8 *get_Player_HandleMagicInput(void) {
    if (player_sbss_002022E4 == NULL) {
        return NULL;
    }
    if (player_sbss_002022E4->unk518 == NULL) {
        return NULL;
    }
    return &player_sbss_002022E4->body->ctl;
}

void Player_HandleMagicInput(Actor *a, Pad *pad) {
    ActorCtl *s;
    u32 mask;
    ActorCtl *t;

    s = &a->body->ctl;
    mask = (Option_GetControlType() < 2) ? 4 : 0x800;
    if (s->x39C == 9) {
        if (Inventory_HasItem(0x12) <= 0) {
            if (s->x3D5 == 3) {
                Player_StartMagicMotion(5);
            }
            return;
        }
    } else {
        if (Inventory_HasItem(0x13) <= 0) {
            if (s->x3D5 == 3) {
                Player_StartMagicMotion(5);
            }
            return;
        }
    }
    if (s->x3D5 == 0) {
        if (pad->x30 & mask) {
            Player_StartMagicMotion(1);
            ((PlayerEquipEntry *)PlayerData_GetEquipEntry())->x3 = 1;
            Player_PlaySwingSeB();
        }
    } else if (s->x3D5 == 1) {
        if (!(pad->x34 & mask)) {
            Player_StartMagicMotion(2);
            ((PlayerEquipEntry *)PlayerData_GetEquipEntry())->x3 = 0;
        }
    } else if (s->x3D5 == 3) {
        if (!(pad->x34 & mask)) {
            Player_StartMagicMotion(4);
            ((PlayerEquipEntry *)PlayerData_GetEquipEntry())->x3 = 0;
            if (s->x39C == 9) {
                Inventory_Consume(0x12, 1);
            } else {
                Inventory_Consume(0x13, 1);
            }
            t = (ActorCtl *)get_Player_HandleMagicInput();
            if (t != NULL) {
                t->x3E0[0] = 0xFFFF;
                t->x3E0[1] = 0xFFFF;
                t->x3E0[2] = 0xFFFF;
                t->x3E0[3] = 0xFFFF;
                t->x3E0[4] = 0xFFFF;
                t->x3E0[5] = 0xFFFF;
                t->x3E0[6] = 0xFFFF;
                t->x3E0[7] = 0xFFFF;
            }
            Player_PlayMagicSe();
        } else if (Option_GetControlType() >= 2 && (pad->x30 & 0x400)) {
            Player_StartMagicMotion(5);
            ((PlayerEquipEntry *)PlayerData_GetEquipEntry())->x3 = 0;
        }
    }
}

static inline ActorCtl *getsub_Player_DrawWeapon(void) {
    Actor *o = player_sbss_002022E4;

    if (o == NULL) {
        return NULL;
    }
    if (o->unk518 == NULL) {
        return NULL;
    }
    return (ActorCtl *)(o->unk518 + 0x180);
}

void Player_HandleWeaponSwitch(Actor *arg0, Arg_Player_DrawWeapon *arg1) {
    s8 *h = arg0->unk518;
    ActorCtl *s = (ActorCtl *)(h + 0x180);
    u8 k = 0;
    f32 f;

    if (((ActorBody *)h)->ctl.x396 > 0 && s->x3D5 == 0) {
        f = arg1->x28;
        if (!(f <= 0.5f)) {
            k = 1;
            if (!(arg1->x20 <= f)) {
                k = 2;
            }
            if (!(arg1->x24 <= f)) {
                k = 4;
            }
        } else {
            f = arg1->x2c;
            if (!(f <= 0.5f)) {
                k = 3;
                if (!(arg1->x20 <= f)) {
                    k = 2;
                }
                if (!(arg1->x24 <= f)) {
                    k = 4;
                }
            } else {
                if (!(arg1->x20 <= 0.5f)) {
                    k = 2;
                }
                if (!(arg1->x24 <= 0.5f)) {
                    k = 4;
                }
            }
        }
        if ((u8)k == 0) {
            s->x3CC = k;
            s->x3D6.f.b6 = 0;
            s->x3D6.f.b4 = 0;
            return;
        }
        if (s->x3D6.f.b4 == 0 && (u8)k != s->x3CC) {
            s->x3CC = k;
            s->x3D6.f.b6 = 0;
        } else {
            s->x3CC = k;
            s->x3D6.f.b6 = 1;
            s->x3D6.f.b4 = 0;
        }
        if (s->x3D6.f.b6 == 0) {
            ActorCtl *p = getsub_Player_DrawWeapon();

            if (p != NULL) {
                p->x3E0[0] = 0xFFFF;
                p->x3E0[1] = 0xFFFF;
                p->x3E0[2] = 0xFFFF;
                p->x3E0[3] = 0xFFFF;
                p->x3E0[4] = 0xFFFF;
                p->x3E0[5] = 0xFFFF;
                p->x3E0[6] = 0xFFFF;
                p->x3E0[7] = 0xFFFF;
            }
            Player_PlaySwitchSe(k);
            s->x398 = 0;
            s->x396--;
            Player_StartSwitchMotion(k);
        }
    }
}

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24], gap at: 0x8. */

f32 Player_CalcMoveSpeed(s8 *arg0) {
    f32 var_f20;
    s32 temp_v0;
    s32 temp_v0_2;
    s8 *temp_v1;
    s8 *p;

    temp_v1 = M2C_FIELD(arg0, s8 **, 0x518);
    p = temp_v1 + 0x180;
    var_f20 = 1.0f;
    if ((((u64)((s64)M2C_FIELD(temp_v1, u8 *, 0x521) << 0x38) >> 0x3F) != 0) &&
            (Player_GetEquipEffect(0x10, NULL, 0, 1) == 0)) {
        var_f20 = 0.5f;
    }
    if ((M2C_FIELD(p, u8 *, 0x3BF) == 7) && !(var_f20 <= 0.5f)) {
        var_f20 = 0.5f;
    }
    if (!(D_00222A54[0] & 1)) {
        temp_v0 = Player_GetOverweightStage();
        if (temp_v0 >= 2) {
            if (!(var_f20 <= 0.33333334f)) {
                var_f20 = 0.33333334f;
            }
        } else if ((temp_v0 == 1) && !(var_f20 <= 0.6666667f)) {
            var_f20 = 0.6666667f;
        }
    }
    temp_v0_2 = PlayerData_GetStatusLevel(3);
    if (temp_v0_2 >= 2) {
        if (!(var_f20 <= 0.33333334f)) {
            var_f20 = 0.33333334f;
        }
    } else if ((temp_v0_2 == 1) && !(var_f20 <= 0.6666667f)) {
        var_f20 = 0.6666667f;
    }
    return var_f20;
}

static inline f32 spd(ActorCtl *a) {
    f32 k;

    if (a->status->x48 != 0) {
        k = 0.5f;
    } else {
        k = 1.0f;
    }
    return 0.06981317f * k;
}

void Player_ReadStick(s8 *arg0, In_Player_ReadStick *in) {
    f32 mag;
    f32 acc;
    ActorCtl *a;
    s32 on;
    f32 sign;

    on = 0;
    a = (ActorCtl *)(M2C_FIELD(arg0, s32 *, 0x518) + 0x180);
    acc = 0.0f;
    mag = 1.0f;
    if ((Option_GetControlType() & 0xFF) >= 2) {
        if (in->btn & 4) {
            mag = 0.64000005f;
            on = 1;
        }
    } else if (in->y > acc && in->x > acc) {
        f32 t;

        mag = in->y * in->y;
        t = in->x * in->x;
        on = 1;
        mag = (t < mag) ? mag : t;
    }
    if (on != 0) {
        if (!(a->x3A0.b & 1)) {
            sign = 1.0f;
            if (a->body->rot.x > 0.0f) {
                sign = -1.0f;
            }
            acc += mag * sign * spd(a);
            a->body->rot.x += acc * a->x42C;
            if (a->body->rot.x * sign > 0.0f) {
                a->body->rot.x = 0.0f;
            }
        }
    } else {
        if (in->y > 0.1f) {
            acc -= 0.4f * spd(a);
        }
        if (in->x > 0.1f) {
            acc += 0.4f * spd(a);
        }
        a->body->rot.x += acc * a->x42C;
    }
}

void Player_UpdateHeadBob(Actor *a) {
    ActorCtl *p;
    Vec v;
    f32 x;

    p = &a->body->ctl;
    sceVu0CopyVector(&v, &p->x50);
    v.y = 0.0f;
    x = sqrtf(sceVu0InnerProduct(&v, &v));
    p->x454 = p->x380;
    if (x <= 100.0f && fabsf(p->x380) < 0.2f) {
        p->x384 = 0.0f;
        p->x388 = 0.0f;
        p->x380 = 0.0f;
        p->x38C = 0;
        p->x3A2.f.b2 = 0;
        return;
    }
    p->x384 *= 0.5f;
    p->x388 *= 0.5f;
    if (p->x3A1.f.b5) {
        x = WRAP(0.3f * p->x38C);
    } else {
        x = WRAP(0.2f * p->x38C);
    }
    p->x388 += 0.5f * sinf(x);
    p->x384 += p->x388;
    p->x38C++;
    p->x380 = Option_GetMoveEffect() ? p->x384 : 0.0f;
    if (!(p->x384 <= 1.5f)) {
        if (!p->x3A2.f.b2) {
            Player_PlayMoveSe(p->x3A1.f.b7 ? 0x10 : p->x3BF, p->x3A1.f.b5);
        }
        p->x3A2.f.b2 = 1;
    } else {
        p->x3A2.f.b2 = 0;
    }
}

void Player_UpdateWalk(Actor *a, f32 *in) {
    Vec v90;
    Vec v80;
    Vec v70;
    Vec v60;
    ActorCtl *p;
    s32 n;
    f32 d;
    f32 y;
    f32 sc;
    f32 yaw;
    f32 pitch;
    f32 t;
    f32 u;
    ActorBody *q;

    yaw = 0.0f;
    p = &a->body->ctl;
    pitch = 0.0f;
    if (!(in[2] <= 0.2f) || !(in[3] <= 0.2f)) {
        n = 0;
        if (!(in[2] < 1.0f) && p->x3CD == 0) {
            n -= 2;
        } else if (!(in[2] <= 0.2f)) {
            n -= 1;
        }
        if (!(in[3] < 1.0f) && p->x3CD == 0) {
            n += 2;
        } else if (!(in[3] <= 0.2f)) {
            n += 1;
        }
        switch (func_00120570(n)) {
        case 0:
            in[3] = 0.0f;
            in[2] = 0.0f;
            break;
        case 1:
            sceVu0ScaleVector(&v90, (Vec *)((u8 *)p->body + 0x80), n > 0 ? 60.000004f : -75.0f);
            sceVu0AddVector(&p->x50, &v90, &p->x50);
            break;
        case 2:
            sceVu0ScaleVector(&v80, (Vec *)((u8 *)p->body + 0x80), n > 0 ? 100.0f : -250.0f);
            sceVu0AddVector(&p->x50, &v80, &p->x50);
            p->x3A1.f.b5 = 1;
            break;
        }
    }
    if (!(in[5] <= 0.2f) || !(in[4] <= 0.2f)) {
        n = 0;
        if (!(in[5] <= 0.4f) && p->x3CD == 0) {
            n -= 2;
        } else if (!(in[5] <= 0.2f)) {
            n -= 1;
        }
        if (!(in[4] <= 0.4f) && p->x3CD == 0) {
            n += 2;
        } else if (!(in[4] <= 0.2f)) {
            n += 1;
        }
        sc = n >= 0 ? 1.0f : -1.0f;
        switch (func_00120570(n)) {
        case 0:
            in[4] = 0.0f;
            in[5] = 0.0f;
            break;
        case 1:
            sceVu0ScaleVector(&v70, (Vec *)((u8 *)p->body + 0x60),
                    sc * (0.6f * (100.0f * (p->status->x48 ? 0.5f : 1.0f))));
            sceVu0AddVector(&p->x50, &v70, &p->x50);
            break;
        case 2:
            sceVu0ScaleVector(&v60, (Vec *)((u8 *)p->body + 0x60),
                    sc * (100.0f * (p->status->x48 ? 0.5f : 1.0f)));
            sceVu0AddVector(&p->x50, &v60, &p->x50);
            p->x3A1.f.b5 = 1;
            break;
        }
    }
    if (!(in[0] <= 0.2f) && in[1] <= 0.2f) {
        yaw += in[0] * (0.0488692187f * (p->status->x48 ? 0.5f : 1.0f));
    }
    if (!(in[1] <= 0.2f) && in[0] <= 0.2f) {
        yaw -= in[1] * (0.0488692187f * (p->status->x48 ? 0.5f : 1.0f));
    }
    sc = Player_CalcMoveSpeed(a);
    y = p->x50.y;
    p->x50.y = 0.0f;
    d = sqrtf(sceVu0InnerProduct(&p->x50, &p->x50));
    if (d < 40.0f) {
        sceVu0CopyVector(&p->x50, &zero_vec_003139A0);
    }
    p->x428 = Lerpf(p->x428, p->x3A1.f.b5 ? 0.8f * sc : 0.5f * sc, 0.2f);
    u = 600.0f * (p->status->x48 ? 0.5f : 1.0f);
    t = p->x428 * u;
    if (!(d <= t)) {
        sceVu0ScaleVector(&p->x50, &p->x50, t / d);
    }
    if (in[2] <= 0.05f && in[3] <= 0.05f && in[5] <= 0.05f && in[4] <= 0.05f) {
        sceVu0ScaleVector(&p->x50, &p->x50, 0.64000005f);
    }
    p->x50.y = y;
    sc = (p->x3CD == 0) ? sc : 0.5f * sc;
    p->x42C = Lerpf(p->x42C, sc, 0.2f);
    q = p->body;
    q->rot.x += pitch * p->x42C;
    q = p->body;
    q->rot.y += yaw * p->x42C;
    Player_UpdateHeadBob(a);
    p->d4 = 1;
    p->g7 = 0;
    p->d0 = 0;
}

static inline f32 mu(f32 a, f32 b) {
    return a * b;
}

void Player_UpdateTurn(s8 *arg0, f32 *a) {
    Vec t0;
    Vec t1;
    Vec t2;
    Vec t3;
    ActorCtl *s;
    f32 k;
    f32 sv;
    f32 len;
    f32 f;
    f32 r;

    s = (ActorCtl *)(*(s8 **)(arg0 + 0x518) + 0x180);
    if (s->g7 < 0x3F) {
        s->g7++;
    }
    if (s->g7 == 10) {
        Player_PlayLandSe();
    }
    if (s->g7 < 4) {
        if (a[2] > 0.0f) {
            sceVu0ScaleVector(&t0, &s->body->m.m[2], 0.2f * (250.0f * -a[2]));
            sceVu0AddVector(&s->x50, &t0, &s->x50);
        }
        if (a[3] > 0.0f) {
            sceVu0ScaleVector(&t1, &s->body->m.m[2], 0.2f * (100.0f * a[3]));
            sceVu0AddVector(&s->x50, &t1, &s->x50);
        }
        if (a[5] > 0.0f) {
            k = s->status->x48 ? 0.5f : 1.0f;
            sceVu0ScaleVector(&t2, &s->body->m.m[0], 0.2f * (-a[5] * (100.0f * k)));
            sceVu0AddVector(&s->x50, &t2, &s->x50);
        }
        if (a[4] > 0.0f) {
            k = s->status->x48 ? 0.5f : 1.0f;
            sceVu0ScaleVector(&t3, &s->body->m.m[0], 0.2f * (a[4] * (100.0f * k)));
            sceVu0AddVector(&s->x50, &t3, &s->x50);
        }
    }
    if (a[0] > 0.0f) {
        k = s->status->x48 ? 0.5f : 1.0f;
        s->body->rot.y = s->body->rot.y + 0.3f * (a[0] * (0.0488692187f * k));
    }
    if (a[1] > 0.0f) {
        k = s->status->x48 ? 0.5f : 1.0f;
        s->body->rot.y = s->body->rot.y - 0.3f * (a[1] * (0.0488692187f * k));
    }
    sv = s->x50.y;
    s->x50.y = 0.0f;
    sceVu0ScaleVector(&s->x50, &s->x50, 0.640000045f);
    len = sceVu0InnerProduct(&s->x50, &s->x50);
    s->x50.y = sv;
    len = sqrtf(len);
    if (fabsf(s->body->rot.x) < 0.0872664675f) {
        if (s->d0 > 3) {
            f = len / 1000.0f;
            f = f > 1.0f ? 1.0f : f;
            r = s->x50.y > 0.0f ? 0.05f : 0.01f;
            s->x3A4 = s->x3A4 + mu((-0.7853982f - s->x3A4) * r, f);
            s->d0 = 5;
        }
        s->d0++;
    } else {
        s->x3A4 *= 0.8f;
        s->d0 = 0;
    }
    s->d4 = 0;
}

void Player_UpdateFall(Actor *a, In_Player_UpdateFall *in, f32 dt) {
    ActorCtl *p;
    Vec t0;
    Vec t1;
    Vec t2;
    Vec t3;
    Vec t4;
    Vec t5;
    Vec t6;
    Vec t7;
    f32 m;

    p = &a->body->ctl;
    sceVu0ScaleVector(&t0, &p->x50, -dt);
    sceVu0AddVector(&p->pos, &t0, &p->pos);
    p->x50.y = p->x50.y - 3920.0f * dt;
    sceVu0ScaleVector(&p->x50, &p->x50, 0.9f);
    if (sqrtf(sceVu0InnerProduct(&p->x50, &p->x50)) < 50.0f) {
        sceVu0CopyVector(&p->x50, &zero_vec_003139A0);
    }
    sceVu0ScaleVector(&t1, &p->x50, dt);
    sceVu0AddVector(&p->pos, &t1, &p->pos);
    if (in->x8 > 0.0f) {
        sceVu0ScaleVector(&t2, &p->body->m.m[2], 250.0f * -in->x8);
        sceVu0AddVector(&p->x50, &t2, &p->x50);
    }
    if (in->xC > 0.0f) {
        sceVu0ScaleVector(&t3, &p->body->m.m[2], 100.0f * in->xC);
        sceVu0AddVector(&p->x50, &t3, &p->x50);
    }
    if (in->x0 > 0.0f) {
        p->body->rot.y += in->x0 * (0.048869219f * (p->status->x48 ? 0.5f : 1.0f));
    }
    if (in->x4 > 0.0f) {
        p->body->rot.y -= in->x4 * (0.048869219f * (p->status->x48 ? 0.5f : 1.0f));
    }
    if (in->x14 > 0.0f) {
        if (in->x14 > 0.4f) {
            sceVu0ScaleVector(
                    &t4, &p->body->m.m[0], -1.0f * (100.0f * (p->status->x48 ? 0.5f : 1.0f)));
            sceVu0AddVector(&p->x50, &t4, &p->x50);
        } else {
            sceVu0ScaleVector(
                    &t5, &p->body->m.m[0], -0.5f * (100.0f * (p->status->x48 ? 0.5f : 1.0f)));
            sceVu0AddVector(&p->x50, &t5, &p->x50);
        }
    }
    if (in->x10 > 0.0f) {
        if (in->x10 > 0.4f) {
            sceVu0ScaleVector(&t6, &p->body->m.m[0], 100.0f * (p->status->x48 ? 0.5f : 1.0f));
            sceVu0AddVector(&p->x50, &t6, &p->x50);
        } else {
            sceVu0ScaleVector(
                    &t7, &p->body->m.m[0], 0.5f * (100.0f * (p->status->x48 ? 0.5f : 1.0f)));
            sceVu0AddVector(&p->x50, &t7, &p->x50);
        }
    }
    p->x3A4 *= 0.5f;
    if (in->x1C > 0.0f && in->x18 > 0.0f) {
        m = in->x18 < in->x1C ? in->x18 : in->x1C;
        p->x50.y += 200.0f * m;
    }
    if (in->x14 > 0.0f && in->x10 > 0.0f) {
        m = in->x10 < in->x14 ? in->x10 : in->x14;
        p->x50.y += -200.0f * m;
    }
    p->g7 = 0;
}

void Player_UpdateSlide(Actor *a, In_Player_UpdateFall *in, f32 dt) {
    Vec c;
    Vec n;
    Vec t0;
    Vec t1;
    Vec t2;
    Vec t3;
    Vec t4;
    Vec t5;
    Vec t6;
    Vec t7;
    Vec t8;
    Vec t9;
    Vec t10;
    Vec t11;
    ActorCtl *p;
    u8 k;

    p = &a->body->ctl;
    if (p->e6 < 0x3F) {
        p->e6++;
    }
    if (!(p->e6 < 15)) {
        sceVu0ScaleVector(&t0, &p->x50, -dt);
        sceVu0AddVector(&p->pos, &t0, &p->pos);
        p->x50.y = p->x50.y - 3920.0f * dt;
        sceVu0ScaleVector(&p->x50, &p->x50, 0.5f);
        sceVu0ScaleVector(&t1, &p->x50, dt);
        sceVu0AddVector(&p->pos, &t1, &p->pos);
    }
    if (p->e12) {
        if (p->e6 < 10) {
            sceVu0ScaleVector(&t2, &player_bss_004B4D00, 120.0f);
            sceVu0AddVector(&p->x50, &t2, &p->x50);
            sceVu0ScaleVector(&t3, &matrix_from_data_001F2140, 150.0f);
            sceVu0AddVector(&p->x50, &t3, &p->x50);
        } else if (p->e6 < 0x30) {
            sceVu0ScaleVector(&t4, &player_bss_004B4D00, -200.0f);
            sceVu0AddVector(&p->x50, &t4, &p->x50);
            sceVu0ScaleVector(&t5, &matrix_from_data_001F2140, 100.0f);
            sceVu0AddVector(&p->x50, &t5, &p->x50);
        } else {
            sceVu0ScaleVector(&t6, &player_bss_004B4D00, -50.0f);
            sceVu0AddVector(&p->x50, &t6, &p->x50);
            if (p->e6 > 0x3C) {
                p->e12 = 0;
            }
        }
        sceVu0CopyVector(&n, &p->body->m.m[2]);
        *(s32 *)&n.y = 0;
        sceVu0Normalize(&n, &n);
        sceVu0OuterProduct(&c, &player_bss_004B4D00, &n);
        if (sceVu0InnerProduct(&player_bss_004B4D00, &n) < -0.9f) {
            p->body->rot.y += 2.0f * (0.048869219f * (p->status->x48 ? 0.5f : 1.0f));
        } else {
            if (c.y < -0.05f) {
                p->body->rot.y -= 2.5f * (c.y * (0.048869219f * (p->status->x48 ? 0.5f : 1.0f)));
            }
            if (c.y > 0.05f) {
                p->body->rot.y -= 2.5f * (c.y * (0.048869219f * (p->status->x48 ? 0.5f : 1.0f)));
            }
        }
    } else {
        sceVu0OuterProduct(&c, &player_bss_004B4D00, &p->body->m.m[2]);
        if (c.y > 0.05f) {
            p->body->rot.y -= 2.0f * (c.y * (0.048869219f * (p->status->x48 ? 0.5f : 1.0f)));
        }
        if (c.y < -0.05f) {
            p->body->rot.y -= 2.0f * (c.y * (0.048869219f * (p->status->x48 ? 0.5f : 1.0f)));
        }
        if (!(p->e6 < 15)) {
            sceVu0ScaleVector(&t7, &player_bss_004B4D00, -400.0f);
            sceVu0AddVector(&p->x50, &t7, &p->x50);
            if (in->x8 > 0.0f) {
                p->x50.y = p->x50.y + 300.0f * -in->x8;
            }
            if (in->xC > 0.0f) {
                p->x50.y = p->x50.y + 300.0f * in->xC;
            }
            if (in->x14 > 0.4f) {
                sceVu0ScaleVector(
                        &t8, &p->body->m.m[0], -0.5f * (100.0f * (p->status->x48 ? 0.5f : 1.0f)));
                sceVu0AddVector(&p->x50, &t8, &p->x50);
            }
            if (in->x10 > 0.4f) {
                sceVu0ScaleVector(
                        &t9, &p->body->m.m[0], 0.5f * (100.0f * (p->status->x48 ? 0.5f : 1.0f)));
                sceVu0AddVector(&p->x50, &t9, &p->x50);
            }
            if (in->x0 > 0.4f) {
                sceVu0ScaleVector(
                        &t10, &p->body->m.m[0], -0.5f * (100.0f * (p->status->x48 ? 0.5f : 1.0f)));
                sceVu0AddVector(&p->x50, &t10, &p->x50);
            }
            if (in->x4 > 0.4f) {
                sceVu0ScaleVector(
                        &t11, &p->body->m.m[0], 0.5f * (100.0f * (p->status->x48 ? 0.5f : 1.0f)));
                sceVu0AddVector(&p->x50, &t11, &p->x50);
            }
        }
    }
    if (p->x154 != 0 && ((PlayerSlide *)p->x15C)->d0 == 1) {
        k = ((PlayerSlide *)p->x15C)->c0;
        if (k == 12 || k == 13) {
            player_sbss_002022E8 = player_sbss_002022E8 + fabsf(p->x50.y);
            if (player_sbss_002022E8 > 10000.0f) {
                player_sbss_002022E8 -= 10000.0f;
                if (fabsf(p->x50.y) > 100.0f) {
                    Player_PlayMoveSe(k, 1);
                }
            }
        }
    }
    p->g7 = 0;
}

void Player_MapControls(Actor *a, Out *o) {
    ActorCtl *s;
    u8 r;
    u16 bt;
    u32 m;
    f32 v;

    s = &a->body->ctl;
    r = Option_GetControlType();
#define CL(x)       \
    if ((x) > 1.0f) \
    (x) = 1.0f
#define AX(g, n, p)    \
    v = (g)[0];        \
    if (v < 0.0f)      \
        (n) = -v;      \
    else if (v > 0.0f) \
    (p) = v
#define BT(a, b, c, d)                       \
    bt = *(volatile u16 *)menu_bss_00317230; \
    if (bt & 0x400)                          \
        (a) = 1.0f;                          \
    else if (bt & 0x800)                     \
        (b) = 1.0f;                          \
    bt = *(volatile u16 *)menu_bss_00317230; \
    if (bt & 0x100)                          \
        (c) = 1.0f;                          \
    else if (bt & 0x200)                     \
    (d) = 1.0f
    switch (r % 6) {
    case 0:
        o->f[2] = 7.0f * player_bss_00317254[0];
        o->f[3] = 7.0f * D_00317258[0];
        CL(o->f[2]);
        CL(o->f[3]);
        AX(player_bss_00317248, o->f[2], o->f[3]);
        o->f[1] = 5.0f * player_bss_00317250[0];
        o->f[0] = 5.0f * player_bss_0031724C[0];
        CL(o->f[1]);
        CL(o->f[0]);
        AX(player_bss_00317244, o->f[1], o->f[0]);
        o->f[4] = player_bss_0031726C[0];
        o->f[5] = player_bss_00317270[0];
        o->f[6] = player_bss_00317274[0];
        o->f[7] = D_00317278[0];
        AX(player_bss_0031723C, o->f[9], o->f[8]);
        AX(player_bss_00317240, o->f[10], o->f[11]);
        break;
    case 1:
        o->f[2] = 7.0f * player_bss_00317254[0];
        o->f[3] = 7.0f * D_00317258[0];
        CL(o->f[2]);
        CL(o->f[3]);
        AX(player_bss_00317248, o->f[2], o->f[3]);
        o->f[1] = 3.0f * player_bss_0031726C[0];
        o->f[0] = 3.0f * player_bss_00317270[0];
        CL(o->f[1]);
        CL(o->f[0]);
        o->f[4] = 3.0f * player_bss_00317250[0];
        o->f[5] = 3.0f * player_bss_0031724C[0];
        CL(o->f[4]);
        CL(o->f[5]);
        AX(player_bss_00317244, o->f[4], o->f[5]);
        o->f[6] = player_bss_00317274[0];
        o->f[7] = D_00317278[0];
        AX(player_bss_0031723C, o->f[9], o->f[8]);
        AX(player_bss_00317240, o->f[10], o->f[11]);
        break;
    case 2:
    case 3:
        o->f[2] = 7.0f * player_bss_00317254[0];
        o->f[3] = 7.0f * D_00317258[0];
        CL(o->f[2]);
        CL(o->f[3]);
        AX(player_bss_00317248, o->f[2], o->f[3]);
        o->f[1] = 5.0f * player_bss_00317250[0];
        o->f[0] = 5.0f * player_bss_0031724C[0];
        CL(o->f[1]);
        CL(o->f[0]);
        AX(player_bss_00317244, o->f[1], o->f[0]);
        AX(player_bss_0031723C, o->f[4], o->f[5]);
        if (r == 2) {
            AX(player_bss_00317240, o->f[6], o->f[7]);
        } else {
            AX(player_bss_00317240, o->f[7], o->f[6]);
        }
        BT(o->f[8], o->f[9], o->f[10], o->f[11]);
        break;
    case 4:
    case 5:
        o->f[2] = 7.0f * player_bss_00317254[0];
        o->f[3] = 7.0f * D_00317258[0];
        CL(o->f[2]);
        CL(o->f[3]);
        AX(player_bss_00317248, o->f[2], o->f[3]);
        AX(player_bss_0031723C, o->f[1], o->f[0]);
        o->f[4] = 3.0f * player_bss_00317250[0];
        o->f[5] = 3.0f * player_bss_0031724C[0];
        CL(o->f[4]);
        CL(o->f[5]);
        AX(player_bss_00317244, o->f[4], o->f[5]);
        if (r == 4) {
            AX(player_bss_00317240, o->f[6], o->f[7]);
        } else {
            AX(player_bss_00317240, o->f[7], o->f[6]);
        }
        BT(o->f[8], o->f[9], o->f[10], o->f[11]);
        break;
    }
    o->x30 = map_command_bss_00317238[0];
    o->x34 = menu_bss_00317230[0];
    if (PlayerData_GetStatusLevel(1)) {
        memset(o, 0, 0x30);
        m = 0x9000;
        if (s->w14 == 0) {
            m |= 0x2000;
        }
        o->x30 &= ~m;
        o->x34 &= ~m;
    }
    if (PlayerData_GetStatusLevel(5)) {
        o->x30 &= ~0x8000;
        o->x34 &= ~0x8000;
    }
}

#undef E80

void PlayerProc_Collide(Actor *a) {
    ActorCtl *p;
    s32 close;
    s32 hit;
    s32 i1;
    s8 ***q1;
    s32 j2;
    s8 *n2;
    s8 ***q2;
    s32 i2;
    s8 ***q3;
    s32 i3;
    s8 *n4;
    s8 ***q4;
    s32 i4;
    s32 j4;
    f32 d;
    f32 t;
    f32 end;
    Vec v;
    Vec dir;

    p = &a->body->ctl;
    if (player_sbss_002022BC == (&map_sbss_00201E80.b)[2]) {
        player_sbss_002022D8 = 0;
    }
    if (player_sbss_002022BC == (&map_sbss_00201E80.b)[3]) {
        player_sbss_002022D8 = 1;
    }
    memset(&p->x130, 0, 0x40);
    close = 0;
    sceVu0SubVector(&dir, &p->pos, ((s8 *)p->body) + 0x10);
    sceVu0Normalize(&dir, &dir);
    if (Vec_DistXZ(&p->pos, ((s8 *)p->body) + 0x10) < 20.0f && !p->x3A2.f.b0) {
        close = 1;
    }
    d = Vec_DistB(&p->pos, ((s8 *)p->body) + 0x10);
    if (close) {
        t = d;
    } else {
        t = 20.0f;
    }
    for (end = 20.0f + d; t < end; t += 20.0f) {
        if (!(t <= d)) {
            t = d;
        }
        sceVu0ScaleVector(&v, &dir, t);
        sceVu0AddVector(&p->x110, ((s8 *)p->body) + 0x10, &v);
        p->x110.y = p->x110.y + 220.0f;
        p->x110.y = p->x110.y - 100.0f;
        p->x110.w = 100.0f;
        hit = 0;
        for (i1 = 0, q1 = (s8 ***)(&map_sbss_00201E80.b + 2); i1 < 2; i1++, q1++) {
            if (*q1 != 0 && **q1 != 0 &&
                    MapColl_SphereCastAll(
                            (void *)(**q1), (void *)(&p->x130), (void *)(&p->x110), 3, 0)) {
                hit = 1;
            }
        }
        for (i2 = 0, q2 = (s8 ***)(&map_sbss_00201E80.b + 2); i2 < 2; i2++, q2++) {
            if (*q2 != 0 && (n2 = **q2) != 0) {
                for (j2 = 0; j2 < *(u16 *)(n2 + 0x6E); j2++) {
                    if (MapColl_SphereCast(
                                (void *)(n2), (void *)(&p->x130), (void *)(&p->x110), j2, 3, 0)) {
                        hit = 1;
                    }
                }
            }
        }
        if (hit) {
            break;
        }
    }
    if (p->x154) {
        sceVu0ScaleVector(&p->xB0, &p->x140, 100.0f);
        sceVu0AddVector(&p->xB0, &p->xB0, &p->x130);
        p->xB0.w = 1.0f;
        sceVu0CopyVector(&p->xC0, &p->xB0);
        p->xB0.y = *(f32 *)(((s8 *)p->base) + 0x14);
        p->xB0.y = p->xB0.y + 220.0f;
        p->xB0.y = p->xB0.y - 80.0f;
        p->xC0.y = p->xC0.y + 103.0f;
    } else {
        sceVu0CopyVector(&p->xB0, &p->pos);
        p->xB0.w = 1.0f;
        sceVu0CopyVector(&p->xC0, &p->pos);
        p->xC0.w = 1.0f;
        p->xB0.y = *(f32 *)(((s8 *)p->base) + 0x14);
        p->xB0.y = p->xB0.y + 220.0f;
        p->xB0.y = p->xB0.y - 80.0f;
        p->xC0.y = p->xC0.y + 223.0f;
    }
    memset(&p->xD0, 0, 0x40);
    for (i3 = 0, q3 = (s8 ***)(&map_sbss_00201E80.b + 2); i3 < 2; i3++, q3++) {
        if (*q3 != 0 && **q3 != 0) {
            MapColl_CapsuleCastAll(
                    (void *)((**q3)), (void *)((Vec *)&p->xD0), (void *)(&p->xB0), 4, 0);
        }
    }
    for (i4 = 0, q4 = (s8 ***)(&map_sbss_00201E80.b + 2); i4 < 2; i4++, q4++) {
        if (*q4 != 0 && (n4 = **q4) != 0) {
            for (j4 = 0; j4 < *(u16 *)(n4 + 0x6E); j4++) {
                MapColl_CapsuleCast(
                        (void *)(n4), (void *)((Vec *)&p->xD0), (void *)(&p->xB0), j4, 4, 0);
            }
        }
    }
}

static inline ActorCtl *getsub_PlayerProc_Collide(void) {
    Actor *o = player_sbss_002022E4;

    if (o == NULL) {
        return NULL;
    }
    if (o->unk518 == NULL) {
        return NULL;
    }
    return (ActorCtl *)(o->unk518 + 0x180);
}

void PlayerProc_Attack(s32 a0, s32 a1, s32 a2, Arg_PlayerProc_Collide *a3, s32 a4, s32 a5) {
    ActorCtl *s = getsub_PlayerProc_Collide();
    s32 v;
    Vec pos;

    if (s != NULL) {
        switch (a3->mode) {
        case 0:
            if (a5 != 0) {
                Attack_PlaySe(a0, a2, a3, a4, a5);
            }
            break;
        case 1:
            if (a5 != 0) {
                v = Attack_SpawnSfx(a0, (s8 *)player_sbss_002022E4 + 0x580, a1, a2, a3, a4, a5);
                if (v != 0) {
                    Sfx_SetOwner((void *)v, player_sbss_002022E4);
                }
            }
            break;
        case 2:
            Combat_UpdateAttackWrap(a0, a1, a2, a3, a4, a5);
            if (s->x39C != 0) {
                ActorCtl *p = getsub_PlayerProc_Collide();

                if (p != NULL) {
                    sceVu0CopyVector(&pos, (s8 *)p + 0x40);
                }
                pos.y += 220.0f;
                MapObj_SnapToGround((f32 *)&pos, (f32 *)(((s8 *)s->body) + 0x20), 300.0f, 500.0f);
            }
            s->x3D6.f.b2 = 1;
            break;
        case 3:
            break;
        }
    }
}

void PlayerProc_Animate(Actor *a, f32 dt) {
    Mtx m1;
    Mtx m2;
    ActorCtl *p;
    s32 r;
    f32 lim;
    s32 *h;

    p = &a->body->ctl;
    h = (s32 *)p->model;
    p->x3D6.f.b0 = 0;
    p->x3D6.f.b1 = 0;
    p->x3D6.f.b2 = 0;
    if (p->k1 < 2) {
        lim = Mdl_GetMotionLength((void *)*h, p->inst->motion);
        p->inst->prevFrame = p->inst->frame;
        if (p->k0) {
            p->inst->frame -= dt * p->inst->x14;
            if (p->x3D6.f.b7) {
                if (p->inst->frame < 0.0f) {
                    do {
                        p->inst->frame += lim;
                    } while (p->inst->frame < 0.0f);
                }
            } else if (p->inst->frame < 0.0f) {
                p->inst->frame = 0.0f;
                p->k1++;
            }
        } else {
            p->inst->frame += dt * p->inst->x14;
            if (p->x3D6.f.b7) {
                while (p->inst->frame > lim) {
                    p->inst->frame -= lim;
                }
            } else if (!(p->inst->frame <= lim)) {
                p->inst->frame = lim;
                p->k1++;
            }
        }
    }
    if (ItemType_IsFullAuto(p->x39C) && p->x3D5 == 4) {
        r = rand() % 2;
        p->x3ADs = r * -(rand() % 2);
        r = rand() % 2;
        p->x3AEs = r * -(rand() % 2);
    }
    Mdl_AnimateWrap(p->inst, p->inst->motion, p->inst->frame);
    ((PlayerFrame *)p->frame)->x3F4 += 25.0f;
    ((PlayerFrame *)p->frame)->x3F8 += -5.0f;
    ((PlayerFrame *)p->frame)->x3F0 += p->x3ADs;
    ((PlayerFrame *)p->frame)->x3F4 += p->x3AEs;
    sceVu0RotMatrixX(&m1, &matrix_from_data_001F2170, WRAP(WRAP(-1.0f * p->body->x30.x)));
    m1.m[3].w = 1.0f;
    sceVu0CopyMatrix(&m2, &matrix_from_data_001F2170);
    if (Option_GetMoveEffect()) {
        if (p->h5) {
            m2.m[3].y += 2.0f * p->x380;
        } else {
            m2.m[3].y += p->x380;
        }
    }
    if (p->status->p0) {
        ((PlayerFrame *)p->frame)->v3C0.x *= -1.0f;
    }
    sceVu0MulMatrix(&((PlayerFrame *)p->frame)->v3C0, &m1, &((PlayerFrame *)p->frame)->v3C0);
    sceVu0MulMatrix(&((PlayerFrame *)p->frame)->v3C0, &m2, &((PlayerFrame *)p->frame)->v3C0);
    sceVu0CopyMatrix(&((PlayerFrame *)p->frame)->v280, &p->body->m.m[0]);
    Mdl_UpdateBoneMatricesCur(p->inst, &matrix_from_data_001F2170);
    if (ItemType_GetRangedKind(p->x39C)) {
        if (ItemType_IsBow(p->x39C)) {
            Player_UpdateMagicState(a);
        } else {
            Player_UpdateAttackState(a);
        }
    } else {
        Player_UpdateSwitchState(a);
    }
    if (p->x3D6.f.b3 && p->x3D5 == 0) {
        p->status->p0 ^= 1;
        p->x3D6.f.b3 = 0;
        p->x3D6.f.b4 = 1;
        p->x3D4 = 0;
        p->x3CCu = 0;
        p->x3CDu = 0;
        p->x3CEu = 0;
        p->x3CFu = 0;
        Player_PlayNullSe();
        Snd_StopStream3();
        Player_RecalcStats(3);
        Player_UpdateEquipModel(p, 1);
        Hud_ClearTimers();
    }
}

#undef E80

/* Player_UpdateArmBones_____ */

/* Player_UpdateArmBones____ */

/* Player_UpdateArmBones___ */

/* Player_UpdateArmBones___ */
/* Player_UpdateArmBones__ */

void Player_UpdateArmBones(Actor *a0) {
    s8 *p;
    s32 i;
    s8 *e;
    s8 **h;
    s8 *o;
    s32 off;
    s8 **l;
    s32 c;
    f32 v[16];

    p = &a0->body->ctl;
    o = *(s8 **)(a0->unk518 + 0x540);
    if (o != NULL) {
        if (Item_GetType(*(s16 *)(o + 0x9C)) == 9 || Item_GetType(*(s16 *)(o + 0x9C)) == 0xC) {
            sceVu0CopyMatrix(o, *(s8 **)(p + 0x2C) + 0x14C0);
        } else {
            sceVu0CopyMatrix(o, *(s8 **)(p + 0x2C) + 0x2640);
        }
    }
    o = *(s8 **)(p + 0x3C4);
    if (o != NULL) {
        if (*(u8 *)(p + 0x39C) == 0xA || *(u8 *)(p + 0x39C) == 0xE) {
            sceVu0CopyMatrix(v, (f32 *)&matrix_from_data_001F2170);
            v[0] = -1.0f;
            sceVu0MulMatrix(o, *(s8 **)(p + 0x2C) + 0x2640, v);
        } else {
            sceVu0CopyMatrix(o, *(s8 **)(p + 0x2C) + 0x2640);
        }
    }
    o = *(s8 **)(p + 0x3C8);
    if (o != NULL) {
        l = *(s8 ***)(o + 0x84);
        if (l != NULL) {
            h = (s8 **)*l;
            e = Mdl_GetFrameData((void *)(l));
            c = 0;
            i = 0;
            if (i < *(u16 *)(*(s8 **)*h + 0x14)) {
                off = 0;
                do {
                    sceVu0CopyMatrix(e + 0xC0, *(s8 **)(p + 0x2C) + off + 0xC0);
                    ((Bits8 *)(e + 0x1F8))->b5 = c;
                    ((Bits8 *)(e + 0x1F8))->b2 = c;
                    i++;
                    off += 0x140;
                    e += 0x140;
                } while (i < *(u16 *)(*(s8 **)*h + 0x14));
            }
            ((Bits8 *)((s8 *)h + 0x25))->b0 = 1;
        }
    }
}

static inline ActorCtl *get_Player_UpdateArmBones(void) {
    if (player_sbss_002022E4 == NULL) {
        return NULL;
    }
    if (player_sbss_002022E4->unk518 == NULL) {
        return NULL;
    }
    return &player_sbss_002022E4->body->ctl;
}

void Player_UpdateAttackState(Actor *a) {
    ActorCtl *p = get_Player_UpdateArmBones();

    if (p == NULL) {
        return;
    }
    switch (p->x3D5) {
    case 0:
        break;
    case 1:
        if (p->x3A1.f.b6) {
            {
                if (p->x39C == 0x12) {
                    Player_StartAttackMotion(8);
                } else {
                    Player_StartAttackMotion(7);
                }
            }
            if (p && p) {
            } /* scheduling barrier: keeps the b-to-b hop */
        } else if (p->x3D6.f.b3) {
            Player_StartAttackMotion(2);
        } else if (p->k1) {
            Player_StartAttackMotion(3);
        }
        break;
    case 2:
        break;
    case 3:
        if (Game_GetBusy()) {
            Player_StartAttackMotion(6);
        } else if (p->x3A1.f.b6) {
            {
                if (p->x39C == 0x12) {
                    Player_StartAttackMotion(8);
                } else {
                    Player_StartAttackMotion(6);
                }
            }
            if (p && p) {
            } /* scheduling barrier: keeps the b-to-b hop */
        } else if (p->x3D6.f.b3) {
            Player_StartAttackMotion(6);
        }
        break;
    case 4:
        p->x3D6.f.b0 = 1;
        if (p->k1) {
            Equip_WearActiveWeapon();
            if (p->x39C == 0x12) {
                Player_StartAttackMotion(0);
                p->x3D4 = 0;
            } else {
                Player_StartAttackMotion(3);
            }
        }
        break;
    case 5:
        p->x3D6.f.b1 = 1;
        if (p->k1) {
            Player_StartAttackMotion(3);
        }
        break;
    case 6:
        if (p->k1) {
            Player_StartAttackMotion(0);
        }
        break;
    case 7:
        if (p->k1) {
            Player_StartAttackMotion(0);
        }
        break;
    }
}

inline s8 *get_Player_UpdateMagicState(void) {
    if (player_sbss_002022E4 == NULL) {
        return NULL;
    }
    if (player_sbss_002022E4->unk518 == NULL) {
        return NULL;
    }
    return &player_sbss_002022E4->body->ctl;
}

void Player_UpdateMagicState(Actor *a) {
    S_Player_UpdateMagicState *s = (S_Player_UpdateMagicState *)get_Player_UpdateMagicState();

    if (s != NULL) {
        switch (s->m3D5) {
        case 0:
            break;
        case 1:
            if (s->m3A1.b6) {
                Player_StartMagicMotion(2);
            } else if (s->m3D6.b3) {
                Player_StartMagicMotion(2);
            } else if (s->m3D7.f1) {
                Player_StartMagicMotion(3);
            }
            break;
        case 2:
            if (s->m3D7.f1) {
                Player_StartMagicMotion(0);
            }
            break;
        case 3:
            if (Game_GetBusy()) {
                Player_StartMagicMotion(5);
            } else if (s->m3A1.b6) {
                Player_StartMagicMotion(5);
            } else if (s->m3D6.b3) {
                Player_StartMagicMotion(5);
            }
            break;
        case 4:
            s->m3D6.b0 = 1;
            if (s->m3D7.f1) {
                Equip_WearActiveWeapon();
                Player_StartMagicMotion(0);
            }
            break;
        case 5:
            break;
        case 6:
            if (s->m3D7.f1) {
                Player_StartMagicMotion(0);
            }
            break;
        case 7:
            if (s->m3D7.f1) {
                Player_StartMagicMotion(0);
            }
            break;
        }
    }
}

void Player_UpdateSwitchState(Actor *a) {
    s32 t;
    ActorCtl *s;

    if (player_sbss_002022E4 == NULL) {
        s = NULL;
    } else {
        t = M2C_FIELD(player_sbss_002022E4, s32 *, 0x518);
        if (t == 0) {
            s = NULL;
        } else {
            s = (ActorCtl *)(t + 0x180);
        }
    }
    if (s != NULL) {
        switch (s->x3D5) {
        case 4:
            if (s->x3D6.f.b5) {
                Player_StartSwitchMotion(5);
                s->x3D6.f.b5 = 0;
                return;
            }
            s->x3CE = s->x3CD;
            s->x3D6.f.b0 = 1;
            if (s->k1) {
                Player_StartSwitchMotion(0);
            }
            break;
        case 8:
            if (s->k1) {
                Player_StartSwitchMotion(0);
            }
            break;
        }
    }
}

inline s8 *get_Player_StartAttackMotion(void) {
    if (player_sbss_002022E4 == NULL) {
        return NULL;
    }
    if (player_sbss_002022E4->unk518 == NULL) {
        return NULL;
    }
    return &player_sbss_002022E4->body->ctl;
}

#define SEL(p) \
    ((*(u8 *)(*(s8 **)(p + 0x390) + 0x94) & 1) ? *(s32 *)(p + 0x3C4) : *(s32 *)(p + 0x3C0))

void Player_StartAttackMotion(u8 a0) {
    s8 *p;
    u16 base;
    s32 k;
    f32 g;
    f32 f;
    f32 s;
    s8 *q;
    Flags8 *fl;

    p = get_Player_StartAttackMotion();
    k = 0;
    g = 0.0f;
    f = g;
    s = 1.0f;
    if (p != NULL) {
        base = *(u8 *)(p + 0x39C) * 100;
        switch (a0) {
        case 0:
            *(s8 *)(p + 0x3CF) = 0;
            *(s8 *)(p + 0x3CD) = 0;
            base = 0;
            *(s8 *)(p + 0x3D5) = 0;
            *(s8 *)(p + 0x3D4) = 0;
            k = 2;
            ItemObj_SetRotation(SEL(p), 0);
            break;
        case 1:
            *(s8 *)(p + 0x3CF) = 2;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 1;
            ItemObj_SetAnim(SEL(p), 2);
            break;
        case 2:
            *(s8 *)(p + 0x3CF) = 2;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 7;
            *(s8 *)(p + 0x3D4) = 0;
            k = 4;
            f = *(f32 *)(*(s8 **)(p + 0x28) + 0xC);
            ItemObj_SetRotation(SEL(p), 0);
            break;
        case 3:
            *(s8 *)(p + 0x3CF) = 0;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 3;
            k = 2;
            ItemObj_SetRotation(SEL(p), 0);
            break;
        case 4:
            *(s8 *)(p + 0x3CF) = 1;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 4;
            ItemObj_SetAnim(SEL(p), 1);
            break;
        case 5:
            *(s8 *)(p + 0x3CF) = 4;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 5;
            if (*(u8 *)(*(s8 **)(p + 0x390) + 0x94) & 1) {
                if (*(u8 *)(p + 0x39C) == 10) {
                    ItemObj_SetAnim(*(s32 *)(p + 0x3C4), 5);
                } else {
                    ItemObj_SetAnim(*(s32 *)(p + 0x3C4), 4);
                }
            } else {
                ItemObj_SetAnim(*(s32 *)(p + 0x3C0), 4);
            }
            break;
        case 6:
            *(s8 *)(p + 0x3CF) = 3;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 6;
            *(s8 *)(p + 0x3D4) = 0;
            ItemObj_SetAnim(SEL(p), 3);
            break;
        case 7:
            *(s8 *)(p + 0x3CF) = 2;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 7;
            *(s8 *)(p + 0x3D4) = 0;
            k = 4;
            f = *(f32 *)(*(s8 **)(p + 0x28) + 0xC);
            ItemObj_SetRotation(SEL(p), 0);
            break;
        case 8:
            *(s8 *)(p + 0x3CF) = 0;
            f = -1.0f;
            *(s8 *)(p + 0x3CD) = 0;
            *(s8 *)(p + 0x3D5) = 0;
            *(s8 *)(p + 0x3D4) = 0;
            base = 0;
            g = 30.0f;
            s = 2.0f;
            q = *(s8 **)(p + 0x3C0);
            if (q != NULL) {
                Flags8 *fl = (Flags8 *)(q + 0xA8);

                if (!fl->f.b5) {
                    fl->f.b5 = 1;
                }
            }
            break;
        }
        base += (u16)(*(s8 *)(p + 0x3CD) + *(s8 *)(p + 0x3CF) * 10);
        Player_SetArmMotion(f, g, base, k, s);
    }
}

inline s8 *get_Player_StartMagicMotion(void) {
    if (player_sbss_002022E4 == NULL) {
        return NULL;
    }
    if (player_sbss_002022E4->unk518 == NULL) {
        return NULL;
    }
    return &player_sbss_002022E4->body->ctl;
}

#define SEL(p) \
    ((*(u8 *)(*(s8 **)(p + 0x390) + 0x94) & 1) ? *(s32 *)(p + 0x3C4) : *(s32 *)(p + 0x3C0))

void Player_StartMagicMotion(u8 a0) {
    s8 *p;
    f32 g;
    f32 f;
    f32 s;
    s32 i;
    s32 n;
    u16 base;
    f32 c = 0.01f;
    s32 k;

    p = get_Player_StartMagicMotion();
    k = 0;
    f = g = 0.0f;
    s = 1.0f;
    if (p != NULL) {
        i = (s16)Equip_GetSlotItem(*(u8 *)(*(s8 **)(p + 0x390) + 0x94) & 1);
        if (i != -1) {
            n = Item_GetMotionId(i);
        } else {
            n = 0;
        }
        if (n > 3) {
            n += 25;
        }
        base = *(u8 *)(p + 0x39C) * 100;
        switch (a0) {
        case 0:
            *(s8 *)(p + 0x3CF) = 0;
            *(s8 *)(p + 0x3CD) = 0;
            base = 0;
            *(s8 *)(p + 0x3D5) = 0;
            k = 2;
            ItemObj_SetRotation(SEL(p), 0);
            break;
        case 1:
            *(s8 *)(p + 0x3CF) = 2;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 1;
            s -= n * c;
            ItemObj_SetAnim(SEL(p), 2);
            break;
        case 2:
            *(s8 *)(p + 0x3CF) = 2;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 2;
            k = 4;
            f = *(f32 *)(*(s8 **)(p + 0x28) + 0xC);
            ItemObj_SetRotation(SEL(p), 3);
            break;
        case 3:
            *(s8 *)(p + 0x3CF) = 0;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 3;
            k = 2;
            ItemObj_SetRotation(SEL(p), 0);
            break;
        case 4:
            *(s8 *)(p + 0x3CF) = 1;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 4;
            ItemObj_SetAnim(SEL(p), 1);
            break;
        case 5:
            *(s8 *)(p + 0x3CF) = 3;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 6;
            ItemObj_SetAnim(SEL(p), 3);
            break;
        case 6:
            *(s8 *)(p + 0x3CF) = 3;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 7;
            g = 5.0f;
            k = 1;
            ItemObj_SetRotation(SEL(p), 0);
            break;
        }
        if (s < 0.25f) {
            s = 0.25f;
        }
        base += (u16)(*(s8 *)(p + 0x3CD) + *(s8 *)(p + 0x3CF) * 10);
        Player_SetArmMotion(f, g, base, k, s);
    }
}

inline s8 *get_Player_UpdateArmBones_(void) {
    if (player_sbss_002022E4 == NULL) {
        return NULL;
    }
    if (player_sbss_002022E4->unk518 == NULL) {
        return NULL;
    }
    return &player_sbss_002022E4->body->ctl;
}

void Player_StartSwitchMotion(u8 a0) {
    s8 *p;
    s32 k;
    f32 f;
    f32 s;
    s32 i;
    s32 n;
    f32 c = 0.01f;
    u16 base;

    p = get_Player_UpdateArmBones_();
    k = 0;
    f = 0.0f;
    s = 1.0f;
    if (p != NULL) {
        i = (s16)Equip_GetSlotItem(*(u8 *)(*(s8 **)(p + 0x390) + 0x94) & 1);
        if (i != -1) {
            n = Item_GetMotionId(i);
        } else {
            n = 0;
        }
        if (n > 3) {
            n += 25;
        }
        base = *(u8 *)(p + 0x39C) * 100;
        switch (a0) {
        case 0:
            *(s8 *)(p + 0x3CF) = 0;
            *(s8 *)(p + 0x3CD) = 0;
            base = 0;
            *(s8 *)(p + 0x3D5) = 0;
            k = 2;
            break;
        case 1:
            *(s8 *)(p + 0x3CF) = 1;
            *(s8 *)(p + 0x3CD) = 3;
            *(s8 *)(p + 0x3D5) = 4;
            s -= n * c;
            break;
        case 2:
            *(s8 *)(p + 0x3CF) = 1;
            if (*(u8 *)(*(s8 **)(p + 0x390) + 0x94) & 1) {
                *(s8 *)(p + 0x3CD) = 2;
            } else {
                *(s8 *)(p + 0x3CD) = 4;
            }
            *(s8 *)(p + 0x3D5) = 4;
            s -= n * c;
            break;
        case 3:
            *(s8 *)(p + 0x3CF) = 1;
            *(s8 *)(p + 0x3CD) = 1;
            *(s8 *)(p + 0x3D5) = 4;
            s -= n * c;
            break;
        case 4:
            *(s8 *)(p + 0x3CF) = 1;
            if (*(u8 *)(*(s8 **)(p + 0x390) + 0x94) & 1) {
                *(s8 *)(p + 0x3CD) = 4;
            } else {
                *(s8 *)(p + 0x3CD) = 2;
            }
            *(s8 *)(p + 0x3D5) = 4;
            s -= n * c;
            break;
        case 5:
            *(s8 *)(p + 0x3D5) = 8;
            k = 4;
            f = *(f32 *)(*(s8 **)(p + 0x28) + 0xC);
            break;
        }
        if (s < 0.25f) {
            s = 0.25f;
        }
        base += (u16)(*(s8 *)(p + 0x3CD) + *(s8 *)(p + 0x3CF) * 10);
        Player_SetArmMotion(f, 0.0f, base, k, s);
    }
}

void Player_SetArmMotion(f32 t, f32 b, u16 idx, s32 flags, f32 c) {
    H_Player_UpdateArmBones **h;
    ActorCtl *s;
    B_Player_UpdateArmBones__ *q;
    u8 a;
    E *e;
    f32 res;

    if (player_sbss_002022E4 == NULL) {
        s = NULL;
    } else if (player_sbss_002022E4->unk518 == NULL) {
        s = NULL;
    } else {
        s = &player_sbss_002022E4->body->ctl;
    }
    if (s == NULL) {
        return;
    }
    h = (H_Player_UpdateArmBones **)s->model;
    if (h == NULL || *h == NULL) {
        return;
    }
    if ((*h)->n <= 0) {
        return;
    }
    e = &((E *)s->x20)[idx];
    a = e->a;
    if (a == 0xFF) {
        return;
    }
    q = &e->q;
    Mdl_SetBoneRotation(s->inst, a, c * (0.0078125f * u2f(e->b)), 0.033333335f * (b + u2f(q->lo)),
            0.033333335f * u2f(q->mid));
    sceVu0CopyVector(((s8 *)s->body) + 0xA0, (u8 *)&zero_vec_003139A0);
    if (flags & 2) {
        s->x3D6.f.b7 = 1;
    } else {
        s->x3D6.f.b7 = 0;
    }
    if (flags & 4) {
        s->x3D7.f.b0 = 1;
    } else {
        s->x3D7.f.b0 = 0;
    }
    res = Mdl_GetMotionLength((void *)(*h), ((E *)s->x20)[idx].a);
    if (!(flags & 1)) {
        s->inst->frame = t;
        s->inst->prevFrame = s->inst->frame;
        s->inst->x20 = s->inst->frame;
    } else {
        s->inst->frame = res - t;
        if (s->inst->frame < 0.0f) {
            s->inst->frame = 0.0f;
        }
        s->inst->prevFrame = s->inst->frame;
        s->inst->x20 = s->inst->frame;
    }
    ((F3 *)&s->x3D7)->f.b1 = 0;
}

u8 Player_IsHitTarget(u16 *a0) {
    ActorCtl *p;
    s32 i;

    p = Player_GetCtl();
    if (p == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (p->x3E0[i] == a0[1]) {
            return 1;
        }
    }
    return 0;
}

void Player_Nop(s8 *unused0, s32 unused1, s32 unused2, u8 unused3) {}

static inline f32 getf(Actor *a) {
    return Enemy_GetMaxHp(a);
}

static inline ActorCtl *get_Player_OnHitEnemy(void) {
    ActorCtl *r;
    s8 *base;

    if (((s8 *)player_sbss_002022E4) == NULL) {
        r = NULL;
    } else if ((base = *(s8 **)(((s8 *)player_sbss_002022E4) + 0x518)) == NULL) {
        r = NULL;
    } else {
        r = (ActorCtl *)(base + 0x180);
    }
    return r;
}

void Player_OnHitEnemy(Actor *a0, u32 a1, u8 a2, s32 a3) {
    ActorCtl *s;
    s16 *r;
    s16 *p;
    f32 d;
    u8 b;
    s32 k;
    f32 f;
    s32 i;
    s8 *base;
    ActorPartDef **t;

    if (((s8 *)player_sbss_002022E4) == NULL) {
        s = NULL;
    } else if ((base = *(s8 **)(((s8 *)player_sbss_002022E4) + 0x518)) == NULL) {
        s = NULL;
    } else {
        s = (ActorCtl *)(base + 0x180);
    }
    if (s == NULL) {
        return;
    }
    if (s->x39C == 0) {
        r = (s16 *)s->status;
        if ((f32)r[2] / (f32)r[0] > 0.01f) {
            Player_ApplyDamage((s32)(0.01f * (f32)r[0]), 0, 0, 0);
        }
    }
    if (Player_GetEquipEffect(10, &b, 1, 1)) {
        ((s16 *)s->status)[2] += (s16)((a1 * b) / 100);
        r = (s16 *)s->status;
        p = &r[2];
        if (r[0] < *p) {
            *p = r[0];
        }
    }
    if (Player_GetEquipEffect(13, &b, 1, 1)) {
        ((s16 *)s->status)[3] += (s16)((a1 * b) / 100);
        r = (s16 *)s->status;
        p = &r[3];
        if (r[1] < *p) {
            *p = r[1];
        }
    }
    if (ItemType_GetRangedKind(s->x39C) == 0) {
        if (Enemy_IsDead(a0)) {
            k = 1;
        } else {
            f = 100.0f * u2f(a1) / getf(a0);
            if (!(f < 30.0f)) {
                k = 2;
            } else {
                k = 4;
            }
        }
        if (a3) {
            k = 8;
        }
        t = (ActorPartDef **)((u8 *)a0 + 0x4B4) + a2;
        Equip_DamageOnHit(k, (*t)->k3);
        Player_PlayHitEnemySe(s->x3CD, (*t)->k3);
    }
    s = get_Player_OnHitEnemy();
    if (s == NULL) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (s->x3E0[i] == 0xFFFF) {
            s->x3E0[i] = a0->slot;
            return;
        }
    }
}

void Player_OnHitObject(A_Player_OnHitObject *a, s32 b) {
    s32 r;
    s32 t;
    s32 m;
    ActorCtl *s;

    if (((s8 *)player_sbss_002022E4) == NULL) {
        s = NULL;
    } else {
        t = M2C_FIELD(((s8 *)player_sbss_002022E4), s32 *, 0x518);
        if (t == 0) {
            s = NULL;
        } else {
            s = (ActorCtl *)(t + 0x180);
        }
    }
    if (s != NULL) {
        s->x3D6.f.b5 = 1;
        if (a->x34 != 0) {
            if (MapObj_Hit((u16 *)b, a) != 0) {
                m = 1;
                s->x3D6.f.b5 = 0;
            } else {
                m = 8;
            }
            r = MapObj_IsSame(a->x30, a->x34);
            Equip_DamageOnHit(m, r);
        } else {
            r = 2;
        }
        if (s->x3D6.f.b5) {
            Player_PlayHitObjectSe(s->x3CD, r);
        }
    }
}

s32 Player_TraceAttack(s8 *a0, s32 a1) {
    Word16 res;
    Rec20E ray;
    s8 *o;
    s32 j;
    s32 i;
    s8 ***pp;
    s32 **q;

    Coll_ClosestPointB(&ray, a0 + 0x60, a0 + 0x40);
    for (i = 0, pp = (s8 ***)(&map_sbss_00201E80.a + 2); i < 2; i++, pp++) {
        if (*pp != 0) {
            o = **pp;
            if (o != 0) {
                for (j = 0; j < *(u16 *)(o + 0x6E); j++) {
                    if (MapColl_RayCast(o, &res, &ray, j, 2, 1) != 0) {
                        Player_OnHitObject(&res, a1);
                    }
                }
            }
        }
    }
    ray = *(Rec20E *)(a0 + 0x40);
    for (i = 0, q = (s32 **)(&map_sbss_00201E80.a + 2); i < 2; i++, q++) {
        if (*q != 0 && **q != 0 &&
                MapColl_RayCastAll((s8 *)**q, (s8 *)&res, (f32 *)&ray, 2, 1) != 0) {
            Player_OnHitObject(&res, a1);
            return 1;
        }
    }
    return 0;
}

void Player_InitAttack(f32 *x_in) {
    X_Player_UpdateArmBones__ *x = (X_Player_UpdateArmBones__ *)x_in;
    ActorCtl *c;

    if (player_sbss_002022E4 == NULL) {
        c = NULL;
    } else {
        s8 *p = player_sbss_002022E4->unk518;

        if (p == NULL) {
            c = NULL;
        } else {
            c = (ActorCtl *)(p + 0x180);
        }
    }
    if (c != 0) {
        memset(x, 0, 0x40);
        Player_CalcAttack(x, x->y, c->x3CD);
        x->f30.f = Equip_CheckAmmo(Equip_GetSlotItem(c->status->x94 & 1));
    }
}

inline s8 *get_Player_UpdateArmBones__(void) {
    if (player_sbss_002022E4 == NULL) {
        return NULL;
    }
    if (player_sbss_002022E4->unk518 == NULL) {
        return NULL;
    }
    return &player_sbss_002022E4->body->ctl;
}

s32 Player_GetWeaponSegment(Vec *out_in) {
    M *out = (M *)out_in;
    M m;
    f32 a[4];
    f32 b[4];
    s8 *p;
    s8 *q;
    s8 *r;
    f32 *pf;
    f32 x;
    f32 c;
    f32 d;

    p = get_Player_UpdateArmBones__();
    if (p == NULL) {
        return 0;
    }
    if ((s16)Equip_GetSlotItem(*(u8 *)(*(s8 **)(p + 0x390) + 0x94) & 1) == -1) {
        return 0;
    }
    if (*(u8 *)(*(s8 **)(p + 0x390) + 0x94) & 1) {
        q = *(s8 **)(p + 0x3C4);
    } else {
        q = *(s8 **)(p + 0x3C0);
    }
    if (q != NULL && *(s32 *)(q + 0x84) != 0) {
        r = *(s8 **)(q + 0x88);
        if (r != NULL) {
            sceVu0CopyVector(a, r);
            sceVu0CopyVector(b, r + 0x10);
            Seg_Init(&m, b, a, a[3]);
            pf = &m.f[7];
            x = *pf;
            p = get_Player_UpdateArmBones__();
            if (p != NULL) {
                c = fabsf(-1.0471976f);
                d = fabsf(WRAP(*(f32 *)(*(s8 **)(p + 0x18) + 0x30)));
                if (!(d <= c)) {
                    d = c;
                }
                x *= 1.0f + d / c;
            }
            *pf = x;
            *out = m;
            return 1;
        }
    }
    return 0;
}

f32 Player_ClampPitch(f32 a) {
    ActorCtl *s;
    f32 lim;
    f32 c;

    if (player_sbss_002022E4 == NULL) {
        s = NULL;
    } else if (player_sbss_002022E4->unk518 == NULL) {
        s = NULL;
    } else {
        s = (ActorCtl *)((u8 *)&player_sbss_002022E4->body->ctl);
    }
    if (s) {
        lim = fabsf(-1.0471976f);
        c = fabsf(WRAP(s->body->x30.x));
        if (!(c <= lim)) {
            c = lim;
        }
        a *= 1.0f + c / lim;
    }
    return a;
}

/* Player_TakeMagicHit___ */

/* Player_TakeMagicHit__ */

static inline ActorCtl *get_Player_TakeMagicHit(void) {
    ActorCtl *r;
    s8 *base;

    if (((s8 *)player_sbss_002022E4) == NULL) {
        r = NULL;
    } else if ((base = *(s8 **)(((s8 *)player_sbss_002022E4) + 0x518)) == NULL) {
        r = NULL;
    } else {
        r = (ActorCtl *)(base + 0x180);
    }
    return r;
}

static inline s32 calc_Player_TakeMagicHit(X_Player_TakeMagicHit_ *a0, s32 k) {
    ActorCtl *s;
    s32 v;
    s16 *r;
    Buf buf;
    s8 *base;

    if (((s8 *)player_sbss_002022E4) == NULL) {
        s = NULL;
    } else if ((base = *(s8 **)(((s8 *)player_sbss_002022E4) + 0x518)) == NULL) {
        s = NULL;
    } else {
        s = (ActorCtl *)(base + 0x180);
    }
    v = 0;
    if (s == NULL) {
        return v;
    }
    if (k) {
        r = (s16 *)s->status;
        v = r[0] / 100;
        if (v < r[2]) {
            v = r[2] - v;
        }
        return v;
    }
    buf.a[0] = s->x462[0] / 5;
    buf.a[1] = s->x462[1] / 5;
    buf.a[2] = s->x462[2] / 5;
    buf.b[0] = s->x462[4] / 5;
    buf.b[1] = s->x462[5] / 5;
    buf.b[2] = s->x462[6] / 5;
    return Combat_SumResist(a0, &buf);
}

s32 Player_TakeMagicHit(X_Player_TakeMagicHit_ *a0) {
    ActorCtl *s;
    s32 v;
    s16 *r;
    Buf buf;
    u8 b;
    s32 k;

    if (get_Player_TakeMagicHit() == NULL) {
        return 0;
    }
    if (!a0->b3) {
        k = a0->b2;
        v = calc_Player_TakeMagicHit(a0, k);
        if (!a0->b2 && Player_GetEquipEffect(0x12, &b, 0, 1)) {
            v -= v * b / 100;
            if (v < 0) {
                v = 0;
            }
        }
    } else {
        v = 9999;
    }
    Equip_DamageArmor(v, a0->x8, 0, a0->lo);
    Player_RollStatusEffect(a0->x10);
    Player_ApplyDamage(v, 1, 1, 1);
    return v;
}

static inline ActorCtl *get_Player_TakePhysicalHit(void) {
    ActorCtl *r;
    s8 *base;

    if (((s8 *)player_sbss_002022E4) == NULL) {
        r = NULL;
    } else if ((base = *(s8 **)(((s8 *)player_sbss_002022E4) + 0x518)) == NULL) {
        r = NULL;
    } else {
        r = (ActorCtl *)(base + 0x180);
    }
    return r;
}

static inline s32 calc_Player_TakePhysicalHit(B_Player_TakePhysicalHit_ *a0, s32 bit) {
    ActorCtl *s;
    s32 n;
    u16 buf[8];
    PlayerStatus *r;
    s8 *base;

    if (((s8 *)player_sbss_002022E4) == NULL) {
        s = NULL;
    } else if ((base = *(s8 **)(((s8 *)player_sbss_002022E4) + 0x518)) == NULL) {
        s = NULL;
    } else {
        s = (ActorCtl *)(base + 0x180);
    }
    n = 0;
    if (s == NULL) {
        return n;
    }
    if (bit) {
        r = s->status;
        n = r->x0 / 100;
        if (n < r->x4) {
            n = r->x4 - n;
        }
        return n;
    }
    buf[1] = s->x460[1] / 5;
    buf[2] = s->x460[2] / 5;
    buf[3] = s->x460[3] / 5;
    buf[5] = s->x460[5] / 5;
    buf[6] = s->x460[6] / 5;
    buf[7] = s->x460[7] / 5;
    n = Combat_SumResist(a0, buf);
    return n;
}

s32 Player_TakePhysicalHit(B_Player_TakePhysicalHit_ *a0, Actor *a1) {
    s32 n;
    u8 k;

    if (get_Player_TakePhysicalHit() == NULL) {
        return 1;
    }
    if (a1 == NULL) {
        return 1;
    }
    n = calc_Player_TakePhysicalHit(a0, a0->v);
    if (!a0->v && Player_GetEquipEffect(0x11, &k, 0, 1)) {
        n -= n * k / 100;
        if (n < 0) {
            n = 0;
        }
    }
    Equip_DamageArmor(n, a0->x8, a1->def->unk_C_lo, a0->p30);
    Player_RollStatusEffect(a0->x10);
    Player_ApplyDamage(n, 1, 1, 1);
    return 1;
}

static inline ActorCtl *get_Player_ApplyDamage(void) {
    ActorCtl *r;
    s8 *base;

    if (((s8 *)player_sbss_002022E4) == NULL) {
        r = NULL;
    } else if ((base = *(s8 **)(((s8 *)player_sbss_002022E4) + 0x518)) == NULL) {
        r = NULL;
    } else {
        r = (ActorCtl *)(base + 0x180);
    }
    return r;
}

s32 Player_ApplyDamage(s32 n, s32 a1, s32 a2, s32 a3) {
    ActorCtl *s;
    ActorCtl *t;

    s = get_Player_ApplyDamage();
    if (s == NULL) {
        return 0;
    }
    if (s->status->x4 <= 0) {
        return 0;
    }
    if (Game_GetBusy()) {
        return 0;
    }
    Player_AddHp(-n);
    s->x3A1.f.b6 = 1;
    s->x410 = n;
    if (a1) {
        s->x3BE = 15;
    }
    if (a2) {
        Vibe_StartB(1.0f, n / 100.0f, 0.0f, 1.0f, 16.0f);
        Vibe_StartA(1.0f, n / 10.0f, 0.0f, 1.0f, 16.0f);
    }
    if (a3) {
        Player_PlayHurtSe(n);
    }
    if (n * 100 / s->status->x0 >= 30) {
        t = get_Player_ApplyDamage();
        if (t != NULL) {
            t->x438 = 10.0f;
            t->x43C = 30.0f;
            t->x440 = 0.9f;
            t->x444 = 10.0f;
            t->x434 = 0.0f;
            t->x430 = 0.0f;
        }
    }
    s->f4 = 0;
    s->e6 = 0;
    return s->status->x4;
}

s32 Player_RollStatusEffect(u32 *arg0) {
    ActorCtl *s6;
    s32 ret;
    PlayerStatus *r;
    u32 *pa;
    u32 *pb;
    s32 i;
    u32 lvl;
    f32 f;
    f32 g;
    s8 *base;

    if (((s8 *)player_sbss_002022E4) == NULL) {
        s6 = NULL;
    } else if ((base = M2C_FIELD(((s8 *)player_sbss_002022E4), s8 **, 0x518)) == NULL) {
        s6 = NULL;
    } else {
        s6 = (ActorCtl *)(base + 0x180);
    }
    ret = 0;
    if (s6 == NULL) {
        return 0;
    }
    if (((u64)((s64)((u8 *)D_00222A53)[0] << 0x38) >> 0x3F) != 0) {
        return 0;
    }
    if (Player_GetEquipEffect(7, NULL, 0, 1) != 0) {
        return 0;
    }
    r = s6->status;
    pa = r->x30;
    pb = r->x50;
    for (i = 0; i <= 5; i++) {
        if (arg0[i] != 0 && pb[i] == 0) {
            g = (1.0f - 0.01f * (f32)s6->x4A0[i]) *
                ((1.0f - 0.0005f * (f32)(u32)s6->x460[6]) * (f32)arg0[i]);
            if (100.0f * (0.000015259022f * (f32)(u32)Rand_Next(arg0[i])) <= g) {
                lvl = pa[i] >> 24;
                if (lvl < 2) {
                    f = (1.0f - 0.0005f * (f32)(u32)s6->x460[7]) *
                        (f32)player_data_001F3880[lvl][i];
                    pa[i] = (u32)f | ((lvl + 1) << 24);
                    ret = 1;
                }
            }
        }
    }
    return ret;
}

void Player_AddStatus(s32 a, u32 b, s32 c) {
    Rec70 *g;
    u32 v;

    g = player_sdata_00201E20;
    if (a < 0 || a > 5) {
        return;
    }
    if (b == 1 || b == 2) {
        if (!D_00222A53[0].f.b7 && !Player_GetEquipEffect(7, 0, 0, 1) && !Equip_IsStatusImmune(a)) {
            v = g->x30[a] >> 24;
            if (v < 2 && v < b) {
                v = player_data_001F3860[b][a];
                g->x30[a] = v | (b << 24);
                g->x50[a] = 0;
            }
        }
    }
}

#undef E80

#define WRAPV(x)                                                      \
    ((((PI + (x)) - TWO_PI * (s32)(INV_TWO_PI * (PI + (x)))) +        \
             ((PI + *(volatile f32 *)&(x)) < 0.0f ? TWO_PI : 0.0f)) - \
            PI)

inline s8 *get_Camera_LookAt(void) {
    if (player_sbss_002022E4 == NULL) {
        return NULL;
    }
    if (player_sbss_002022E4->unk518 == NULL) {
        return NULL;
    }
    return &player_sbss_002022E4->body->ctl;
}

#define RR (*(R **)(p + 0x18))

void Camera_LookAt(Vec *dir, f32 t) {
    Vec v;
    s8 *p;
    s8 *q;
    f32 w;
    f32 d;
    f32 y;
    f32 *a;

    p = get_Camera_LookAt();
    if (p == NULL) {
        return;
    }
    q = get_Camera_LookAt();
    if (q != NULL) {
        sceVu0CopyVector(&v, q + 0x40);
    }
    sceVu0SubVector(&v, dir, &v);
    w = Vec_YawAngle(&v);
    w = WRAP(w);
    RR->x24 = WRAP(RR->x24);
    d = RR->x24 - w;
    if (d > PI) {
        d -= TWO_PI;
    }
    if (d < -PI) {
        d += TWO_PI;
    }
    RR->x24 = w + d * t;
    RR->x24 = WRAP(RR->x24);
    y = v.y;
    v.y = 0.0f;
    w = -atan2f(y, sqrtf(sceVu0InnerProduct(&v, &v)));
    w = WRAP(w);
    RR->x20 = WRAP(RR->x20);
    d = RR->x20 - w;
    if (d > PI) {
        d -= TWO_PI;
    }
    if (d < -PI) {
        d += TWO_PI;
    }
    RR->x20 = w + d * t;
    RR->x20 = WRAP(RR->x20);
    ((Bits8 *)(p + 0x3A2))->b1 = 0;
}

#undef RR

void Camera_SetPosition(s32 v_in, f32 f) {
    f32 *v = (f32 *)v_in;
    ActorCtl *t;

    if (player_sbss_002022E4 == NULL) {
        t = NULL;
    } else {
        u8 *p = player_sbss_002022E4->unk518;

        if (p == NULL) {
            t = NULL;
        } else {
            t = (ActorCtl *)(p + 0x180);
        }
    }
    if (t != NULL) {
        sceVu0CopyVector(t->x400, v);
        t->x37C = f;
        t->x3A2.f.b1 = 1;
    }
}

void Camera_SetParams(f32 x, f32 y, f32 z, f32 w) {
    ActorCtl *t;

    if (((Actor *)player_sbss_002022E4) == NULL) {
        t = NULL;
    } else {
        u8 *p = ((Actor *)player_sbss_002022E4)->unk518;

        if (p == NULL) {
            t = NULL;
        } else {
            t = (ActorCtl *)(p + 0x180);
        }
    }
    if (t != NULL) {
        t->x438v[0] = x;
        t->x438v[1] = y;
        t->x438v[2] = z;
        t->x438v[3] = w;
        t->x434i = 0;
        t->x430i = 0;
    }
}

void Camera_Update(Mtx *a0) {
    ActorCtl *p;
    MtxF m;
    Vec v;
    Vec t;

    p = Player_GetCtl();
    if (p == 0) {
        return;
    }
    sceVu0CopyMatrix(&m, &matrix_from_data_001F2170);
    sceVu0RotMatrixX(&m, &m, p->x3A4 + WRAP(*(f32 *)(((s8 *)p->body) + 0x30)));
    sceVu0RotMatrixZ(&m, &m, WRAP(*(f32 *)(((s8 *)p->body) + 0x38)));
    sceVu0RotMatrixY(&m, &m, WRAP(PI + *(f32 *)(((s8 *)p->body) + 0x34)));
    sceVu0ScaleVector(&v, &matrix_from_data_001F2140, p->x370);
    sceVu0SubVector(&v, ((s8 *)p->body), &v);
    if (p->x3A1.f.b5) {
        v.y += 4.0f * p->x454;
    } else {
        v.y += 2.0f * p->x454;
    }
    t.x = p->x430;
    t.y = p->x434;
    t.w = 1.0f;
    t.z = 0.0f;
    sceVu0ApplyMatrix(&t, &m, &t);
    sceVu0AddVector(&v, &v, &t);
    sceVu0CameraMatrix(a0, &v, (Vec *)m.m[2], (Vec *)m.m[1]);
    if (ItemType_IsSniperRifle(p->x39C)) {
        D_00222A40[0] = 75.0f * (1.0f - -0.6f * (p->x3D0 / -0.17453294f));
    } else {
        D_00222A40[0] = 75.0f;
    }
}

#undef RR

/* Player_Warp__ */

/* Player_Warp__ */

void Player_Warp(Vec *arg0) {
    s32 temp_3;
    s32 var_3;

    if (player_sbss_002022E4 == NULL) {
        var_3 = 0;
    } else {
        temp_3 = M2C_FIELD(player_sbss_002022E4, s32 *, 0x518);
        if (temp_3 == 0) {
            var_3 = 0;
        } else {
            var_3 = temp_3 + 0x180;
        }
    }
    if (var_3 != 0) {
        sceVu0CopyVector((void *)(var_3 + 0x3F0), (void *)arg0);
    }
}

void Player_SetPosition(Vec *arg0) {
    u8 *var_3;
    s32 temp_3;

    if (player_sbss_002022E4 == NULL) {
        var_3 = (u8 *)(NULL);
    } else {
        temp_3 = M2C_FIELD(player_sbss_002022E4, s32 *, 0x518);
        if (temp_3 == 0) {
            var_3 = (u8 *)(NULL);
        } else {
            var_3 = (u8 *)(temp_3 + 0x180);
        }
    }
    if (var_3 != NULL) {
        sceVu0CopyVector(arg0, (void *)(M2C_FIELD(var_3, s32 *, 0x18) + 0x10));
    }
    M2C_FIELD(arg0, f32 *, 4) += 220.0f;
}

void Player_GetHeadPos(Vec *out) {
    ActorCtl *t;

    if (player_sbss_002022E4 == NULL) {
        t = NULL;
    } else {
        u8 *p = player_sbss_002022E4->unk518;

        if (p == NULL) {
            t = NULL;
        } else {
            t = (ActorCtl *)(p + 0x180);
        }
    }
    if (t != NULL) {
        sceVu0CopyVector(out, &t->body->x10);
    }
}

void Player_GetPos(Vec *v_in) {
    f32 *v = (f32 *)v_in;
    u8 *t;

    if (player_sbss_002022E4 == NULL) {
        t = NULL;
    } else {
        u8 *p = player_sbss_002022E4->unk518;

        if (p == NULL) {
            t = NULL;
        } else {
            t = p + 0x180;
        }
    }
    if (t != NULL) {
        sceVu0CopyVector(v, ((f32 *)(t + 0x40)));
    }
    v[1] += 220.0f;
}

void Player_GetPosB(Vec *v) {
    u8 *t;

    if (player_sbss_002022E4 == NULL) {
        t = NULL;
    } else {
        u8 *p = player_sbss_002022E4->unk518;

        if (p == NULL) {
            t = NULL;
        } else {
            t = p + 0x180;
        }
    }
    if (t != NULL) {
        sceVu0CopyVector(v, ((f32 *)(t + 0x40)));
    }
}

void Player_SetPosAndGround(Vec *a0_in) {
    f32 *a0 = (f32 *)a0_in;
    ActorCtl *p;
    Vec v;

    p = Player_GetCtl();
    if (p == 0) {
        return;
    }
    v.x = 0.0f;
    v.y = WRAP(a0[3]);
    v.z = v.w = 0.0f;
    sceVu0CopyVector(((s8 *)p->body), a0);
    sceVu0CopyVector(((s8 *)p->body) + 0x10, a0);
    sceVu0CopyVector(((s8 *)p->body) + 0x20, &v);
    sceVu0CopyVector(((s8 *)p->body) + 0x30, &v);
    sceVu0CopyVector(((s8 *)p->body) + 0x40, (s8 *)&zero_vec_003139A0);
}

void Player_SetStartPos(Vec *a, Vec *b) {
    ActorCtl *t;

    if (((Actor *)player_sbss_002022E4) == NULL) {
        t = NULL;
    } else {
        u8 *p = ((Actor *)player_sbss_002022E4)->unk518;

        if (p == NULL) {
            t = NULL;
        } else {
            t = (ActorCtl *)(p + 0x180);
        }
    }
    if (t != NULL) {
        sceVu0CopyVector(&t->body->pos.x, a);
        sceVu0CopyVector((((f32 *)t->body) + 4), a);
        sceVu0CopyVector((((f32 *)t->body) + 8), b);
        sceVu0CopyVector((((f32 *)t->body) + 12), b);
        sceVu0CopyVector((((f32 *)t->body) + 16), (s8 *)&zero_vec_003139A0);
    }
}

void Player_LoadStartPos(s32 a0) {
    Vec *r;
    ActorCtl *s;
    Vec v;

    if (a0 != NULL) {
        r = *(Vec **)(a0 + 0x158);
        s = Player_GetCtl();
        if (s != NULL) {
            v.x = 0.0f;
            v.y = WRAP(r->w);
            v.w = 0.0f;
            v.z = 0.0f;
            sceVu0CopyVector(&((Vec *)s->body)[0], r);
            sceVu0CopyVector(&((Vec *)s->body)[1], r);
            sceVu0CopyVector(&((Vec *)s->body)[2], &v);
            sceVu0CopyVector(&((Vec *)s->body)[3], &v);
            sceVu0CopyVector(&((Vec *)s->body)[4], ((s8 *)&zero_vec_003139A0));
        }
    }
}

void Player_UpdateFrame(void) {
    s8 *v;

    if (player_sbss_002022E4 == NULL) {
        v = NULL;
    } else if (M2C_FIELD(player_sbss_002022E4, s32 *, 0x518) == 0) {
        v = NULL;
    } else {
        v = (s8 *)(M2C_FIELD(player_sbss_002022E4, s32 *, 0x518) + 0x180);
    }
    if (v != NULL) {
        ((PlayerSdata *)player_sdata_00201E20)->b = sound_sbss_002022B8;
        if (((P_Player_UpdateFrame **)(*(MapObjArea ***)&player_sbss_002022BC)) != NULL &&
                *((P_Player_UpdateFrame **)(*(MapObjArea ***)&player_sbss_002022BC)) != NULL) {
            ((PlayerSdata *)player_sdata_00201E20)->h[0] =
                    (s32)(M2C_FIELD(v, f32 *, 0x40) -
                            (*((P_Player_UpdateFrame **)(*(MapObjArea ***)&player_sbss_002022BC)))
                                    ->x);
            ((PlayerSdata *)player_sdata_00201E20)->h[1] =
                    (s32)(M2C_FIELD(v, f32 *, 0x44) -
                            (*((P_Player_UpdateFrame **)(*(MapObjArea ***)&player_sbss_002022BC)))
                                    ->y);
            ((PlayerSdata *)player_sdata_00201E20)->h[2] =
                    (s32)(M2C_FIELD(v, f32 *, 0x48) -
                            (*((P_Player_UpdateFrame **)(*(MapObjArea ***)&player_sbss_002022BC)))
                                    ->z);
        } else {
            ((PlayerSdata *)player_sdata_00201E20)->h[0] = (s32)M2C_FIELD(v, f32 *, 0x40);
            ((PlayerSdata *)player_sdata_00201E20)->h[1] = (s32)M2C_FIELD(v, f32 *, 0x44);
            ((PlayerSdata *)player_sdata_00201E20)->h[2] = (s32)M2C_FIELD(v, f32 *, 0x48);
        }
        ((PlayerSdata *)player_sdata_00201E20)->h[3] =
                (s32)(4096.0f * M2C_FIELD(M2C_FIELD(v, s8 **, 0x18), f32 *, 0x20));
        ((PlayerSdata *)player_sdata_00201E20)->h[4] =
                (s32)(4096.0f * M2C_FIELD(M2C_FIELD(v, s8 **, 0x18), f32 *, 0x24));
    }
}

s32 Player_IsBusy(void) {
    return Game_GetBusy() != 0;
}

s64 Player_GetHpS16(void) {
    u8 *t;

    if (player_sbss_002022E4 == NULL) {
        t = NULL;
    } else {
        u8 *p = player_sbss_002022E4->unk518;

        if (p == NULL) {
            t = NULL;
        } else {
            t = p + 0x180;
        }
    }
    if (t == NULL) {
        return 0;
    }
    return (*(PlayerStatus **)(t + 0x390))->x4;
}

s32 Player_IsCrouching(void) {
    u8 *t;

    if (player_sbss_002022E4 == NULL) {
        t = NULL;
    } else {
        u8 *p = player_sbss_002022E4->unk518;

        if (p == NULL) {
            t = NULL;
        } else {
            t = p + 0x180;
        }
    }
    if (t == NULL) {
        return 0;
    }
    return t[0x3D6] & 1;
}

s32 Player_IsMoving(void) {
    u8 *t;

    if (player_sbss_002022E4 == NULL) {
        t = NULL;
    } else {
        u8 *p = player_sbss_002022E4->unk518;

        if (p == NULL) {
            t = NULL;
        } else {
            t = p + 0x180;
        }
    }
    if (t == NULL) {
        return 0;
    }
    return ((B_Player_IsMoving *)(t + 0x3A2))->f;
}

u32 Player_IsActionLocked(void) {
    u8 *t;

    if (player_sbss_002022E4 == NULL) {
        t = NULL;
    } else {
        u8 *p = player_sbss_002022E4->unk518;

        if (p == NULL) {
            t = NULL;
        } else {
            t = p + 0x180;
        }
    }
    if (t == NULL) {
        return 0;
    }
    return ((B_Player_IsActionLocked *)(t + 0x39C))->f;
}

s8 *Player_GetCameraData(void) {
    return ((s32 *)player_bss_004B4C40);
}

s32 Player_GetCameraMode(void) {
    return player_sbss_002022D8;
}

s32 Player_GetBodyState(void) {
    s32 temp_2;

    if (player_sbss_002022E4 == NULL) {
        return 0;
    }
    temp_2 = M2C_FIELD(player_sbss_002022E4, s32 *, 0x518);
    if (temp_2 == 0) {
        return 0;
    }
    return temp_2 + 0x180;
}

void *PlayerData_Get(void) {
    return (*(void **)&player_sdata_00201E20);
}

void PlayerData_Load(u8 *arg0) {
    memcpy((void *)((*(s32 *)&player_sdata_00201E20)), (void *)arg0, 0x10A0);
    Player_RecalcStats(3);
    Player_RefreshEquipModel(0);
}

s32 Player_Exists(void) {
    return player_sbss_002022E4 != 0;
}

u8 Player_CopyLightPos(f32 *v) {
    if (v) {
        sceVu0CopyVector(v, (f32 *)player_bss_004B4CE0);
    }
    return player_sdata_00201E24;
}

void Player_Destroy(void) {
    s8 *temp_s0;

    if (player_sbss_002022E4 != NULL) {
        temp_s0 = (signed char *)(M2C_FIELD(player_sbss_002022E4, s32 *, 0x518) + 0x180);
        memset(hud_marker_bss_004B4BE0, 0, 0x58);
        Tex_Release(M2C_FIELD(temp_s0, s8 **, 0x448));
        Tex_Release(M2C_FIELD(temp_s0, s8 **, 0x44C));
        Tex_Release(M2C_FIELD(temp_s0, s8 **, 0x3B0));
        Tex_Release(M2C_FIELD(temp_s0, s8 **, 0x3B4));
        Tex_Release(M2C_FIELD(temp_s0, s8 **, 0x450));
        Pool_Free((void *)((void *)enemy_list_sbss_00202278),
                (void *)((void *)M2C_FIELD(temp_s0, s32 *, 0x3A8)));
        Enemy_Destroy(ActorList_FromHandle(player_sbss_002022E4));
        player_sbss_002022E4 = NULL;
    }
    Player_ReleaseHeldItem();
}

void Player_LoadModel(s8 *a) {
    s8 *o;
    s32 tmp;

    o = *(s8 **)(a + 0x518) + 0x180;
    player_sbss_002022E4 = a;
    Enemy_UpdateModelMatrix(a);
    *(void **)(a + 0x538) = PlayerProc_Animate;
    *(void **)(a + 0x53C) = PlayerProc_Collide;
    *(void **)(a + 0x540) = PlayerProc_Update;
    *(void **)(a + 0x544) = PlayerProc_UpdateMove;
    *(void **)(a + 0x548) = PlayerProc_Attack;
    *(s16 *)(a + 0x4AE) = -1;
    *(s32 *)(*(s8 **)(o + 0x18) + 0x4F0) = 0;
    *(s32 *)(*(s8 **)(o + 0x18) + 0x510) = (*(s32 *)&player_sdata_00201E20);
    *(s16 *)(*(s8 **)(o + 0x18) + 0x538) = -1;
    *(s16 *)(*(s8 **)(o + 0x18) + 0x53A) = -1;
    *(u8 *)(o + 0x39C) = 0;
    Arc_LoadFile(0x374169A, (s8 *)enemy_list_sbss_00202278, (s8 ***)(o + 0x3A8), (u32 *)&tmp);
    *(s32 *)(o + 0x3B0) = (s32)Tex_Find(Tex_HashName("RIFLE01"), (s32 **)*(s32 *)(o + 0x3A8));
    *(s32 *)(o + 0x3B4) = (s32)Tex_Find(Tex_HashName("JYO"), (s32 **)*(s32 *)(o + 0x3A8));
    *(s32 *)(o + 0x448) = (s32)Tex_Find(Tex_HashName("DM_09"), (s32 **)*(s32 *)(o + 0x3A8));
    *(s32 *)(o + 0x44C) = (s32)Tex_Find(Tex_HashName("DM_10"), (s32 **)*(s32 *)(o + 0x3A8));
    *(s32 *)(o + 0x450) = (s32)Tex_Find(Tex_HashName("TEN"), (s32 **)*(s32 *)(o + 0x3A8));
    memset(hud_marker_bss_004B4BE0, 0, 0x58);
}

void Player_Respawn(void) {
    void **temp_3;
    void *temp_5;

    Enemy_Respawn(player_sbss_002022E4);
    temp_3 = M2C_FIELD(M2C_FIELD(player_sbss_002022E4, void **, 0x518), void ***, 0xB0);
    if ((temp_3 != NULL) || (*temp_3 != NULL)) {
        temp_5 = *temp_3;
        ((BF_25_1_1 *)temp_5)->f = 1;
    }
    Player_RecalcStats(3);
    Player_RefreshEquipModel(1);
}

void PlayerData_InitNew(void) {
    s32 var_3;
    s32 var_2;

    memset(((u8 *)((PlayerSdata *)player_sdata_00201E20)), 0, 0x10A0);
    var_3 = 0;
    var_2 = 0;
    M2C_FIELD(((u8 *)((PlayerSdata *)player_sdata_00201E20)), s16 *, 0x20) = 0xF;
    M2C_FIELD(((u8 *)((PlayerSdata *)player_sdata_00201E20)), s16 *, 0x22) = 0xC;
    M2C_FIELD(((u8 *)((PlayerSdata *)player_sdata_00201E20)), s16 *, 0x24) = 0xC;
    M2C_FIELD(((u8 *)((PlayerSdata *)player_sdata_00201E20)), s16 *, 0x26) = 0xA;
    M2C_FIELD(((u8 *)((PlayerSdata *)player_sdata_00201E20)), s16 *, 0x28) = 0xC;
    M2C_FIELD(((u8 *)((PlayerSdata *)player_sdata_00201E20)), s16 *, 0x2A) = 8;
    M2C_FIELD(((u8 *)((PlayerSdata *)player_sdata_00201E20)), s16 *, 0x2C) = 8;
    M2C_FIELD(((u8 *)((PlayerSdata *)player_sdata_00201E20)), s16 *, 0x2E) = 8;
    M2C_FIELD(((u8 *)((PlayerSdata *)player_sdata_00201E20)), s16 *, 4) = 0x270F;
    M2C_FIELD(((u8 *)((PlayerSdata *)player_sdata_00201E20)), s16 *, 6) = 0x270F;
    do {
        var_3 += 5;
        M2C_FIELD((((u8 *)((PlayerSdata *)player_sdata_00201E20)) + var_2), s16 *, 0x80) = -1;
        M2C_FIELD((((u8 *)((PlayerSdata *)player_sdata_00201E20)) + var_2), s16 *, 0x82) = -1;
        M2C_FIELD((((u8 *)((PlayerSdata *)player_sdata_00201E20)) + var_2), s16 *, 0x84) = -1;
        M2C_FIELD((((u8 *)((PlayerSdata *)player_sdata_00201E20)) + var_2), s16 *, 0x86) = -1;
        M2C_FIELD((((u8 *)((PlayerSdata *)player_sdata_00201E20)) + var_2), s16 *, 0x88) = -1;
        var_2 += 0xA;
    } while (var_3 < 0xA);
    Inventory_ChangeCount(0x14, 4, 0);
    Inventory_Give(0x3B6);
    Equip_SetSlot(0, 0x3B6);
}

/* .rodata */

/* .bss */
u8 player_bss_004B4D10[0x10a0];
f32 player_bss_004B4D00[0x4];
Vec player_bss_004B4CF0;
u8 player_bss_004B4CE0[0x10];
u8 player_bss_004B4CD0[0x10];
Vec player_bss_004B4CC0[0x1];
Vec player_bss_004B4CB0[0x1];
Vec player_bss_004B4CA0[0x1];
Vec player_bss_004B4C90[0x1];
Vec player_bss_004B4C80[0x1];
Vec player_bss_004B4C70[0x1];
Vec player_bss_004B4C60[0x1];
Vec player_bss_004B4C50[0x1];
u8 player_bss_004B4C40[0x10];
