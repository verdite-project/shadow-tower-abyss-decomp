#include "game/gfx_types.h"
#include "game/data.h"
#include "game/gfx.h"
#include "game/model.h"

typedef struct {
    void *p;
    s32 x;
} E;

typedef struct {
    s32 x[4];
} H;

typedef struct {
    s32 h[3];
    s32 size;
    s8 data[1];
} B;

typedef struct {
    u64 key;
    u8 p8[0x30];
    TexHashNode *x38;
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
extern TexHashNode texture_hash_bss_004800C0[];
extern s16 texture_hash_bss_004800DC[];
extern s16 D_004800DE[];
extern s16 texture_bss_004830C8[];
extern s16 D_004830CA[];
extern s16 texture_bss_004830CC[];
extern s16 D_004830CE[];

typedef union {
    E a;
    Ent_Tex_RegisterTtix b;
} U_gTextureHashBss_0047F080;

extern U_gTextureHashBss_0047F080 texture_hash_bss_0047F080[8];

TexHashNode *Tex_Lookup(u64 key, s32 **r, s32 off);
void *Node_FindById(void *, s32);
void Tex_SetTex0(TexHashNode *, Tbl *, Ent_Tex_Lookup *);
s32 toupper(s32);

void *Tex_Find(u64 a, s32 **b) {
    void *p = Tex_Lookup(a, b, -1);

    if (p) {
        return p;
    }
    return NULL;
}

void *Tex_FindByHash(u64 a) {
    s32 i;
    void *r = NULL;

    if (a == (u64)-1) {
        return r;
    }
    for (i = 0; i < 8; i++) {
        if (texture_hash_bss_0047F080[i].a.p != NULL &&
                (r = Tex_Lookup(a, texture_hash_bss_0047F080[i].a.p,
                         texture_hash_bss_0047F080[i].a.x)) != NULL) {
            break;
        }
    }
    return r;
}

static inline s32 getsz_Tex_Lookup(s32 *s) {
    H *v;
    B *b;

    if (*s == (texture_find_rodata_001FB908[0] | (texture_find_rodata_001FB909[0] << 8) |
                      (texture_find_rodata_001FB90A[0] << 16) |
                      (texture_hash_rodata_001FB90B[0] << 24))) {
        return 0;
    }
    v = (H *)Node_FindById((void *)(s), texture_hash_sdata_00201CB4);
    if (v != NULL) {
        b = (B *)(v + 1);
        return ((s32)b->data + ((b->size + 0xF) & ~0xF)) - (s32)s;
    }
    return -1;
}

static inline void link(s16 idx) {
    s16 h;

    D_004830CE[0]++;
    h = texture_bss_004830CC[0];
    if (h == -1) {
        texture_bss_004830CC[0] = idx;
        texture_hash_bss_004800DC[idx * 24] = idx;
        D_004800DE[idx * 24] = idx;
    } else {
        texture_hash_bss_004800DC[idx * 24] = h;
        D_004800DE[idx * 24] = D_004800DE[h * 24];
        D_004800DE[texture_hash_bss_004800DC[idx * 24] * 24] = idx;
        texture_hash_bss_004800DC[D_004800DE[idx * 24] * 24] = idx;
        texture_bss_004830CC[0] = idx;
    }
}

static inline TexHashNode *unlink(s16 idx) {
    s16 *pv;
    TexHashNode *n;

    n = &texture_hash_bss_004800C0[idx];
    D_004830CA[0]--;
    pv = &texture_hash_bss_004800DC[idx * 24];
    if (idx == *pv) {
        texture_bss_004830C8[0] = -1;
    } else {
        D_004800DE[*pv * 24] = D_004800DE[idx * 24];
        texture_hash_bss_004800DC[D_004800DE[idx * 24] * 24] = *pv;
        if (*(volatile s16 *)texture_bss_004830C8 == idx) {
            texture_bss_004830C8[0] = *pv;
        }
    }
    return n;
}

TexHashNode *Tex_Lookup(u64 key, s32 **r, s32 off) {
    Ent_Tex_Lookup *e;
    Tbl *t;
    u32 i;
    TexHashNode *nd;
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
        off = getsz_Tex_Lookup(*r);
    }
    if (off == -1) {
        return 0;
    }
    t = (Tbl *)((s8 *)*r + off);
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
        nd = (TexHashNode *)TexAnim_GetFrame(n);
    } else {
        e = &e[i];
        if (i != t->n) {
            if (e->x3C) {
                e->x3C++;
                nd = e->x38;
            } else {
                idx = texture_bss_004830C8[0];
                nd = unlink(idx);
                link(idx);
                nd->x10p = r;
                nd->x24 = off;
                nd->x20h = i;
                nd->b28_0w3 = 1;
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
    H *v;
    s8 *p;
    B *b;

    if (*s == (texture_find_rodata_001FB908[0] | (texture_find_rodata_001FB909[0] << 8) |
                      (texture_find_rodata_001FB90A[0] << 16) |
                      (texture_hash_rodata_001FB90B[0] << 24))) {
        return 0;
    }
    v = (H *)Node_FindById((void *)(s), texture_hash_sdata_00201CB4);
    if (v != NULL) {
        b = (B *)(v + 1);
        return ((s32)b->data + ((b->size + 0xF) & ~0xF)) - (s32)s;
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
