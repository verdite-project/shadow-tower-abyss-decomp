#include "m2c.h"
#include "game/gfx.h"
#include "game/map_object.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/save.h"
#include "game/player.h"
#include "game/effect.h"

typedef struct {
    u8 pad[0x50];
    u32 a : 11;
    u32 f : 8;
    u32 b : 13;
    u8 pad2[0x2C];
} Rec80;

typedef struct {
    char p[0x38];
    u8 x38;
    s8 x39;
    char q[6];
} S_Map_GetDefaultLight;

typedef struct {
    Vec p;
    Vec b;
    Vec c;
    f32 x30;
    f32 x34;
    u8 x38;
    u8 pad[7];
} E;

typedef struct {
    u8 pad[0x10];
    Vec pos;
    u8 pad20[0x5C];
    u16 n;
    u8 pad7E[0xEA];
    E *e;
} O_Map_SetupLights;

typedef struct {
    u8 p : 3;
    u8 v : 1;
} BF3;

typedef struct {
    u8 pad[0x18];
    u16 x18;
    u16 x1A;
    u8 pad2[0x30 - 0x1C];
} E_MapObj_GetNodeFlags;

typedef struct {
    char pad[0x6E];
    u16 n;
    char p70[0xC8];
    Rec30c *e;
} T_MapObj_GetNode;

typedef struct {
    char pad[0x6E];
    u16 n;
    char p70[0xC8];
    Rec30c *e;
} T_MapObj_GetNodeIndex;

typedef struct {
    u8 pad[0x14];
    u16 n;
} C;

typedef struct {
    u8 pad[0x1A];
    u16 id;
    u8 pad2[0x14];
} E30;

typedef struct {
    u8 pad[0x40];
    void ***m;
    u8 pad2[0x3C];
} E80_MapObj_SetNodeMatrix;

typedef struct {
    u8 pad[0x6E];
    u16 count;
    u8 pad2[0x138 - 0x70];
    E30 *arr;
    u8 pad3[0x180 - 0x13C];
    E80_MapObj_SetNodeMatrix *ent;
} Obj_MapObj_SetNodeMatrix;

typedef struct {
    u8 pad[0x51];
    u8 b0 : 1;
    u8 b1 : 2;
    u8 b3 : 5;
    u8 pad2[0x2E];
} E80_MapObj_SetNodeMatrixB;

typedef struct {
    u8 pad[0x6E];
    u16 count;
    u8 pad2[0x138 - 0x70];
    E30 *arr;
    u8 pad3[0x180 - 0x13C];
    E80_MapObj_SetNodeMatrixB *ent;
} Obj_MapObj_SetNodeMatrixB;

typedef struct {
    s8 pad[0x1A];
    u16 x1A;
    s8 pad2[0x14];
} Ent;

typedef struct {
    s8 pad[0x6E];
    u16 n;
    s8 pad70[0xC8];
    Ent *ents;
    s8 pad13C[0x44];
    s8 *x180;
} Chr;

typedef struct {
    u8 pad[0x1A];
    u16 x1A;
    u8 p[0x14];
} It;

typedef struct {
    u8 pad[0x6E];
    u16 n;
    u8 p[0xC8];
    It *items;
} Obj_MapObj_StopAnim;

typedef struct {
    u8 pad[0x1A];
    u16 x1A;
    u8 pad2[0x14];
} E_MapObj_PlayAnim;

typedef struct {
    u8 pad[0x6E];
    u16 n;
    u8 pad2[0xC8];
    E_MapObj_PlayAnim *e;
} P;

typedef struct {
    u8 pad[0x6E];
    u16 count;
    u8 pad2[0x138 - 0x70];
    E30 *arr;
    u8 pad3[0x180 - 0x13C];
    Rec80 *ent;
} Obj_MapObj_GetAnimState;

typedef struct {
    u8 pad[0x6E];
    u16 count;
    u8 pad2[0x138 - 0x70];
    E30 *arr;
    u8 pad3[0x180 - 0x13C];
    Rec80 *ent;
} Obj_MapObj_SetAnimState;

typedef struct {
    u8 pad[0x13];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 pad14[0x2C];
} E_MapObj_CheckProximity;

typedef struct {
    u8 pad[0x170];
    E_MapObj_CheckProximity *e;
} V;

typedef struct {
    u8 pad[0x18];
    u16 x18;
    u16 x1A;
} A;

typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 pad[3];
    f32 x1C;
    s32 pad2[4];
} S_MapObj_GetAnimFrame;

typedef struct {
    u8 b0 : 2;
} BF50;

typedef struct {
    u8 p : 1;
    u8 v : 2;
} BF51;

typedef Bits8 BF8;

typedef struct {
    u8 p : 2;
    u8 v : 2;
} BF24;

extern s32 D_002022C4;

void MapObj_StopAnimImpl(s32 a0, u32 a1);
f32 Mdl_GetMotionLength(MdlRes *, u16);
void *Mdl_GetFrameData(void *);
s32 Event_CheckTrigger(void *);
void MapObj_SetAnimFrame(MapObjArea *, u32, s32, s32, f32, f32);
void Mdl_AnimateWrap(MdlInst *, u16, f32);
void Mdl_UpdateBoneMatricesCur(void *, void *);

s32 D_001F3840[0x4] = { 0, 0, 0, 0x46ea6000 };

s32 *Map_GetDefaultLight(void) {
    return D_001F3840;
}

s8 *Map_FindSfxEntry(MapObjArea *o, s32 id) {
    s32 i;
    S_Map_GetDefaultLight *s;
    u16 n;

    if (o == NULL || id < 0 || id > 127) {
        return NULL;
    }
    n = o->x7C;
    s = ((S_Map_GetDefaultLight *)o->x168);
    for (i = 0; i < n; i++, s++) {
        if (s->x38 == 1 && s->x39 >= 0 && id == s->x39) {
            break;
        }
    }
    if (i == n) {
        return NULL;
    }
    return s;
}

void Map_SetupLights(O_Map_SetupLights *o, s32 idx) {
    Vec c;
    Vec p;
    s32 i;
    E *e;

    sceVu0CopyVector(&c, &o->pos);
    LightGroup_Clear(idx);
    for (i = 0; i < o->n; i++) {
        e = &o->e[i];
        if (!e->x38) {
            sceVu0CopyVector(&p, &e->p);
            sceVu0AddVector(&p, &p, &c);
            p.w = e->p.w;
            Light_Add(idx, &p, &e->b, &e->c, p.w, e->b.w, e->x30, e->x34);
        }
    }
}

void Map_SetPools(void *arg0_in, s32 arg1) {
    s32 arg0 = (s32)arg0_in;

    D_002022C4 = arg0;
    map_area_load_sbss_002022D0 = arg1;
}

f32 MapObj_GetAnimFrame(s32 a0, s32 a1, u32 a2) {
    s8 ****pp;
    s8 **q;
    u16 k;
    s8 *e;
    u16 idx;
    s8 *p;
    s8 *tbl;
    s8 *t;
    s8 *o;
    s8 *s;
    s32 c;

    p = MapObj_Find(a0);
    if (p == NULL) {
        return 0.0f;
    }
    e = *(s8 **)(p + 0x180) + (a1 << 7);
    idx = *(u16 *)(*(s8 **)(p + 0x138) + a1 * 0x30 + 0x18);
    tbl = *(s8 **)(p + 0x170);
    t = tbl + (idx << 6);
    if ((*(u8 *)(e + 0x50) & 3) && ((BF3 *)(t + 0x12))->v) {
        k = *(u16 *)(tbl + (*(u16 *)(t + 6) << 6));
        pp = *(s8 *****)(e + 0x44);
    } else {
        pp = *(s8 *****)(e + 0x40);
        k = idx;
    }
    if (pp == NULL || *pp == NULL) {
        return 0.0f;
    }
    q = **pp;
    s = *(s8 **)(p + 0x194) + k * 0x10;
    if (q == NULL || (o = *q) == NULL) {
        return 0.0f;
    }
    if (*(u16 *)(o + 0x16) <= 0) {
        return 0.0f;
    }
    if (a2 >= *(u32 *)(s + 4)) {
        return 0.0f;
    }
    c = (*(u8 **)(s + 8))[a2];
    if (c == 0xFF) {
        return 0.0f;
    }
    if (q && q) {
    } /* permuter: scheduling barrier */
    return 30.0f * Mdl_GetMotionLength(o, c);
}

f32 MapObj_GetAnimFrameB(s32 arg0, s32 arg1, s32 arg2) {
    s8 *e;
    s8 *p;
    s32 n;
    s32 i;

    p = MapObj_Find(arg0);
    if (p == NULL) {
        return 0.0f;
    }
    n = M2C_FIELD(p, u16 *, 0x6E);
    i = 0;
    if (i < n) {
        e = M2C_FIELD(p, s8 **, 0x138);
        do {
            if (arg1 == M2C_FIELD(e, u16 *, 0x1A) % 100) {
                return MapObj_GetAnimFrame(arg0, i, arg2);
            }
            i++;
            e += 0x30;
        } while (i < n);
    }
    return 0.0f;
}

static inline E_MapObj_GetNodeFlags *find_MapObj_GetNodeFlags(s32 a0, s32 a1) {
    s32 i;
    u16 n;
    E_MapObj_GetNodeFlags *q;
    s8 *p;
    E_MapObj_GetNodeFlags *e;

    p = MapObj_Find(a0);
    if (p == NULL) {
        return NULL;
    }
    n = M2C_FIELD(p, u16 *, 0x6E);
    i = 0;
    if (i < n) {
        e = M2C_FIELD(p, E_MapObj_GetNodeFlags **, 0x138);
        q = e;
        do {
            if (a1 == q->x1A % 100) {
                return &e[i];
            }
            i++;
            q++;
        } while (i < n);
    }
    return NULL;
}

s32 MapObj_GetNodeFlags(s32 a0, s32 a1) {
    s8 *s;
    E_MapObj_GetNodeFlags *r;

    s = MapObj_Find(a0);
    r = find_MapObj_GetNodeFlags(a0, a1);
    if (s == NULL || r == NULL) {
        return 0;
    }
    return M2C_FIELD(s, s32 *, 0x170) + (r->x18 << 6);
}

Rec30c *MapObj_GetNode(s32 a, s32 k) {
    T_MapObj_GetNode *t = MapObj_Find(a);
    s32 i;

    if (!t) {
        return NULL;
    }
    for (i = 0; i < t->n; i++) {
        if (k == t->e[i].id % 100) {
            return &t->e[i];
        }
    }
    return NULL;
}

s32 MapObj_GetNodeIndex(s32 a, s32 k) {
    T_MapObj_GetNodeIndex *t = MapObj_Find(a);
    s32 i;

    if (!t) {
        return -1;
    }
    for (i = 0; i < t->n; i++) {
        if (k == t->e[i].id % 100) {
            return i;
        }
    }
    return -1;
}

static inline s32 find_MapObj_SetNodeMatrix(s32 a0, s32 a1) {
    Obj_MapObj_SetNodeMatrix *p = MapObj_Find(a0);
    s32 i;

    if (p == NULL) {
        return -1;
    }
    for (i = 0; i < p->count; i++) {
        if (a1 == p->arr[i].id % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_SetNodeMatrix(s32 arg0, s32 arg1, u32 arg2, Mtx *arg3) {
    Obj_MapObj_SetNodeMatrix *o = MapObj_Find(arg0);
    u32 i = find_MapObj_SetNodeMatrix(arg0, arg1);
    void ***m;
    C *c;
    s8 *v;

    if (o != NULL && i < o->count) {
        m = ((E80_MapObj_SetNodeMatrix *)((s8 *)o->ent + (i << 7)))->m;
        if (m == NULL || *m == NULL) {
            return;
        }
        if (**m == NULL || (c = **(C ***)*m) == NULL) {
            return;
        }
        v = Mdl_GetFrameData((void *)(m));
        if (arg2 < c->n) {
            sceVu0CopyMatrix((void *)arg3, (v + (arg2 + 1) * 0x140 + 0xC0));
        }
    }
}

static inline s32 find_MapObj_SetNodeMatrixB(s32 a0, s32 a1) {
    Obj_MapObj_SetNodeMatrixB *p = MapObj_Find(a0);
    s32 i;

    if (p == NULL) {
        return -1;
    }
    for (i = 0; i < p->count; i++) {
        if (a1 == p->arr[i].id % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_SetNodeMatrixB(s32 arg0, s32 arg1, void *arg2) {
    Obj_MapObj_SetNodeMatrixB *o = MapObj_Find(arg0);
    u32 i = find_MapObj_SetNodeMatrixB(arg0, arg1);
    E80_MapObj_SetNodeMatrixB *e;

    if (o != NULL && i < o->count) {
        e = (E80_MapObj_SetNodeMatrixB *)((s8 *)o->ent + (i << 7));
        sceVu0CopyMatrix((void *)((s32)e), arg2);
        e->b1 = 2;
    }
}

static inline s32 lookup(Chr *c, s32 key) {
    s32 i;

    if (c == 0) {
        return -1;
    }
    for (i = 0; i < c->n; i++) {
        if (key == c->ents[i].x1A % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_GetNodeMatrix(s32 id, s32 key, void *out) {
    Chr *t = MapObj_Find(id);
    u32 idx = lookup(MapObj_Find(id), key);

    if (t != 0 && idx < t->n) {
        sceVu0CopyMatrix((void *)((s32)out), t->x180 + idx * 0x80);
    }
}

static inline s32 find_MapObj_StopAnim(s32 a, s32 k) {
    Obj_MapObj_StopAnim *o = MapObj_Find(a);
    s32 i;

    if (o == 0) {
        return -1;
    }
    for (i = 0; i < o->n; i++) {
        if (k == o->items[i].x1A % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_StopAnim(s32 a, s32 k) {
    MapObj_StopAnimImpl(a, find_MapObj_StopAnim(a, k));
}

void MapObj_PlayAnimWrap(s32 arg0, s32 arg1) {
    MapObj_PlayAnimImpl(arg0, arg1, 0);
}

static inline s32 find_MapObj_PlayAnim(s32 a, s32 k) {
    P *p;
    E_MapObj_PlayAnim *e;
    s32 n;
    s32 i;

    p = MapObj_Find(a);
    if (p == NULL) {
        return -1;
    }
    n = p->n;
    i = 0;
    if (i < n) {
        e = p->e;
        do {
            if (k == e->x1A % 100) {
                return i;
            }
            i++;
            e++;
        } while (i < n);
    }
    return -1;
}

void MapObj_PlayAnim(s32 a, s32 k) {
    MapObj_PlayAnimImpl(a, find_MapObj_PlayAnim(a, k), 0);
}

static inline s32 find_MapObj_GetAnimState(s32 a0, s32 a1) {
    Obj_MapObj_GetAnimState *p = MapObj_Find(a0);
    s32 i;

    if (p == NULL) {
        return -1;
    }
    for (i = 0; i < p->count; i++) {
        if (a1 == p->arr[i].id % 100) {
            return i;
        }
    }
    return -1;
}

u16 MapObj_GetAnimState(s32 arg0, s32 arg1) {
    Obj_MapObj_GetAnimState *o = MapObj_Find(arg0);
    s32 i = find_MapObj_GetAnimState(arg0, arg1);

    if (o == NULL) {
        return 0;
    }
    if (i < 0 || i >= o->count) {
        return 0;
    }
    return o->ent[i].f;
}

static inline s32 find_MapObj_SetAnimState(s32 a0, s32 a1) {
    Obj_MapObj_SetAnimState *p = MapObj_Find(a0);
    s32 i;

    if (p == NULL) {
        return -1;
    }
    for (i = 0; i < p->count; i++) {
        if (a1 == p->arr[i].id % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_SetAnimState(s32 arg0, s32 arg1, s32 arg2) {
    Obj_MapObj_SetAnimState *o = MapObj_Find(arg0);
    s32 i = find_MapObj_SetAnimState(arg0, arg1);

    if (o != NULL) {
        if (i < 0 || i >= o->count) {
            return;
        }
        o->ent[i].f = arg2;
    }
}

void MapObj_CheckProximity(A *a0, s32 *a1, s32 a2, s32 a3) {
    V *v;
    E_MapObj_CheckProximity *e;
    s8 *r;
    S_MapObj_GetAnimFrame s;
    Vec d;

    v = MapObj_Find(a2);
    if (v == NULL) {
        return;
    }
    if (a0->x1A % 100 == 0) {
        return;
    }
    e = &v->e[a0->x18];
    r = Mdl_GetFrameData((void *)((void *)a1[0x10]));
    Player_GetPos(&d);
    sceVu0SubVector(&d, &d, (Vec *)(r + 0x230));
    if (!e->b3) {
        d.y = 0.0f;
    }
    memset(&s, 0, 0x30);
    s.x0 = 0;
    s.x4 = a0->x1A % 100;
    s.x8 = a2;
    s.xC = a3;
    s.x1C = sqrtf(sceVu0InnerProduct(&d, &d));
    Event_CheckTrigger((void *)(&s));
}

void MapObj_StopAnimImpl(s32 a0, u32 a1) {
    s8 *p;
    s8 *t;
    s8 *e;
    s8 *s;
    s8 **q;
    s8 **m;
    s8 *r;
    s32 mode;

    p = MapObj_Find(a0);
    if (p != NULL) {
        t = *(s8 **)(p + 0x138) + a1 * 0x30;
        e = *(s8 **)(p + 0x180) + (a1 << 7);
        s = *(s8 **)(p + 0x170) + (*(u16 *)(t + 0x18) << 6);
        if (*(u16 *)(s + 4) == 2 && (*(u8 *)(e + 0x50) & 3)) {
            MapState_SetField(*(s32 *)p, a1, MapState_GetField(*(s32 *)p, a1) & ~1);
            ((BF50 *)(e + 0x50))->b0 = 0;
            ((BF8 *)(e + 0x52))->b3 = 1;
            ((BF8 *)(e + 0x52))->b4 = 0;
            *(f32 *)(e + 0x58) = 1.0f;
            m = *(s8 ***)(e + 0x40);
            if (m == NULL || *m == NULL) {
                return;
            }
            q = *(s8 ***)*m;
            if (q == NULL || *q == NULL) {
                return;
            }
            if (((BF8 *)(s + 0x12))->b0 && *(u16 *)(*q + 0x16) != 0) {
                mode = ((BF24 *)(t + 0x24))->v;
                if (mode == 1) {
                    MapObj_SetAnimFrame(p, a1, 0, 0x80, 0.0f, 1.0f);
                } else if (mode == 2) {
                    MapObj_SetAnimFrame(p, a1, 0, 0, 0.0f, 1.0f);
                    ((BF8 *)(e + 0x52))->b7 = 1;
                }
                Mdl_AnimateWrap(*m, *(u16 *)(*m + 8), *(f32 *)(*m + 0xC));
            }
            sceVu0CopyVector(*m + 0x30, p + 0x10);
            Mdl_UpdateBoneMatricesCur(*m, e);
            ((BF51 *)(e + 0x51))->v = 2;
            if (*(s8 **)(e + 0x54) != NULL) {
                r = Mdl_GetFrameData((void *)(m));
                if (*(u8 *)(s + 2) < *(u16 *)(*q + 0x14)) {
                    Sfx_SetTransform(*(s8 **)(e + 0x54), r + (*(u8 *)(s + 2) + 1) * 0x140 + 0xC0);
                    return;
                }
                Sfx_SetTransform(*(s8 **)(e + 0x54), r + 0x200);
            }
        }
    }
}
