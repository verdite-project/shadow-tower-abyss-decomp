#include "m2c.h"
#include "game/map_object.h"
#include "game/effect.h"

typedef struct {
    s8 pad[0x1A];
    u16 id;
    s8 pad2[0x10];
} MapSfxEntry;

typedef struct {
    void *effect;
    s32 flags;
} MapSfxSlot;

typedef struct {
    s32 id;
    s8 pad4[0x74];
    u16 entryCount;
    s8 pad7A[0xD6];
    MapSfxEntry *entries;
    s8 pad154[0x3C];
    MapSfxSlot *slots;
    s8 pad194[0x44];
    u8 flags;
} MapSfxArea;

typedef struct {
    s32 a;
    u8 b0 : 1;
    u8 b1 : 1;
} Slot_MapObj_SetSfxFlag;

typedef struct {
    s32 id;
    s8 pad4[0x74];
    u16 n;
    s8 pad7A[0xD6];
    MapSfxEntry *ents;
    s8 pad154[0x3C];
    Slot_MapObj_SetSfxFlag *x190;
    s8 pad194[0x44];
    u8 x1D8;
} Chr_MapObj_SetSfxFlag;

typedef struct {
    s32 id;
    u8 pad[0x154];
    u8 *p;
} Obj_MapObj_GetSfxMatrix;

typedef struct {
    s8 pad[0xB6];
    u8 a, b, c, d;
} Sub;

typedef struct {
    s32 id;
    s8 pad[0x154];
    Sub *sub;
    s8 pad2[0x1D8 - 0x15C];
    u8 flags;
} Obj_MapObj_GetCamera;

typedef struct {
    s8 pad[0x1C];
    u16 key;
    s8 pad2[3];
    s8 v;
    s8 pad3[0xE];
} Ent_MapObj_SetNodeFlag;

typedef struct {
    s32 id;
    s8 pad[0x68];
    u16 n;
    s8 pad1[0x134 - 0x6E];
    Ent_MapObj_SetNodeFlag *ents;
    s8 pad2[0x1D8 - 0x138];
    u8 flags;
} Obj_MapObj_GetSfxMatrix_;

typedef struct {
    s8 pad[0x1C];
    u16 key;
    s8 pad2[0x12];
} Ent;

typedef struct {
    s32 id;
    s8 pad[0xA8];
    Ent *cur;
    s8 pad1[0x134 - 0xB0];
    Ent *ents;
} Obj_MapObj_GetCount;

typedef struct {
    u8 pad[0x1A];
    u16 x1A;
    u8 pad1C[0x14];
} E;

typedef struct {
    s32 x0;
    u8 pad4[0xAC];
    E *xB0;
    u8 padB4[0x84];
    E *x138;
} X;

extern s32 map_sbss_00201E80;
extern MapObjArea **player_sbss_002022BC;

void Sfx_SetFlag(void *, int);

static inline s32 isActiveSfxSlot(MapSfxArea **slot) {
    s32 active;

    if (slot != NULL) {
        active = ((*slot)->flags & 1) != 0;
    } else {
        active = 0;
    }
    return active;
}

static inline MapSfxArea **getMapAreaSlot(s32 index) {
    return ((MapSfxArea ***)&map_sbss_00201E80)[index];
}

static inline MapSfxArea *findSfxArea(s32 id) {
    MapSfxArea **slot = getMapAreaSlot(2);
    MapSfxArea *area = NULL;

    if (isActiveSfxSlot(slot) && (*slot)->id == id) {
        area = *slot;
    }
    if (isActiveSfxSlot(slot = getMapAreaSlot(3)) && (*slot)->id == id) {
        area = *slot;
    }
    return area;
}

static inline s32 findSfxIndex(MapSfxArea *area, s32 key) {
    s32 i;

    if (area == NULL) {
        return -1;
    }
    for (i = 0; i < area->entryCount; i++) {
        if (key == area->entries[i].id % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_SetSfxMatrix(s32 id, s32 key, Mtx *matrix) {
    s32 index;
    MapObjArea *area;

    area = findSfxArea(id);
    index = findSfxIndex(findSfxArea(id), key);
    if (area != NULL && index != -1) {
        Sfx_SetMatrixOrAim(((MapSfxSlot *)area->x190)[index].effect, matrix);
    }
}

void MapObj_GetSfxMatrix(s32 id, s32 key, Mtx *matrix) {
    s32 index;
    MapObjArea *area;

    area = findSfxArea(id);
    index = findSfxIndex(findSfxArea(id), key);
    if (area != NULL && index != -1) {
        Sfx_GetMatrix(((MapSfxSlot *)area->x190)[index].effect, (f32(*)[4])matrix);
    }
}

#define C (((Chr_MapObj_SetSfxFlag ***)&map_sbss_00201E80)[2])
#define D (((Chr_MapObj_SetSfxFlag ***)&map_sbss_00201E80)[3])

static inline s32 ok_MapObj_SetSfxFlag(Chr_MapObj_SetSfxFlag **p) {
    s32 r;

    if (p != 0) {
        r = ((*p)->x1D8 & 1) != 0;
    } else {
        r = 0;
    }
    return r;
}

static inline Chr_MapObj_SetSfxFlag *find_MapObj_SetSfxFlag(s32 id) {
    Chr_MapObj_SetSfxFlag **c = C;
    Chr_MapObj_SetSfxFlag *r = 0;

    if (ok_MapObj_SetSfxFlag(c) && (*c)->id == id) {
        r = *c;
    }
    if (ok_MapObj_SetSfxFlag(c = D) && (*c)->id == id) {
        r = *c;
    }
    return r;
}

static inline s32 lookup_MapObj_SetSfxFlag(Chr_MapObj_SetSfxFlag *c, s32 key) {
    s32 i;

    if (c == 0) {
        return -1;
    }
    for (i = 0; i < c->n; i++) {
        if (key == c->ents[i].id % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_SetSfxFlag(s32 id, s32 key, s32 a2) {
    s32 idx;
    Chr_MapObj_SetSfxFlag *t;

    t = find_MapObj_SetSfxFlag(id);
    idx = lookup_MapObj_SetSfxFlag(find_MapObj_SetSfxFlag(id), key);
    if (t != 0 && idx != -1) {
        Slot_MapObj_SetSfxFlag *s = &t->x190[idx];

        s->b1 = 1;
        Sfx_SetFlag((void *)(s->a), (int)(a2));
    }
}

#undef C
#undef D
#undef C
#undef D

#define C (((Obj_MapObj_GetSfxMatrix ***)&map_sbss_00201E80)[2])
#define D (((Obj_MapObj_GetSfxMatrix ***)&map_sbss_00201E80)[3])

static inline s32 IS(MapObjArea **p) {
    if (p != NULL) {
        return (((MapObjArea *)*p)->x1D8b & 1) != 0;
    } else {
        return 0;
    }
}

static inline s32 IS2(MapObjArea **p) {
    s32 r = 0;

    if (p != NULL) {
        r = (((MapObjArea *)*p)->x1D8b & 1) != 0;
    }
    return r;
}

s32 MapObj_SetCamera(s32 arg0, f32 a, f32 b, f32 c, f32 d) {
    Obj_MapObj_GetSfxMatrix *v0 = NULL;
    s32 v1;

    if (C != NULL) {
        v1 = (((MapObjArea *)*C)->x1D8b & 1) != 0;
    } else {
        v1 = 0;
    }
    if (v1 != 0) {
        if ((*C)->id == arg0) {
            v0 = *C;
        }
    }
    v1 = D ? (((MapObjArea *)*D)->x1D8b & 1) != 0 : 0;
    if (v1 != 0) {
        if ((*D)->id == arg0) {
            v0 = *D;
        }
    }
    if (v0 == NULL) {
        return -1;
    }
    v0->p[0xB6] = a;
    v0->p[0xB7] = b;
    v0->p[0xB8] = c;
    v0->p[0xB9] = d;
    return 1;
}

#undef C
#undef D
#undef C
#undef D

#define P8 M2C_FIELD(&map_sbss_00201E80, Obj_MapObj_GetCamera ***, 8)
#define PC M2C_FIELD(&map_sbss_00201E80, Obj_MapObj_GetCamera ***, 0xC)

static inline s32 isAct_MapObj_GetSfxMatrix(Obj_MapObj_GetCamera **p) {
    if (p != NULL) {
        return ((*p)->flags & 1) != 0;
    }
    return 0;
}

static inline Obj_MapObj_GetCamera *findObj_MapObj_GetSfxMatrix(s32 id) {
    Obj_MapObj_GetCamera *r = NULL;

    if (isAct_MapObj_GetSfxMatrix(P8) && (*P8)->id == id) {
        r = *P8;
    }
    if (isAct_MapObj_GetSfxMatrix(PC) && (*PC)->id == id) {
        r = *PC;
    }
    return r;
}

s32 MapObj_GetCamera(s32 id, f32 *a, f32 *b, f32 *c, f32 *d) {
    Obj_MapObj_GetCamera *o = findObj_MapObj_GetSfxMatrix(id);

    if (o == NULL) {
        return -1;
    }
    *a = o->sub->a;
    *b = o->sub->b;
    *c = o->sub->c;
    *d = o->sub->d;
    return 1;
}

#undef P8
#undef PC
#undef C
#undef D
#undef P8
#undef PC

#define P8 M2C_FIELD(&map_sbss_00201E80, Obj_MapObj_GetSfxMatrix_ ***, 8)
#define PC M2C_FIELD(&map_sbss_00201E80, Obj_MapObj_GetSfxMatrix_ ***, 0xC)

static inline s32 isAct_MapObj_SetNodeFlag(Obj_MapObj_GetSfxMatrix_ **p) {
    if (p != NULL) {
        return ((*p)->flags & 1) != 0;
    }
    return 0;
}

static inline Obj_MapObj_GetSfxMatrix_ *findObj_MapObj_SetNodeFlag(s32 id) {
    Obj_MapObj_GetSfxMatrix_ *r = NULL;

    if (isAct_MapObj_SetNodeFlag(P8) && (*P8)->id == id) {
        r = *P8;
    }
    if (isAct_MapObj_SetNodeFlag(PC) && (*PC)->id == id) {
        r = *PC;
    }
    return r;
}

static inline Ent_MapObj_SetNodeFlag *findE(Obj_MapObj_GetSfxMatrix_ *obj, s32 key) {
    s32 i;

    if (obj == NULL) {
        return NULL;
    }
    for (i = 0; i < obj->n; i++) {
        if (key == obj->ents[i].key) {
            return &obj->ents[i];
        }
    }
    return NULL;
}

s32 MapObj_SetNodeFlag(s32 arg0, s32 arg1, s8 arg2) {
    Ent_MapObj_SetNodeFlag *e = findE(findObj_MapObj_SetNodeFlag(arg0), arg1);

    if (e == NULL) {
        return -1;
    }
    e->v = arg2;
    return 1;
}

#undef P8
#undef PC
#undef C
#undef D
#undef P8
#undef PC

static inline s32 idx(s32 *out) {
    Obj_MapObj_GetCount *o;

    if (player_sbss_002022BC != NULL) {
        o = (Obj_MapObj_GetCount *)*(s32 *)player_sbss_002022BC;
    } else {
        return -1;
    }
    if (player_sbss_002022BC == NULL) {
        if (out) {
            *out = -1;
        }
        return -1;
    }
    if (out) {
        *out = o->id;
    }
    if (o->cur) {
        return o->cur - o->ents;
    }
    return -1;
}

s32 MapObj_GetCount(int *out) {
    Obj_MapObj_GetCount *o;
    s32 i;

    if (player_sbss_002022BC != NULL) {
        o = *player_sbss_002022BC;
    } else {
        return -1;
    }
    i = idx(out);
    if (i == -1) {
        return -1;
    } else {
        return o->ents[i].key;
    }
}

static inline s32 cur(X **pp, X *x, s32 *out) {
    if (pp == 0) {
        if (out) {
            *out = -1;
        }
        return -1;
    }
    if (out) {
        *out = x->x0;
    }
    if (x->xB0) {
        return x->xB0 - x->x138;
    }
    return -1;
}

s32 MapObj_GetCountB(s32 *out) {
    X *x;
    s32 i;

    if (player_sbss_002022BC) {
        x = *player_sbss_002022BC;
    } else {
        return -1;
    }
    i = cur(player_sbss_002022BC, x, out);
    if (i == -1) {
        return -1;
    }
    return x->x138[i].x1A;
}
