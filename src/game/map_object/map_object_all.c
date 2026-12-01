#include "m2c.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/collision.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "game/map.h"
#include "game/math.h"
#include "game/save.h"
#include "game/player.h"

typedef struct {
    u8 st : 2;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
} F50;

typedef struct {
    u8 b0 : 1;
    u8 c : 2;
    u8 r : 5;
} F51;

typedef Bits8 BF8;

typedef struct {
    u8 v : 2;
} BF50;

typedef struct {
    u8 p : 1;
    u8 v : 2;
} BF51;

typedef struct {
    u8 p : 2;
    u8 v : 2;
} BF24;

/* a view of MapObjArea, not merged */
typedef struct C_MapObj_SpawnContainedItem C_MapObj_SpawnContainedItem;

typedef struct {
    u8 pad0[0x10];
    s32 x10;
} C10;

extern MapObjArea *map_object_all_sbss_002022D4;
extern MapObjArea **map_sbss_00201E80[2];

void MapObj_InitAnim(s8 *p, u32 i);
void MapObj_SpawnContainedItem(C_MapObj_SpawnContainedItem *c, s32 f, s32 id, void *m, s32 lift);
void MapObj_CheckProximity(MapObjEntry *, s32 *, s32, s32);
void Trap_SetState(f32, f32, MapObjArea *, s32);
void Trap_UpdateIdle(MapObjArea *, s32, f32, f32);
void Trap_Update(MapObjArea *, s32, f32, f32);
void MapObj_SetAnimFrame(MapObjArea *, u32, s32, s32, f32, f32);
void Mdl_AnimateWrap(MdlInst *, u16, f32);
void Mdl_UpdateBoneMatricesCur(void *, void *);
void Mdl_RunMotionEvents(MdlInst *, u16, f32, f32, void (*)(void));
void Trap_Attack(s32, s32, s32, Key *, s32, s32);
void *Sfx_SpawnFromStam(u16, s32, u8 *, s32, s32, s32);
void Mdl_AnimateSel(s8 *, u16, f32, s32);
void Mdl_ResetBones(MdlInst *);
s32 Inventory_CountItem(s16, s32);
void ItemObj_SpawnFromMap(MapObjArea **, s32, Vec *, Vec *, u16);
void Tex_LoadAnimated(s32, s32, s32 **, s32 **, s32 **);
void Mdl_SetDrawFlag(s32, s32, s32);

static inline MapObjNode *getc(MapObjArea *o, s32 i, s32 ***hp) {
    MapObjState *e = &o->states[i];
    MapObjEntry *e30 = &o->entries[i];
    MapObjNode *base = o->nodes;
    MapObjNode *t = &base[e30->node_index];

    if (e->status && t->flags.f.b3) {
        *hp = e->alternate_model;
        return &base[t->alternate_node_index];
    }
    *hp = e->model;
    return t;
}

void MapObj_UpdateAll(MapObjArea *o, f32 dt) {
    s32 i;
    MapObjEntry *a;
    MapObjState *b;
    MapObjNode *c;
    s32 **h;
    MdlInst *hh;
    MdlRes **x;
    s32 flag;
    MapObjState *b2;
    MapObjEntry *a2;
    s8 *sk;
    f32 r;
    u8 t;
    u16 id;
    Vec v;
    MapObjState *e;
    MapObjEntry *e30;
    MapObjNode *base;

    for (i = 0; i < o->entry_count; i++) {
        a = &o->entries[i];
        b = &o->states[i];
        flag = 0;
        if (!o->flags.f.b4) {
            MapObj_InitAnim(o, i);
        }
        e = &o->states[i];
        e30 = &o->entries[i];
        base = o->nodes;
        c = &base[e30->node_index];
        if (e->status && c->flags.f.b3) {
            c = &base[c->alternate_node_index];
            h = e->alternate_model;
        } else {
            h = e->model;
        }
        hh = (MdlInst *)*h;
        x = *(MdlRes ***)hh;
        sceVu0CopyVector(&hh->unk_30, &o->offset);
        if (o->unk_20 != 0) {
            b->unk_9 = 2;
        }
        MapObj_CheckProximity(a, b, o->id, i);
        switch (c->type) {
        case 0:
            Trap_SetState(dt, 0.0f, o, i);
            break;
        case 1:
            a2 = &o->entries[i];
            b2 = &o->states[i];
            if (b2->b22) {
                break;
            }
            if (a2->flags.b6 == 2) {
                sk = (s8 *)Mdl_GetFrameData((void *)(b2->model));
                Player_GetPos(&v);
                if (Vec_DistB(&v, sk + 0x230) <= (f32)a2->unk_2A) {
                    MapObj_SetAnimFrame(o, i, 0xB, 0, 0.0f, 1.0f);
                    b2->b22 = 1;
                    MapState_SetField(o->id, i, 1);
                    break;
                }
            }
            Trap_SetState(dt, 0.0f, o, i);
            break;
        case 2:
            Trap_UpdateIdle(o, i, dt, 0.0f);
            break;
        case 3:
            if (!o->states[i].b21) {
                Trap_SetState(dt, 0.0f, o, i);
            }
            break;
        case 4:
            Trap_Update(o, i, dt, 0.0f);
            break;
        case 5:
            if (!o->states[i].b27) {
                Trap_SetState(dt, 0.0f, o, i);
            }
            break;
        }
        if ((a->unk_25.f.b0 || (!a->unk_25.f.b0 && b->b19 && b->drawn)) &&
                (*x)->motion_count != 0 && b->b2) {
            r = Mdl_GetMotionLength(*x, hh->motion);
            hh->prev_frame = hh->frame;
            if (b->b5) {
                hh->frame -= dt * hh->unk_14;
            } else {
                hh->frame += dt * hh->unk_14;
            }
            t = b->b4;
            if (!t && b->b19) {
                flag = 1;
            }
            if (b->b3) {
                if (b->b5) {
                    if (hh->frame < 0.0f) {
                        hh->frame = hh->frame + r;
                    }
                } else {
                    if (!(hh->frame <= r)) {
                        hh->frame = hh->frame - r;
                    }
                }
            } else {
                if (t) {
                    b->b2 = 0;
                }
                if (b->b5) {
                    if (hh->frame < 0.0f) {
                        hh->frame = 0.0f;
                        b->b4 = 1;
                    }
                } else {
                    if (!(hh->frame <= r)) {
                        hh->frame = r;
                        b->b4 = 1;
                    }
                }
            }
            Mdl_AnimateWrap(hh, hh->motion, hh->frame);
            b->unk_9 = 2;
        }
        if (b->unk_9) {
            Mdl_UpdateBoneMatricesCur(hh, b);
            b->unk_9--;
        }
        if (flag) {
            map_object_all_sbss_002022D4 = o;
            Mdl_RunMotionEvents(hh, hh->motion, hh->frame, hh->prev_frame, Trap_Attack);
        }
        sk = (s8 *)Mdl_GetFrameData((void *)(h));
        if (!b->b20 && b->b19 && !b->status && c->flags.f.b6) {
            sceVu0CopyVector(&b->unk_70, &c->unk_20);
            b->unk_70.w = 1.0f;
            sceVu0ApplyMatrix(&b->unk_70, sk + 0x200, &b->unk_70);
            b->unk_70.w = c->unk_20.w * b->unk_60;
        }
        if (!o->flags.f.b4 && a->flags.b4 && (id = c->unk_08) != 0) {
            if (Sfx_IsLoaded(id)) {
                b->sfx = (void *)Sfx_Spawn(c->unk_08, 0, 0, 0);
            } else {
                b->sfx = Sfx_SpawnFromStam(
                        c->unk_08, (*((Rec14 **)o->res))->x10, o->sfx_list, 0, 0, 0);
            }
        }
        if (b->sfx != 0) {
            if (c->unk_02 < (*x)->mesh_count) {
                Sfx_SetTransform(b->sfx, sk + (c->unk_02 + 1) * 0x140 + 0xC0);
            } else {
                Sfx_SetTransform(b->sfx, sk + 0x200);
            }
        }
    }
    o->flags.f.b4 = 1;
}

void MapObj_InitAnim(s8 *p, u32 i) {
    s8 *t;
    s8 *s;
    s8 **m;
    s32 r;
    s8 *e;
    s8 *e30;
    s32 mode;
    s8 *q;

    e30 = *(s8 **)(p + 0x138) + i * 0x30;
    e = *(s8 **)(p + 0x180) + (i << 7);
    t = *(s8 **)(p + 0x170) + (*(u16 *)(e30 + 0x18) << 6);
    if ((*(u8 *)(e + 0x50) & 3) && ((BF8 *)(t + 0x12))->b3) {
        t = *(s8 **)(p + 0x170) + (*(u16 *)(t + 6) << 6);
        m = *(s8 ***)(e + 0x44);
    } else {
        m = *(s8 ***)(e + 0x40);
    }
    s = *m;
    q = *(s8 **)s;
    if ((*(u8 *)(t + 0x12) & 1) && *(u16 *)(*(s8 **)q + 0x16) != 0) {
        mode = ((BF24 *)(e30 + 0x24))->v;
        if (mode == 1) {
            MapObj_SetAnimFrame(p, i, 0, 0x80, 0.0f, 1.0f);
        } else if (mode == 2) {
            MapObj_SetAnimFrame(p, i, 0, 0, 0.0f, 1.0f);
            ((BF8 *)(e + 0x52))->b7 = 1;
        }
    }
    r = MapState_GetField(*(s32 *)p, i);
    switch (*(u16 *)(t + 4)) {
    case 0:
        break;
    case 1:
        if (r & 1) {
            MapObj_SetAnimFrame(p, i, 0xB, 1, 0.0f, 1.0f);
            ((BF8 *)(e + 0x52))->b6 = 1;
        }
        break;
    case 2:
        if (r & 1) {
            s8 *e2;
            s8 *t2;

            ((BF50 *)(e + 0x50))->v = 3;
            ((BF8 *)(e + 0x52))->b4 = 1;
            e2 = *(s8 **)(p + 0x180) + (i << 7);
            t2 = *(s8 **)(p + 0x170) + (*(u16 *)(*(s8 **)(p + 0x138) + i * 0x30 + 0x18) << 6);
            if ((*(u8 *)(e2 + 0x50) & 3) && ((BF8 *)(t2 + 0x12))->b3) {
                t2 = *(s8 **)(p + 0x170) + (*(u16 *)(t2 + 6) << 6);
                m = *(s8 ***)(e2 + 0x44);
            } else {
                m = *(s8 ***)(e2 + 0x40);
            }
            s = *m;
            MapObj_SetAnimFrame(p, i, 1, 1, 0.0f, 1.0f);
            if (((BF8 *)(t2 + 0x12))->b7) {
                ((BF8 *)(e + 0x52))->b3 = 0;
            }
            if (!(r & 2)) {
                MapObj_SpawnContainedItem(p, i, *(s16 *)(e30 + 0x28), e30, 0);
            }
        }
        break;
    case 3:
        if (r & 1) {
            MapObj_SetAnimFrame(p, i, 0xA, 1, 0.0f, 1.0f);
            ((BF8 *)(e + 0x52))->b5 = 1;
            if (!(r & 2)) {
                MapObj_SpawnContainedItem(p, i, *(s16 *)(e30 + 0x28), e30, 1);
            }
        }
        break;
    case 4:
        ((BF8 *)(e + 0x52))->b6 = 0;
        break;
    case 5:
        if (r & 1) {
            MapObj_SetAnimFrame(p, i, 0xA, 1, 0.0f, 1.0f);
            ((BF8 *)(e + 0x53))->b3 = 1;
        }
        break;
    }
    if (((BF8 *)(e + 0x50))->b2) {
        Mdl_AnimateSel(s, *(u16 *)(s + 8), *(f32 *)(s + 0xC), !(sfx_all_sbss_00201F2C != 0));
        Mdl_ResetBones(m);
    }
    ((BF51 *)(e + 0x51))->v = 2;
}

#define CC (((C_MapObj_SpawnContainedItem ***)&map_sbss_00201E80)[2])
#define DD (((C_MapObj_SpawnContainedItem ***)&map_sbss_00201E80)[3])

void MapObj_SpawnContainedItem(C_MapObj_SpawnContainedItem *c, s32 f, s32 id, void *m, s32 lift) {
    s32 k;
    Vec a;
    Vec b;
    Vec d;

    k = -1;
    if ((s16)id <= 0 || !((s16)id < 0x400)) {
        return;
    }
    if (CC && *CC && *CC == c) {
        k = 0;
    }
    if (DD && *DD && *DD == c) {
        k = 1;
    }
    if (k == -1) {
        return;
    }
    if (!Inventory_CountItem(id, 0)) {
        return;
    }
    Map_DecodeTransform(m, &a, &b, &d);
    if (lift) {
        a.y -= 20.0f;
    }
    ItemObj_SpawnFromMap(map_sbss_00201E80[k + 2], id, &a, &b, f);
}

#undef CC
#undef DD

#define MAX(a, b) ((a) < (b) ? (b) : (a))

void MapObj_Create(s32 a0, MapObjArea *o, s32 a2) {
    Vec v0;
    Vec v1;
    Vec v2;
    s32 *A[256];
    s32 *B[256];
    s32 *C[256];
    s32 i;
    MapObjEntry *s;
    s32 k;
    MapObjState *e;
    MapObjNode *t;
    s16 id;

    if (a2) {
        for (i = 0; i < o->animation_count; i++) {
            A[i] = &((Word4B *)o->animations)[i].x0;
            B[i] = &((Word4B *)o->animations)[i].x4;
            C[i] = &((Word4B *)o->animations)[i].xC;
        }
        Tex_LoadAnimated(a0, (*((C10 **)o->res))->x10, A, B, C);
        for (i = 0; i < o->animation_count; i++) {
            Mdl_SetDrawFlag(*(s32 *)*A[i], o->unk_24, 0);
        }
    }
    for (i = 0; i < o->entry_count; i++) {
        s = &o->entries[i];
        e = &o->states[i];
        t = &o->nodes[s->node_index];
        id = s->node_index;
        e->unk_48 = Frame_IncCounter();
        e->unk_4C = t->threshold;
        e->b6 = t->flags.f.b1;
        e->b7 = t->flags.f.b2;
        e->b8 = t->flags.f.b3;
        e->light_index = 0xFF;
        e->b19 = 1;
        e->unk_9 = 2;
        e->alpha = 1.0f;
        Map_DecodeTransform(s, &v0, &v1, &v2);
        Mtx_Compose(e, &v0, &v1, &v2);
        e->unk_60 = MAX(MAX(v2.x, v2.y), v2.z);
        e->model = Mdl_CreateInstance(
                (s32 *)(a0), (MdlRes **)(((Word4B *)o->animations)[id].x0), (s32)(-1), (s32)(-1));
        (*e->model)->b2 = 0;
        for (k = 0; k < 2; k++) {
            sfx_all_sbss_00201F2C = k;
            Mdl_UpdateBoneMatricesCur(*e->model, e);
        }
        if (t->flags.f.b3 && o->nodes[t->alternate_node_index].id < o->animation_count) {
            e->alternate_model = Mdl_CreateInstance((s32 *)(a0),
                    (MdlRes **)(((Word4B *)o->animations)[o->nodes[t->alternate_node_index].id].x0),
                    (s32)(-1), (s32)(-1));
            (*e->alternate_model)->b2 = 0;
            for (k = 0; k < 2; k++) {
                sfx_all_sbss_00201F2C = k;
                Mdl_UpdateBoneMatricesCur(*e->alternate_model, e);
            }
        }
    }
}

MapObjArea *map_object_all_sbss_002022D4;
