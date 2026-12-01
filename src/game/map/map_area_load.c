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
/* A MdlFrame in steps of a bone, from its start (not from its bones). */
typedef struct {
    f32 x, y, z;
    s16 rx, ry, rz;
    u16 sx, sy, sz;
    s16 x18;
    s16 x1A;
    f32 x1C;
    u8 pad20[2];
    u8 x22;
    u8 pad23[0xD];
} E_Map_OnAreaLoaded;

typedef struct {
    f32 x, y, z, w;
    f32 x10[3];
    f32 x1C;
    u8 pad20[2];
    u8 x22;
    u8 pad23[0xD];
} E2;

typedef struct {
    MdlInst **obj;
    Flags8 f;
    u8 pad[3];
} P8;

typedef struct {
    u8 pad[0x3C];
    u8 x3C;
} O4;

typedef struct {
    Vec v[8];
} V8;

typedef struct {
    u8 pad[0xA0];
} A0;

typedef struct {
    char pad[0x3C];
    unsigned int : 4;
    unsigned int f : 1;
} BF_3C_4_1;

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
    u8 p[0x10];
    Vec x10;
    u8 p20[0x5E];
    u16 n;
    u8 p80[0xEC];
    E_Map_SetupPointLights *e;
} O;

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
extern f32 map_area_load_data_001F3850[4];
extern f32 player_data_001F3860[4];
extern f32 player_data_001F3870[0x4];

s32 Sfx_LoadStam(void *, void *, u32);
void *Pool_Alloc(void *, s32);
MdlInst **Mdl_CreateInstance(s32 *, MdlRes **, s32, s32);
void *Mdl_GetFrameData(void *);
void Mdl_UpdateBoneMatricesCur(void *, void *);
void Fog_BuildPlanes(O *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *, Vec *);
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
    E_Map_OnAreaLoaded *e;
    s32 *o;
    E2 *f;

    r = (s32)Map_FindChunk(a, *(*a->res)->basep, *(*a->res)->basep);
    Sfx_LoadStam((void *)((*a->res)->basep), (void *)(a->xB4), 0x20);
    sz = ((a->x6C + a->x70 + a->x72) * 8 + 15) & ~15;
    sz = (sz + a->entryCount * 0x80 + 15) & ~15;
    sz += a->x74 * 0xA0;
    sz += a->x80 * 0x10 + (a->x76 * 4 + a->x78 * 8);
    ((s32 *)a->x8) = Pool_Alloc((void *)(D_002022C4), sz);
    memset((void *)*((s32 *)a->x8), 0, sz);
    Map_ResetArea(a);
    saved = sfx_all_sbss_00201F2C;
    ((P8 *)a->x178)[0].obj = Mdl_CreateInstance(
            (s32 *)(map_area_load_sbss_002022D0), (MdlRes **)(a->res), (s32)(-1), a->x6C);
    sceVu0CopyVector((u8 *)*((P8 *)a->x178)[0].obj + 0x30, &a->offset);
    (*((P8 *)a->x178)[0].obj)->x24.f.b2 = 0;
    j = 0;
    do {
        sfx_all_sbss_00201F2C = j;
        m = (u8 *)Mdl_GetFrameData((void *)(((P8 *)a->x178)[0].obj));
        sceVu0CopyMatrix(m + 0x140, &matrix_from_data_001F2170);
        sceVu0CopyMatrix(m + 0xC0, &matrix_from_data_001F2170);
        m[0x1F0] = 0xFF;
        *(s32 *)m = ((O4 *)*a->res)->x3C & 7;
        *(s32 *)(m + 4) = 0;
        for (i = 0; i < a->x6C; i++) {
            e = &((E_Map_OnAreaLoaded *)a->x134)[i];
            for (k = 0; k < 3; k++) {
                pos[k] = (&e->x)[k];
                rot[k] = 0.00024414062f * (&e->rx)[k];
                scl[k] = 0.00024414062f * u2f((&e->sx)[k]);
            }
            pos[3] = 1.0f;
            rot[3] = 0.0f;
            scl[3] = 1.0f;
            b = (u8 *)&((Byte320 *)m)[i + 1];
            Mtx_Compose((Mtx *)(b + 0x140), (Vec *)(pos), (Vec *)(rot), (Vec *)(scl));
            e = &((E_Map_OnAreaLoaded *)a->x134)[i];
            for (k = 0; k < 3; k++) {
                pos2[k] = (&e->x)[k];
                rot2[k] = 0.00024414062f * (&e->rx)[k];
                scl2[k] = 0.00024414062f * u2f((&e->sx)[k]);
            }
            pos2[3] = 1.0f;
            rot2[3] = 0.0f;
            scl2[3] = 1.0f;
            Mtx_Compose((Mtx *)(b + 0xC0), (Vec *)(pos2), (Vec *)(rot2), (Vec *)(scl2));
            if (((E_Map_OnAreaLoaded *)a->x134)[i].x18 == -1) {
                m[i * 0x140 + 0x330] = 0xFF;
            } else {
                m[i * 0x140 + 0x330] = ((E_Map_OnAreaLoaded *)a->x134)[i].x18;
            }
            if (((E_Map_OnAreaLoaded *)a->x134)[i].x1A == -1) {
                m[i * 0x140 + 0x332] = 0xFF;
            } else {
                m[i * 0x140 + 0x332] = ((E_Map_OnAreaLoaded *)a->x134)[i].x1A;
            }
            m[i * 0x140 + 0x331] = 0;
        }
        Mdl_UpdateBoneMatricesCur(*((P8 *)a->x178)[0].obj, &matrix_from_data_001F2170);
        j++;
    } while (j < 2);
    for (k = 0; k < a->x6C; k++) {
        P8 *p = &((P8 *)a->x178)[k];

        p->f.f.b0 = 1;
        p->f.f.b1 = 0;
    }
    Map_InitObjects(a);
    MapObj_Create(map_area_load_sbss_002022D0, a, r);
    Map_SpawnItems((s8 *)(a), a1);
    Map_SpawnSfx(a);
    sceVu0CopyVector(v, &a->offset);
    for (i = 0; i < a->x76; i++) {
        f = &((E2 *)a->x148)[i];
        o = &a->x18C[i];
        sceVu0CopyVector(w, f);
        sceVu0AddVector(w, w, v);
        w[3] = f->w;
        *o = Glow_Add(f->x22, w, f->x10, w[3], f->x1C);
    }
    for (i = 0; i < a->x74; i++) {
        V8 *q = &((V8 *)a->x144)[i];

        Fog_BuildPlanes((O *)(&((A0 *)a->x188)[i]), (Vec *)(&q->v[0]), (Vec *)(&q->v[2]),
                (Vec *)(&zero_vec_003139A0), (Vec *)(&zero_vec_003139A0), (Vec *)(&q->v[1]),
                (Vec *)(&q->v[3]), (Vec *)(&zero_vec_003139A0), (Vec *)(&zero_vec_003139A0),
                (Vec *)(&q->v[5]), (Vec *)(&q->v[4]));
    }
    if (a->x64) {
        a->xC = Pool_Alloc((void *)(D_002022C4), (s32)(0x963C));
        Script_InitContext((void *)(a->xC), a->x24, a->x64, 0x3F);
        Script_SendEvent(*a->xC, 0x7FFF, 0);
    }
    sfx_all_sbss_00201F2C = saved;
    a->x1D8.b0 = 1;
    a->x8Cs = 0;
    a->x8Es = -2;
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
    if (((BF_3C_4_1 *)temp_3)->f != 0) {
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

void Map_SetupPointLights(O *o, s32 a) {
    Vec base;
    Vec v;
    s32 i;
    s32 off;
    E_Map_SetupPointLights *e;

    sceVu0CopyVector(&base, &o->x10);
    PointLightGroup_Clear(a);
    i = 0;
    if (i < o->n) {
        off = 0;
        do {
            e = (E_Map_SetupPointLights *)((u8 *)o->e + off);
            sceVu0CopyVector(&v, &e->p);
            sceVu0AddVector(&v, &v, &base);
            v.w = e->p.w;
            PointLight_Add(a, &v, v.w, e->x18, e->x10, e->x14, e->x1C, e->x1D, e->x1E, e->x1F,
                    e->x20, e->x22);
            i++;
            off += 0x30;
        } while (i < o->n);
    }
}

void Map_SetupAmbient(void) {
    T *t = LightGroup_Get(-1);

    sceVu0CopyVector(player_data_001F3860, t->b);
    sceVu0ScaleVector(map_area_load_data_001F3850, t->a, 255.0f);
    player_data_001F3870[0] = t->f;
}
