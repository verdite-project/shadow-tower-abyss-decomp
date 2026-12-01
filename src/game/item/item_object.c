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
    u8 pad[0x14];
    s32 x14;
    Flags8 f18;
} A;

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
    Anim *a;
} M84;

typedef union {
    f32 f;
    struct {
        Flags8 b0;
        Flags8 b1;
        Flags8 b2;
        u8 b3;
    } s;
} P;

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
    MdlInst *a;
} M84_ItemObj_Animate;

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
    u8 pad[8];
    Obj3D *t[2][16];
} Tbl;

extern A *item_object_sbss_00202290;
extern Obj3D *item_object_sbss_00202288;
extern s32 *item_object_bss_004B4B80[];
extern F3b D_00222A54[];
extern s8 load_buf_00270F40[];
extern s32 item_object_bss_004B4B78[];
extern s32 item_object_bss_004B4B7C[];
extern s8 glow_init_bss_0030D0E0[];
extern MapObjArea **player_sbss_002022BC;
extern BF D_00222A50[];
extern Obj3D *D_002022A4;
extern s32 map_sbss_00201E80;
extern Tbl item_object_spawn_bss_004AC5A0;

void *ItemMdl_NextRequest(void);
void ItemMdl_Spawn(Obj3D *o, s32 *a1);
s32 ItemObj_TestVisible(MapObjArea **a0, s16 bit);
void Pool_Free(A *, Obj3D *);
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
void sceVu0MulVector(Vec *, Vec *, Vec *);
Obj3D *Node_FindById(Obj3D *, s32);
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
    Obj3D *b;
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
    if (!item_object_sbss_00202288->unk_A8.f.b1) {
        c = item_object_sbss_00202288->pool == 2 && item_object_sbss_00202288->item_id >= 800;
        k = item_object_sbss_00202288->item_id;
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
        item_object_sbss_00202288->unk_A8.f.b1 = 1;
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
        b->tex_anim = Tex_FindAnim(*item_object_bss_004B4B84[0]);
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
    Obj3D *o;
    s32 i;

    for (i = 0, o = item_object_spawn_bss_004AC630; i < 4; i++, o++) {
        if (o->item_id != -1 && !o->unk_A8.f.b0 && !o->unk_A8.f.b1) {
            return o;
        }
    }
    for (i = 0, o = item_object_bss_004AC970[0]; i < 16; i++, o++) {
        if (o->item_id != -1 && !o->unk_A8.f.b0 && !o->unk_A8.f.b1) {
            return o;
        }
    }
    for (i = 0, o = item_object_bss_004AC970[1]; i < 16; i++, o++) {
        if (o->item_id != -1 && !o->unk_A8.f.b0 && !o->unk_A8.f.b1) {
            return o;
        }
    }
    for (i = 0, o = item_object_bss_004AE370[0]; i < 64; i++, o++) {
        if (o->item_id != -1 && !o->unk_A8.f.b0 && !o->unk_A8.f.b1) {
            return o;
        }
    }
    for (i = 0, o = item_object_bss_004AE370[1]; i < 64; i++, o++) {
        if (o->item_id != -1 && !o->unk_A8.f.b0 && !o->unk_A8.f.b1) {
            return o;
        }
    }
    return NULL;
}

static inline ItemDefinition *ent_ItemMdl_Update(s16 i) {
    if (item_object_sbss_002022B0 != NULL && i > 0 && i < 0x400) {
        return &item_object_sbss_002022B0[i];
    }
    return NULL;
}

void ItemMdl_Spawn(Obj3D *o, s32 *a1) {
    s8 *s;
    s32 k;
    s32 j;
    ItemDefinition *e;
    s32 save;
    s32 i;

    e = ent_ItemMdl_Update(o->item_id);
    o->mdl = (M84 *)Mdl_CreateInstance(
            (s32 *)(item_object_sbss_002022A0), (MdlRes **)((s32)a1), (s32)(-1), (s32)(-1));
    (*o->mdl)->x24.f.b2 = 0;
    save = sfx_all_sbss_00201F2C;
    for (i = 0; i < 2; i++) {
        sfx_all_sbss_00201F2C = i;
        Mdl_UpdateBoneMatricesCur(*o->mdl, o);
    }
    sfx_all_sbss_00201F2C = save;
    o->unk_A8.f.b1 = 0;
    o->unk_A8.f.b0 = 1;
    o->unk_A8.f.b7 = 1;
    o->unk_A9.f.b0 = 0;
    if (e->sfx && Sfx_IsLoaded(e->sfx)) {
        s = (s8 *)Sfx_Spawn(e->sfx, 0, 0, 0);
        if (s) {
            Sfx_SetTransform(s, o);
        }
        o->sfx = s;
    }
    if (e->category == 2 && e->weapon_ex.sfx && Sfx_IsLoaded(e->weapon_ex.sfx)) {
        s = (s8 *)Sfx_Spawn(e->weapon_ex.sfx, 1, 0, 0);
        if (s) {
            Sfx_SetTransform(s, o);
        }
        o->sfx_weapon = s;
    }
    if (e->category == 1) {
        for (k = 0; k < 2; k++) {
            if (e->armour_ex.sfx[k]) {
                for (j = 0; j < 2; j++) {
                    if (!(e->armour_ex.sfx_mesh[k][j] <= -1) && Sfx_IsLoaded(e->armour_ex.sfx[k])) {
                        s = (s8 *)Sfx_Spawn(e->armour_ex.sfx[k], 1, 0, 0);
                        if (s) {
                            Sfx_SetTransform(s, o);
                        }
                        o->sfx_armour[k][j] = s;
                    }
                }
            }
        }
    }
}

static inline void update(Obj3D *o) {
    f32 tmp[16];
    ItemDefinition *bones = item_object_sbss_002022B0;

    if (o != NULL && o->item_id != -1) {
        if (o->unk_A9.f.b1) {
            Mtx_Compose(o, &o->pos, &o->rot, &o->scale);
        } else {
            ItemDefinition *b = &bones[o->item_id];

            Mtx_Compose(tmp, &b->model_pos, &b->model_rot, &b->model_scale);
            Mtx_Compose(o, &o->pos, &o->rot, &o->scale);
            sceVu0MulMatrix(o, o, tmp);
        }
        sceVu0AddVector(&o->m.m[3], &o->m.m[3], &o->offset);
    }
}

s32 ItemMdl_SetTransform(s32 key, u16 arg1_in, Vec *arg2_in) {
    s32 arg1 = (s32)arg1_in;
    s32 arg2 = (s32)arg2_in;
    u32 id = arg1 & 0xFFFF;
    s32 j, i;
    Obj3D *o;
    Obj3D *row;

    if (id == 0) {
        return 0;
    }
    for (i = 0, row = item_object_bss_004AE370[0]; i < 2; i++, row += 64) {
        for (o = row, j = 0; j < 64; j++, o++) {
            if (o->pool == 0 && o->unk_A9.f.b2 == 0 && o->area != NULL && *o->area != NULL &&
                    o->item_id != -1 && (*o->area)->id == key && o->unk_AA == id) {
                sceVu0SubVector(&o->pos, arg2, &o->offset, id);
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
            if (p->pool == 0 && p->unk_A9.f.b2 == 0 && p->area != NULL && *p->area != NULL &&
                    p->item_id != -1 && (*p->area)->id == arg0 && p->unk_AA == arg1) {
                sceVu0AddVector((void *)arg2, &p->pos, &p->offset);
                return 1;
            }
        }
    }
    return 0;
}

void ItemObj_TestPickRay(Obj3D *o, Obj3D **best, f32 *dist) {
    f32 v[4];
    f32 a[4];
    f32 b[4];
    f32 x, y, z, d;

    if (o->item_id != -1 && o->unk_A8.f.b0 && !o->unk_A8.f.b2 && o->unk_A4 == 0) {
        if (o->unk_88 != 0) {
            memcpy((void *)((s32)a), o->unk_88, 0x10);
            memcpy((void *)((s32)b), o->unk_88 + 0x40, 0x10);
            sceVu0InterVector(0.5f, v, a, b);
            v[3] = 1.0f;
            sceVu0ApplyMatrix(v, o, v);
        } else {
            sceVu0CopyVector((s32)v, &o->m.m[3]);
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

static inline void upd_ItemObj_UpdateTransforms(Obj3D *n, void *m) {
    if (n->item_id != -1) {
        sceVu0AddVector(&n->offset, &n->offset, m);
        {
            ItemDefinition *tbl = item_object_sbss_002022B0;

            if (n != NULL && n->item_id != -1) {
                if (((u64)((s64)n->unk_A9.b << 0x3E) >> 0x3F) != 0) {
                    Mtx_Compose(n, &n->pos, &n->rot, &n->scale);
                } else {
                    Mtx tmp;
                    ItemDefinition *e = &tbl[n->item_id];

                    Mtx_Compose(&tmp, &e->model_pos, &e->model_rot, &e->model_scale);
                    Mtx_Compose(n, &n->pos, &n->rot, &n->scale);
                    sceVu0MulMatrix(n, n, &tmp);
                }
                sceVu0AddVector(&n->m.m[3], &n->m.m[3], &n->offset);
            }
        }
    }
}

void ItemObj_UpdateTransforms(f32 *arg0) {
    s32 i;
    Obj3D *n;

    n = item_object_bss_004AE370;
    for (i = 0; i < 0x40; i++) {
        upd_ItemObj_UpdateTransforms(n, arg0);
        upd_ItemObj_UpdateTransforms(n + 0x40, arg0);
        n++;
    }
    {
        Obj3D *m = item_object_bss_004AC970;

        for (i = 0; i < 0x10; i++) {
            upd_ItemObj_UpdateTransforms(m, arg0);
            upd_ItemObj_UpdateTransforms(m + 0x10, arg0);
            m++;
        }
    }
}

void ItemObj_DrawAll(Obj3D *o, s32 (*cb)(MdlInst **, P), s32 chk) {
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

    if (o->item_id != -1 && o->unk_A8.f.b0) {
        if (o->sfx != NULL) {
            Sfx_SetFlag(o->sfx, 0);
        }
        if (o->sfx_weapon != NULL) {
            Sfx_SetFlag(o->sfx_weapon, 0);
        }
        for (i = 0; i < 4; i++) {
            if (o->sfx_armour[i / 2][i % 2] != NULL) {
                Sfx_SetFlag(o->sfx_armour[i / 2][i % 2], 0);
            }
        }
        if (o->unk_A8.f.b7 && !cb(o->mdl, *(P *)&o->draw_mode) &&
                (chk == 0 || ItemObj_TestVisible(o->area, o->unk_AE))) {
            if (o->area != NULL && *o->area != NULL) {
                Map_UpdateTexAnim(*o->area);
            }
            p = *(P *)&o->draw_mode;
            f = &p.s.b2;
            f->f.b4 = 0;
            if (o->alpha < 1.0f) {
                p.s.b0.f.b4 = 1;
                f->f.b4 = 1;
            }
            if (o->sfx != NULL) {
                Sfx_SetFlag(o->sfx, 1);
                if (o->unk_A8.f.b2) {
                    Sfx_SetOwnerFlag(o->sfx, 1);
                }
            }
            if (o->sfx_weapon != NULL && Player_IsCrouching()) {
                Sfx_SetFlag(o->sfx_weapon, 1);
                Sfx_SetOwnerFlag(o->sfx_weapon, 1);
            }
            for (i = 0; i < 4; i++) {
                pp = &o->sfx_armour[i / 2][i % 2];
                if (*pp != NULL) {
                    Sfx_SetFlag(*pp, 1);
                    if (o->unk_A8.f.b2) {
                        Sfx_SetOwnerFlag(*pp, 1);
                    }
                }
            }
            if (o->unk_A8.f.b2) {
                GsPkt_SetLayer(5, 0);
                if (o->item_id / 100 == 3) {
                    f->f.b5 = 1;
                }
            }
            q = NULL;
            if (o->unk_A7 != -1 && o->area != NULL) {
                q = Map_FindSfxEntry(*o->area, o->unk_A7);
            }
            if (q != NULL) {
                Light_CopyColor(&buf, q + 0x20);
                Fog_SetReg(&buf, q + 0x10);
            } else {
                Fog_ApplyDefault();
            }
            h = o->mdl;
            id = ***(s32 ***)h;
            r = (s8 *)Mdl_GetFrameData((void *)(h));
            if (o->unk_A8.f.b2 && o->item_id == 0x14A) {
                ((Flags8 *)(r + 0x5B8))->f.b3 = 1;
                ((Flags8 *)(r + 0x1738))->f.b3 = 1;
            }
            if (o->unk_A8.f.b2) {
                if (o->area != NULL && *o->area != NULL && o->unk_A6 != -1) {
                    v = (*o->area)->x188 + o->unk_A6 * 0xA0;
                } else {
                    v = Player_GetCameraData();
                }
            } else if (o->unk_A6 == -1 || o->area == NULL) {
                v = glow_init_bss_0030D0E0;
            } else {
                v = (*o->area)->x188 + o->unk_A6 * 0xA0;
            }
            if (o->alpha < 1.0f) {
                memcpy((void *)((s32)buf2), v, 0xA0);
                Mtx_ScaleRotation(buf2, o->alpha);
                Mdl_DrawLit((void *)(r), (void *)(buf2), (void *)(id), (void *)(r + 0x200),
                        (s32)(0), (s32)(2), (s32)(1));
            } else {
                Mdl_DrawLitWrap(r, v, id, r + 0x200, 0, 2);
            }
            if (((P *)&o->draw_mode)->s.b1.f.b7) {
                Mdl_DrawMeshes(id, *h, r, p);
            } else {
                Mdl_DrawMeshesB(id, *h, r, p);
            }
            if (o->unk_A8.f.b2) {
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

void ItemObj_DrawPass(s32 (*arg0)(MdlInst **, P)) {
    s32 i;

    for (i = 0; i < 64; i++) {
        ItemObj_DrawAll(&item_object_bss_004AE370[0][i], arg0, 1);
        ItemObj_DrawAll(&item_object_bss_004AE370[1][i], arg0, 1);
    }
    for (i = 0; i < 16; i++) {
        ItemObj_DrawAll(&item_object_bss_004AC970[0][i], arg0, 0);
        ItemObj_DrawAll(&item_object_bss_004AC970[1][i], arg0, 0);
    }
    D_00222A50[0].b = 1;
    for (i = 0; i < 4; i++) {
        ItemObj_DrawAll(&item_object_spawn_bss_004AC630[i], arg0, 0);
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
        if (item_object_bss_004AE370[0][i].item_id != -1 &&
                (item_object_bss_004AE370[0][i].unk_A8.b & 1)) {
            Mdl_ResetBones(item_object_bss_004AE370[0][i].mdl);
        }
        if (item_object_bss_004AE370[1][i].item_id != -1 &&
                (item_object_bss_004AE370[1][i].unk_A8.b & 1)) {
            Mdl_ResetBones(item_object_bss_004AE370[1][i].mdl);
        }
    }
    for (i = 0; i < 0x10; i++) {
        if (item_object_bss_004AC970[0][i].item_id != -1 &&
                (item_object_bss_004AC970[0][i].unk_A8.b & 1)) {
            Mdl_ResetBones(item_object_bss_004AC970[0][i].mdl);
        }
        if (item_object_bss_004AC970[1][i].item_id != -1 &&
                (item_object_bss_004AC970[1][i].unk_A8.b & 1)) {
            Mdl_ResetBones(item_object_bss_004AC970[1][i].mdl);
        }
    }
    for (i = 0; i < 4; i++) {
        if (item_object_spawn_bss_004AC630[i].item_id != -1 &&
                (item_object_spawn_bss_004AC630[i].unk_A8.b & 1)) {
            Mdl_ResetBones(item_object_spawn_bss_004AC630[i].mdl);
        }
    }
}

static inline void upd_ItemObj_Animate(Obj3D *n) {
    ItemDefinition *tbl = item_object_sbss_002022B0;

    if (n != NULL && n->item_id != -1) {
        if (n->unk_A9.f.b1) {
            Mtx_Compose(n, &n->pos, &n->rot, &n->scale);
        } else {
            Mtx tmp;
            ItemDefinition *e = &tbl[n->item_id];

            Mtx_Compose(&tmp, &e->model_pos, &e->model_rot, &e->model_scale);
            Mtx_Compose(n, &n->pos, &n->rot, &n->scale);
            sceVu0MulMatrix(n, n, &tmp);
        }
        sceVu0AddVector(&n->m.m[3], &n->m.m[3], &n->offset);
    }
}

static inline ItemDefinition *ent_ItemObj_OffsetAll(s16 i) {
    if (item_object_sbss_002022B0 != NULL && i > 0 && i < 0x400) {
        return &item_object_sbss_002022B0[i];
    }
    return NULL;
}

void ItemObj_Animate(Obj3D *o0, f32 dt) {
    s32 i;
    MdlInst *a;
    Obj3D *o;
    ItemDefinition *en;
    R_ItemObj_Animate *r;
    s32 played;
    Vec e[2];
    Vec d;
    Vec c;
    f32 len;
    s8 *s;

    o = o0;
    played = 0;
    if (o->item_id == -1) {
        return;
    }
    if (!o->unk_A8.f.b0) {
        return;
    }
    a = *o->mdl;
    r = ((R_ItemObj_Animate *)a->res);
    if (r == NULL || r->q == NULL) {
        return;
    }
    if (o->unk_A4) {
        o->unk_A4--;
    }
    en = ent_ItemObj_OffsetAll(o->item_id);
    if (r->q->motionCount != 0 && (o->unk_A8.f.b3 || o->unk_A8.f.b4)) {
        len = Mdl_GetMotionLength(r->q, a->motion);
        a->prevFrame = a->frame;
        if (!o->unk_A8.f.b5) {
            a->frame = a->frame + dt * a->x14;
        }
        played = 1;
        if (o->unk_A8.f.b3) {
            if (a->frame > len) {
                a->frame = a->frame - len;
            }
        } else {
            if (o->unk_A8.f.b5) {
                o->unk_A8.f.b4 = 0;
            }
            if (a->frame > len) {
                a->frame = len;
                o->unk_A8.f.b5 = 1;
            }
        }
        Mdl_AnimateWrap(a, a->motion, a->frame);
    }
    if (o->unk_A8.f.b6) {
        o->unk_A0 += 50.0f * dt;
        o->pos.y = o->pos.y + o->unk_A0;
        if (o->pos.y > o->unk_B0) {
            o->pos.y = o->unk_B0 - 1.0f;
            o->unk_A8.f.b6 = 0;
        }
        if (o->pos.y > 29000.0f) {
            o->pos.y = 29000.0f;
            o->unk_A8.f.b6 = 0;
        }
        upd_ItemObj_Animate(o);
    }
    if (!o->unk_A9.f.b0) {
        Mdl_UpdateBoneMatricesCur(*o->mdl, o);
    }
    if (played && o->unk_A8.f.b7) {
        D_002022A4 = o;
        Mdl_RunMotionEvents(a, a->motion, a->frame, a->prevFrame, ItemObj_SpawnProjectile);
    }
    if (o->sfx) {
        if (o->unk_88) {
            sceVu0CopyVector((s32)&d, o->unk_88 + 0x60);
            sceVu0CopyVector((s32)&c, o->unk_88 + 0x70);
            Seg_Init(e, &d, &c, d.w);
            Sfx_SetColor((s32)o->sfx, e);
        }
        Sfx_SetTransform((void *)o->sfx, o);
    }
    if (o->sfx_weapon) {
        if (en->weapon_ex.sfx_mesh > -1 && en->weapon_ex.sfx_mesh < r->q->meshCount) {
            s = (s8 *)Mdl_GetFrameData((void *)(o->mdl));
            Sfx_SetTransform(
                    (void *)o->sfx_weapon, s + (en->weapon_ex.sfx_mesh + 1) * 0x140 + 0xC0);
        } else {
            Sfx_SetTransform((void *)o->sfx_weapon, o);
        }
    }
    for (i = 0; i < 4; i++) {
        s8 *k;
        s32 h = i / 2;
        s32 l = i % 2;
        s32 *p = &o->sfx_armour[h][l];

        if (*p) {
            k = &en->armour_ex.sfx_mesh[h][l];
            if (*k > -1 && *k < r->q->meshCount) {
                s = (s8 *)Mdl_GetFrameData((void *)(o->mdl));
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
        if (item_object_bss_004AC970[0][i].item_id != -1 &&
                !(item_object_bss_004AC970[0][i].pos.y < 29000.0f)) {
            ItemObj_Free((void *)(&item_object_bss_004AC970[0][i]));
            ItemObj_SaveState();
        }
        if (item_object_bss_004AC970[1][i].item_id != -1 &&
                !(item_object_bss_004AC970[1][i].pos.y < 29000.0f)) {
            ItemObj_Free((void *)(&item_object_bss_004AC970[1][i]));
            ItemObj_SaveState();
        }
    }
    ItemObj_SaveState();
}

void ItemObj_GetScale(Obj3D *n, Vec *out) {
    ItemDefinition *tbl = item_object_sbss_002022B0;

    out->x = out->y = out->z = 1.0f;
    out->w = 0.0f;
    if (n != NULL && n->item_id != -1) {
        if (n->unk_A9.f.b1) {
            sceVu0CopyVector((s32)out, &n->scale);
            return;
        }
        sceVu0CopyVector((s32)out, (&tbl[n->item_id].model_scale));
        sceVu0MulVector(out, out, &n->scale);
    }
}

void ItemObj_GetMatrix(Obj3D *n, Mtx *out) {
    ItemDefinition *tbl = item_object_sbss_002022B0;

    if (n != NULL && n->item_id != -1) {
        if (((u64)((s64)n->unk_A9.b << 0x3E) >> 0x3F) != 0) {
            Mtx_Compose(out, &n->pos, &n->rot, &n->scale);
        } else {
            Mtx tmp;
            ItemDefinition *e = &tbl[n->item_id];

            Mtx_Compose(&tmp, &e->model_pos, &e->model_rot, &e->model_scale);
            Mtx_Compose(out, &n->pos, &n->rot, &n->scale);
            sceVu0MulMatrix(out, out, &tmp);
        }
        sceVu0AddVector(&out->m[3], &out->m[3], &n->offset);
    }
}

/* the FOURCC literal lives in .rodata */
#define DATA(h) ((u8 *)((s32)(h) + 0x10) + (((h)->c + 15) & ~15))

static inline void fix(Obj3D *o) {
    Ch *c;

    if (o->item_id != -1 && o->unk_A8.f.b0) {
        o->unk_88 = 0;
        c = (Ch *)Node_FindById((Obj3D *)(*((s32 **)***(s32 ****)o->mdl)[4]),
                (s32)("CAPS"[0] | ("CAPS"[1] << 8) | ("CAPS"[2] << 16) | ("CAPS"[3] << 24)));
        if (c != NULL) {
            o->unk_88 = (s8 *)DATA((H_ItemObj_BindCaps *)((s32)c + 0x10));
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
    Obj3D *obj = (Obj3D *)obj_in;
    Res res;
    Ray ray;
    s32 i;
    s32 side;

    side = 0;
    if (obj == 0) {
        return;
    }
    if (obj->item_id == -1) {
        return;
    }
    sceVu0CopyVector((s32)ray.p0, &obj->m.m[3]);
    ray.p0[3] = 1.0f;
    sceVu0CopyVector((s32)ray.p1, &obj->m.m[3]);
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
        obj->unk_B0 = res.x4 - obj->offset.y;
    } else {
        obj->unk_B0 = 50000.0f;
    }
    obj->unk_A8.f.b6 = 1;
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
    ItemDefinition *ents;
    s32 i;
    s32 m;

    ents = item_object_sbss_002022B0;
    for (i = 0; i < 16; i++) {
        if (item_object_bss_004AC970[side][i].item_id == -1) {
            return &item_object_bss_004AC970[side][i];
        }
    }
    for (k = 0; k < ents[id].unk_08; k++) {
        for (i = 0; i < 16; i++) {
            if (ents[item_object_spawn_bss_004AC5A0.t[side][i]->item_id].unk_08 <= k) {
                ItemObj_Free(
                        (void *)(*(Obj3D *volatile *)&item_object_spawn_bss_004AC5A0.t[side][i]));
                for (m = 0; m < 16; m++) {
                    if (item_object_bss_004AC970[side][m].item_id == -1) {
                        return &item_object_bss_004AC970[side][m];
                    }
                }
            }
        }
    }
    return 0;
}
