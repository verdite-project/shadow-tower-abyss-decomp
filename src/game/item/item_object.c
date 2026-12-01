#include "m2c.h"
#include "actor.h"
#include "game/core.h"
#include "game/data.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/item.h"
#include "game/model.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "sdk/eekernel.h"
#include "game/math.h"
#include "game/map.h"
#include "game/player.h"
#include "game/map_object.h"

typedef struct {
    Mtx m;
    Float4 v40, v50, v60, v70;
    u8 pad80[0x1C];
    s16 idx;
    u8 pad9E[0xB];
    u8 fA9;
    u8 padAA[0x26];
} Recd0;

typedef struct {
    u8 pad[0x14];
    s32 x14;
    Flags8 f18;
} A;

typedef struct {
    u8 pad[0x90];
    s32 x90;
    u8 pad2[0x8];
    s16 h9C;
    s16 h9E;
    u8 pad3[8];
    Flags8 fA8;
} B;

typedef struct {
    u8 a : 3;
    u8 f : 3;
    u8 c : 2;
} F3b;

typedef struct {
    u8 pad[0x24];
    Flags8 x24;
} Anim;

typedef struct {
    u8 pad[0xA];
    u16 xA;
    u16 xC;
    u8 padE[0x42];
    u16 x50;
    u8 pad52[6];
    s16 x58[2];
    s8 x5C[2][2];
    u8 pad60[0x30];
} Ent;

typedef struct {
    Anim *a;
} M84;

typedef struct {
    u8 pad0[0x84];
    M84 *x84;
    u8 pad88[0x14];
    s16 idx;
    u8 pad9E[0xA];
    Flags8 xA8;
    Flags8 xA9;
    u8 padAA[0xE];
    s8 *xB8;
    s8 *xBC;
    s8 *xC0[2][2];
} Node;

typedef struct {
    u8 pad[0x60];
    f32 a[4];
    f32 b[4];
    f32 c[4];
} Bone;

typedef struct {
    f32 m[8][4];
    u8 pad80[0xC];
    s32 **pp;
    u8 pad8c[0x9C - 0x90];
    s16 bone;
    s16 busy;
    u8 padA0[0xA9 - 0xA0];
    u8 f0 : 1;
    u8 local : 1;
    u8 hide : 1;
    u8 rest : 5;
    u16 id;
    u8 padAC[0xD0 - 0xAC];
} Obj;

typedef struct {
    u8 pad[0x60];
    Float4 a;
    Float4 b;
    Float4 c;
} Ent_ItemObj_UpdateTransforms;

typedef union {
    f32 f;
    struct {
        Flags8 b0;
        Flags8 b1;
        Flags8 b2;
        u8 b3;
    } s;
} P;

/* a view of Obj3D, not merged */
typedef struct {
    Mtx m;
    Vec x40;
    Vec x50;
    Vec x60;
    Vec x70;
    P x80;
    s8 **x84;
    s32 x88;
    s8 **x8C;
    u8 pad90[0xC];
    s16 x9C;
    s16 x9E;
    u8 padA0[6];
    s8 xA6;
    s8 xA7;
    Flags8 xA8;
    Flags8 xA9;
    u16 xAA;
    s16 xAC;
    s16 xAE;
    s32 xB0;
    f32 xB4;
    s8 *xB8;
    s8 *xBC;
    s8 *xC0[2][2];
} O_ItemObj_DrawAll;

typedef struct {
    u8 a : 4;
    u8 b : 1;
    u8 c : 3;
} BF;

typedef struct {
    u8 p[0x10];
    u8 **tbl;
    u8 p14[2];
    u16 n;
} M;

typedef struct {
    u8 p[0x84];
    M ****m;
    u8 p88[8];
    s32 x90;
    u8 p94[0x14];
    Flags8 f;
} O_ItemObj_SetRotation;

typedef struct {
    u8 pad[0x10];
    u8 (**tbl)[16];
    u16 n14;
    u16 n16;
} Q_ItemObj_SetAnim;

typedef struct {
    Q_ItemObj_SetAnim *q;
} R_ItemObj_SetAnim;

typedef struct {
    R_ItemObj_SetAnim *r;
} Anim_ItemObj_SetAnim;

typedef struct {
    Anim_ItemObj_SetAnim *a;
} M84_ItemObj_SetAnim;

typedef struct {
    u8 pad[0x84];
    M84_ItemObj_SetAnim *x84;
    u8 pad88[8];
    s32 x90;
    u8 pad94[0x14];
    Flags8 xA8;
} Node_ItemObj_SetAnim;

typedef struct {
    u8 pad[8];
    u16 x8;
    u16 xA;
} E;

typedef struct {
    MdlRes *q;
} R_ItemObj_Animate;

typedef struct {
    u8 pad[0x52];
    s8 x52;
    u8 pad53[9];
    s8 x5C[2][2];
    u8 pad60[0x30];
} Ent_ItemObj_Animate;

typedef struct {
    MdlInst *a;
} M84_ItemObj_Animate;

/* a view of Obj3D, not merged */
typedef struct {
    Mtx m;
    Vec v40, v50, v60, v70;
    s32 x80;
    M84_ItemObj_Animate *x84;
    s8 *x88;
    u8 pad8C[0x10];
    s16 idx;
    u8 pad9E[2];
    f32 xA0;
    u8 xA4;
    u8 padA5[3];
    Flags8 xA8;
    Flags8 xA9;
    u8 padAA[6];
    f32 xB0;
    u8 padB4[4];
    s32 xB8;
    s32 xBC;
    s32 xC0[2][2];
} Node_ItemObj_Animate;

typedef struct {
    u8 pad[0x80];
    Vec s;
} Ent_ItemObj_GetScale;

typedef struct {
    u8 pad[0x10];
    s32 x10;
    u8 pad14[0x4C];
    Float4 a;
    Float4 b;
    Float4 c;
} Ent_ItemObj_GetMatrix;

/* a view of Obj3D, not merged */
typedef struct {
    s32 a;
    s32 b;
    s32 c8;
    s32 c;
} H_ItemObj_BindCaps;

typedef struct {
    u8 pad[0x10];
    Word4 h;
} Ch;

typedef struct {
    f32 p0[4];
    f32 p1[4];
} Ray;

typedef struct {
    f32 x0;
    f32 x4;
    s32 pad8[7];
    s32 hit;
    s32 pad28[6];
} Res;

typedef struct {
    u8 p : 6;
    u8 v : 1;
} BF6;

typedef struct {
    u8 pad0[0x30];
    f32 pos[4];
    u8 pad40[0x34];
    f32 x74;
    u8 pad78[0x24];
    s16 x9C;
    u8 pad9E[0xA];
    BF6 xA8;
    u8 padA9[7];
    f32 xB0;
} Obj_ItemObj_DropToGround;

typedef struct {
    u8 pad[8];
    u16 x8;
    u8 padA[0x90 - 0xA];
} Ent_ItemObj_AllocSlot;

typedef struct {
    u8 pad[8];
    Obj3D *t[2][16];
} Tbl;

extern A *item_object_sbss_00202290;
extern B *item_object_sbss_00202288;
extern s32 *item_object_bss_004B4B80[];
extern F3b D_00222A54[];
extern s8 load_buf_00270F40[];
extern s32 item_object_bss_004B4B78[];
extern s32 item_object_bss_004B4B7C[];
extern ItemDefinition *item_object_sbss_002022B0;
extern s8 glow_init_bss_0030D0E0[];
extern MapObjArea **player_sbss_002022BC;
extern BF D_00222A50[];
extern Obj3D *D_002022A4;
extern s32 map_sbss_00201E80;
extern Tbl item_object_spawn_bss_004AC5A0;

void *ItemMdl_NextRequest(void);
void ItemMdl_Spawn(Node *o, s32 *a1);
s32 ItemObj_TestVisible(MapObjArea **a0, s16 bit);
void Pool_Free(A *, B *);
F_Arc_FindByHash *Arc_FindByHash(s32);
void File_Close(F_File_Close *);
void *Pool_Alloc(void *, s32);
s32 Task_SetPriorityWrap(s8 *, s32, s8 *);
u8 Task_KillWrap(s32);
void Dma_SprCopy(s32, s8 *, s32);
s32 Obj_SetTimerEx(s32, s32, s32, s32);
MdlInst **Mdl_CreateInstance(s32 *, MdlRes **, s32, s32);
void Mdl_UpdateBoneMatricesCur(void *, void *);
void sceVu0MulMatrix(void *, void *, void *);
void sceVu0AddVector(void *, void *, void *);
void sceVu0SubVector(void *, s32, void *, u32);
void sceVu0CopyVector(s32, void *);
void sceVu0InterVector(f32, f32 *, f32 *, f32 *);
void sceVu0ApplyMatrix(f32 *, void *, f32 *);
void Sfx_SetFlag(FxInstance *, int);
void *Mdl_GetFrameData(void *);
void Mdl_DrawLit(void *, void *, void *, void *, s32, s32, s32);
void Mdl_DrawLitWrap(s8 *, void *, s32, s8 *, s32, s32);
void Mdl_DrawMeshes(s32, s8 *, s8 *, P);
void Mdl_DrawMeshesB(s32, s8 *, s8 *, P);
void Mdl_SetLayerForMesh(void *, Rec4C, s32);
void Attack_PlaySe(s32, s32, E *, s32, s32);
s8 *Attack_SpawnSfx(s32, s32, s32, s32, E *, s32, s32);
s32 Sfx_GetState(void *, void *);
f32 Mdl_GetMotionLength(MdlRes *, u16);
void Mdl_AnimateWrap(MdlInst *, u16, f32);
void Mdl_RunMotionEvents(MdlInst *, u16, f32, f32, void *);
void Seg_Init(Float8 *, f32 *, f32 *, f32);
void ItemObj_Free(void *);
void sceVu0MulVector(Vec *, Vec *, Vec *);
Node *Node_FindById(Node *, s32);
s32 MapColl_RayVsObjects(void *, void *, void *, void *, s32);

/* .rodata */

static inline void cleanup(void) {
    if (item_object_bss_004B4B80[0]) {
        Pool_Free(item_object_sbss_00202290, item_object_bss_004B4B80[0]);
    }
    if (item_object_bss_004B4B74[0]) {
        Task_RunWrap(item_object_bss_004B4B74[0]);
        item_object_bss_004B4B74[0] = 0;
    }
    item_object_bss_004B4B80[0] = 0;
    item_object_sbss_00202288 = 0;
    item_object_bss_004B4B74[0] = 0;
    item_object_spawn_sbss_0020228C = 0;
    item_object_bss_004B4B70[0] = 0;
    item_object_bss_004B4B88[0] = 0;
}

void ItemMdl_Update(void) {
    s8 buf2[0x100];
    s8 buf1[0x100];
    s32 s;
    u32 n;
    s32 r;
    s32 q;
    s32 p;
    B *b;
    s32 c;
    s32 k;

    if (item_object_sbss_00202290 == NULL) {
        return;
    }
    if (item_object_sbss_00202290->f18.f.b1 && item_object_sbss_00202290->x14 != 0) {
        return;
    }
    if (item_object_spawn_sbss_0020228C != 0) {
        cleanup();
        return;
    }
    if (item_object_sbss_00202288 == 0) {
        item_object_sbss_00202288 = ItemMdl_NextRequest();
    }
    if (item_object_sbss_00202288 == 0) {
        return;
    }
    if (!item_object_sbss_00202288->fA8.f.b1) {
        c = item_object_sbss_00202288->h9E == 2 && item_object_sbss_00202288->h9C >= 800;
        k = item_object_sbss_00202288->h9C;
        if (c) {
            sprintf(buf1, "equip/e%4.04dm.stm", k);
        } else {
            sprintf(buf1, "item/i%4.04dm.stm", k);
        }
        strcpy(buf2, buf1);
        if (item_object_bss_004B4B78) {
            s = (s32)Arc_FindByHash((s32)File_HashName((s8 *)(buf1)));
            item_object_bss_004B4B78[0] = File_GetSectorOrSize((void *)(s));
            File_Close((F_File_Close *)(s));
        }
        item_object_bss_004B4B80[0] =
                (s32 *)Pool_Alloc((void *)(item_object_sbss_00202290), item_object_bss_004B4B78[0]);
        item_object_bss_004B4B84[0] = 0;
        item_object_bss_004B4B7C[0] = 0;
        item_object_bss_004B4B74[0] = Task_SetPriorityWrap(buf2, 0x102, load_buf_00270F40);
        item_object_bss_004B4B7C[0] = Obj_FreeTimer(item_object_bss_004B4B74[0]);
        Task_FlushWrap(item_object_bss_004B4B74[0], 0);
        item_object_sbss_00202288->fA8.f.b1 = 1;
    }
    switch (Task_KillWrap(item_object_bss_004B4B74[0])) {
    case 0:
        break;
    case 5:
        n = item_object_bss_004B4B78[0] - item_object_bss_004B4B7C[0];
        n = (n > 0x80000) ? 0x80000 : n;
        q = (s32)n >> 4;
        r = n - q * 16;
        FlushCache(0);
        Dma_SprCopy(
                *item_object_bss_004B4B80[0] + item_object_bss_004B4B7C[0], load_buf_00270F40, q);
        if (r > 0) {
            memcpy((void *)(*item_object_bss_004B4B80[0] + item_object_bss_004B4B7C[0] + q * 16),
                    (load_buf_00270F40 + q * 16), r);
        }
        item_object_bss_004B4B7C[0] += n;
        Task_RemoveWrap(item_object_bss_004B4B74[0]);
        break;
    case 3:
    case 6:
        if (item_object_bss_004B4B70[0] != 0) {
            break;
        }
        p = *item_object_bss_004B4B80[0];
        if (item_object_bss_004B4B88[0] == 0) {
            if (Obj_SetTimerEx(item_object_bss_004B4B74[0], p, p, item_object_bss_004B4B78[0])) {
                item_object_bss_004B4B88[0] = 1;
            }
        }
        if (item_object_bss_004B4B88[0] != 0 && Obj_SetTimer(item_object_bss_004B4B74[0], 8) != 0) {
            break;
        }
        item_object_bss_004B4B88[0] = 0;
        item_object_bss_004B4B84[0] =
                (s32 *)Tex_LoadArchive(item_object_sbss_002022A0, item_object_bss_004B4B80[0]);
        b = item_object_sbss_00202288;
        b->x90 = Tex_FindAnim(*item_object_bss_004B4B84[0]);
        ItemMdl_Spawn(item_object_sbss_00202288, item_object_bss_004B4B84[0]);
        item_object_bss_004B4B80[0] = 0;
        item_object_bss_004B4B70[0] = 1;
        cleanup();
        break;
    case 1:
    case 2:
    case 4:
        D_00222A54[0].f = 3;
        break;
    }
}

void *ItemMdl_NextRequest(void) {
    u8 temp_4_5;
    u8 temp_4_4;
    u8 temp_4_3;
    u8 temp_4_2;
    u8 temp_4;
    s32 var_6_5;
    s32 var_6_4;
    s32 var_6_3;
    s32 var_6_2;
    s32 var_6;
    s32 *var_2_5;
    s32 *var_2_4;
    s32 *var_2_3;
    s32 *var_2_2;
    s32 *var_2;

    var_6 = 0;
    var_2_5 = (s32 *)(item_object_spawn_bss_004AC630);
loop_1:
    if (M2C_FIELD(var_2_5, s16 *, 0x9C) != -1) {
        temp_4 = M2C_FIELD(var_2_5, u8 *, 0xA8);
        if (!(temp_4 & 1) && (((u64)((s64)temp_4 << 0x3E) >> 0x3F) == 0)) {
            return (s32 *)(var_2_5);
        }
    }
    var_6 += 1;
    var_2_5 = (s32 *)((u8 *)var_2_5 + 0xD0);
    if (var_6 >= 4) {
        var_6_2 = 0;
        var_2_4 = (s32 *)(item_object_bss_004AC970);
loop_7:
        if (M2C_FIELD(var_2_4, s16 *, 0x9C) != -1) {
            temp_4_2 = M2C_FIELD(var_2_4, u8 *, 0xA8);
            if (!(temp_4_2 & 1) && (((u64)((s64)temp_4_2 << 0x3E) >> 0x3F) == 0)) {
                return (s32 *)(var_2_4);
            }
        }
        var_6_2 += 1;
        var_2_4 = (s32 *)((u8 *)var_2_4 + 0xD0);
        if (var_6_2 >= 0x10) {
            var_6_3 = 0;
            var_2_3 = (s32 *)(item_object_bss_004AD670);
loop_13:
            if (M2C_FIELD(var_2_3, s16 *, 0x9C) != -1) {
                temp_4_3 = M2C_FIELD(var_2_3, u8 *, 0xA8);
                if (!(temp_4_3 & 1) && (((u64)((s64)temp_4_3 << 0x3E) >> 0x3F) == 0)) {
                    return (s32 *)(var_2_3);
                }
            }
            var_6_3 += 1;
            var_2_3 = (s32 *)((u8 *)var_2_3 + 0xD0);
            if (var_6_3 >= 0x10) {
                var_6_4 = 0;
                var_2_2 = (s32 *)(item_object_bss_004AE370);
loop_19:
                if (M2C_FIELD(var_2_2, s16 *, 0x9C) != -1) {
                    temp_4_4 = M2C_FIELD(var_2_2, u8 *, 0xA8);
                    if (!(temp_4_4 & 1) && (((u64)((s64)temp_4_4 << 0x3E) >> 0x3F) == 0)) {
                        return (s32 *)(var_2_2);
                    }
                }
                var_6_4 += 1;
                var_2_2 = (s32 *)((u8 *)var_2_2 + 0xD0);
                if (var_6_4 >= 0x40) {
                    var_6_5 = 0;
                    var_2 = (s32 *)(item_object_bss_004B1770);
loop_25:
                    if (M2C_FIELD(var_2, s16 *, 0x9C) != -1) {
                        temp_4_5 = M2C_FIELD(var_2, u8 *, 0xA8);
                        if (!(temp_4_5 & 1) && (((u64)((s64)temp_4_5 << 0x3E) >> 0x3F) == 0)) {
                            return (s32 *)(var_2);
                        }
                    }
                    var_6_5 += 1;
                    var_2 = (s32 *)((u8 *)var_2 + 0xD0);
                    if (var_6_5 >= 0x40) {
                        return NULL;
                    }
                    goto loop_25;
                }
                goto loop_19;
            }
            goto loop_13;
        }
        goto loop_7;
    }
    goto loop_1;
}

static inline ItemDefinition *ent_ItemMdl_Update(s16 i) {
    if (item_object_sbss_002022B0 != NULL && i > 0 && i < 0x400) {
        return &item_object_sbss_002022B0[i];
    }
    return NULL;
}

void ItemMdl_Spawn(Node *o, s32 *a1) {
    s8 *s;
    s32 k;
    s32 j;
    Ent *e;
    s32 save;
    s32 i;

    e = ent_ItemMdl_Update(o->idx);
    o->x84 = (M84 *)Mdl_CreateInstance(
            (s32 *)(item_object_sbss_002022A0), (MdlRes **)((s32)a1), (s32)(-1), (s32)(-1));
    o->x84->a->x24.f.b2 = 0;
    save = sfx_all_sbss_00201F2C;
    for (i = 0; i < 2; i++) {
        sfx_all_sbss_00201F2C = i;
        Mdl_UpdateBoneMatricesCur(o->x84->a, o);
    }
    sfx_all_sbss_00201F2C = save;
    o->xA8.f.b1 = 0;
    o->xA8.f.b0 = 1;
    o->xA8.f.b7 = 1;
    o->xA9.f.b0 = 0;
    if (e->xC && Sfx_IsLoaded(e->xC)) {
        s = (s8 *)Sfx_Spawn(e->xC, 0, 0, 0);
        if (s) {
            Sfx_SetTransform(s, o);
        }
        o->xB8 = s;
    }
    if (e->xA == 2 && e->x50 && Sfx_IsLoaded(e->x50)) {
        s = (s8 *)Sfx_Spawn(e->x50, 1, 0, 0);
        if (s) {
            Sfx_SetTransform(s, o);
        }
        o->xBC = s;
    }
    if (e->xA == 1) {
        for (k = 0; k < 2; k++) {
            if (e->x58[k]) {
                for (j = 0; j < 2; j++) {
                    if (!(e->x5C[k][j] <= -1) && Sfx_IsLoaded(e->x58[k])) {
                        s = (s8 *)Sfx_Spawn(e->x58[k], 1, 0, 0);
                        if (s) {
                            Sfx_SetTransform(s, o);
                        }
                        o->xC0[k][j] = s;
                    }
                }
            }
        }
    }
}

static inline void update(Obj *o) {
    f32 tmp[16];
    Bone *bones = item_object_sbss_002022B0;

    if (o != NULL && o->bone != -1) {
        if (o->local) {
            Mtx_Compose(o, o->m[4], o->m[5], o->m[6]);
        } else {
            Bone *b = &bones[o->bone];

            Mtx_Compose(tmp, b->a, b->b, b->c);
            Mtx_Compose(o, o->m[4], o->m[5], o->m[6]);
            sceVu0MulMatrix(o, o, tmp);
        }
        sceVu0AddVector(o->m[3], o->m[3], o->m[7]);
    }
}

s32 ItemMdl_SetTransform(s32 key, u16 arg1_in, Vec *arg2_in) {
    s32 arg1 = (s32)arg1_in;
    s32 arg2 = (s32)arg2_in;
    u32 id = arg1 & 0xFFFF;
    s32 j, i;
    Obj *o;
    Obj *row;

    if (id == 0) {
        return 0;
    }
    for (i = 0, row = item_object_bss_004AE370[0]; i < 2; i++, row += 64) {
        for (o = row, j = 0; j < 64; j++, o++) {
            if (o->busy == 0 && o->hide == 0 && o->pp != NULL && *o->pp != NULL && o->bone != -1 &&
                    **o->pp == key && o->id == id) {
                sceVu0SubVector(o->m[4], arg2, o->m[7], id);
                update(o);
                return 1;
            }
        }
    }
    return 0;
}

s32 ItemObj_OffsetAll(s32 arg0, u16 arg1, Vec *arg2_in) {
    s32 arg2 = (s32)arg2_in;
    Obj3D *p;
    s32 j;
    s32 i;
    Obj3D *row;

    sceVu0CopyVector(arg2, &zero_vec_003139A0);
    if (arg1 == 0) {
        return 0;
    }
    for (i = 0, row = item_object_bss_004AE370[0]; i < 2; i++, row += 64) {
        for (p = row, j = 0; j < 0x40; j++, p++) {
            if (p->x9E == 0 && p->xA9.f.b2 == 0 && p->x8C != NULL && *p->x8C != NULL &&
                    p->x9C != -1 && **p->x8C == arg0 && p->xAA == arg1) {
                sceVu0AddVector((void *)arg2, (s8 *)p + 0x40, (s8 *)p + 0x70);
                return 1;
            }
        }
    }
    return 0;
}

void ItemObj_TestPickRay(Obj_ItemObj_TestPickRay *o, Obj_ItemObj_TestPickRay **best, f32 *dist) {
    f32 v[4];
    f32 a[4];
    f32 b[4];
    f32 x, y, z, d;

    if (o->x9C != -1 && o->xA8.b0 && !o->xA8.b2 && o->xA4 == 0) {
        if (o->x88 != 0) {
            memcpy((void *)((s32)a), o->x88, 0x10);
            memcpy((void *)((s32)b), o->x88 + 0x40, 0x10);
            sceVu0InterVector(0.5f, v, a, b);
            v[3] = 1.0f;
            sceVu0ApplyMatrix(v, o, v);
        } else {
            sceVu0CopyVector((s32)v, o->pos);
        }
        sceVu0ApplyMatrix(v, D_00222850, v);
        z = v[2];
        x = v[0];
        y = v[1];
        if (!(z < 0.0f) && z <= 330.0f) {
            if (!(fabsf(x) <= 150.0f) || !(fabsf(y) <= 100.0f)) {
                return;
            }
            z = 2.0f * z + 10.0f * fabsf(x);
            d = z + 10.0f * fabsf(y);
            if (d < *dist) {
                *dist = d;
                *best = o;
            }
        }
    }
}

Obj3D *ItemObj_FindPickTarget(void) {
    Obj3D *best;
    f32 dist;
    s32 i;

    best = NULL;
    dist = 1e8f;
    for (i = 0; i < 64; i++) {
        ItemObj_TestPickRay(&item_object_bss_004AE370[0][i], &best, &dist);
        ItemObj_TestPickRay(&item_object_bss_004AE370[1][i], &best, &dist);
    }
    for (i = 0; i < 16; i++) {
        ItemObj_TestPickRay(&item_object_bss_004AC970[0][i], &best, &dist);
        ItemObj_TestPickRay(&item_object_bss_004AC970[1][i], &best, &dist);
    }
    return best;
}

static inline void upd_ItemObj_UpdateTransforms(Recd0 *n, void *m) {
    if (n->idx != -1) {
        sceVu0AddVector(&n->v70, &n->v70, m);
        {
            Ent_ItemObj_UpdateTransforms *tbl = item_object_sbss_002022B0;

            if (n != NULL && n->idx != -1) {
                if (((u64)((s64)n->fA9 << 0x3E) >> 0x3F) != 0) {
                    Mtx_Compose(n, &n->v40, &n->v50, &n->v60);
                } else {
                    Mtx tmp;
                    Ent_ItemObj_UpdateTransforms *e = &tbl[n->idx];

                    Mtx_Compose(&tmp, &e->a, &e->b, &e->c);
                    Mtx_Compose(n, &n->v40, &n->v50, &n->v60);
                    sceVu0MulMatrix(n, n, &tmp);
                }
                sceVu0AddVector(&n->m.m[3], &n->m.m[3], &n->v70);
            }
        }
    }
}

void ItemObj_UpdateTransforms(f32 *arg0) {
    s32 i;
    Recd0 *n;

    n = item_object_bss_004AE370;
    for (i = 0; i < 0x40; i++) {
        upd_ItemObj_UpdateTransforms(n, arg0);
        upd_ItemObj_UpdateTransforms(n + 0x40, arg0);
        n++;
    }
    {
        Recd0 *m = item_object_bss_004AC970;

        for (i = 0; i < 0x10; i++) {
            upd_ItemObj_UpdateTransforms(m, arg0);
            upd_ItemObj_UpdateTransforms(m + 0x10, arg0);
            m++;
        }
    }
}

void ItemObj_DrawAll(O_ItemObj_DrawAll *o, s32 (*cb)(s8 **, P), s32 chk) {
    s32 i;
    Flags8 *f;
    s8 **pp;
    s8 *q;
    s8 **h;
    s32 id;
    s8 *r;
    s8 *v;
    Vec buf;
    u8 buf2[0xA0];
    P p;

    if (o->x9C != -1 && o->xA8.f.b0) {
        if (o->xB8 != NULL) {
            Sfx_SetFlag(o->xB8, 0);
        }
        if (o->xBC != NULL) {
            Sfx_SetFlag(o->xBC, 0);
        }
        for (i = 0; i < 4; i++) {
            if (o->xC0[i / 2][i % 2] != NULL) {
                Sfx_SetFlag(o->xC0[i / 2][i % 2], 0);
            }
        }
        if (o->xA8.f.b7 && !cb(o->x84, o->x80) &&
                (chk == 0 || ItemObj_TestVisible(o->x8C, o->xAE))) {
            if (o->x8C != NULL && *o->x8C != NULL) {
                Map_UpdateTexAnim(*o->x8C);
            }
            p = o->x80;
            f = &p.s.b2;
            f->f.b4 = 0;
            if (o->xB4 < 1.0f) {
                p.s.b0.f.b4 = 1;
                f->f.b4 = 1;
            }
            if (o->xB8 != NULL) {
                Sfx_SetFlag(o->xB8, 1);
                if (o->xA8.f.b2) {
                    Sfx_SetOwnerFlag(o->xB8, 1);
                }
            }
            if (o->xBC != NULL && Player_IsCrouching()) {
                Sfx_SetFlag(o->xBC, 1);
                Sfx_SetOwnerFlag(o->xBC, 1);
            }
            for (i = 0; i < 4; i++) {
                pp = &o->xC0[i / 2][i % 2];
                if (*pp != NULL) {
                    Sfx_SetFlag(*pp, 1);
                    if (o->xA8.f.b2) {
                        Sfx_SetOwnerFlag(*pp, 1);
                    }
                }
            }
            if (o->xA8.f.b2) {
                GsPkt_SetLayer(5, 0);
                if (o->x9C / 100 == 3) {
                    f->f.b5 = 1;
                }
            }
            q = NULL;
            if (o->xA7 != -1 && o->x8C != NULL) {
                q = Map_FindSfxEntry(*o->x8C, o->xA7);
            }
            if (q != NULL) {
                Light_CopyColor(&buf, q + 0x20);
                Fog_SetReg(&buf, q + 0x10);
            } else {
                Fog_ApplyDefault();
            }
            h = o->x84;
            id = ***(s32 ***)h;
            r = (s8 *)Mdl_GetFrameData((void *)(h));
            if (o->xA8.f.b2 && o->x9C == 0x14A) {
                ((Flags8 *)(r + 0x5B8))->f.b3 = 1;
                ((Flags8 *)(r + 0x1738))->f.b3 = 1;
            }
            if (o->xA8.f.b2) {
                if (o->x8C != NULL && *o->x8C != NULL && o->xA6 != -1) {
                    v = *(s8 **)(*o->x8C + 0x188) + o->xA6 * 0xA0;
                } else {
                    v = Player_GetCameraData();
                }
            } else if (o->xA6 == -1 || o->x8C == NULL) {
                v = glow_init_bss_0030D0E0;
            } else {
                v = *(s8 **)(*o->x8C + 0x188) + o->xA6 * 0xA0;
            }
            if (o->xB4 < 1.0f) {
                memcpy((void *)((s32)buf2), v, 0xA0);
                Mtx_ScaleRotation(buf2, o->xB4);
                Mdl_DrawLit((void *)(r), (void *)(buf2), (void *)(id), (void *)(r + 0x200),
                        (s32)(0), (s32)(2), (s32)(1));
            } else {
                Mdl_DrawLitWrap(r, v, id, r + 0x200, 0, 2);
            }
            if (o->x80.s.b1.f.b7) {
                Mdl_DrawMeshes(id, *h, r, p);
            } else {
                Mdl_DrawMeshesB(id, *h, r, p);
            }
            if (o->xA8.f.b2) {
                GsPkt_EndLayer();
            }
        }
    }
}

s32 ItemObj_TestVisible(MapObjArea **a0, s16 bit) {
    s32 m;
    s16 a;
    s32 *tbl;
    MapObjArea *p;
    s32 n;
    s16 idx;
    MapObjArea *o;

    m = 0;
    n = 0;
    if (a0 == 0 || (o = *a0) == 0 || !o->x1D8.b0) {
        return 0;
    }
    if (bit == -1) {
        return 1;
    }
    tbl = o->x154;
    a = o->x8Es;
    idx = o->x8Cs;
    if (a != -2) {
        idx = a;
    }
    if (idx != -1) {
        m = tbl[idx];
    }
    if (player_sbss_002022BC && (p = *player_sbss_002022BC) && p != o && p->x8Cs != -1) {
        n = p->x154[p->x8Cs + 0x20];
    }
    if (idx == -1) {
        if (!(n & (1 << bit))) {
            return 0;
        }
    } else {
        if (!(m & (1 << bit))) {
            return 0;
        }
    }
    return 1;
}

void ItemObj_DrawPass(s32 (*arg0)(s8 **, P)) {
    s32 i;
    u8 *p;
    u8 *q;
    s32 j;
    u8 *r;
    s32 k;

    for (i = 0, p = item_object_bss_004AE370; i < 0x40; i++, p += 0xD0) {
        ItemObj_DrawAll(p, arg0, 1);
        ItemObj_DrawAll((void *)(p + 0x3400), arg0, 1);
    }
    for (j = 0, q = item_object_bss_004AC970; j < 0x10; j++, q += 0xD0) {
        ItemObj_DrawAll(q, arg0, 0);
        ItemObj_DrawAll((void *)(q + 0xD00), arg0, 0);
    }
    D_00222A50[0].b = 1;
    for (k = 0, r = item_object_spawn_bss_004AC630; k < 4; k++, r += 0xD0) {
        ItemObj_DrawAll(r, arg0, 0);
    }
    D_00222A50[0].b = 0;
    GsPkt_CloseChain();
}

s32 ItemObj_FilterOpaque(void *a, Rec4C h) {
    if (h.f) {
        return 1;
    }
    Mdl_SetLayerForMesh(a, h, 3);
    return 0;
}

s32 ItemObj_FilterTranslucent(void *a, Rec4D h) {
    if (!h.f) {
        return 1;
    }
    Mdl_SetLayerForMesh(a, *(Rec4C *)&h, 0);
    return 0;
}

void ItemObj_Draw(void) {
    ItemObj_DrawPass(ItemObj_FilterTranslucent);
    ItemObj_DrawPass(ItemObj_FilterOpaque);
    Mdl_FlushLayer();
}

void ItemObj_SetRotation(s32 o_in, s32 id) {
    O_ItemObj_SetRotation *o = (O_ItemObj_SetRotation *)o_in;
    u8 v;
    s32 w;

    if (o != NULL && (o->f.b & 1)) {
        if (o->x90 != 0) {
            v = (u8)id;
        } else {
            v = (*(***o->m)->tbl + o->x90 * 16)[id];
        }
        w = v;
        if ((***o->m)->n != 0) {
            Mdl_SetBoneRotation(*o->m, w, 1.0f, 0.0f, 0.0f);
            o->f.f.b3 = 1;
            o->f.f.b4 = 0;
            o->f.f.b5 = 0;
        }
    }
}

static inline u8 get(Node_ItemObj_SetAnim *o, s32 a1) {
    if (o->x90 != 0) {
        return a1;
    }
    return (*o->x84->a->r->q->tbl)[o->x90][a1];
}

void ItemObj_SetAnim(s32 o_in, s32 a1) {
    Node_ItemObj_SetAnim *o = (Node_ItemObj_SetAnim *)o_in;
    s32 v;
    Anim_ItemObj_SetAnim *a;

    if (o != NULL && o->xA8.f.b0) {
        v = get(o, a1);
        a = o->x84->a;
        if (a->r->q->n16 != 0) {
            Mdl_SetBoneRotation(a, v, 1.0f, 0.0f, 0.0f);
            o->xA8.f.b3 = 0;
            o->xA8.f.b4 = 1;
            o->xA8.f.b5 = 0;
        }
    }
}

void ItemObj_SpawnProjectile(s32 a0, s32 a1, s32 a2, E *e, s32 t0, s32 t1) {
    Byte64 d;
    s8 *o;

    if (t1) {
        switch (e->x8) {
        case 0:
            Attack_PlaySe(a0, a2, e, t0, t1);
            break;
        case 1:
            o = Attack_SpawnSfx(a0, 0, a1, a2, e, t0, t1);
            if (o) {
                Sfx_SetOwner(o, player_sbss_002022E4);
                if (e->xA == 0xFFFF) {
                    Player_InitAttack(&d);
                    Sfx_GetState((void *)(o), (void *)(&d));
                }
            }
            break;
        }
    }
}

void ItemObj_ResetAll(void) {
    s32 i;

    for (i = 0; i < 0x40; i++) {
        if (item_object_bss_004AE370[0][i].x9C != -1 &&
                (item_object_bss_004AE370[0][i].xA8.b & 1)) {
            Mdl_ResetBones(item_object_bss_004AE370[0][i].x84);
        }
        if (item_object_bss_004AE370[1][i].x9C != -1 &&
                (item_object_bss_004AE370[1][i].xA8.b & 1)) {
            Mdl_ResetBones(item_object_bss_004AE370[1][i].x84);
        }
    }
    for (i = 0; i < 0x10; i++) {
        if (item_object_bss_004AC970[0][i].x9C != -1 &&
                (item_object_bss_004AC970[0][i].xA8.b & 1)) {
            Mdl_ResetBones(item_object_bss_004AC970[0][i].x84);
        }
        if (item_object_bss_004AC970[1][i].x9C != -1 &&
                (item_object_bss_004AC970[1][i].xA8.b & 1)) {
            Mdl_ResetBones(item_object_bss_004AC970[1][i].x84);
        }
    }
    for (i = 0; i < 4; i++) {
        if (item_object_spawn_bss_004AC630[i].x9C != -1 &&
                (item_object_spawn_bss_004AC630[i].xA8.b & 1)) {
            Mdl_ResetBones(item_object_spawn_bss_004AC630[i].x84);
        }
    }
}

static inline void upd_ItemObj_Animate(Obj3D *n) {
    ItemDefinition *tbl = item_object_sbss_002022B0;

    if (n != NULL && n->x9C != -1) {
        if (n->xA9.f.b1) {
            Mtx_Compose(n, &n->x40, &n->x50, &n->x60);
        } else {
            Mtx tmp;
            ItemDefinition *e = &tbl[n->x9C];

            Mtx_Compose(&tmp, (Vec *)((s8 *)e + 0x60), (Vec *)((s8 *)e + 0x70),
                    (Vec *)((s8 *)e + 0x80));
            Mtx_Compose(n, &n->x40, &n->x50, &n->x60);
            sceVu0MulMatrix(n, n, &tmp);
        }
        sceVu0AddVector(&n->m.m[3], &n->m.m[3], &n->x70);
    }
}

static inline ItemDefinition *ent_ItemObj_OffsetAll(s16 i) {
    if (item_object_sbss_002022B0 != NULL && i > 0 && i < 0x400) {
        return &item_object_sbss_002022B0[i];
    }
    return NULL;
}

void ItemObj_Animate(Node_ItemObj_Animate *o0, f32 dt) {
    s32 i;
    MdlInst *a;
    Node_ItemObj_Animate *o;
    Ent_ItemObj_Animate *en;
    R_ItemObj_Animate *r;
    s32 played;
    Vec e[2];
    Vec d;
    Vec c;
    f32 len;
    s8 *s;

    o = o0;
    played = 0;
    if (o->idx == -1) {
        return;
    }
    if (!o->xA8.f.b0) {
        return;
    }
    a = o->x84->a;
    r = ((R_ItemObj_Animate *)a->res);
    if (r == NULL || r->q == NULL) {
        return;
    }
    if (o->xA4) {
        o->xA4--;
    }
    en = ent_ItemObj_OffsetAll(o->idx);
    if (r->q->motionCount != 0 && (o->xA8.f.b3 || o->xA8.f.b4)) {
        len = Mdl_GetMotionLength(r->q, a->motion);
        a->prevFrame = a->frame;
        if (!o->xA8.f.b5) {
            a->frame = a->frame + dt * a->x14;
        }
        played = 1;
        if (o->xA8.f.b3) {
            if (a->frame > len) {
                a->frame = a->frame - len;
            }
        } else {
            if (o->xA8.f.b5) {
                o->xA8.f.b4 = 0;
            }
            if (a->frame > len) {
                a->frame = len;
                o->xA8.f.b5 = 1;
            }
        }
        Mdl_AnimateWrap(a, a->motion, a->frame);
    }
    if (o->xA8.f.b6) {
        o->xA0 += 50.0f * dt;
        o->v40.y = o->v40.y + o->xA0;
        if (o->v40.y > o->xB0) {
            o->v40.y = o->xB0 - 1.0f;
            o->xA8.f.b6 = 0;
        }
        if (o->v40.y > 29000.0f) {
            o->v40.y = 29000.0f;
            o->xA8.f.b6 = 0;
        }
        upd_ItemObj_Animate(o);
    }
    if (!o->xA9.f.b0) {
        Mdl_UpdateBoneMatricesCur(o->x84->a, o);
    }
    if (played && o->xA8.f.b7) {
        D_002022A4 = o;
        Mdl_RunMotionEvents(a, a->motion, a->frame, a->prevFrame, ItemObj_SpawnProjectile);
    }
    if (o->xB8) {
        if (o->x88) {
            sceVu0CopyVector((s32)&d, o->x88 + 0x60);
            sceVu0CopyVector((s32)&c, o->x88 + 0x70);
            Seg_Init(e, &d, &c, d.w);
            Sfx_SetColor(o->xB8, e);
        }
        Sfx_SetTransform((void *)o->xB8, o);
    }
    if (o->xBC) {
        if (en->x52 > -1 && en->x52 < r->q->meshCount) {
            s = (s8 *)Mdl_GetFrameData((void *)(o->x84));
            Sfx_SetTransform((void *)o->xBC, s + (en->x52 + 1) * 0x140 + 0xC0);
        } else {
            Sfx_SetTransform((void *)o->xBC, o);
        }
    }
    for (i = 0; i < 4; i++) {
        s8 *k;
        s32 h = i / 2;
        s32 l = i % 2;
        s32 *p = &o->xC0[h][l];

        if (*p) {
            k = &en->x5C[h][l];
            if (*k > -1 && *k < r->q->meshCount) {
                s = (s8 *)Mdl_GetFrameData((void *)(o->x84));
                Sfx_SetTransform((void *)(*p), s + (*k + 1) * 0x140 + 0xC0);
            } else {
                Sfx_SetTransform((void *)(*p), o);
            }
        }
    }
}

void ItemObj_UpdateAll(f32 arg0) {
    s32 i;

    for (i = 0; i < 0x40; i++) {
        ItemObj_Animate(&item_object_bss_004AE370[0][i], arg0);
        ItemObj_Animate(&item_object_bss_004AE370[1][i], arg0);
    }
    for (i = 0; i < 0x10; i++) {
        ItemObj_Animate(&item_object_bss_004AC970[0][i], arg0);
        ItemObj_Animate(&item_object_bss_004AC970[1][i], arg0);
    }
    for (i = 0; i < 4; i++) {
        ItemObj_Animate(&item_object_spawn_bss_004AC630[i], arg0);
    }
    for (i = 0; i < 0x10; i++) {
        if (item_object_bss_004AC970[0][i].x9C != -1 &&
                !(item_object_bss_004AC970[0][i].x40.y < 29000.0f)) {
            ItemObj_Free((void *)(&item_object_bss_004AC970[0][i]));
            ItemObj_SaveState();
        }
        if (item_object_bss_004AC970[1][i].x9C != -1 &&
                !(item_object_bss_004AC970[1][i].x40.y < 29000.0f)) {
            ItemObj_Free((void *)(&item_object_bss_004AC970[1][i]));
            ItemObj_SaveState();
        }
    }
    ItemObj_SaveState();
}

void ItemObj_GetScale(Obj3D *n, Vec *out) {
    Ent_ItemObj_GetScale *tbl = item_object_sbss_002022B0;

    out->x = out->y = out->z = 1.0f;
    out->w = 0.0f;
    if (n != NULL && n->x9C != -1) {
        if (n->xA9.f.b1) {
            sceVu0CopyVector((s32)out, &n->x60);
            return;
        }
        sceVu0CopyVector((s32)out, (&tbl[n->x9C].s));
        sceVu0MulVector(out, out, &n->x60);
    }
}

void ItemObj_GetMatrix(s8 *n_in, s8 *out_in) {
    Recd0 *n = (Recd0 *)n_in;
    Mtx *out = (Mtx *)out_in;
    Ent_ItemObj_GetMatrix *tbl = item_object_sbss_002022B0;

    if (n != NULL && n->idx != -1) {
        if (((u64)((s64)n->fA9 << 0x3E) >> 0x3F) != 0) {
            Mtx_Compose(out, &n->v40, &n->v50, &n->v60);
        } else {
            Mtx tmp;
            Ent_ItemObj_GetMatrix *e = &tbl[n->idx];

            Mtx_Compose(&tmp, &e->a, &e->b, &e->c);
            Mtx_Compose(out, &n->v40, &n->v50, &n->v60);
            sceVu0MulMatrix(out, out, &tmp);
        }
        sceVu0AddVector(&out->m[3], &out->m[3], &n->v70);
    }
}

/* the FOURCC literal lives in .rodata */
#define DATA(h) ((u8 *)((s32)(h) + 0x10) + (((h)->c + 15) & ~15))

static inline void fix(Obj3D *o) {
    Ch *c;

    if (o->x9C != -1 && o->xA8.f.b0) {
        o->x88 = 0;
        c = (Ch *)Node_FindById((Node *)(*((s32 **)***(s32 ****)o->x84)[4]),
                (s32)("CAPS"[0] | ("CAPS"[1] << 8) | ("CAPS"[2] << 16) | ("CAPS"[3] << 24)));
        if (c != NULL) {
            o->x88 = (s32)DATA((H_ItemObj_BindCaps *)((s32)c + 0x10));
        }
    }
}

void ItemObj_BindCaps(void) {
    s32 i;

    for (i = 0; i < 0x40; i++) {
        fix(&item_object_bss_004AE370[0][i]);
        fix(&item_object_bss_004AE370[1][i]);
    }
    for (i = 0; i < 0x10; i++) {
        fix(&item_object_bss_004AC970[0][i]);
        fix(&item_object_bss_004AC970[1][i]);
    }
    for (i = 0; i < 4; i++) {
        fix(&item_object_spawn_bss_004AC630[i]);
    }
}

void ItemObj_DropToGround(MapObjArea **arg0_in, s32 obj_in, MapObjArea *unused2) {
    s32 arg0 = (s32)arg0_in;
    Obj_ItemObj_DropToGround *obj = (Obj_ItemObj_DropToGround *)obj_in;
    Res res;
    Ray ray;
    s32 i;
    s32 side;

    side = 0;
    if (obj == 0) {
        return;
    }
    if (obj->x9C == -1) {
        return;
    }
    sceVu0CopyVector((s32)ray.p0, obj->pos);
    ray.p0[3] = 1.0f;
    sceVu0CopyVector((s32)ray.p1, obj->pos);
    ray.p1[3] = 1.0f;
    ray.p1[1] += 60000.0f;
    memset(&res, 0, 0x40);
    if (arg0 == (&map_sbss_00201E80)[2]) {
        side = 0;
    }
    if (arg0 == (&map_sbss_00201E80)[3]) {
        side = 1;
    }
    for (i = 0; i < 2; i++) {
        s32 *p = ((s32 **)(&map_sbss_00201E80 + 2))[side];

        if (p != 0) {
            MapColl_RayVsObjects(
                    (void *)(*p), (void *)(&res), (void *)(&ray), (void *)(6), (s32)(3));
            if (res.hit != 0) {
                break;
            }
        }
        side = !side;
    }
    if (res.hit != 0) {
        obj->xB0 = res.x4 - obj->x74;
    } else {
        obj->xB0 = 50000.0f;
    }
    obj->xA8.v = 1;
}

s32 ItemObj_FindGround(s32 arg0, f32 *pos, f32 *out) {
    Res res;
    Ray ray;
    s32 i;
    s32 side;

    side = 0;
    sceVu0CopyVector((s32)ray.p0, pos);
    ray.p0[3] = 1.0f;
    sceVu0CopyVector((s32)ray.p1, ray.p0);
    ray.p1[1] += 60000.0f;
    memset(&res, 0, 0x40);
    if (arg0 == (&map_sbss_00201E80)[2]) {
        side = 0;
    }
    if (arg0 == (&map_sbss_00201E80)[3]) {
        side = 1;
    }
    for (i = 0; i < 2; i++) {
        s32 *p = ((s32 **)(&map_sbss_00201E80 + 2))[side];

        if (p != 0) {
            MapColl_RayVsObjects(
                    (void *)(*p), (void *)(&res), (void *)(&ray), (void *)(6), (s32)(3));
            if (res.hit != 0) {
                *out = res.x4;
                return 1;
            }
        }
        side = !side;
    }
    return 0;
}

Obj3D *ItemObj_AllocSlot(s16 id, u8 side) {
    s32 k;
    Ent_ItemObj_AllocSlot *ents;
    s32 i;
    s32 m;

    ents = item_object_sbss_002022B0;
    for (i = 0; i < 16; i++) {
        if (item_object_bss_004AC970[side][i].x9C == -1) {
            return &item_object_bss_004AC970[side][i];
        }
    }
    for (k = 0; k < ents[id].x8; k++) {
        for (i = 0; i < 16; i++) {
            if (ents[item_object_spawn_bss_004AC5A0.t[side][i]->x9C].x8 <= k) {
                ItemObj_Free(
                        (void *)(*(Obj3D *volatile *)&item_object_spawn_bss_004AC5A0.t[side][i]));
                for (m = 0; m < 16; m++) {
                    if (item_object_bss_004AC970[side][m].x9C == -1) {
                        return &item_object_bss_004AC970[side][m];
                    }
                }
            }
        }
    }
    return 0;
}
