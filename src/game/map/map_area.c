#include "m2c.h"
#include "game/collision_mesh.h"
#include "game/core.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/map.h"
#include "game/model.h"
#include "game/sound.h"
#include "game/data.h"
#include "game/enemy.h"
#include "sdk/math.h"
#include "game/map_object.h"
#include "game/math.h"
#include "game/item.h"
#include "game/save.h"
#include "game/player.h"
/* a view of MdlRes, not merged */
typedef struct {
    u8 pad00[0x10];
    u8 **data;
    u16 count16;
    u16 count8;
    u16 count4;
    u16 pad1A;
    u16 meshCount;
    u8 pad1E[0x22];
    u8 records[1];
} MapCastModel;

typedef struct {
    MdlRes *model;
} MapCastResource;

typedef struct {
    u8 pad00[0x1A];
    s16 index;
    u8 pad1C[0x14];
} MapCastSection;

typedef struct {
    s32 frameHandle;
    Flags8 flags;
    u8 pad05[3];
} MapCastElement;

typedef struct {
    u8 pad00[4];
    MapCastResource *resource;
    u8 pad08[0x64];
    u16 partCount;
    u8 pad6E[0xC6];
    MapCastSection *sections;
    u8 pad138[0x40];
    MapCastElement *elements;
    u8 pad17C[0x5C];
    Flags8 flags;
} MapCastObject;

/* a view of MdlBone, not merged */
typedef struct {
    Mtx transform;
    u8 pad40[0xF2];
    u8 meshIndex;
    u8 pad133[0xD];
} MapCastFrame;

typedef struct {
    u8 pad00[0xC0];
    MapCastFrame frames[1];
} MapCastFrames;

typedef struct {
    u8 pad[0xC0];
    MdlBone el[1];
} B;

typedef struct {
    s32 off;
    s32 pad[3];
} Ent;

typedef struct {
    u8 pad[0x10];
    u8 **p;
    u8 pad14[0x2C];
    Ent t[1];
} H_Map_GetNodeTransform;

typedef struct {
    u128 q[10];
} Big;

typedef struct {
    f32 x, y, z;
    s16 rx, ry, rz;
    u16 sx, sy, sz;
    s16 x18;
    u8 pad1A[6];
    u8 x20;
    s8 x21;
    u8 pad22[2];
    u8 x24;
    s8 x25;
    u8 pad26[2];
    Flags8 f28;
    u8 pad29[3];
    Key x2C;
} E_Map_DrawArea;

typedef struct {
    s32 **h;
    Flags8 f;
    u8 pad[3];
} P8_Map_DrawArea;

/* a view of MdlBone, not merged */
typedef struct {
    u8 pad[0xC0];
    Mtx m0;
    Mtx m1;
} N;

/* a view of MapObjArea, not merged */
typedef struct O_Map_DrawArea O_Map_DrawArea;

/* a view of MdlBone, not merged */
typedef struct {
    Mtx m[5];
} El_Map_DrawArea;

typedef struct {
    u8 pad[0xBA];
    u16 xBA;
    u8 xBC;
} D;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
} F;

typedef struct {
    u8 pad[0x20];
    s32 x20;
    u8 pad24[0x64];
    s16 x88;
    s16 x8A;
    u8 pad8c[0x158 - 0x8C];
    D *x158;
    u8 pad15c[0x1D8 - 0x15C];
    F x1D8;
} O_Map_Draw;

typedef struct {
    char pad[0xBA];
    u16 h;
} T_Map_UpdateTexAnim;

typedef struct {
    char pad[0x158];
    T_Map_UpdateTexAnim *t;
} Obj;

typedef struct {
    Vec v[8];
} V8;

typedef struct {
    u8 pad[0xA0];
} A0;

typedef struct {
    u8 pad[0x1C];
    u8 bit;
    u8 pad2[0xF];
} E_Map_UpdateSfxVisibility;

typedef struct {
    s8 *p;
    u8 b0 : 1;
    u8 b1 : 1;
} Slot;

typedef struct {
    u8 pad0[0x78];
    u16 n;
    u8 pad7A[0x12];
    s16 i8C;
    s16 i8E;
    u8 pad90[0xC0];
    E_Map_UpdateSfxVisibility *elems;
    s32 *tbl;
    u8 pad158[0x38];
    Slot *slots;
    u8 pad194[0x44];
    u8 f0 : 1;
} O_Map_UpdateSfxVisibility;

typedef struct {
    u8 t : 2;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
} EF;

typedef struct {
    f32 x, y, z;
    u8 padC[0xC];
    u16 x18;
    u16 x1A;
    u16 x1C;
    u16 x1E;
    u16 x20;
    u16 x22;
    u16 x24;
    u16 x26;
    u16 x28;
    u16 x2A;
    u8 x2C;
    u8 pad2D[3];
    EF x30;
    u8 pad31[0x23];
} E_Map_UpdateEnemySpawns;

typedef struct {
    Actor **x0;
    s32 x4;
} S_Map_UpdateEnemySpawns;

typedef struct {
    u8 pad[0xC4];
    u8 xC4;
} P158;

/* a view of MapObjArea, not merged */
typedef struct {
    s32 x0;
    u8 pad4[0xC];
    Vec x10;
    u8 pad20[0x50];
    u16 x70;
    u8 pad72[0x1E];
    u32 x90[2];
    u32 x98[2];
    u32 xA0[2];
    u32 xA8;
    u8 padAC[0x90];
    E_Map_UpdateEnemySpawns *x13C;
    u8 pad140[0x18];
    P158 *x158;
    u8 pad15C[0x20];
    S_Map_UpdateEnemySpawns *x17C;
} O_Map_UpdateEnemySpawns;

typedef struct {
    s32 **obj;
} P8_Map_UpdateBones;

typedef struct {
    u8 pad[0x10];
    f32 v[3];
    s32 x1C;
    s32 x20;
    u8 pad24[0x154];
    Rec40a ***x178;
    u8 pad17C[0x5C];
    u8 b0 : 1;
} O_Map_SetOrigin;

typedef struct O_Map_RecenterWorld {
    s8 pad0[0x10];
    f32 pos[3];
    s32 x1C;
    s32 x20;
    s8 pad24[0x154];
    struct O_Map_RecenterWorld ***x178;
    s8 pad17C[0x5C];
    u8 x1D8;
} O_Map_RecenterWorld;

typedef struct {
    s32 pad[3];
    s32 c;
} E_Map_ResetArea;

/* a view of MapObjArea, not merged */
typedef struct {
    s32 pad0;
    s32 ***p4;
    s32 **p8;
    s32 padc[7];
    s32 o[15];
    s32 o64, o68;
    u16 n[11];
    u16 pad82;
    u8 pad84[0x134 - 0x84];
    s32 r[24];
    E_Map_ResetArea *e;
} S_Map_ResetArea;

extern Mtx matrix_from_data_001F2170;
extern MapObjArea **player_sbss_002022BC;
extern u32 sound_sbss_002022B8;
extern Big glow_init_bss_0030D0E0;
extern MapObjArea **map_sbss_00201E88[2];
extern s32 map_sbss_00201E80;
extern f32 gfx_build_view_matrices_bss_004B4BD0[0x4];

void *Mdl_GetFrameData(void *);
void sceVu0CopyVector(void *, void *);
void sceVu0CopyMatrix(void *, void *);
void sceVu0AddVector(Vec *, Vec *, Vec *);
void sceVu0ApplyMatrix(Vec *, f32 *, Vec *);
void Mdl_DrawLitWrap(s8 *, Big *, Vec *, f32 *, s32, s32);
void Mdl_DrawMeshesD(s32, s32 *, s8 *, s32, Key);
void MapObj_DrawAll(MapObjArea *, s32 (*)(s32 **, Key), u32, u32, s16);
void Mdl_SetLayerForMesh(void *, Rec4D, s32);
void Fog_BuildPlanes(O *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *);
void Sfx_SetFlag(FxInstance *, int);
s32 Rand_Next(void);
void Mdl_UpdateBoneMatricesCur(void *, void *);
void sceVu0ScaleVector(f32, f32 *, f32 *);

static inline void recordCastHit(CollMeshHit *hit, MapCastObject *object, MdlRes *model, s32 part) {
    hit->model = model;
    hit->part = part;
    hit->object = object;
    hit->element = NULL;
    hit->section = NULL;
}

s32 MapColl_CapsuleCastAll(
        MapCastObject *object, CollMeshHit *hit, Vec *endpoints, u8 mask, u8 firstHit) {
    MapCastElement *element;
    MapCastModel *model;
    s32 part;
    s32 found;
    MapCastFrames *frames;
    MapCastSection *section;
    CollMeshOffsets *meshes;
    u8 *data;
    s32 *offsets;
    u32 meshIndex;

    found = 0;
    if (!mask || object == NULL) {
        return 0;
    }
    if (object->flags.f.b1 || !object->flags.f.b0) {
        return 0;
    }
    if (object->resource == NULL || (model = object->resource->model) == NULL) {
        return 0;
    }
    section = object->sections;
    element = object->elements;
    meshes = (CollMeshOffsets *)((u32)model->records + model->count16 * 16 + model->count8 * 8 +
                                 model->count4 * 4);
    data = *model->data;
    frames = (MapCastFrames *)Mdl_GetFrameData((void *)(element->frameHandle));
    if (frames == NULL || model->meshCount == 0) {
        return 0;
    }
    for (part = 0; part < object->partCount; part++, section++, element++) {
        if (section->index != -1 && element->flags.f.b0 && !element->flags.f.b1) {
            meshIndex = frames->frames[part + 1].meshIndex;
            if (meshIndex != 0xFF && meshIndex < model->meshCount) {
                offsets = meshes[meshIndex];
                if (offsets[MESH_COUNTS] != 0 && offsets[MESH_BOUNDS] != 0 &&
                        Coll_CapsuleVsMesh(hit, offsets, data, endpoints, endpoints + 1,
                                &frames->frames[part + 1].transform, mask, 1)) {
                    recordCastHit(hit, object, model, part);
                    found = 1;
                    if (firstHit) {
                        return found;
                    }
                }
            }
        }
    }
    return found;
}

s32 MapColl_SphereCastAll(
        MapCastObject *object, CollMeshHit *hit, Vec *sphere, u8 mask, u8 firstHit) {
    MapCastElement *element;
    MapCastModel *model;
    s32 part;
    s32 found;
    MapCastFrames *frames;
    MapCastSection *section;
    CollMeshOffsets *meshes;
    u8 *data;
    s32 *offsets;
    u32 meshIndex;

    found = 0;
    if (!mask || object == NULL) {
        return 0;
    }
    if (object->flags.f.b1 || !object->flags.f.b0) {
        return 0;
    }
    if (object->resource == NULL || (model = object->resource->model) == NULL) {
        return 0;
    }
    section = object->sections;
    element = object->elements;
    meshes = (CollMeshOffsets *)((u32)model->records + model->count16 * 16 + model->count8 * 8 +
                                 model->count4 * 4);
    data = *model->data;
    frames = (MapCastFrames *)Mdl_GetFrameData((void *)(element->frameHandle));
    if (frames == NULL || model->meshCount == 0) {
        return 0;
    }
    for (part = 0; part < object->partCount; part++, section++, element++) {
        if (section->index != -1 && element->flags.f.b0 && !element->flags.f.b1) {
            meshIndex = frames->frames[part + 1].meshIndex;
            if (meshIndex != 0xFF && meshIndex < model->meshCount) {
                offsets = meshes[meshIndex];
                if (offsets[MESH_COUNTS] != 0 && offsets[MESH_BOUNDS] != 0 &&
                        Coll_SphereVsMesh(hit, offsets, data, sphere,
                                &frames->frames[part + 1].transform, mask, 1)) {
                    recordCastHit(hit, object, model, part);
                    found = 1;
                    if (firstHit) {
                        return found;
                    }
                }
            }
        }
    }
    return found;
}

void Map_GetNodeTransform(H_Map_GetNodeTransform *h, B *base, s32 i, Vec *v, Mtx *m) {
    Ent *t;
    MdlBone *el;
    u8 *p;
    s32 e;
    u8 b;

    t = h->t;
    el = &base->el[i];
    p = *h->p;
    b = el->index;
    if (b == 0xFF) {
        sceVu0CopyVector(v, &zero_vec_003139A0);
        sceVu0CopyMatrix(m, &matrix_from_data_001F2170);
    } else {
        e = (s32)p + t[b].off;
        if (*(u8 *)(e + 0xF) & 1) {
            sceVu0CopyVector(v, (void *)(e + 0x10));
            sceVu0CopyMatrix(m, el);
        } else {
            sceVu0CopyVector(v, &zero_vec_003139A0);
            sceVu0CopyMatrix(m, &matrix_from_data_001F2170);
        }
    }
}

struct O_Map_DrawArea {
    u8 pad0[0x6C];
    u16 n;
    u8 pad6E[0x88 - 0x6E];
    u16 x88;
    u8 pad8A[2];
    s16 x8C;
    s16 x8E;
    u8 pad90[0x134 - 0x90];
    E_Map_DrawArea *x134;
    u8 pad138[0x154 - 0x138];
    u32 *x154;
    u8 pad158[0x178 - 0x158];
    P8_Map_DrawArea *x178;
    u8 pad17C[0x188 - 0x17C];
    Big *x188;
    u8 pad18C[0x1D8 - 0x18C];
    Flags8 f1D8;
};

static inline void mk(E_Map_DrawArea *e, N *s1, s32 i, s32 j) {
    f32 pos[4];
    f32 rot[4];
    f32 scl[4];
    u32 k;

    for (k = 0; k < 3; k++) {
        pos[k] = ((f32 *)e)[k];
        rot[k] = 0.00024414062f * ((s16 *)e)[k + 6];
        scl[k] = 0.00024414062f * u2f(((u16 *)e)[k + 9]);
    }
    pos[3] = 1.0f;
    rot[3] = 0.0f;
    scl[3] = 1.0f;
    Mtx_Compose(&((El_Map_DrawArea *)s1)[i + 1].m[j], pos, rot, scl);
}

static inline void mk2(E_Map_DrawArea *e, N *s1, s32 i, s32 j) {
    f32 pos[4];
    f32 rot[4];
    f32 scl[4];
    s32 k;

    for (k = 0; k < 3; k++) {
        pos[k] = (&e->x)[k];
        rot[k] = 0.00024414062f * (&e->rx)[k];
        scl[k] = 0.00024414062f * u2f((&e->sx)[k]);
    }
    pos[3] = 1.0f;
    rot[3] = 0.0f;
    scl[3] = 1.0f;
    Mtx_Compose(&((El_Map_DrawArea *)s1)[i + 1].m[j], pos, rot, scl);
}

void Map_DrawArea(O_Map_DrawArea *o, s32 (*cb)(s32 **, Key)) {
    u32 *tb;
    u32 m1;
    u32 m2;
    u32 m3;
    s16 id;
    s32 c0;
    s32 k;
    s32 **fp;
    s32 i;
    N *s1;
    E_Map_DrawArea *e;
    P8_Map_DrawArea *p;
    O_Map_DrawArea *a;
    s16 j;
    u32 bit;
    s8 *r;
    s32 s4;
    El_Map_DrawArea *b;
    Key key;
    Vec V;
    Vec X;
    Vec D;
    f32 B[12];
    Vec A;
    Vec C;

    tb = o->x154;
    m1 = 0;
    m2 = 0;
    m3 = 0;
    if (!o->f1D8.f.b0) {
        return;
    }
    id = o->x8C;
    if (o->x8E != -2) {
        id = o->x8E;
    }
    k = id;
    if (k != -1) {
        m1 = tb[k];
    }
    if (player_sbss_002022BC != 0 && (a = *player_sbss_002022BC) != 0 && a != o) {
        j = a->x8C;
        if (a->x8E != -2) {
            j = a->x8E;
        }
        if (j != -1) {
            m2 = a->x154[j + 0x20];
        }
    }
    fp = o->x178->h;
    s1 = (N *)Mdl_GetFrameData((void *)((s32)fp));
    e = o->x134;
    p = o->x178;
    c0 = **(s32 **)*fp;
    for (i = 0; i < o->n; i++, e++, p++) {
        key.w = e->x2C.w;
        if (e->x18 == -1) {
            continue;
        }
        if (e->f28.f.b0) {
            continue;
        }
        if (!p->f.f.b0) {
            continue;
        }
        e->f28.f.b4 = 0;
        if (k == -1) {
            if (!key.f.b.f.b5) {
                continue;
            }
            if (e->x24 != 0 && sound_sbss_002022B8 != e->x24) {
                continue;
            }
            bit = 1 << e->x20;
            if (!(m2 & bit)) {
                continue;
            }
        } else {
            bit = 1 << e->x20;
            if (!(m1 & bit)) {
                continue;
            }
        }
        m3 |= bit;
        e->f28.f.b4 = 1;
        if (cb(fp, key) != 0) {
            continue;
        }
        if (e->f28.f.b2) {
            mk(e, s1, i, 5);
            mk2(e, s1, i, 3);
            b = &((El_Map_DrawArea *)s1)[i + 1];
            Player_GetHeadPos(&V);
            sceVu0AddVector(&(&b[1].m[0])->m[3], &(&b[1].m[0])->m[3], &V);
            sceVu0AddVector(&(&b->m[3])->m[3], &(&b->m[3])->m[3], &V);
            ((El_Map_DrawArea *)s1)[i + 2].m[0].m[3].w = 1.0f;
            ((El_Map_DrawArea *)s1)[i + 1].m[3].m[3].w = 1.0f;
        }
        r = e->f28.f.b5 ? Map_FindSfxEntry(o, e->x25) : 0;
        if (r != 0) {
            Light_CopyColor(&X, r + 0x20);
            Fog_SetReg(&X, r + 0x10);
        } else {
            Fog_ApplyDefault();
        }
        s4 = e->x21;
        Map_GetNodeTransform((void *)c0, s1, i + 1, &A, B);
        sceVu0CopyVector(&C, &D);
        sceVu0CopyVector(&D, &zero_vec_003139A0);
        {
            f32 w;

            D.w = 1.0f;
            w = A.w;
            A.w = 1.0f;
            sceVu0ApplyMatrix(&A, B, &A);
            A.w = w;
        }
        sceVu0CopyVector(&D, &C);
        if ((s8)s4 == -1) {
            Mdl_DrawLitWrap((s8 *)s1, &glow_init_bss_0030D0E0, &A, B, 0xC, 0);
        } else {
            Mdl_DrawLitWrap((s8 *)s1, &o->x188[(s8)s4], &A, B, 0xC, 0);
        }
        Mdl_DrawMeshesD(**(s32 **)*fp, *fp, (s8 *)s1, i + 1, key);
        o->x88++;
    }
    GsPkt_CloseChain();
    MapObj_DrawAll(o, cb, m1, m3, id);
}

s32 Map_FilterOpaque(void *a, Rec4D h) {
    if (!h.f) {
        return 1;
    }
    Mdl_SetLayerForMesh(a, h, 0);
    return 0;
}

s32 Map_FilterTranslucent(void *a, Rec4C h) {
    if (h.f) {
        return 1;
    }
    Mdl_SetLayerForMesh(a, *(Rec4D *)&h, 3);
    return 0;
}

void Map_Draw(s32 o_in) {
    O_Map_Draw *o = (O_Map_Draw *)o_in;

    o->x88 = 0;
    o->x8A = 0;
    if (!o->x1D8.b2 && !o->x1D8.b3) {
        Gfx_SetFogScale(u2f(o->x158->xBA));
        if (o->x158->xBC & 1) {
            Map_DrawArea(o, Map_FilterOpaque);
        }
        Map_DrawArea(o, Map_FilterTranslucent);
        Mdl_FlushLayer();
        if (o->x20) {
            o->x20--;
        }
    }
}

void Map_UpdateTexAnim(s8 *o_in) {
    Obj *o = (Obj *)o_in;
    u32 v = o->t->h;

    Gfx_SetFogScale(v);
}

s32 Map_GetFogEntry(void *arg0, s32 arg1) {
    return M2C_FIELD(arg0, s32 *, 0x144) + (arg1 << 7);
}

void Map_UpdateFog(MapObjArea *a) {
    s32 i;

    for (i = 0; i < a->x74; i++) {
        V8 *q = &((V8 *)a->x144)[i];

        Fog_BuildPlanes(&((A0 *)a->x188)[i], &q->v[0], &q->v[2], &zero_vec_003139A0,
                &zero_vec_003139A0, &q->v[1], &q->v[3], &zero_vec_003139A0, &zero_vec_003139A0,
                &q->v[5], &q->v[4]);
    }
}

void Map_UpdateSfxVisibility(O_Map_UpdateSfxVisibility *o) {
    E_Map_UpdateSfxVisibility *e;
    s32 m1;
    s32 m2;
    s32 i;
    Slot *s;
    s32 off1;
    s32 off2;
    s32 idx;
    O_Map_UpdateSfxVisibility *p;
    s32 *t;
    s16 k;

    m2 = 0;
    m1 = 0;
    if (o != NULL && o->f0) {
        t = o->tbl;
        k = o->i8C;
        if (o->i8E != -2) {
            k = o->i8E;
        }
        idx = k;
        if (idx != -1) {
            m1 = t[idx];
        }
        if (player_sbss_002022BC != NULL && (p = *player_sbss_002022BC) != NULL && p != o &&
                p->i8C != -1) {
            m2 = p->tbl[p->i8C + 0x20];
        }
        i = 0;
        if (0 < o->n) {
            off1 = 0;
            off2 = 0;
            do {
                e = (E_Map_UpdateSfxVisibility *)((s8 *)o->elems + off1);
                s = (Slot *)((s8 *)o->slots + off2);
                if (s->p != NULL && !s->b1) {
                    Sfx_SetFlag(s->p, 0);
                    if (e->bit < 0x20) {
                        if (idx == -1) {
                            if (!(m2 & (1 << e->bit))) {
                            } else {
                                goto on;
                            }
                        } else if (!(m1 & (1 << e->bit))) {
                        } else {
                            goto on;
                        }
                    } else if (idx != -1) {
on:
                        Sfx_SetFlag(s->p, 1);
                    }
                }
                i++;
                off1 += 0x2C;
                off2 += 8;
            } while (i < o->n);
        }
    }
}

static inline s32 inr(E_Map_UpdateEnemySpawns *e, O_Map_UpdateEnemySpawns *o, u16 *r) {
    Vec pos;
    Vec cam;
    volatile f32 h;
    f32 d;
    s32 k;

    Player_GetPos(&cam);
    for (k = 0; k < 3; k++) {
        (&pos.x)[k] = (&e->x)[k];
    }
    pos.w = 1.0f;
    sceVu0AddVector(&pos, &pos, &o->x10);
    h = fabsf(pos.y - cam.y);
    d = Vec_DistXZ(&pos, &cam);
    if (u2f(r[0]) < d) {
        goto no;
    }
    if (r[1] == 0) {
        goto yes;
    }
    if (h <= u2f(r[1])) {
        goto yes;
    }
no:
    return 0;
yes:
    return 1;
}

void Map_UpdateEnemySpawns(O_Map_UpdateEnemySpawns *o) {
    s32 idx;
    s32 i;
    E_Map_UpdateEnemySpawns *e;
    S_Map_UpdateEnemySpawns *s;
    u32 k;
    u32 j;
    u32 mask;
    u32 *w;
    E_Map_UpdateEnemySpawns *e2;
    Actor *a;
    u32 m2;
    u32 j2;
    S_Map_UpdateEnemySpawns *s2;
    u32 *w2;

    idx = -1;
    if (map_sbss_00201E88[0] && *map_sbss_00201E88[0] == o) {
        idx = 0;
    }
    if (map_sbss_00201E88[1] && *map_sbss_00201E88[1] == o) {
        idx = 1;
    }
    for (i = 0; i < o->x70; i++) {
        e = &o->x13C[i];
        s = &o->x17C[i];
        k = e->x1A % 100;
        j = k >> 5;
        mask = 1 << (k & 31);
        if (MapState_GetCounter(o->x0, k) < e->x2C) {
            w = &o->x90[j];
            if (!(*w & mask) && inr(e, o, &e->x1E)) {
                s->x4 = Frame_IncCounter();
                s->x0 = EnemyData_Alloc(e->x18);
                Enemy_SetPartModel(*s->x0, map_sbss_00201E88[idx], i);
                *w |= mask;
            }
        }
    }
    for (i = 0; i < o->x70; i++) {
        e2 = &o->x13C[i];
        s2 = &o->x17C[i];
        k = e2->x1A % 100;
        j2 = k >> 5;
        m2 = 1 << (k & 31);
        if (s2->x0 == 0) {
            continue;
        }
        a = *s2->x0;
        if (a == 0) {
            continue;
        }
        if (!a->unk_5A0.f.b0) {
            continue;
        }
        if (a->unk_5A0.f.b0 && a->unk_5A0.f.b2) {
            if ((u8)Enemy_Get5B2b3(a) == 1) {
                Enemy_Despawn(a);
                if (!e2->x30.b3 && o->xA8) {
                    o->xA8--;
                }
                o->x98[j2] |= m2;
            } else if (!e2->x30.b3 && !inr(e2, o, &e2->x1E)) {
                Enemy_Despawn(a);
                if (o->xA8) {
                    o->xA8--;
                }
                o->x98[j2] |= m2;
            }
        } else if (MapState_GetCounter(o->x0, k) < e2->x2C) {
            if (e2->x30.t != 2 || (o->xA0[j2] & m2)) {
                if (inr(e2, o, &e2->x26)) {
                    if (!e2->x30.b3 && !(o->xA8 < o->x158->xC4)) {
                        if (!e2->x30.b4) {
                            o->x98[j2] |= m2;
                        }
                    } else if (e2->x30.t == 1) {
                        Enemy_Respawn(a);
                        if (!e2->x30.b3) {
                            o->xA8++;
                        }
                    } else {
                        w2 = &o->x98[j2];
                        if (!(*w2 & m2)) {
                            if ((u32)Rand_Next() % 100 < e2->x2A) {
                                Enemy_Respawn(a);
                                if (!e2->x30.b3) {
                                    o->xA8++;
                                }
                            }
                            *w2 |= m2;
                        }
                    }
                } else {
                    o->x98[j2] &= ~m2;
                }
            }
        }
    }
}

void Map_UpdateBones(MapObjArea *a) {
    if (a == NULL || ((P8_Map_UpdateBones *)a->x178) == NULL) {
        return;
    }
    Mdl_UpdateBoneMatricesCur(
            (*((P8_Map_UpdateBones *)a->x178)->obj), (s32 *)&matrix_from_data_001F2170);
    MapObj_ResetBones(a);
}

void Map_UpdateArea(MapObjArea *arg0_in, f32 f) {
    u8 *arg0 = (u8 *)arg0_in;
    s32 *t;

    Mdl_UpdateBoneMatricesCur(
            (void *)(***(s32 ***)(arg0 + 0x178)), (s32 *)&matrix_from_data_001F2170);
    MapObj_UpdateAll(arg0, f);
    Map_UpdateEnemySpawns(arg0);
    Map_UpdateSfxVisibility(arg0);
    t = *(s32 **)(arg0 + 0xC);
    if (t != NULL) {
        Script_RunAll(*t);
    }
}

static inline f32 diff_Map_SetOrigin(f32 *a, f32 *b) {
    f32 d;

    if ((d = a[0] - b[0]) != 0.0f) {
        return d;
    }
    if ((d = a[1] - b[1]) != 0.0f) {
        return d;
    }
    d = a[2] - b[2];
    return d != 0.0f ? d : 0.0f;
}

void Map_SetOrigin(s32 o_in, void *v_in) {
    O_Map_SetOrigin *o = (O_Map_SetOrigin *)o_in;
    f32 *v = (f32 *)v_in;

    if (diff_Map_SetOrigin(o->v, v) != 0.0f) {
        sceVu0CopyVector(o->v, v);
        o->x1C = 0;
        o->x20 = 2;
        if (o->b0) {
            sceVu0CopyVector((**o->x178)->v, o->v);
        }
    }
}

static inline f32 diff_Map_RecenterWorld(f32 *a, f32 *b) {
    f32 d;

    if ((d = a[0] - b[0]) != 0.0f) {
        return d;
    }
    if ((d = a[1] - b[1]) != 0.0f) {
        return d;
    }
    d = a[2] - b[2];
    return d != 0.0f ? d : 0.0f;
}

void Map_RecenterWorld(void) {
    f32 v[4];
    s32 side;
    O_Map_RecenterWorld **pp;
    O_Map_RecenterWorld *o;

    side = !(&map_sbss_00201E80)[1];
    if (gfx_build_view_matrices_sbss_002022C0 != 0) {
        sceVu0CopyVector(v, gfx_build_view_matrices_bss_004B4BD0);
        o = *((O_Map_RecenterWorld ***)(&map_sbss_00201E80 + 2))[side];
        if (diff_Map_RecenterWorld(o->pos, (f32 *)&zero_vec_003139A0) != 0.0f) {
            sceVu0CopyVector(o->pos, (f32 *)&zero_vec_003139A0);
            o->x1C = 0;
            o->x20 = 2;
            if (o->x1D8 & 1) {
                sceVu0CopyVector((f32 *)((s8 *)**o->x178 + 0x30), o->pos);
            }
        }
        sceVu0ScaleVector(-1.0f, v, v);
        pp = ((O_Map_RecenterWorld ***)(&map_sbss_00201E80 + 2))[!side];
        if (pp != 0) {
            o = *pp;
            if (diff_Map_RecenterWorld(o->pos, v) != 0.0f) {
                sceVu0CopyVector(o->pos, v);
                o->x1C = 0;
                o->x20 = 2;
                if (o->x1D8 & 1) {
                    sceVu0CopyVector((f32 *)((s8 *)**o->x178 + 0x30), o->pos);
                }
            }
        }
        ActorList_TranslateAll(v);
        ItemObj_UpdateTransforms(v);
        Sfx_OffsetAll(v);
        ScreenFx_SetFadeColor(v);
        Light_OffsetAll(v);
        PointLight_OffsetAll(v);
        Glow_OffsetAll(v);
        SndEmit_OffsetPositions(v);
        gfx_build_view_matrices_sbss_002022C0 = -1;
    }
}

void Map_ResetArea(MapObjArea *a_in) {
    S_Map_ResetArea *a = (S_Map_ResetArea *)a_in;
    s32 base;
    s32 p;
    s32 i;

    base = *(*a->p4)[4];
    if (a->n[0]) {
        a->r[0] = base + a->o[0];
    }
    if (a->n[1]) {
        a->r[1] = base + a->o[1];
    }
    if (a->n[2]) {
        a->r[2] = base + a->o[2];
    }
    if (a->n[3]) {
        a->r[3] = base + a->o[3];
    }
    if (a->n[4]) {
        a->r[4] = base + a->o[4];
    }
    if (a->n[5]) {
        a->r[5] = base + a->o[5];
    }
    if (a->n[7]) {
        a->r[6] = base + a->o[6];
    }
    if (a->n[6]) {
        a->r[7] = base + a->o[8];
    }
    if (a->n[8]) {
        a->r[13] = base + a->o[11];
    }
    if (a->n[9]) {
        a->r[14] = base + a->o[12];
    }
    a->r[11] = a->o64 ? base + a->o64 : 0;
    a->r[12] = a->o68 ? base + a->o68 : 0;
    a->r[8] = base + a->o[9];
    a->r[9] = base + a->o[10];
    a->r[15] = base + a->o[13];
    a->r[16] = a->o[14] ? base + a->o[14] : 0;
    a->r[10] = a->r[9] + 0x36;
    p = (s32)*a->p8;
    if (a->n[0]) {
        a->r[17] = p;
    }
    p += a->n[0] * 8;
    if (a->n[2]) {
        a->r[18] = p;
    }
    p += a->n[2] * 8;
    if (a->n[3]) {
        a->r[20] = p;
    }
    p += a->n[3] * 8;
    p = (p + 0xF) & ~0xF;
    if (a->n[1]) {
        a->r[19] = p;
    }
    p += a->n[1] * 0x80;
    p = (p + 0xF) & ~0xF;
    if (a->n[4]) {
        a->r[21] = p;
    }
    p += a->n[4] * 0xA0;
    if (a->n[5]) {
        a->r[22] = p;
    }
    p += a->n[5] * 4;
    if (a->n[6]) {
        a->r[23] = p;
    }
    p += a->n[6] * 8;
    if (a->n[10]) {
        a->e = (E_Map_ResetArea *)p;
    }
    for (i = 0; i < a->n[10]; i++) {
        E_Map_ResetArea *q = &a->e[i];

        q->pad[2] = *(*a->p4)[4] + q->c;
    }
}

void Map_CopyOrigin(MapObjArea *obj_in, void *v_in) {
    u8 *obj = (u8 *)obj_in;
    f32 *v = (f32 *)v_in;

    sceVu0CopyVector(v, (f32 *)(obj + 0x10));
}
