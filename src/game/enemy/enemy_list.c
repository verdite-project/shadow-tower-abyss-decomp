#include "m2c.h"
#include "common.h"
#include "actor.h"
#include "game/core.h"
#include "game/data.h"
#include "game/effect.h"
#include "game/enemy.h"
#include "game/gfx.h"
#include "game/model.h"
#include "game/map_object_records.h"
#include "game/mdl.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/map.h"
#include "game/math.h"
#include "game/item.h"
#include "game/entity.h"
#include "game/player.h"

typedef f32 Mtx_Enemy_GetAttachMatrix[4][4];

typedef struct {
    u8 pad[0x30];
} Elem;

typedef struct {
    u8 pad[0x138];
    Elem *base;
} Tbl;

typedef struct {
    u8 pad[0x40];
    s32 id;
} Inf;

typedef struct {
    u8 pad0[0xC0];
    Tbl *tbl;
    s32 padC4;
    Elem *cur;
    Inf *inf;
    Mtx_Enemy_GetAttachMatrix m;
    s32 x110;
    s32 x114;
} Obj;

typedef struct {
    u8 pad[0x10];
    Obj *obj;
} Arg;

/* a view of ActorColor, not merged */
typedef union {
    f32 f;
    Flags8 f8;
} Col;

/* a view of ActorPartDef, not merged */
typedef struct {
    Vec p;
    Vec r;
    u8 pad[0x40];
    Col c;
} P_Enemy_Draw;

/* a view of ActorPart, not merged */
typedef struct {
    u8 pad[0x160];
    Flags8 f;
    u8 pad2[3];
    s32 h;
    u8 pad3[8];
} E_Enemy_Draw;

/* a view of ActorDef, not merged */
typedef struct {
    u8 pad[0x240];
    Col c;
} C;

typedef struct {
    MdlInst *h;
} H_Enemy_Draw;

typedef struct {
    u128 q[10];
} Big;

typedef struct {
    u8 pad[0x20];
    u8 x20;
    s8 x21;
    u8 pad22[2];
    u8 x24;
    u8 pad25[8];
    Flags8 x2D;
} A_Enemy_Draw;

typedef struct {
    u8 pad[0xBC];
    u8 xBC;
} G2;

/* a view of MapObjArea, not merged */
typedef struct {
    u8 pad0[0x8C];
    s16 x8C;
    s16 x8E;
    u8 pad90[0x154 - 0x90];
    s32 *x154;
    G2 *x158;
    u8 pad15C[0x188 - 0x15C];
    Big *x188;
} G;

/* a view of ActorBody, not merged */
typedef struct {
    u8 pad[0xC0];
    G *xC0;
    A_Enemy_Draw *xC4;
    A_Enemy_Draw *xC8;
} X;

/* a view of ActorCtl, not merged */
typedef struct {
    u8 pad[0x10];
    ActorBody *x10;
} B_Enemy_Draw;

/* a view of ActorBody, not merged */
typedef struct {
    u8 pad[0xB0];
    H_Enemy_Draw *xB0;
    u8 padB4[0x180 - 0xB4];
    B_Enemy_Draw x180;
} S_Enemy_Draw;

/* a view of Actor, not merged */
typedef struct {
    u8 pad0[0x78];
    s32 n;
    u8 pad7C[0x19A - 0x7C];
    u8 a[0x100];
    u8 b[0x100];
    u8 pad39A[0x4A8 - 0x39A];
    G **x4A8;
    u8 pad4AC[2];
    s16 x4AE;
    C *x4B0;
    P_Enemy_Draw *tbl[0x19];
    S_Enemy_Draw *x518;
    E_Enemy_Draw *x51C;
    u8 pad520[0x30];
    Vec x550;
    Vec x560;
    u8 pad570[0x30];
    Flags8 f5A0;
    Flags8 f5A1;
} O_Enemy_Draw;

typedef Bits8 B8;

typedef struct {
    u8 pad[0x10];
    s32 *x10;
} M_Enemies_ResetFlags;

/* a view of Actor, not merged */
typedef struct A_Enemies_ResetFlags {
    u16 m0;
    u8 pad2[2];
    M_Enemies_ResetFlags **m4;
    s32 *m8;
    s32 mC;
    s32 m10;
    s32 m14;
    s32 m18[0x19];
    s32 m7C;
    u8 pad80[0x4B0 - 0x80];
    s32 m4B0;
    s32 m4B4[0x18];
    s32 m514;
    s32 m518;
    s32 m51C;
    u8 pad520[0x80];
    Flags8 f5A0;
} A_Enemies_ResetFlags;

typedef struct {
    u8 pad[0x10];
    s32 x10;
    u8 pad14[0x28];
    B8 x3C;
} Q_Enemy_Destroy;

typedef struct {
    u8 pad[0xB0];
    s32 *pB0;
    u8 padB4[0xC];
    u8 mC0[0x60];
    Flags8 f120;
    u8 pad121[0x23];
    u8 m144[0x28];
    s32 m16C;
} Sub_Enemy_InitBody;

typedef struct {
    u8 m00[0x20];
    u8 m20[0x20];
    u8 m40[0x20];
    u8 m60[0x20];
    u8 pad80[0xC];
    s32 m8C;
    u8 pad90[0xC];
    s32 m9C;
    u8 padA0[0xBC];
    u16 m15C;
    u8 pad15E[2];
    Flags8 f160;
    u8 pad161[0xF];
} Ent_Enemy_InitBody;

typedef struct {
    u8 pad[0x20];
    u16 m20;
    u8 pad22[0x8A];
    f32 mAC;
} Src_Enemy_InitBody;

typedef struct {
    MapObjArea *t;
} B_Enemy_SetPartModel;

typedef struct {
    Rec14 *m;
} MP;

/* a view of ActorPartDef, not merged */
typedef struct {
    u8 pad[0x2C];
    u32 pad2 : 14;
    u32 id : 10;
} Def;

/* a view of ActorPart, not merged */
typedef struct {
    u8 pad[0x160];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 pad2[3];
    s32 x164;
    u8 pad3[0x8];
} Ent_Enemy_LoadSfx;

typedef struct {
    u8 pad[0xC];
    u8 c0 : 6;
    u8 c6 : 1;
    u8 pad2[0x2E0 - 0xD];
    u16 id;
    u8 pad3[0x3E];
} T0;

/* a view of ActorBody, not merged */
typedef struct {
    u8 pad[0x120];
    u16 a : 2;
    u16 m : 8;
    u16 pad1 : 6;
    u16 pad2;
    s32 x124[8];
} Q_Enemy_LoadSfx;

/* a view of Actor, not merged */
typedef struct {
    u8 pad[4];
    MP *mp;
    u8 pad8[0x74];
    s32 n;
    u8 pad80[0x4B0 - 0x80];
    u8 *t;
    Def *defs[(0x518 - 0x4B4) / 4];
    Q_Enemy_LoadSfx *q;
    Ent_Enemy_LoadSfx *ents;
    u8 pad520[0x60];
    u8 buf[1];
} O_Enemy_LoadSfx;

typedef Bits8 Bits;

/* a view of MdlInst, not merged */
typedef struct {
    u8 pad[6];
    u16 m6;
    u8 pad8[0x1C];
    Bits f24;
    u8 pad25[0x1B];
    u8 m40[1];
} Mdl;

/* a view of ActorBody, not merged */
typedef struct {
    Vec m0;
    Vec m10;
    Vec m20;
    Vec m30;
    Vec m40;
    Vec m50;
    u8 pad60[0x50];
    Mdl **pB0;
    u8 mB4;
    u8 mB5;
    u8 mB6;
    u8 mB7;
    u8 padB8[0xB4];
    s32 m16C;
    f32 m170;
} Sub_Enemy_Spawn;

typedef struct {
    u8 pad0[0x8C];
    s32 m8C;
    u8 pad90[0xC];
    s32 m9C;
    u8 padA0[0xBC];
    u16 m15C;
    u8 pad15E[6];
    s32 m164;
    u8 pad168[8];
} Ent_Enemy_Spawn;

/* a view of ActorPartDef, not merged */
typedef struct {
    u8 pad[0x20];
    u16 m20;
    u8 pad22[8];
    u8 m2A;
    u8 pad2B;
    u8 m2C;
    u8 pad2D[0x7F];
    f32 mAC;
} Src_Enemy_Spawn;

/* a view of Actor, not merged */
typedef struct A_Enemy_Spawn {
    u16 m0;
    u8 pad2[2];
    s32 ***m4;
    s32 **m8;
    s32 mC;
    s32 m10;
    s32 m14;
    s32 m18[0x19];
    s32 m7C;
    u8 pad80;
    u8 m81;
    u8 m82[0x41A];
    s32 m49C;
    s32 m4A0;
    s32 m4A4;
    s32 *m4A8;
    u16 m4AC;
    u8 pad4AE[2];
    s32 m4B0;
    Src_Enemy_Spawn *m4B4[0x18];
    s32 m514;
    Sub_Enemy_Spawn *m518;
    s32 m51C;
    u8 pad520[0x80];
    Bits f5A0;
} A_Enemy_Spawn;

typedef void (*Fn)(Actor *, f32);

typedef struct {
    s32 a;
    s32 b;
    s32 c8;
    s32 c;
} H_EnemyData_Parse;

typedef struct Ch {
    s32 x0;
    s32 x4;
    u32 type : 8;
    u32 off : 24;
    u16 xC;
    u16 xE;
    Word4 h;
} Ch;

typedef struct {
    u8 pad0[0x20];
    u16 x20;
    u8 pad22[8];
    u8 x2A;
    u8 x2B;
    u8 x2C;
    Flags8 x2D;
} El;

typedef struct {
    u8 pad0[0x10];
    u8 **x10;
    u16 x14;
} Src;

typedef struct {
    s32 x0;
    Src **x4;
    void *x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18[24];
    s32 x78;
    s32 x7C;
    u8 pad80[0x1A];
    u8 t[4][0x100];
    u8 pad49A[6];
    s32 x4A0;
} Obj_EnemyData_Parse;

typedef struct {
    char pad[0x3C];
    unsigned int : 4;
    unsigned int f : 1;
} BF_3C_4_1;

extern EnemyDataEntry enemy_data_tbl_004A43B0[];
extern EnemyDataEntry enemy_manager_bss_004A43B8[];
extern s32 enemy_list_bss_004A4878[];
extern Actor **enemy_list_bss_004A4570[0xc4];
extern Mtx_Enemy_GetAttachMatrix matrix_from_data_001F2170;
extern Flags8 D_00222A50[];
extern MapObjArea **map_sbss_00201E80[2];
extern MapObjArea **player_sbss_002022BC;
extern u32 sound_sbss_002022B8;
extern Big glow_init_bss_0030D0E0;
extern const f32 enemy_list_rodata_001FD910[0x10];
extern const f32 enemy_list_rodata_001FD914[];
extern const f32 enemy_list_rodata_001FD918[];
extern Vec enemy_list_data_001F37A0;
extern f32 enemy_list_sdata_00201DAC;
/* .rodata */
extern const f32 D_001FD91C[];

const f32 enemy_list_rodata_001FD910[0x10] = { 128.0f, 0.0f, 128.0f, 100.0f, 0.0f, 0.0f, 0.0f,
    100.0f, 128.0f, 128.0f, 128.0f, 100.0f, 128.0f, 128.0f, 0.0f, 100.0f };

const f32 D_001FD950[0x4] = { 0.3f, 0.4f, 0.3f, 0.3f };

extern s32 enemy_list_data_001F33A0[0x100];

void Enemy_InitBody(Actor *a0);
void Enemy_SetVisible(Actor *arg0, s32 arg1, s32 arg2);
void Task_Register(void (*)());
s32 Rand_Next(void);
void *ItemObj_Drop(void *, s16, void *, void *, s32, s32);
void *Mdl_GetFrameData(void *);
s32 MapObj_CheckActivate(void *, s32, s32);
s32 Mdl_SetLayerForMesh(H_Enemy_Draw *, Col, u8);
void Mdl_SetLayerSimple(Col, u8);
void Mdl_DrawLitWrap(s8 *, s32, u16 *, s8 *, s32, s32);
void Mdl_DrawMeshesC(u16 *, MdlInst *, s8 *, s32, Col, u8);
void Seg_Init(Float8 *, f32 *, f32 *, f32);
void Mtx_LerpRows(Obj *, Vec *, f32);
void Mdl_DestroyInstance(s32, s32 **);
void Pool_Free(void *, void *);
void Sfx_ReleaseOwned(Actor *);
void Script_InitContext(void *, s32, s32, u32);
void Sfx_SetFlag(FxInstance *, int);
s32 Sfx_SpawnFromStam(s32, s32, void *, s32, s32, s32);
s32 Sfx_LoadStam(s32 *, Blk **, u32);
MdlInst **Mdl_CreateInstance(s32 *, MdlRes **, s32, s32);
void Mdl_UpdateBoneMatricesCur(void *, void *);
void *Pool_Alloc(void *, s32);
void Enemy_UpdateModelMatrix(Actor *);

void EnemyMgr_Init(void) {
    s32 i;

    if (enemy_mgr_update_sdata_00201DA8 != -1 &&
            *(volatile s32 *)&enemy_manager_bss_004A43B8[enemy_mgr_update_sdata_00201DA8].key !=
                    0) {
        Task_RunWrap(enemy_manager_bss_004A43B8[enemy_mgr_update_sdata_00201DA8].key);
        enemy_manager_bss_004A43B8[enemy_mgr_update_sdata_00201DA8].key = 0;
    }
    enemy_mgr_update_sdata_00201DA8 = -1;
    Task_Register(EnemyMgr_Update);
    memset(enemy_data_tbl_004A43B0, 0, 0x1B8);
    for (i = 10; i >= 0; i--) {
        enemy_data_tbl_004A43B0[i].key = -1;
    }
    enemy_mgr_update_sdata_00201DA8 = -1;
}

s32 ActorList_GetCount(void) {
    return (*enemy_list_bss_004A4878);
}

s32 ActorList_SetCount(Actor *arg0_in) {
    s32 arg0 = (s32)arg0_in;
    s32 temp_2;

    temp_2 = (*enemy_list_bss_004A4878);
    (*enemy_list_bss_004A4878) = arg0;
    return temp_2;
}

Actor *ActorList_Next(s32 *it) {
    Actor *r;
    s32 i;
    Actor **o;

    i = *it;
    r = 0;
    while (i < 0x81) {
        o = enemy_list_bss_004A4570[0x80 - i];
        i++;
        if (o != 0 && (*o)->x5A0.f.b0 && (*o)->x5A0.f.b2 && (u8)Enemy_Get5B2b3((void *)(*o)) == 0) {
            r = *o;
            break;
        }
    }
    *it = i;
    return r;
}

Actor **ActorList_AllocSlot(void) {
    s32 i;
    Actor ***p;

    i = enemy_list_sbss_00202274;
    if (i >= 0x81) {
        return NULL;
    }
    goto setup;
body:
    if (*p != NULL && ((**p)->x5A0.f.b0 || (**p)->x5A0.f.b1)) {
        enemy_list_sbss_00202274 = i + 1;
        return enemy_list_bss_004A4570[i];
    }
    p++;
    i++;
cond:
    if (i < 0x81) {
        goto body;
    }
    return NULL;
setup:
    p = &enemy_list_bss_004A4570[i];
    goto cond;
}

Actor **ActorList_FindFree(void) {
    s32 var_5;
    u8 ***var_4;
    u8 **temp_2;
    u8 temp_3;

    enemy_list_sbss_00202274 = 0;
    var_5 = 0;
    var_4 = (u8 ***)(enemy_list_bss_004A4570);
loop_1:
    temp_2 = (u8 **)(*var_4);
    if ((temp_2 != NULL) && ((temp_3 = M2C_FIELD(*temp_2, u8 *, 0x5A0), ((temp_3 & 1) != 0)) ||
                                    (((u64)((s64)temp_3 << 0x3E) >> 0x3F) != 0))) {
        enemy_list_sbss_00202274 = var_5 + 1;
        return (u8 **)((enemy_list_bss_004A4570)[var_5]);
    }
    var_5 += 1;
    var_4 = (u8 ***)((u8 *)var_4 + 4);
    if (var_5 >= 0x81) {
        return NULL;
    }
    goto loop_1;
}

Actor *ActorList_NextTargetable(void) {
    s32 i = enemy_list_sbss_00202274;
    Actor ***p;

    if (!(i < 0x81)) {
        return NULL;
    }
    goto setup;
body:
    if (*p && ((**p)->x5A0.b & 1) && (**p)->x5A0.f.b2) {
        enemy_list_sbss_00202274 = i + 1;
        return *enemy_list_bss_004A4570[i];
    }
    p++;
    i++;
cond:
    if (!(i < 0x81)) {
        return NULL;
    }
    goto body;
setup:
    p = &enemy_list_bss_004A4570[i];
    goto cond;
}

Actor *ActorList_NextB(void) {
    s32 var_5;
    u8 ***var_4;
    u8 **temp_2;
    u8 temp_3;

    enemy_list_sbss_00202274 = 0;
    var_5 = 0;
    var_4 = (u8 ***)(enemy_list_bss_004A4570);
loop_1:
    temp_2 = (u8 **)(*var_4);
    if (temp_2 != NULL) {
        temp_3 = M2C_FIELD(*temp_2, u8 *, 0x5A0);
        if ((temp_3 & 1) && (((u64)((s64)temp_3 << 0x3D) >> 0x3F) != 0)) {
            enemy_list_sbss_00202274 = var_5 + 1;
            return (u8 *)(*(enemy_list_bss_004A4570)[var_5]);
        }
    }
    var_5 += 1;
    var_4 = (u8 ***)((u8 *)var_4 + 4);
    if (var_5 >= 0x81) {
        return NULL;
    }
    goto loop_1;
}

void Actor_TransformRay(Vec *o1, Vec *o2, Mtx *m, Vec *p, Vec *d) {
    Vec a;
    Vec b;
    f32 *wa;
    f32 *wb;
    f32 len;

    sceVu0CopyVector(&a, p);
    wa = &a.w;
    *wa = 1.0f;
    sceVu0CopyVector(&b, d);
    wb = &b.w;
    *wb = 0.0f;
    sceVu0ApplyMatrix(&a, m, &a);
    sceVu0ApplyMatrix(&b, m, &b);
    len = sqrtf(sceVu0InnerProduct(&b, &b));
    sceVu0Normalize(&b, &b);
    *wa = p->w * len;
    *wb = d->w * len;
    sceVu0CopyVector(o1, &a);
    sceVu0CopyVector(o2, &b);
}

void Actor_ClosestOnSegment(Vec *a, Vec *b, Vec *o1, Vec *o2, f32 f) {
    Vec p;
    Vec q;
    Vec d;
    f32 l;

    p.x = a->x;
    p.y = a->y;
    p.z = a->z;
    p.w = 0.0f;
    q.x = b->x;
    q.y = b->y;
    q.z = b->z;
    q.w = 0.0f;
    sceVu0SubVector(&d, &q, &p);
    l = sqrtf(sceVu0InnerProduct(&d, &d));
    sceVu0CopyVector(o1, &p);
    sceVu0Normalize(o2, &d);
    o2->w = l;
    o1->w = f;
}

s32 ActorList_FromHandle(u16 *p) {
    return ((s32 *)enemy_list_bss_004A4570)[p[1]];
}

void Enemy_DropItems(Actor *a0_in) {
    s8 *a0 = (s8 *)a0_in;
    u16 *p;
    s32 i;
    s32 id;
    u16 v;
    Vec a;
    Vec b;

    p = (u16 *)(*(s8 **)(a0 + 0x4B0) + 0x250);
    for (i = 0; i < 4; i++) {
        id = p[8];
        v = p[0xC];
        if (id < 0x400 && v != 0 && Inventory_CountItem(id, 1) && (u32)Rand_Next() % 100 < v) {
            sceVu0CopyVector(&a, *(void **)(a0 + 0x518));
            sceVu0CopyVector(&b, *(s8 **)(a0 + 0x518) + 0x20);
            a.y -= 100.0f;
            ItemObj_Drop((void *)(*(s32 *)(a0 + 0x4A8)), id, (void *)(&a), (void *)(&b), (s32)(1),
                    (s32)(1));
            return;
        }
        p++;
    }
}

u8 Enemy_GetAttachMatrix(u16 *flag, Arg *a, Mtx_Enemy_GetAttachMatrix out) {
    Mtx_Enemy_GetAttachMatrix m1;
    Mtx_Enemy_GetAttachMatrix m2;
    Mtx_Enemy_GetAttachMatrix m3;
    s8 *p;
    u8 i;
    u8 j;
    u8 changed = 0;

    sceVu0CopyMatrix(out, matrix_from_data_001F2170);
    if (a->obj->cur != NULL) {
        p = Mdl_GetFrameData((void *)(a->obj->inf->id));
        sceVu0CopyMatrix(m1, a->obj->m);
        sceVu0CopyMatrix(m2, (f32(*)[4])(p + 0x200));
        sceVu0CopyMatrix(a->obj->m, m2);
        if (a->obj->x114 == a->obj->x110) {
            for (i = 0; i < 4; i++) {
                for (j = 0; j < 4; j++) {
                    if (m1[i][j] != m2[i][j]) {
                        changed = 1;
                    }
                }
            }
            if (changed) {
                sceVu0CopyMatrix(m3, matrix_from_data_001F2170);
                m3[0][0] = m1[0][0];
                m3[0][1] = m1[1][0];
                m3[0][2] = m1[2][0];
                m3[0][3] = 0.0f;
                m3[1][0] = m1[0][1];
                m3[1][1] = m1[1][1];
                m3[1][2] = m1[2][1];
                m3[1][3] = 0.0f;
                m3[2][0] = m1[0][2];
                m3[2][1] = m1[1][2];
                m3[2][2] = m1[2][2];
                m3[2][3] = 0.0f;
                m3[3][3] = 0.0f;
                sceVu0MulMatrix(out, m2, m3);
                out[3][0] = m2[3][0] - m1[3][0];
                out[3][1] = m2[3][1] - m1[3][1];
                out[3][2] = m2[3][2] - m1[3][2];
                out[3][3] = 1.0f;
            }
        }
        if (*flag == 0) {
            MapObj_CheckActivate(
                    (void *)(a->obj->tbl), (s32)(a->obj->cur - a->obj->tbl->base), (s32)(1));
        }
    }
    return changed;
}

void ActorList_TranslateAll(f32 *arg0_in) {
    s32 arg0 = (s32)arg0_in;
    s32 i;
    s8 **o;
    s8 ***pp;
    s8 *a;
    s8 *t;

    pp = enemy_list_bss_004A4570;
    for (i = 0; i < 0x81; i++) {
        o = *pp;
        if (o != NULL) {
            a = *o;
            if ((M2C_FIELD(a, u8 *, 0x5A0) & 1) &&
                    ((u64)((s64)M2C_FIELD(a, u8 *, 0x5A0) << 61) >> 63)) {
                t = M2C_FIELD(a, s8 **, 0x518);
                sceVu0AddVector(t, t, (void *)arg0);
                a = M2C_FIELD(*o, s8 **, 0x518) + 0x10;
                sceVu0AddVector(a, a, (void *)arg0);
                a = M2C_FIELD(*o, s8 **, 0x518) + 0x1C0;
                sceVu0AddVector(a, a, (void *)arg0);
                a = M2C_FIELD(t, s8 **, 0x190) + 0x100;
                sceVu0AddVector(a, a, (void *)arg0);
                a = M2C_FIELD(*o, s8 **, 0x518) + 0x90;
                sceVu0AddVector(a, a, (void *)arg0);
                Actor_Translate(*o, arg0);
            }
        }
        pp++;
    }
}

static inline f32 lp(f32 a, f32 b, f32 f, f32 u) {
    return f * a + b * u;
}

void Enemy_Draw(O_Enemy_Draw *o) {
    Col c;
    Col c3;
    Col c2;
    u32 sv;
    u8 fl;
    u16 *x;
    s32 i;
    P_Enemy_Draw *p;
    u8 low;
    H_Enemy_Draw *h;
    s8 *r;
    E_Enemy_Draw *ee;
    B_Enemy_Draw *b;
    G *g;
    X *e;
    A_Enemy_Draw *a3;
    A_Enemy_Draw *a2;
    G **pp;
    G *t;
    s32 *tb;
    s32 m1;
    s32 m0;
    s16 sel;
    s16 idx;
    u8 k;
    f32 f;
    f32 u;
    Vec q;
    Vec pv;
    Vec v;
    Vec cv;
    Rec20C m;
    Vec buf;

    fl = 0;
    low = 0;
    sv = D_00222A50[0].f.b3;
    if (o == NULL) {
        return;
    }
    h = o->x518->xB0;
    x = *((u16 **)h->h->res);
    r = Mdl_GetFrameData((void *)((s32)h));
    b = &o->x518->x180;
    if (!h->h->x24.f.b1) {
        return;
    }
    g = NULL;
    idx = -1;
    if (o->x4A8 != NULL) {
        g = *o->x4A8;
        m0 = 0;
        e = b->x10;
        a3 = e->xC4;
        a2 = e->xC8;
        m1 = 0;
        if (map_sbss_00201E80[2] != NULL && *map_sbss_00201E80[2] != NULL &&
                *map_sbss_00201E80[2] == e->xC0) {
            g = e->xC0;
        }
        if (map_sbss_00201E80[3] != NULL && *map_sbss_00201E80[3] != NULL &&
                *map_sbss_00201E80[3] == e->xC0) {
            g = e->xC0;
        }
        tb = g->x154;
        sel = g->x8C;
        if (g->x8E != -2) {
            sel = g->x8E;
        }
        if (sel != -1) {
            m1 = tb[sel];
        }
        if ((pp = player_sbss_002022BC) != NULL && (t = *pp) != NULL && t != g && t->x8C != -1) {
            m0 = t->x154[t->x8C + 0x20];
        }
        if (sel == -1) {
            if (a3 != NULL) {
                if (!a3->x2D.f.b5) {
                    return;
                }
                if (a3->x24 != 0 && sound_sbss_002022B8 != a3->x24) {
                    return;
                }
                if (!(m0 & (1 << a3->x20))) {
                    return;
                }
            }
            if (a2 != NULL && !(m0 & (1 << a2->x20))) {
                return;
            }
        } else {
            if (a3 != NULL && !(m1 & (1 << a3->x20))) {
                return;
            }
            if (a2 != NULL && !(m1 & (1 << a2->x20))) {
                return;
            }
        }
        idx = o->x4AE;
        if (idx == -1) {
            if (a3 != NULL) {
                idx = a3->x21;
            }
            if (a2 != NULL) {
                idx = a2->x21;
            }
        }
        if (g != NULL) {
            low = g->x158->xBC & 1;
        }
    }
    if (idx == -1 || g == NULL) {
        *(Big *)(r + 0x10) = glow_init_bss_0030D0E0;
    } else {
        *(Big *)(r + 0x10) = g->x188[idx];
    }
    Enemy_SetVisible(o, 1, 0);
    o->f5A1.f.b6 = 1;
    if (low) {
        Mdl_SetLayerForMesh(h, o->x4B0->c, 0);
        Mdl_DrawLitWrap(r, 0, x, r + 0x280, 0, 2);
        Light_CopyColor(&v, &o->x560);
        Fog_SetReg(&v, &o->x550);
        for (i = 0; i < o->n; i++) {
            k = o->a[i];
            if (k == 0xFF) {
                c = o->x4B0->c;
            } else {
                c = o->tbl[k]->c;
            }
            if (Mdl_SetLayerForMesh(h, c, 0)) {
                Mdl_DrawLitWrap(r, 0, x, r + 0x280, 0, 2);
            }
            if (c.f8.f.b2) {
                Mdl_DrawMeshesC(*((u16 **)h->h->res), h->h, r, i, c, 0);
            }
        }
        GsPkt_CloseChain();
    }
    c2 = o->x4B0->c;
    Mdl_SetLayerForMesh(h, c2, 3);
    Mdl_DrawLitWrap(r, 0, x, r + 0x280, 0, 2);
    if (Enemy_Get5B5mF(o)) {
        u8 j;
        s32 jj;

        f = Enemy_Get5C4(o);
        j = Enemy_Get5B5b4w2(o);
        if (!(f <= 1.0f)) {
            f = 2.0f - f;
        }
        u = 1.0f - f;
        jj = j;
        q.x = lp(enemy_list_rodata_001FD910[jj * 4], o->x550.x, f, u);
        q.y = lp(enemy_list_rodata_001FD914[jj * 4], o->x550.y, f, u);
        q.z = lp(enemy_list_rodata_001FD918[jj * 4], o->x550.z, f, u);
        q.w = lp(D_001FD91C[jj * 4], o->x550.w, f, u);
        pv.x = o->x560.x;
        pv.y = o->x560.y;
        pv.z = lp(D_001FD950[jj], o->x560.z, f, u);
        pv.w = lp(D_001FD950[jj], o->x560.w, f, u);
        Light_CopyColor(&pv, &pv);
        Fog_SetReg(&pv, &q);
    } else {
        Light_CopyColor(&pv, &o->x560);
        sceVu0CopyVector(&q, &o->x550);
        Fog_SetReg(&pv, &q);
    }
    if (Enemy_Get5B7b7(o)) {
        cv = enemy_list_data_001F37A0;
        cv.x *= enemy_list_sdata_00201DAC;
        cv.y *= enemy_list_sdata_00201DAC;
        cv.z *= enemy_list_sdata_00201DAC;
        Mtx_LerpRows(r + 0x10, &cv, 1.0f);
        enemy_list_sdata_00201DAC -= 0.05f;
        if (enemy_list_sdata_00201DAC < 0.0f) {
            enemy_list_sdata_00201DAC = 1.0f;
        }
        Enemy_Clear5B7b7(o);
    }
    f = Enemy_CalcSpeedScale(o);
    Mtx_ScaleRotation(r + 0x10, f);
    if (f < 1.0f) {
        fl = 1;
    }
    for (i = 0; i < o->n; i++) {
        k = o->a[i];
        p = o->tbl[k];
        if (k == 0xFF) {
            c2 = o->x4B0->c;
        } else {
            c2 = p->c;
        }
        c2.f8.f.b4 |= fl;
        if (Mdl_SetLayerForMesh(h, c2, 3)) {
            Fog_SetReg(&pv, &q);
            Mdl_DrawLitWrap(r, 0, x, r + 0x280, 0, 2);
        }
        if (!c2.f8.f.b3) {
            Mdl_DrawMeshesC(*((u16 **)h->h->res), h->h, r, i, c2, fl);
        }
        k = o->b[i];
        p = o->tbl[k];
        ee = &o->x51C[k];
        if (k == 0xFF) {
            continue;
        }
        if (ee->h == 0) {
            continue;
        }
        if (ee->f.f.b2) {
            continue;
        }
        Seg_Init(&m, p, &p->r, p->p.w);
        Sfx_SetColor(ee->h, &m);
        Sfx_SetTransform((s8 *)(ee->h), (s8 *)((r + (i + 1) * 0x140) + 0xC0));
    }
    GsPkt_CloseChain();
    if (!D_00222A50[0].f.b6 && !(f <= 0.5f) && x[0xF] != 0) {
        c3 = c2;
        c3.f8.f.b4 = 0;
        Mdl_SetLayerSimple(c3, 4);
        Player_CopyLightPos((f32 *)&buf);
        Mdl_DrawWithOverlay(*((u16 **)h->h->res), h->h, r, &buf);
        GsPkt_CloseChain();
    }
    D_00222A50[0].f.b3 = sv;
}

static inline void setb6(Actor *p, s32 v) {
    p->flags5A1.f.b6 = v;
}

void Enemies_DrawAll(void) {
    Vec v;
    s32 i;
    Actor ***pp;

    if (!((B8 *)D_00222A50)[0].b6) {
        GsPkt_SetLayerTop(4);
        ScreenFx_Begin(0x15E, 0x100, 0x100);
        GsPkt_EndLayer();
    }
    i = 0;
    pp = enemy_list_bss_004A4570;
    for (; i < 0x81; i++, pp++) {
        Actor **q = *pp;

        if (q != NULL) {
            Actor *p = *q;

            if (p != NULL && p->id != 0) {
                Enemy_SetVisible(p, 0, 0);
                setb6(p, 0);
                if (!p->flags5A1.f.b5) {
                    MapObjArea **rr = p->area;
                    MapObjArea *r;

                    if (rr == NULL || (r = *rr) == NULL || !r->x1D8.b3) {
                        u8 f = p->x5A0.b;

                        if ((f & 1) && ((u64)((s64)f << 0x3D) >> 0x3F) && Enemy_CanAct(p) != 0) {
                            Enemy_Draw(p);
                        }
                    }
                }
            }
        }
    }
    if (!((B8 *)D_00222A50)[0].b6) {
        GsPkt_SetLayerTop(4);
        v.w = (f32)Player_CopyLightPos(0) / 255.0f;
        ScreenFx_Draw(&v);
        GsPkt_EndLayer();
    }
    Mdl_FlushLayer();
}

void Enemies_ResetFlags(void) {
    s32 i;

    for (i = 0; i < 0x81; i++) {
        A_Enemies_ResetFlags **p = enemy_list_bss_004A4570[i];

        if (p) {
            A_Enemies_ResetFlags *a = *p;

            if (a->f5A0.b & 1) {
                s32 j;
                s32 base = *(*a->m4)->x10;

                a->m4B0 = base + a->m10;
                a->m514 = base + a->m14;
                for (j = 0; j < a->m7C; j++) {
                    a->m4B4[j] = base + a->m18[j];
                }
                a->m518 = *a->m8;
                a->m51C = a->m518 + 0x640;
            }
        }
    }
}

void Enemy_Destroy(s32 a0_in) {
    Actor **a0 = (Actor **)a0_in;
    Actor *p;
    Q_Enemy_Destroy **q;
    s32 i;
    ActorBody *s;

    p = *a0;
    q = (Q_Enemy_Destroy **)p->x4;
    enemy_list_bss_004A4570[p->slot] = 0;
    {
        u16 v = (*a0)->slot;
        s16 n = enemy_list_bss_004A4774[0]++;

        D_004A4776[n] = v;
    }
    if (p->x8i != 0) {
        for (i = 0; i < p->partCount; i++) {
            if (p->parts[i].x164 != 0) {
                Sfx_Release(p->parts[i].x164);
            }
        }
        if ((*q)->x3C.b4) {
            Tex_ReleaseList((*q)->x10);
        }
        if (((s32)p->body->inst) != 0) {
            Mdl_DestroyInstance(enemy_list_sbss_00202280, (s32 **)(((s32)p->body->inst)));
        }
        if (p->x49C != 0) {
            Pool_Free((void *)(enemy_list_sbss_00202278), (void *)((void *)p->x49C));
        }
        if (p->x4A4 != 0) {
            Pool_Free((void *)(enemy_list_sbss_00202278), (void *)((void *)p->x4A4));
        }
        Pool_Free((void *)(enemy_list_sbss_00202278), (void *)((void *)p->x8i));
    }
    if (p->def != NULL && (s = p->body) != NULL && p->def->xCb.b6) {
        for (i = 0; i < 8; i++) {
            if (s->x124[i] != 0) {
                Sfx_Release(s->x124[i]);
            }
        }
    }
    Sfx_RegisterList(p->x580, 8);
    if (p->dataSlot != 0xFF) {
        EnemyMgr_FreeSlot(a0);
    }
    Pool_Free((void *)(enemy_list_sbss_00202278), (void *)(a0));
}

void Enemy_Despawn(Actor *a) {
    if (a != NULL) {
        if (!a->x5A0.f.b0 || !a->x5A0.f.b2) {
            return;
        }
        Enemy_SetVisible(a, 0, 1);
        Sfx_ReleaseOwned(a);
        a->x5A0.f.b2 = 0;
    }
}

void Enemy_Respawn(Actor *arg0) {
    u8 *temp_17;
    u8 **temp_2;
    u8 *temp_16;

    if (arg0 != NULL) {
        if (!(M2C_FIELD(arg0, u8 *, 0x5A0) & 1)) {
            ((Actor *)arg0)->flags5A1.f.b4 = 1;
            return;
        }
        ((Actor *)arg0)->flags5A1.f.b4 = 0;
        ((Actor *)arg0)->x5A0.f.b2 = 1;
        temp_2 = M2C_FIELD(arg0, u8 ***, 0x4A8);
        if (temp_2 != NULL) {
            temp_17 = *temp_2;
            temp_16 = M2C_FIELD(arg0, u8 **, 0x518);
            Map_DecodeTransform((void *)(M2C_FIELD(temp_17, s32 *, 0x13C) +
                                         (M2C_FIELD(arg0, u16 *, 0x4AC) * 0x54)),
                    temp_16, (temp_16 + 0x20), (temp_16 + 0x50));
            sceVu0AddVector(temp_16, temp_16, (void *)((s32)(temp_17 + 0x10)));
            sceVu0CopyVector(temp_16 + 0x10, temp_16);
            sceVu0CopyVector(temp_16 + 0x30, temp_16 + 0x20);
        }
        Enemy_InitBody(arg0);
        if (M2C_FIELD(arg0, u16 *, 0) != 0) {
            Enemy_InitState(arg0);
            Enemy_SetVisible(arg0, 1, 0);
        }
    }
}

void Enemy_InitBody(Actor *a0) {
    Sub_Enemy_InitBody *b;
    u32 i;
    Src_Enemy_InitBody *e;
    Ent_Enemy_InitBody *ent;
    u16 *t;

    if (a0 != 0 && *(u16 *)a0 != 0) {
        t = (u16 *)a0->unk4B0;
        b = (Sub_Enemy_InitBody *)a0->unk518;
        b->m16C = *t;
        b->f120.f.b0 = 0;
        b->f120.f.b1 = 0;
        memset(b->mC0, 0, 0x60);
        memset(b->m144, 0, 0x28);
        for (i = 0; i < (u32)a0->partCount; i++) {
            e = ((Src_Enemy_InitBody **)a0)[i + 0x12D];
            ent = &((Ent_Enemy_InitBody *)a0->unk51C)[i];
            ent->m15C = e->m20;
            ent->f160.f.b0 = 0;
            ent->f160.f.b2 = 0;
            memset(ent->m00, 0, 0x20);
            memset(ent->m20, 0, 0x20);
            memset(ent->m40, 0, 0x20);
            memset(ent->m60, 0, 0x20);
            if (!(e->mAC <= 0.0f)) {
                ent->m8C = 0xC2C80000;
                ent->m9C = 0xC2C80000;
            }
            Enemy_InitPartState(a0, i);
            Enemy_ResetPartAnim(a0, i);
        }
        memset(a0->x520, 0, 0x18);
        a0->x80 = 0;
        a0->flags5A1.f.b5 = 0;
        Script_InitContext((void *)(a0->x4A4), a0->xCi, a0->x4A0, 8);
        Mdl_UpdateBoneMatrices((MdlInst *)(*b->pB0), (Mtx *)(matrix_from_data_001F2170), (s32)(0));
        Mdl_UpdateBoneMatrices((MdlInst *)(*b->pB0), (Mtx *)(matrix_from_data_001F2170), (s32)(1));
    }
}

void Enemy_SetPartModel(Actor *o, MapObjArea **b_in, u16 i) {
    B_Enemy_SetPartModel *b = (B_Enemy_SetPartModel *)b_in;
    MapSpawn *e = &b->t->spawns[i];

    ((B_Enemy_SetPartModel *)o->area) = b;
    o->unk4AC = i;
    o->x4AE = e->partModel;
}

void Enemy_SetVisible(Actor *arg0, s32 arg1, s32 arg2) {
    s8 *u;
    ActorDef *t;
    ActorPart *s;
    s32 i;

    u = (s8 *)arg0->unk518;
    t = arg0->def;
    if (arg0->parts != NULL) {
        for (i = 0; i < arg0->partCount; i++) {
            s = &arg0->parts[i];
            if (s != NULL && s->x164p != NULL) {
                if (s->x160.f.b2 && arg2 == 0) {
                    Sfx_SetFlag(s->x164p, 0);
                } else {
                    Sfx_SetFlag(s->x164p, arg1);
                }
            }
        }
    }
    if (u != NULL && t != NULL) {
        for (i = 0; i < 8; i++, t = (ActorDef *)((s8 *)t + 0x40), u += 4) {
            s = &arg0->parts[arg0->x9A[0][M2C_FIELD(t, u8 *, 0x2E2)]];
            if (M2C_FIELD(u, void **, 0x124) != NULL) {
                if (s != NULL && s->x160.f.b2 && arg2 == 0) {
                    Sfx_SetFlag(M2C_FIELD(u, void **, 0x124), 0);
                } else {
                    Sfx_SetFlag(M2C_FIELD(u, void **, 0x124), arg1);
                }
            }
        }
    }
}

static inline s32 load(O_Enemy_LoadSfx *o, u16 id, volatile s32 *flag) {
    s32 r;

    r = 0;
    if (id) {
        if (Sfx_IsLoaded(id)) {
            r = Sfx_Spawn(id, 1, 0, 0);
            *flag = 1;
        } else {
            r = Sfx_SpawnFromStam(id, o->mp->m->x10, o->buf, 1, 0, 0);
            *flag = 0;
        }
    }
    return r;
}

void Enemy_LoadSfx(O_Enemy_LoadSfx *o) {
    s32 i;
    Ent_Enemy_LoadSfx *e;
    volatile s32 flag;
    s32 id;
    Q_Enemy_LoadSfx *q;
    u16 id1;

    Sfx_LoadStam((s32 *)(o->mp->m->x10), (Blk **)(o->buf), 8);
    for (i = 0; i < o->n; i++) {
        Def *d = o->defs[i];

        e = &o->ents[i];
        if (d->id) {
            e->x164 = load(o, d->id, &flag);
            e->b1 = flag;
        }
    }
    if (((T0 *)o->t)->c6) {
        q = o->q;
        q->m = 0;
        for (i = 0; i < 8; i++) {
            id = ((T0 *)(o->t + i * 0x40))->id;
            if (id) {
                s32 r = 0;

                if (id) {
                    if (Sfx_IsLoaded(id)) {
                        r = Sfx_Spawn(id, 1, 0, 0);
                        flag = 1;
                    } else {
                        r = Sfx_SpawnFromStam(id, o->mp->m->x10, o->buf, 1, 0, 0);
                        flag = 0;
                    }
                }
                q->x124[i] = r;
                q->m |= (u16)(flag << i);
            }
        }
    }
}

void Enemy_Spawn(Actor **pp) {
    Vec v0;
    Vec v1;
    u8 buf[0x100];
    A_Enemy_Spawn *a;
    Sub_Enemy_Spawn *b;
    s8 *base;
    s32 ***p4;
    s32 i;
    s32 bs;
    Src_Enemy_Spawn *e;
    Ent_Enemy_Spawn *ent;
    Mdl *m;

    a = *pp;
    p4 = a->m4;
    bs = *(*p4)[4];
    a->m4B0 = bs + a->m10;
    a->m514 = bs + a->m14;
    for (i = 0; i < a->m7C; i++) {
        a->m4B4[i] = (Src_Enemy_Spawn *)(bs + a->m18[i]);
    }
    a->m518 = (Sub_Enemy_Spawn *)a->m8[0];
    a->m51C = (s32)a->m518 + 0x640;
    b = a->m518;
    a->m518->pB0 = (MdlInst **)Mdl_CreateInstance(
            (s32 *)(enemy_list_sbss_00202280), (MdlRes **)(p4), (s32)(-1), (s32)(-1));
    a->m518->pB0[0]->f24.b2 = 0;
    a->m518->pB0[0]->f24.b5 = 1;
    a->m518->m0.y = -170.0f;
    b->m16C = *(u16 *)a->m4B0;
    a->m81 = 0;
    b->mB4 = 0xFF;
    b->mB5 = 0xFF;
    for (i = 0; i < a->m7C; i++) {
        e = ((Src_Enemy_Spawn **)a)[i + 0x12D];
        ent = &((Ent_Enemy_Spawn *)a->m51C)[i];
        switch (e->m2C & 7) {
        case 1:
            b->mB4 = e->m2A;
            b->mB6 = i;
            break;
        case 2:
            b->mB5 = e->m2A;
            b->mB7 = i;
            break;
        }
        ent->m15C = e->m20;
        ent->m164 = 0;
        if (!(e->mAC <= 0.0f)) {
            a->m82[a->m81] = i;
            a->m81++;
            ent->m8C = 0xC2C80000;
            ent->m9C = 0xC2C80000;
        }
    }
    m = b->pB0[0];
    base = (s8 *)(sfx_all_sbss_00201F2C * (m->m6 * 0x140 + 0x200) + (s32)m->m40);
    Mdl_UpdateBoneMatricesCur(m, matrix_from_data_001F2170);
    sceVu0CopyVector(&v0, base + (b->mB5 + 1) * 0x140 + 0xF0);
    sceVu0CopyVector(&v1, base + (b->mB4 + 1) * 0x140 + 0xF0);
    b->m170 = v0.y - v1.y;
    if (((Fn *)enemy_list_data_001F33A0)[a->m0] != 0) {
        ((Fn *)enemy_list_data_001F33A0)[a->m0](a, 0.0f);
    }
    if (a->m518->m50.x == 0.0f) {
        sceVu0CopyVector(&a->m518->m50, &matrix_from_data_001F2120);
    }
    if (a->m4A8 != 0) {
        s8 *s = (s8 *)*a->m4A8;
        Sub_Enemy_Spawn *t = a->m518;

        Map_DecodeTransform((*(s8 **)(s + 0x13C) + a->m4AC * 0x54), &t->m0, &t->m20, &t->m50);
        sceVu0AddVector(&t->m0, &t->m0, (void *)((s32)(s + 0x10)));
        sceVu0CopyVector(&t->m10, &t->m0);
        sceVu0CopyVector(&t->m30, &t->m20);
    }
    a->m49C = 0;
    a->m4A4 = 0;
    if (a->m0 != 0) {
        EnemyScr_GetScriptPath(a->m0, buf);
        a->m4A4 = (s32)Pool_Alloc((void *)(enemy_list_sbss_00202278), (s32)(0x1554));
        Script_InitContext((void *)(a->m4A4), a->mC, a->m4A0, 8);
    }
    if (a->m0 != 0) {
        Enemy_UpdateModelMatrix(a);
    }
    Enemy_LoadSfx(a);
    a->f5A0.b1 = 0;
    a->f5A0.b0 = 1;
}

#define DATA(h) ((u8 *)((s32)(h) + 0x10) + (((h)->c + 15) & ~15))

void EnemyData_Parse(Obj_EnemyData_Parse **a0, Src **a1) {
    s32 dbc1;
    s32 dbc2;
    u8 *base;
    Obj_EnemyData_Parse *o;
    s32 n;
    s32 rcs;
    Ch *c;
    Ch *d;
    H_EnemyData_Parse *h;
    u32 i;
    u32 j;
    u32 cnt;
    s32 k;
    s32 m;
    El *e;
    s32 tbl[24];

    dbc2 = 0;
    dbc1 = 0;
    n = 0;
    rcs = 0;
    o = *a0;
    base = *(*a1)->x10;
    switch (*(s32 *)base) {
    case 0x4D415453:
        c = (Ch *)(base + ((Ch *)base)->off);
        cnt = ((Ch *)base)->xE;
        for (i = 0; i < cnt; i++) {
            if (c->x0 == ("STCI"[0] | ("STCI"[1] << 8) | ("STCI"[2] << 16) | ("STCI"[3] << 24))) {
                break;
            }
            c = (Ch *)((u8 *)c + c->x4);
        }
        d = (Ch *)((u8 *)c + c->off);
        for (i = 0; i < c->xE; i++) {
            switch (d->x0) {
            case 0x61444243:
                h = &d->h;
                dbc1 = DATA(h) - base;
                h = (H_EnemyData_Parse *)((u8 *)h + h->a);
                dbc2 = DATA(h) - base;
                break;
            case 0x61545043:
                h = &d->h;
                tbl[n++] = DATA(h) - base;
                break;
            case 0x61524353:
                h = &d->h;
                rcs = DATA(h) - base;
                if (h->b == 0) {
                    rcs = 0;
                }
                break;
            }
            d = (Ch *)((u8 *)d + d->x4);
        }
        break;
    }
    o->x8 = (void *)(s32)Pool_Alloc((void *)(enemy_list_sbss_00202278), (s32)(n * 0x170 + 0x640));
    o->x4 = a1;
    o->x10 = dbc1;
    o->x14 = dbc2;
    o->x4A0 = rcs;
    for (k = 0; k < 0x100; k++) {
        o->t[0][k] = 0xFF;
        o->t[1][k] = 0xFF;
        o->t[2][k] = 0xFF;
        o->t[3][k] = 0xFF;
    }
    for (k = 0; k < n; k++) {
        e = (El *)(base + tbl[k]);
        for (m = e->x2A; m < e->x2A + e->x2B; m++) {
            o->t[0][m] = k;
            if (e->x2D.f.b4) {
                o->t[1][m] = (u8)k;
            }
            if (e->x2D.f.b5) {
                o->t[2][m] = k;
            }
            if (e->x20) {
                o->t[3][m] = k;
            }
        }
    }
    for (k = 0; k < n; k++) {
        o->x18[k] = tbl[k];
    }
    o->x78 = (*a1)->x14;
    o->x7C = n;
}

void EnemyData_ParseWrap(
        void **arg0, void **arg1, u32 arg2, s8 arg3, void *arg4, void *arg5, s32 arg6, s32 arg7) {
    EnemyData_Parse(arg0, arg1);
}

u8 **EnemyData_LoadTextures(u8 **arg0_in) {
    s32 arg0 = (s32)arg0_in;
    u8 *temp_3;
    u8 **temp_2;
    s32 **var_16;

    var_16 = (s32 **)(NULL);
    temp_2 = (u8 **)(Tex_LoadArchive(enemy_list_sbss_00202280, (u8 **)arg0));
    if (temp_2 == NULL) {
        return NULL;
    }
    temp_3 = (u8 *)(*temp_2);
    if (((BF_3C_4_1 *)temp_3)->f != 0) {
        var_16 = (s32 **)(M2C_FIELD(temp_3, s32 ***, 0x10));
    }
    if (var_16 != NULL) {
        Tex_RegisterTtix(var_16);
    }
    return (u8 **)(temp_2);
}

/* .rodata */

/* .bss */
Actor **enemy_list_bss_004A4570[0xc4];

/* .data */
s32 enemy_list_data_001F33A0[0x100] = { (s32)Player_LoadModel, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

Vec enemy_list_data_001F37A0 = { 128.0f, 128.0f, 128.0f, 1.0f };
