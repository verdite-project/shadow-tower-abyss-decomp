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
    u8 pad0[0x18];
    u16 x18;
    u8 pad1A[0xA];
    Flags8_6x2 f24;
    Flags8 f25;
    u8 pad26[4];
    u16 x2A;
    u8 pad2C[4];
} A;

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

typedef struct {
    u8 pad0[0x40];
    s32 **x40;
    s32 **x44;
    u8 pad48[8];
    F50 f50;
    F51 f51;
    Flags8 f52;
    Flags8 f53;
    void *x54;
    f32 x58;
    f32 x5C;
    f32 x60;
    u8 pad64[0xC];
    Vec x70;
} B;

typedef struct {
    u8 pad0[2];
    u8 x2;
    u8 pad3;
    u16 x4;
    u16 x6;
    u16 x8;
    u8 padA[8];
    Flags8 f12;
    u8 pad13[0xD];
    Vec x20;
    u8 pad30[0x10];
} C_MapObj_UpdateAll;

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
    u8 pad0[0x24];
    Flags8 x24;
} M_MapObj_Create;

typedef struct {
    u8 pad0[0x40];
    M_MapObj_Create **x40;
    M_MapObj_Create **x44;
    s32 x48;
    s32 x4C;
    u32 p0 : 6;
    u32 a : 1;
    u32 b : 1;
    u32 c : 1;
    u32 d : 2;
    u32 f : 8;
    u32 g : 1;
    u32 rest : 12;
    u8 pad54[4];
    f32 x58;
    u8 pad5C[4];
    f32 x60;
    u8 pad64[0x1C];
} E;

typedef struct {
    u8 pad0[0x18];
    u16 x18;
    u8 pad1A[0x16];
} S;

typedef struct {
    u16 x0;
    u8 pad2[4];
    u16 x6;
    u8 pad8[0xA];
    Flags8 x12;
    u8 pad13;
    u16 x14;
    u8 pad16[0x2A];
} T;

typedef struct {
    u8 pad0[0x10];
    s32 x10;
} C10;

extern MapObjArea *map_object_all_sbss_002022D4;
extern MapObjArea **map_sbss_00201E80[2];

void MapObj_InitAnim(s8 *p, u32 i);
void MapObj_SpawnContainedItem(C_MapObj_SpawnContainedItem *c, s32 f, s32 id, void *m, s32 lift);
void MapObj_CheckProximity(A *, s32 *, s32, s32);
void Trap_SetState(f32, f32, MapObjArea *, s32);
void Trap_UpdateIdle(MapObjArea *, s32, f32, f32);
void Trap_Update(MapObjArea *, s32, f32, f32);
void *Mdl_GetFrameData(void *);
void MapObj_SetAnimFrame(MapObjArea *, u32, s32, s32, f32, f32);
f32 Mdl_GetMotionLength(MdlRes *, u16);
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
MdlInst **Mdl_CreateInstance(s32 *, MdlRes **, s32, s32);

static inline C_MapObj_UpdateAll *getc(MapObjArea *o, s32 i, s32 ***hp) {
    B *e = &((B *)o->states)[i];
    A *e30 = &((A *)o->entries)[i];
    C_MapObj_UpdateAll *base = ((C_MapObj_UpdateAll *)o->nodes);
    C_MapObj_UpdateAll *t = &base[e30->x18];

    if (e->f50.st && t->f12.f.b3) {
        *hp = e->x44;
        return &base[t->x6];
    }
    *hp = e->x40;
    return t;
}

void MapObj_UpdateAll(MapObjArea *o, f32 dt) {
    s32 i;
    A *a;
    B *b;
    C_MapObj_UpdateAll *c;
    s32 **h;
    MdlInst *hh;
    MdlRes **x;
    s32 flag;
    B *b2;
    A *a2;
    s8 *sk;
    f32 r;
    u8 t;
    u16 id;
    Vec v;
    B *e;
    A *e30;
    C_MapObj_UpdateAll *base;

    for (i = 0; i < o->entryCount; i++) {
        a = &((A *)o->entries)[i];
        b = &((B *)o->states)[i];
        flag = 0;
        if (!o->x1D8.b4) {
            MapObj_InitAnim(o, i);
        }
        e = &((B *)o->states)[i];
        e30 = &((A *)o->entries)[i];
        base = ((C_MapObj_UpdateAll *)o->nodes);
        c = &base[e30->x18];
        if (e->f50.st && c->f12.f.b3) {
            c = &base[c->x6];
            h = e->x44;
        } else {
            h = e->x40;
        }
        hh = (MdlInst *)*h;
        x = *(MdlRes ***)hh;
        sceVu0CopyVector(&hh->x30, &o->offset);
        if (o->x20 != 0) {
            b->f51.c = 2;
        }
        MapObj_CheckProximity(a, b, o->id, i);
        switch (c->x4) {
        case 0:
            Trap_SetState(dt, 0.0f, o, i);
            break;
        case 1:
            a2 = &((A *)o->entries)[i];
            b2 = &((B *)o->states)[i];
            if (b2->f52.f.b6) {
                break;
            }
            if (a2->f24.f.b6 == 2) {
                sk = (s8 *)Mdl_GetFrameData((void *)(b2->x40));
                Player_GetPos(&v);
                if (Vec_DistB(&v, sk + 0x230) <= (f32)a2->x2A) {
                    MapObj_SetAnimFrame(o, i, 0xB, 0, 0.0f, 1.0f);
                    b2->f52.f.b6 = 1;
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
            if (!((B *)o->states)[i].f52.f.b5) {
                Trap_SetState(dt, 0.0f, o, i);
            }
            break;
        case 4:
            Trap_Update(o, i, dt, 0.0f);
            break;
        case 5:
            if (!((B *)o->states)[i].f53.f.b3) {
                Trap_SetState(dt, 0.0f, o, i);
            }
            break;
        }
        if ((a->f25.f.b0 || (!a->f25.f.b0 && b->f52.f.b3 && b->f53.f.b0)) &&
                (*x)->motionCount != 0 && b->f50.b2) {
            r = Mdl_GetMotionLength(*x, hh->motion);
            hh->prevFrame = hh->frame;
            if (b->f50.b5) {
                hh->frame -= dt * hh->x14;
            } else {
                hh->frame += dt * hh->x14;
            }
            t = b->f50.b4;
            if (!t && b->f52.f.b3) {
                flag = 1;
            }
            if (b->f50.b3) {
                if (b->f50.b5) {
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
                    b->f50.b2 = 0;
                }
                if (b->f50.b5) {
                    if (hh->frame < 0.0f) {
                        hh->frame = 0.0f;
                        b->f50.b4 = 1;
                    }
                } else {
                    if (!(hh->frame <= r)) {
                        hh->frame = r;
                        b->f50.b4 = 1;
                    }
                }
            }
            Mdl_AnimateWrap(hh, hh->motion, hh->frame);
            b->f51.c = 2;
        }
        if (b->f51.c) {
            Mdl_UpdateBoneMatricesCur(hh, b);
            b->f51.c--;
        }
        if (flag) {
            map_object_all_sbss_002022D4 = o;
            Mdl_RunMotionEvents(hh, hh->motion, hh->frame, hh->prevFrame, Trap_Attack);
        }
        sk = (s8 *)Mdl_GetFrameData((void *)(h));
        if (!b->f52.f.b4 && b->f52.f.b3 && !b->f50.st && c->f12.f.b6) {
            sceVu0CopyVector(&b->x70, &c->x20);
            b->x70.w = 1.0f;
            sceVu0ApplyMatrix(&b->x70, sk + 0x200, &b->x70);
            b->x70.w = c->x20.w * b->x60;
        }
        if (!o->x1D8.b4 && a->f24.f.b4 && (id = c->x8) != 0) {
            if (Sfx_IsLoaded(id)) {
                b->x54 = (void *)Sfx_Spawn(c->x8, 0, 0, 0);
            } else {
                b->x54 = Sfx_SpawnFromStam(c->x8, (*((Rec14 **)o->res))->x10, o->xB4, 0, 0, 0);
            }
        }
        if (b->x54 != 0) {
            if (c->x2 < (*x)->meshCount) {
                Sfx_SetTransform(b->x54, sk + (c->x2 + 1) * 0x140 + 0xC0);
            } else {
                Sfx_SetTransform(b->x54, sk + 0x200);
            }
        }
    }
    o->x1D8.b4 = 1;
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
    S *s;
    s32 k;
    E *e;
    T *t;
    s16 id;

    if (a2) {
        for (i = 0; i < o->x80; i++) {
            A[i] = &((Word4B *)o->animations)[i].x0;
            B[i] = &((Word4B *)o->animations)[i].x4;
            C[i] = &((Word4B *)o->animations)[i].xC;
        }
        Tex_LoadAnimated(a0, (*((C10 **)o->res))->x10, A, B, C);
        for (i = 0; i < o->x80; i++) {
            Mdl_SetDrawFlag(*(s32 *)*A[i], o->x24, 0);
        }
    }
    for (i = 0; i < o->entryCount; i++) {
        s = &((S *)o->entries)[i];
        e = &((E *)o->states)[i];
        t = &((T *)o->nodes)[s->x18];
        id = s->x18;
        e->x48 = Frame_IncCounter();
        e->x4C = t->x14;
        e->a = t->x12.f.b1;
        e->b = t->x12.f.b2;
        e->c = t->x12.f.b3;
        e->f = 0xFF;
        e->g = 1;
        e->d = 2;
        e->x58 = 1.0f;
        Map_DecodeTransform(s, &v0, &v1, &v2);
        Mtx_Compose(e, &v0, &v1, &v2);
        e->x60 = MAX(MAX(v2.x, v2.y), v2.z);
        e->x40 = (M_MapObj_Create **)Mdl_CreateInstance(
                (s32 *)(a0), (MdlRes **)(((Word4B *)o->animations)[id].x0), (s32)(-1), (s32)(-1));
        (*e->x40)->x24.f.b2 = 0;
        for (k = 0; k < 2; k++) {
            sfx_all_sbss_00201F2C = k;
            Mdl_UpdateBoneMatricesCur(*e->x40, e);
        }
        if (t->x12.f.b3 && ((T *)o->nodes)[t->x6].x0 < o->x80) {
            e->x44 = (M_MapObj_Create **)Mdl_CreateInstance((s32 *)(a0),
                    (MdlRes **)(((Word4B *)o->animations)[((T *)o->nodes)[t->x6].x0].x0), (s32)(-1),
                    (s32)(-1));
            (*e->x44)->x24.f.b2 = 0;
            for (k = 0; k < 2; k++) {
                sfx_all_sbss_00201F2C = k;
                Mdl_UpdateBoneMatricesCur(*e->x44, e);
            }
        }
    }
}
