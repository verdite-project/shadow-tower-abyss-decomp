#include "common.h"
#include "game/data.h"
#include "game/gfx.h"
#include "game/map.h"
#include "game/mdl.h"
#include "game/map_object_records.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/map_object.h"
#include "game/math.h"
#include "game/core.h"
#include "m2c.h"
#include "sdk/math.h"
#include "game/save.h"
#include "game/player.h"
#include "game/effect.h"

typedef struct {
    Vec p;
    f32 x10;
    f32 x14;
    f32 x18;
    u8 x1C;
    u8 x1D;
    u8 x1E;
    u8 x1F;
    u16 x20;
    u8 x22;
    u8 p23[0xD];
} E_Map_SetupPointLights;

typedef struct {
    char p[0x10];
    f32 a[4];
    f32 b[4];
    f32 f;
} T;

extern s32 D_002022C4;
extern Mtx matrix_from_data_001F2170;

const char D_001FDA80[0x20] = { 0x6d, 0x61, 0x70, 0x2f, 0x6d, 0x25, 0x34, 0x2e, 0x30, 0x34, 0x64,
    0x6d, 0x2e, 0x73, 0x74, 0x6d, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

extern s32 map_area_load_sbss_002022B4;

s32 D_001F3840[0x4] = { 0, 0, 0, 0x46ea6000 };
f32 map_area_load_data_001F3850[0x4] = { 0.0f, 0.0f, 0.0f, 100.0f };
f32 player_data_001F3860[0x4] = { 1000.0f, 15000.0f, 0.0f, 1.0f };
f32 player_data_001F3870[0x4] = { 1.0f, 0.1f, 0.0f, 0.0f };

s32 Sfx_LoadStam(void *, void *, u32);
void *Pool_Alloc(void *, s32);
void Mdl_UpdateBoneMatricesCur(void *, void *);
void Fog_BuildPlanes(
        MdlLights *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *);
void Script_InitContext(void *, s32, s32, u32);
void Script_SendEvent(s32, s32, s32);
void *Arc_FindByHash(s32);
void File_Close(void *);

void Map_OnAreaLoaded(MapObjArea *a, s32 a1) {
    f32 v[4];
    f32 w[4];
    f32 pos[4];
    f32 rot[4];
    f32 scl[4];
    f32 pos2[4];
    f32 rot2[4];
    f32 scl2[4];
    s32 r;
    s32 sz;
    s32 saved;
    s32 j;
    s32 i;
    s32 k;
    u8 *m;
    u8 *b;
    MapPart *e;
    s32 *o;
    MapGlow *f;

    r = (s32)Map_FindChunk(a, *(*a->res)->base_w, *(*a->res)->base_w);
    Sfx_LoadStam((void *)((*a->res)->base_w), (void *)(a->sfx_list), 0x20);
    sz = ((a->part_count + a->spawn_count + a->ite_count) * 8 + 15) & ~15;
    sz = (sz + a->entry_count * 0x80 + 15) & ~15;
    sz += a->ltd_count * 0xA0;
    sz += a->animation_count * 0x10 + (a->ltp_count * 4 + a->sfx_count * 8);
    ((s32 *)((s8 *)a->work)) = Pool_Alloc((void *)(D_002022C4), sz);
    memset((void *)*((s32 *)((s8 *)a->work)), 0, sz);
    Map_ResetArea(a);
    saved = sfx_all_sbss_00201F2C;
    a->part_states[0].model = Mdl_CreateInstance(
            (s32 *)(map_area_load_sbss_002022D0), (MdlRes **)(a->res), (s32)(-1), a->part_count);
    sceVu0CopyVector((u8 *)*a->part_states[0].model + 0x30, &a->offset);
    (*a->part_states[0].model)->b2 = 0;
    j = 0;
    do {
        sfx_all_sbss_00201F2C = j;
        m = (u8 *)Mdl_GetFrameData((void *)(a->part_states[0].model));
        sceVu0CopyMatrix(m + 0x140, &matrix_from_data_001F2170);
        sceVu0CopyMatrix(m + 0xC0, &matrix_from_data_001F2170);
        m[0x1F0] = 0xFF;
        *(s32 *)m = ((MdlRes *)*a->res)->kind;
        *(s32 *)(m + 4) = 0;
        for (i = 0; i < a->part_count; i++) {
            e = &a->parts[i];
            for (k = 0; k < 3; k++) {
                pos[k] = e->pos[k];
                rot[k] = 0.00024414062f * e->rot[k];
                scl[k] = 0.00024414062f * u2f(e->scale[k]);
            }
            pos[3] = 1.0f;
            rot[3] = 0.0f;
            scl[3] = 1.0f;
            b = (u8 *)&((Byte320 *)m)[i + 1];
            Mtx_Compose((Mtx *)(b + 0x140), (Vec *)(pos), (Vec *)(rot), (Vec *)(scl));
            e = &a->parts[i];
            for (k = 0; k < 3; k++) {
                pos2[k] = e->pos[k];
                rot2[k] = 0.00024414062f * e->rot[k];
                scl2[k] = 0.00024414062f * u2f(e->scale[k]);
            }
            pos2[3] = 1.0f;
            rot2[3] = 0.0f;
            scl2[3] = 1.0f;
            Mtx_Compose((Mtx *)(b + 0xC0), (Vec *)(pos2), (Vec *)(rot2), (Vec *)(scl2));
            if (a->parts[i].unk_18 == -1) {
                m[i * 0x140 + 0x330] = 0xFF;
            } else {
                m[i * 0x140 + 0x330] = a->parts[i].unk_18;
            }
            if (a->parts[i].coll_mesh == -1) {
                m[i * 0x140 + 0x332] = 0xFF;
            } else {
                m[i * 0x140 + 0x332] = a->parts[i].coll_mesh;
            }
            m[i * 0x140 + 0x331] = 0;
        }
        Mdl_UpdateBoneMatricesCur(*a->part_states[0].model, &matrix_from_data_001F2170);
        j++;
    } while (j < 2);
    for (k = 0; k < a->part_count; k++) {
        MapPartState *p = &a->part_states[k];

        p->flags.f.b0 = 1;
        p->flags.f.b1 = 0;
    }
    Map_InitObjects(a);
    MapObj_Create(map_area_load_sbss_002022D0, a, r);
    Map_SpawnItems((s8 *)(a), a1);
    Map_SpawnSfx(a);
    sceVu0CopyVector(v, &a->offset);
    for (i = 0; i < a->ltp_count; i++) {
        f = &a->ltp[i];
        o = &a->glows[i];
        sceVu0CopyVector(w, f);
        sceVu0AddVector(w, w, v);
        w[3] = f->pos.w;
        *o = Glow_Add(f->kind, w, f->unk_10, w[3], f->unk_1C);
    }
    for (i = 0; i < a->ltd_count; i++) {
        MapLightDef *q = &a->ltd[i];

        Fog_BuildPlanes(&a->lights[i], (Vec *)(&q->v[0]), (Vec *)(&q->v[2]),
                (Vec *)(&zero_vec_003139A0), (Vec *)(&zero_vec_003139A0), (Vec *)(&q->v[1]),
                (Vec *)(&q->v[3]), (Vec *)(&zero_vec_003139A0), (Vec *)(&zero_vec_003139A0),
                (Vec *)(&q->v[5]), (Vec *)(&q->v[4]));
    }
    if (a->scr_offset) {
        a->script = Pool_Alloc((void *)(D_002022C4), (s32)(0x963C));
        Script_InitContext((void *)(a->script), a->unk_24, a->scr_offset, 0x3F);
        Script_SendEvent(*a->script, 0x7FFF, 0);
    }
    sfx_all_sbss_00201F2C = saved;
    a->flags.f.b0 = 1;
    a->unk_8C = 0;
    a->unk_8E = -2;
}

void Map_OnAreaLoadedWrap(s32 arg0_in) {
    s32 *arg0 = (s32 *)arg0_in;

    Map_OnAreaLoaded((void *)*arg0, (s32)arg0);
}

void Map_LoadTextures(s32 arg0_in) {
    u8 **arg0 = (u8 **)arg0_in;
    u8 *temp_3;
    u8 *temp_17;
    u8 **temp_2;
    s32 **temp_4;

    temp_17 = (u8 *)(*arg0);
    temp_2 =
            (u8 **)(Tex_LoadArchive(map_area_load_sbss_002022D0, M2C_FIELD(temp_17, u8 ***, 0x24)));
    M2C_FIELD(temp_17, u8 ***, 4) = temp_2;
    sceVu0CopyVector(temp_17 + 0x10, (s32 *)&zero_vec_003139A0);
    temp_3 = (u8 *)(*temp_2);
    if (((MdlRes *)temp_3)->b4 != 0) {
        temp_4 = (s32 **)(M2C_FIELD(temp_3, s32 ***, 0x10));
        if (temp_4 != NULL) {
            Tex_RegisterTtix(temp_4);
        }
    }
    Mdl_RegisterTexAnims(temp_2);
}

void Map_GetFile(s32 n, u8 *name, s32 *size) {
    char buf[0x100];
    s32 h;

    sprintf(buf, D_001FDA80, n);
    if (name) {
        strcpy(name, buf);
    }
    if (size) {
        h = (s32)Arc_FindByHash((s32)File_HashName((s8 *)(buf)));
        *size = File_GetSectorOrSize((void *)(h));
        File_Close((void *)(h));
    }
}

static inline void ld(s32 n, s32 *size) {
    char buf[0x100];
    s32 h;

    sprintf(buf, D_001FDA80, n);
    if (size) {
        h = (s32)Arc_FindByHash((s32)File_HashName((s8 *)(buf)));
        *size = File_GetSectorOrSize((void *)(h));
        File_Close((void *)(h));
    }
}

s32 **Map_AllocAreaBuf(s32 n) {
    s32 size;
    s32 **r;
    s32 *p;

    ld(n, &size);
    map_area_load_sbss_002022B4 = n;
    r = Pool_Alloc((void *)(D_002022C4), (s32)(0x1E0));
    p = *r;
    memset(p, 0, 0x1E0);
    p[9] = (s32)Pool_Alloc((void *)(D_002022C4), size);
    p[0] = n;
    return r;
}

void Map_SetupPointLights(MapObjArea *o, s32 a) {
    Vec base;
    Vec v;
    s32 i;
    s32 off;
    E_Map_SetupPointLights *e;

    sceVu0CopyVector(&base, &o->offset);
    PointLightGroup_Clear(a);
    i = 0;
    if (i < o->eff_count) {
        off = 0;
        do {
            e = (E_Map_SetupPointLights *)((u8 *)o->eff + off);
            sceVu0CopyVector(&v, &e->p);
            sceVu0AddVector(&v, &v, &base);
            v.w = e->p.w;
            PointLight_Add(a, &v, v.w, e->x18, e->x10, e->x14, e->x1C, e->x1D, e->x1E, e->x1F,
                    e->x20, e->x22);
            i++;
            off += 0x30;
        } while (i < o->eff_count);
    }
}

void Map_SetupAmbient(void) {
    T *t = LightGroup_Get(-1);

    sceVu0CopyVector(player_data_001F3860, t->b);
    sceVu0ScaleVector(map_area_load_data_001F3850, t->a, 255.0f);
    player_data_001F3870[0] = t->f;
}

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
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 pad[3];
    f32 x1C;
    s32 pad2[4];
} S_MapObj_GetAnimFrame;

void MapObj_StopAnimImpl(s32 a0, u32 a1);
s32 Event_CheckTrigger(void *);
void MapObj_SetAnimFrame(MapObjArea *, u32, s32, s32, f32, f32);
void Mdl_AnimateWrap(MdlInst *, u16, f32);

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
    n = o->fog_count;
    s = ((S_Map_GetDefaultLight *)o->fog);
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

static inline MapObjEntry *find_MapObj_GetNodeFlags(s32 a0, s32 a1) {
    s32 i;
    u16 n;
    MapObjEntry *q;
    s8 *p;
    MapObjEntry *e;

    p = MapObj_Find(a0);
    if (p == NULL) {
        return NULL;
    }
    n = M2C_FIELD(p, u16 *, 0x6E);
    i = 0;
    if (i < n) {
        e = M2C_FIELD(p, MapObjEntry **, 0x138);
        q = e;
        do {
            if (a1 == q->id % 100) {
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
    MapObjEntry *r;

    s = MapObj_Find(a0);
    r = find_MapObj_GetNodeFlags(a0, a1);
    if (s == NULL || r == NULL) {
        return 0;
    }
    return M2C_FIELD(s, s32 *, 0x170) + (r->node_index << 6);
}

MapObjEntry *MapObj_GetNode(s32 a, s32 k) {
    MapObjArea *t = MapObj_Find(a);
    s32 i;

    if (!t) {
        return NULL;
    }
    for (i = 0; i < t->entry_count; i++) {
        if (k == t->entries[i].id % 100) {
            return &t->entries[i];
        }
    }
    return NULL;
}

s32 MapObj_GetNodeIndex(s32 a, s32 k) {
    MapObjArea *t = MapObj_Find(a);
    s32 i;

    if (!t) {
        return -1;
    }
    for (i = 0; i < t->entry_count; i++) {
        if (k == t->entries[i].id % 100) {
            return i;
        }
    }
    return -1;
}

static inline s32 find_MapObj_SetNodeMatrix(s32 a0, s32 a1) {
    MapObjArea *p = MapObj_Find(a0);
    s32 i;

    if (p == NULL) {
        return -1;
    }
    for (i = 0; i < p->entry_count; i++) {
        if (a1 == p->entries[i].id % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_SetNodeMatrix(s32 arg0, s32 arg1, u32 arg2, Mtx *arg3) {
    MapObjArea *o = MapObj_Find(arg0);
    u32 i = find_MapObj_SetNodeMatrix(arg0, arg1);
    void ***m;
    MdlRes *c;
    s8 *v;

    if (o != NULL && i < o->entry_count) {
        m = ((MapObjState *)((s8 *)o->states + (i << 7)))->model;
        if (m == NULL || *m == NULL) {
            return;
        }
        if (**m == NULL || (c = **(MdlRes ***)*m) == NULL) {
            return;
        }
        v = Mdl_GetFrameData((void *)(m));
        if (arg2 < c->mesh_count) {
            sceVu0CopyMatrix((void *)arg3, (v + (arg2 + 1) * 0x140 + 0xC0));
        }
    }
}

static inline s32 find_MapObj_SetNodeMatrixB(s32 a0, s32 a1) {
    MapObjArea *p = MapObj_Find(a0);
    s32 i;

    if (p == NULL) {
        return -1;
    }
    for (i = 0; i < p->entry_count; i++) {
        if (a1 == p->entries[i].id % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_SetNodeMatrixB(s32 arg0, s32 arg1, void *arg2) {
    MapObjArea *o = MapObj_Find(arg0);
    u32 i = find_MapObj_SetNodeMatrixB(arg0, arg1);
    MapObjState *e;

    if (o != NULL && i < o->entry_count) {
        e = &o->states[i];
        sceVu0CopyMatrix((void *)((s32)e), arg2);
        e->unk_9 = 2;
    }
}

static inline s32 lookup(MapObjArea *c, s32 key) {
    s32 i;

    if (c == 0) {
        return -1;
    }
    for (i = 0; i < c->entry_count; i++) {
        if (key == c->entries[i].id % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_GetNodeMatrix(s32 id, s32 key, void *out) {
    MapObjArea *t = MapObj_Find(id);
    u32 idx = lookup(MapObj_Find(id), key);

    if (t != 0 && idx < t->entry_count) {
        sceVu0CopyMatrix((void *)((s32)out), ((s8 *)t->states) + idx * 0x80);
    }
}

static inline s32 find_MapObj_StopAnim(s32 a, s32 k) {
    MapObjArea *o = MapObj_Find(a);
    s32 i;

    if (o == 0) {
        return -1;
    }
    for (i = 0; i < o->entry_count; i++) {
        if (k == o->entries[i].id % 100) {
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
    MapObjArea *p;
    MapObjEntry *e;
    s32 n;
    s32 i;

    p = MapObj_Find(a);
    if (p == NULL) {
        return -1;
    }
    n = p->entry_count;
    i = 0;
    if (i < n) {
        e = p->entries;
        do {
            if (k == e->id % 100) {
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
    MapObjArea *p = MapObj_Find(a0);
    s32 i;

    if (p == NULL) {
        return -1;
    }
    for (i = 0; i < p->entry_count; i++) {
        if (a1 == p->entries[i].id % 100) {
            return i;
        }
    }
    return -1;
}

u16 MapObj_GetAnimState(s32 arg0, s32 arg1) {
    MapObjArea *o = MapObj_Find(arg0);
    s32 i = find_MapObj_GetAnimState(arg0, arg1);

    if (o == NULL) {
        return 0;
    }
    if (i < 0 || i >= o->entry_count) {
        return 0;
    }
    return o->states[i].light_index;
}

static inline s32 find_MapObj_SetAnimState(s32 a0, s32 a1) {
    MapObjArea *p = MapObj_Find(a0);
    s32 i;

    if (p == NULL) {
        return -1;
    }
    for (i = 0; i < p->entry_count; i++) {
        if (a1 == p->entries[i].id % 100) {
            return i;
        }
    }
    return -1;
}

void MapObj_SetAnimState(s32 arg0, s32 arg1, s32 arg2) {
    MapObjArea *o = MapObj_Find(arg0);
    s32 i = find_MapObj_SetAnimState(arg0, arg1);

    if (o != NULL) {
        if (i < 0 || i >= o->entry_count) {
            return;
        }
        o->states[i].light_index = arg2;
    }
}

void MapObj_CheckProximity(MapObjEntry *a0, s32 *a1, s32 a2, s32 a3) {
    MapObjArea *v;
    MapObjNode *e;
    s8 *r;
    S_MapObj_GetAnimFrame s;
    Vec d;

    v = MapObj_Find(a2);
    if (v == NULL) {
        return;
    }
    if (a0->id % 100 == 0) {
        return;
    }
    e = &v->nodes[a0->node_index];
    r = Mdl_GetFrameData((void *)((void *)a1[0x10]));
    Player_GetPos(&d);
    sceVu0SubVector(&d, &d, (Vec *)(r + 0x230));
    if (!e->unk_13.f.b3) {
        d.y = 0.0f;
    }
    memset(&s, 0, 0x30);
    s.x0 = 0;
    s.x4 = a0->id % 100;
    s.x8 = a2;
    s.xC = a3;
    s.x1C = sqrtf(sceVu0InnerProduct(&d, &d));
    Event_CheckTrigger((void *)(&s));
}

void MapObj_StopAnimImpl(s32 a0, u32 a1) {
    MapObjArea *p;
    MapObjEntry *t;
    MapObjState *e;
    MapObjNode *s;
    s8 **q;
    s8 **m;
    s8 *r;
    s32 mode;

    p = MapObj_Find(a0);
    if (p != NULL) {
        t = &p->entries[a1];
        e = &p->states[a1];
        s = &p->nodes[t->node_index];
        if (s->type == 2 && e->status) {
            MapState_SetField(p->id, a1, MapState_GetField(p->id, a1) & ~1);
            e->status = 0;
            e->b19 = 1;
            e->b20 = 0;
            e->alpha = 1.0f;
            m = (s8 **)e->model;
            if (m == NULL || *m == NULL) {
                return;
            }
            q = *(s8 ***)*m;
            if (q == NULL || *q == NULL) {
                return;
            }
            if (s->flags.f.b0 && *(u16 *)(*q + 0x16) != 0) {
                mode = t->flags.mode;
                if (mode == 1) {
                    MapObj_SetAnimFrame(p, a1, 0, 0x80, 0.0f, 1.0f);
                } else if (mode == 2) {
                    MapObj_SetAnimFrame(p, a1, 0, 0, 0.0f, 1.0f);
                    e->b23 = 1;
                }
                Mdl_AnimateWrap(*m, *(u16 *)(*m + 8), *(f32 *)(*m + 0xC));
            }
            sceVu0CopyVector(*m + 0x30, &p->offset);
            Mdl_UpdateBoneMatricesCur(*m, e);
            e->unk_9 = 2;
            if (e->sfx != NULL) {
                r = Mdl_GetFrameData((void *)(m));
                if (s->unk_02 < *(u16 *)(*q + 0x14)) {
                    Sfx_SetTransform((s8 *)e->sfx, r + (s->unk_02 + 1) * 0x140 + 0xC0);
                    return;
                }
                Sfx_SetTransform((s8 *)e->sfx, r + 0x200);
            }
        }
    }
}
