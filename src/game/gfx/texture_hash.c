#include "game/gfx_types.h"
#include "game/core.h"
#include "game/data.h"
#include "game/gfx.h"
#include "game/model.h"
#include "game/texture.h"

typedef struct {
    void *p;
    s32 x;
} E;

typedef struct {
    u64 key;
    u8 p8[0x30];
    Texture *x38;
    s32 x3C;
    u8 p40[0x10];
} Ent_Tex_Lookup;

typedef struct {
    s32 x0;
    s32 x4;
    u32 n;
    u8 pC[4];
    Ent_Tex_Lookup e[1];
} Tbl;

typedef struct {
    s32 **a;
    s32 b;
} Ent_Tex_RegisterTtix;

extern const s8 texture_hash_rodata_001FB90B[];
extern const s8 texture_hash_rodata_001FB911[];
extern const s8 texture_hash_rodata_001FB912[];

const s8 texture_find_rodata_001FB908[0x8] = "TTIX";

extern const s8 texture_find_rodata_001FB909[];
extern const s8 texture_find_rodata_001FB90A[];

const s8 texture_hash_rodata_001FB910[0x10] = "TXMI";

extern const s8 D_001FB913[];
extern s32 sfx_create_sdata_00201CAC, sfx_all_sdata_00201CB8, texture_hash_sdata_00201CB4;

typedef union {
    E a;
    Ent_Tex_RegisterTtix b;
} U_gTextureHashBss_0047F080;

extern U_gTextureHashBss_0047F080 texture_hash_bss_0047F080[8];

Texture *Tex_Lookup(u64 key, MemPoolBlock *file, s32 off);
void Tex_SetTex0(Texture *, Tbl *, Ent_Tex_Lookup *);
s32 toupper(s32);

Texture *Tex_Find(u64 hash, MemPoolBlock *file) {
    Texture *p = Tex_Lookup(hash, file, -1);

    if (p) {
        return p;
    }
    return NULL;
}

Texture *Tex_FindByHash(u64 hash) {
    s32 i;
    Texture *r = NULL;

    if (hash == (u64)-1) {
        return r;
    }
    for (i = 0; i < 8; i++) {
        if (texture_hash_bss_0047F080[i].a.p != NULL &&
                (r = Tex_Lookup(hash, texture_hash_bss_0047F080[i].a.p,
                         texture_hash_bss_0047F080[i].a.x)) != NULL) {
            break;
        }
    }
    return r;
}

static inline s32 getsz_Tex_Lookup(s32 *s) {
    StamChunk *v;

    if (*s == (texture_find_rodata_001FB908[0] | (texture_find_rodata_001FB909[0] << 8) |
                      (texture_find_rodata_001FB90A[0] << 16) |
                      (texture_hash_rodata_001FB90B[0] << 24))) {
        return 0;
    }
    v = Stam_FindChunk((StamChunk *)s, texture_hash_sdata_00201CB4);
    if (v != NULL) {
        return (s32)Stam_GetChunkData(v) - (s32)s;
    }
    return -1;
}

/* Texture.next of each texture, as an array of its own: Tex_Lookup only matches through a
   second symbol. */
extern s16 texture_hash_bss_004800DC[];

static inline void link(s16 idx) {
    s16 h;

    texture_bss_004830C0.used_count++;
    h = texture_bss_004830C0.used_head;
    if (h == -1) {
        texture_bss_004830C0.used_head = idx;
        texture_hash_bss_004800DC[idx * 24] = idx;
        texture_hash_bss_004800C0[idx].prev = idx;
    } else {
        texture_hash_bss_004800DC[idx * 24] = h;
        texture_hash_bss_004800C0[idx].prev = texture_hash_bss_004800C0[h].prev;
        texture_hash_bss_004800C0[texture_hash_bss_004800DC[idx * 24]].prev = idx;
        texture_hash_bss_004800DC[texture_hash_bss_004800C0[idx].prev * 24] = idx;
        texture_bss_004830C0.used_head = idx;
    }
}

static inline Texture *unlink(s16 idx) {
    s16 *pv;
    Texture *n;

    n = &texture_hash_bss_004800C0[idx];
    texture_bss_004830C0.free_count--;
    pv = &texture_hash_bss_004800DC[idx * 24];
    if (idx == *pv) {
        texture_bss_004830C0.free_head = -1;
    } else {
        texture_hash_bss_004800C0[*pv].prev = texture_hash_bss_004800C0[idx].prev;
        texture_hash_bss_004800DC[texture_hash_bss_004800C0[idx].prev * 24] = *pv;
        if (texture_bss_004830C0.free_head == idx) {
            texture_bss_004830C0.free_head = *pv;
        }
    }
    return n;
}

Texture *Tex_Lookup(u64 key, MemPoolBlock *file, s32 off) {
    Ent_Tex_Lookup *e;
    Tbl *t;
    u32 i;
    Texture *nd;
    s32 idx;
    s32 n;
    union {
        u64 d;
        struct {
            s32 w;
            u8 c[4];
        } s;
    } k;

    if (off == -1) {
        off = getsz_Tex_Lookup((s32 *)file->addr);
    }
    if (off == -1) {
        return 0;
    }
    t = (Tbl *)(file->addr + off);
    e = t->e;
    for (i = 0; i < t->n; i++) {
        if (key == e[i].key) {
            break;
        }
    }
    k.d = key;
    if (k.s.w == (texture_hash_rodata_001FB910[0] | (texture_hash_rodata_001FB911[0] << 8) |
                         (texture_hash_rodata_001FB912[0] << 16) | (D_001FB913[0] << 24)) &&
            k.s.c[0] == 'X') {
        n = (k.s.c[1] - '0') * 100 + (k.s.c[2] - '0') * 10;
        n += k.s.c[3] - '0';
        nd = (Texture *)TexAnim_GetFrame(n);
    } else {
        e = &e[i];
        if (i != t->n) {
            if (e->x3C) {
                e->x3C++;
                nd = e->x38;
            } else {
                idx = texture_bss_004830C0.free_head;
                nd = unlink(idx);
                link(idx);
                nd->file = file;
                nd->offset = off;
                nd->index = i;
                nd->kind = 1;
                Tex_SetTex0(nd, t, e);
                e->x3C++;
            }
        } else {
            return 0;
        }
    }
    return nd;
}

u64 Tex_HashName(u8 *s) {
    u64 h = 0;
    u8 *p = s;

    while (*p) {
        p++;
    }
    p--;
    while (*p) {
        h = ((h << 8) | (h >> 56)) ^ toupper(*p);
        if (p == s) {
            break;
        }
        p--;
    }
    return h;
}

void Tex_ReleaseList(s32 p_in) {
    void *p = (void *)p_in;
    s32 i;

    if (!p) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (texture_hash_bss_0047F080[i].a.p == p) {
            texture_hash_bss_0047F080[i].a.p = NULL;
            return;
        }
    }
}

static inline s32 getsz_Tex_RegisterTtix(s32 *s) {
    StamChunk *v;
    s8 *p;

    if (*s == (texture_find_rodata_001FB908[0] | (texture_find_rodata_001FB909[0] << 8) |
                      (texture_find_rodata_001FB90A[0] << 16) |
                      (texture_hash_rodata_001FB90B[0] << 24))) {
        return 0;
    }
    v = Stam_FindChunk((StamChunk *)s, texture_hash_sdata_00201CB4);
    if (v != NULL) {
        return (s32)Stam_GetChunkData(v) - (s32)s;
    }
    return -1;
}

void Tex_RegisterTtix(s32 **arg0) {
    s32 n;
    s32 i;

    n = getsz_Tex_RegisterTtix(*arg0);
    if (n != -1) {
        for (i = 0; i < 8; i++) {
            if (texture_hash_bss_0047F080[i].b.a == NULL) {
                texture_hash_bss_0047F080[i].b.a = arg0;
                texture_hash_bss_0047F080[i].b.b = n;
                return;
            }
        }
    }
}

/* .bss */
U_gTextureHashBss_0047F080 texture_hash_bss_0047F080[8];
s32 texture_hash_sdata_00201CB4 = 0x43494454;
