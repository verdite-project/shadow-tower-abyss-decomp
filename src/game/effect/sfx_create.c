#include "game/fx.h"
#include "game/core.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/gfx.h"
#include "game/effect.h"

typedef struct {
    u8 type : 3;
    u8 rest : 5;
    u8 pad1[7];
    union {
        u64 d;
        u16 h;
    } x8;
    u16 x10, x12, x14, x16;
} Hd;

s8 Sfx_BuildNodeTree(void *, void *, s8, void *);
void *Tex_Find(u64, s32 **);

extern s8 matrix_from_data_001F2170[];
extern s32 sfx_create_sdata_00201CAC, sfx_all_sdata_00201CB8, texture_hash_sdata_00201CB4;

static inline void reloc(FxInstance *e) {
    if (e != NULL) {
        s32 n;
        s8 *base;
        s32 j;

        n = e->node_count;
        base = *e->file + e->offset;
        for (j = 0; j < n; j++) {
            e->emitters[j] = (FxEmitter *)(base + e->nodes[j].off);
        }
    }
}

static inline u32 rgba(u32 r, u32 g, u32 b, u32 a) {
    return (a << 24) | (b << 16) | (g << 8) | r;
}

static inline void setTextureCoordinates(FxPrim *layer, const volatile Hd *header) {
    u16 u0;
    u16 v0;
    u16 u1;
    u16 v1;

    u0 = header->x10;
    u1 = header->x14;
    v1 = header->x16;
    v0 = header->x12;
    layer->uv[0] = u0;
    layer->uv[1] = v0;
    layer->uv[2] = u1;
    layer->uv[3] = v1;
}

static inline void tex(FxInstance *e, FxNode *sub, Hd *h, FxPrim *l) {
    s32 t = 0;

    if (h->type == 1) {
        s32 v = 0;

        if (e->textures != NULL) {
            v = (s32)Tex_Find(h->x8.d, (s32 **)(e->textures));
        }
        if (v == 0) {
            v = (s32)Tex_FindByHash(h->x8.d);
        }
        sub->res = (void *)v;
        setTextureCoordinates(l, h);
        t = 1;
    }
    l->prim = ((u64)t << 4) | 0x148;
    sub->prim = *l;
}

static inline FxInstance *alloc(void) {
    u32 i;
    FxInstance *e;

    for (i = 0; i < 0x100; i++) {
        e = &sfx_system_bss_003407E0[i];
        if (!e->h0) {
            e->flags = 0;
            e->h0 = 1;
            e->h1 = 1;
            e->g0 = 1;
            break;
        }
    }
    if (i == 0x100) {
        e = NULL;
    }
    return e;
}

FxInstance *Sfx_Create(s8 **a0, s32 a1, s32 *tbl, s32 a3, s32 f5, s32 f6, u16 f7) {
    FxInstance *e;
    s32 a, b, c;
    s8 r;
    s32 k;
    u32 col;
    FxHeader *m0;
    FxEmitter *mk;
    FxNode *sub;
    Hd *h;
    FxPrim l;

    e = alloc();
    a = (s32)Stam_FindChunk((StamChunk *)(*a0 + a1), sfx_create_sdata_00201CAC);
    b = (s32)Stam_FindChunk((StamChunk *)*a0, sfx_all_sdata_00201CB8);
    c = (s32)Stam_FindChunk((StamChunk *)*a0, texture_hash_sdata_00201CB4);
    if (a == 0) {
        return NULL;
    }
    if (e == NULL) {
        return NULL;
    }
    memset(e, 0, 0xED0);
    e->time = 0.0f;
    e->unk_178 = 1.0f;
    e->file = a0;
    e->offset = a1;
    e->h0 = 1;
    e->h1 = 1;
    e->h2 = !(a3 != 0);
    e->h5 = f5;
    e->h6 = f6;
    e->g0 = 1;
    e->g2 = f7;
    for (k = 0; k < 24; k++) {
        e->nodes[k].head = 0xFFFF;
    }
    if (c != 0) {
        e->textures = a0;
    }
    if (b != 0) {
        e->unk_E78 = b - (s32)e->file;
    }
    sceVu0CopyMatrix(e, matrix_from_data_001F2170);
    memset(&e->attack, 0, sizeof(e->attack));
    e->alpha = 1.0f;
    e->scale = 1.0f;
    e->rate_scale = 1.0f;
    r = Sfx_BuildNodeTree((void *)(*a0 + a1), (void *)(a), 0, (void *)(e->nodes));
    e->node_count = r;
    reloc(e);
    m0 = e->header;
    for (k = 0; k < 6; k++) {
        e->shape.v[k].x = m0->vecs[k].v[0];
        e->shape.v[k].y = m0->vecs[k].v[1];
        e->shape.v[k].z = m0->vecs[k].v[2];
        *(s32 *)&e->shape.v[k].w = 0;
    }
    e->shape.x60 = m0->values[0].v;
    e->shape.x64 = m0->values[1].v;
    e->shape.x70 = m0->values[4].v;
    e->shape.x74 = *(f32 *)&m0->flags;
    e->shape.x70 = m0->values[4].v;
    m0->b3 = 0;
    e->h5 = e->h5 | m0->b2;
    m0 = e->header;
    for (k = 1; k < r; k++) {
        mk = e->emitters[k];
        sub = &e->nodes[k];
        h = (Hd *)&mk->x10;
        sub->sample.v[0].x = mk->x34.v[0];
        sub->sample.v[0].y = mk->x34.v[1];
        sub->sample.v[0].z = mk->x34.v[2];
        *(s32 *)&sub->sample.v[0].w = 0;
        sub->sample.v[1].x = mk->x4C.v[0];
        sub->sample.v[1].y = mk->x4C.v[1];
        sub->sample.v[1].z = mk->x4C.v[2];
        *(s32 *)&sub->sample.v[1].w = 0;
        sub->sample.rate = mk->x2C.v;
        sub->sample.values[0] = mk->rate.v;
        sub->sample.v[1].w = mk->x5C.v;
        sub->sample.values[1] = mk->x64.v;
        sub->sample.values[2] = mk->x6C.v;
        col = rgba(255.0f * mk->x9C.v[0] / 255.0f, 255.0f * mk->x9C.v[1] / 255.0f,
                255.0f * mk->x9C.v[2] / 255.0f, 255.0f * (mk->xAC.v * m0->values[4].v) / 255.0f);
        l.x = mk->x34.v[0];
        l.y = mk->x34.v[1];
        l.z = mk->x34.v[2];
        l.rgba = col;
        switch (h->type) {
        case 0:
        case 1:
            l.size[0] = mk->x74.v[0];
            l.size[1] = mk->x74.v[1];
            break;
        case 2:
            l.scale[0] = (u32)(100.0f * mk->x74.v[0]);
            l.scale[1] = (u32)(100.0f * mk->x74.v[1]);
            l.scale[2] = (u32)(100.0f * mk->x74.v[2]);
            break;
        }
        switch (h->type) {
        case 0:
            break;
        case 1:
            tex(e, sub, h, &l);
            break;
        case 2:
            sub->res = (void *)tbl[h->x8.h];
            break;
        }
    }
    return e;
}
