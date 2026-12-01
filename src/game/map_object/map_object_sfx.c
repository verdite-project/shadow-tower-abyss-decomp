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
    s32 a;
    u8 b0 : 1;
    u8 b1 : 1;
} Slot_MapObj_SetSfxFlag;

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
    s8 pad[0x1C];
    u16 key;
    s8 pad2[3];
    s8 v;
    s8 pad3[0xE];
} Ent_MapObj_SetNodeFlag;

typedef struct {
    s8 pad[0x1C];
    u16 key;
    s8 pad2[0x12];
} Ent;

/* MapObj_GetCount only matches reading MapObjArea.parts through a typed pointer. */
typedef struct {
    s8 pad[0x134];
    Ent *parts;
} AreaParts;

extern s32 map_sbss_00201E80;
extern MapObjArea **player_sbss_002022BC;

void Sfx_SetFlag(void *, int);

static inline s32 isActiveSfxSlot(MapObjArea **slot) {
    s32 active;

    if (slot != NULL) {
        active = ((*slot)->flags.b & 1) != 0;
    } else {
        active = 0;
    }
    return active;
}

static inline MapObjArea **getMapAreaSlot(s32 index) {
    return ((MapObjArea ***)&map_sbss_00201E80)[index];
}

static inline MapObjArea *findSfxArea(s32 id) {
    MapObjArea **slot = getMapAreaSlot(2);
    MapObjArea *area = NULL;

    if (isActiveSfxSlot(slot) && (*slot)->id == id) {
        area = *slot;
    }
    if (isActiveSfxSlot(slot = getMapAreaSlot(3)) && (*slot)->id == id) {
        area = *slot;
    }
    return area;
}

static inline s32 findSfxIndex(MapObjArea *area, s32 key) {
    s32 i;

    if (area == NULL) {
        return -1;
    }
    for (i = 0; i < area->sfx_count; i++) {
        if (key == ((MapSfxEntry *)area->sfx_entries)[i].id % 100) {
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
        Sfx_SetMatrixOrAim(((MapSfxSlot *)area->sfx_slots)[index].effect, matrix);
    }
}

void MapObj_GetSfxMatrix(s32 id, s32 key, Mtx *matrix) {
    s32 index;
    MapObjArea *area;

    area = findSfxArea(id);
    index = findSfxIndex(findSfxArea(id), key);
    if (area != NULL && index != -1) {
        Sfx_GetMatrix(((MapSfxSlot *)area->sfx_slots)[index].effect, (f32(*)[4])matrix);
    }
}

#define C (((MapObjArea ***)&map_sbss_00201E80)[2])
#define D (((MapObjArea ***)&map_sbss_00201E80)[3])

static inline s32 ok_MapObj_SetSfxFlag(MapObjArea **p) {
    s32 r;

    if (p != 0) {
        r = ((*p)->flags.b & 1) != 0;
    } else {
        r = 0;
    }
    return r;
}

static inline MapObjArea *find_MapObj_SetSfxFlag(s32 id) {
    MapObjArea **c = C;
    MapObjArea *r = 0;

    if (ok_MapObj_SetSfxFlag(c) && (*c)->id == id) {
        r = *c;
    }
    if (ok_MapObj_SetSfxFlag(c = D) && (*c)->id == id) {
        r = *c;
    }
    return r;
}

static inline s32 lookup_MapObj_SetSfxFlag(MapObjArea *c, s32 key) {
    s32 i;

    if (c == 0) {
        return -1;
    }
    for (i = 0; i < c->sfx_count; i++) {
        if (key == ((MapSfxEntry *)c->sfx_entries)[i].id % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_SetSfxFlag(s32 id, s32 key, s32 a2) {
    s32 idx;
    MapObjArea *t;

    t = find_MapObj_SetSfxFlag(id);
    idx = lookup_MapObj_SetSfxFlag(find_MapObj_SetSfxFlag(id), key);
    if (t != 0 && idx != -1) {
        Slot_MapObj_SetSfxFlag *s = &((Slot_MapObj_SetSfxFlag *)t->sfx_slots)[idx];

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
        return (((MapObjArea *)*p)->flags.b & 1) != 0;
    } else {
        return 0;
    }
}

static inline s32 IS2(MapObjArea **p) {
    s32 r = 0;

    if (p != NULL) {
        r = (((MapObjArea *)*p)->flags.b & 1) != 0;
    }
    return r;
}

s32 MapObj_SetCamera(s32 arg0, f32 a, f32 b, f32 c, f32 d) {
    Obj_MapObj_GetSfxMatrix *v0 = NULL;
    s32 v1;

    if (C != NULL) {
        v1 = (((MapObjArea *)*C)->flags.b & 1) != 0;
    } else {
        v1 = 0;
    }
    if (v1 != 0) {
        if ((*C)->id == arg0) {
            v0 = *C;
        }
    }
    v1 = D ? (((MapObjArea *)*D)->flags.b & 1) != 0 : 0;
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

#define P8 M2C_FIELD(&map_sbss_00201E80, MapObjArea ***, 8)
#define PC M2C_FIELD(&map_sbss_00201E80, MapObjArea ***, 0xC)

static inline s32 isAct_MapObj_GetSfxMatrix(MapObjArea **p) {
    if (p != NULL) {
        return ((*p)->flags.b & 1) != 0;
    }
    return 0;
}

static inline MapObjArea *findObj_MapObj_GetSfxMatrix(s32 id) {
    MapObjArea *r = NULL;

    if (isAct_MapObj_GetSfxMatrix(P8) && (*P8)->id == id) {
        r = *P8;
    }
    if (isAct_MapObj_GetSfxMatrix(PC) && (*PC)->id == id) {
        r = *PC;
    }
    return r;
}

s32 MapObj_GetCamera(s32 id, f32 *a, f32 *b, f32 *c, f32 *d) {
    MapObjArea *o = findObj_MapObj_GetSfxMatrix(id);

    if (o == NULL) {
        return -1;
    }
    *a = ((Sub *)o->sys)->a;
    *b = ((Sub *)o->sys)->b;
    *c = ((Sub *)o->sys)->c;
    *d = ((Sub *)o->sys)->d;
    return 1;
}

#undef P8
#undef PC
#undef C
#undef D
#undef P8
#undef PC

#define P8 M2C_FIELD(&map_sbss_00201E80, MapObjArea ***, 8)
#define PC M2C_FIELD(&map_sbss_00201E80, MapObjArea ***, 0xC)

static inline s32 isAct_MapObj_SetNodeFlag(MapObjArea **p) {
    if (p != NULL) {
        return ((*p)->flags.b & 1) != 0;
    }
    return 0;
}

static inline MapObjArea *findObj_MapObj_SetNodeFlag(s32 id) {
    MapObjArea *r = NULL;

    if (isAct_MapObj_SetNodeFlag(P8) && (*P8)->id == id) {
        r = *P8;
    }
    if (isAct_MapObj_SetNodeFlag(PC) && (*PC)->id == id) {
        r = *PC;
    }
    return r;
}

static inline Ent_MapObj_SetNodeFlag *findE(MapObjArea *obj, s32 key) {
    s32 i;

    if (obj == NULL) {
        return NULL;
    }
    for (i = 0; i < obj->part_count; i++) {
        if (key == ((Ent_MapObj_SetNodeFlag *)obj->parts)[i].key) {
            return &((Ent_MapObj_SetNodeFlag *)obj->parts)[i];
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
    MapObjArea *o;

    if (player_sbss_002022BC != NULL) {
        o = (MapObjArea *)*(s32 *)player_sbss_002022BC;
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
    if (((Ent *)o->unk_AC)) {
        return ((Ent *)o->unk_AC) - ((Ent *)o->parts);
    }
    return -1;
}

s32 MapObj_GetCount(int *out) {
    AreaParts *o;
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
        return o->parts[i].key;
    }
}

static inline s32 cur(MapObjArea **pp, MapObjArea *x, s32 *out) {
    if (pp == 0) {
        if (out) {
            *out = -1;
        }
        return -1;
    }
    if (out) {
        *out = x->id;
    }
    if (((MapObjEntry *)x->unk_B0)) {
        return ((MapObjEntry *)x->unk_B0) - x->entries;
    }
    return -1;
}

s32 MapObj_GetCountB(s32 *out) {
    MapObjArea *x;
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
    return x->entries[i].id;
}
