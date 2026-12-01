#include "m2c.h"
#include "game/core.h"
#include "game/data.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "game/model.h"

typedef struct Node {
    s32 id;
    s32 next;
    u32 lo : 8;
    u32 child : 24;
    u16 pC;
    u16 cnt;
    s32 p10[3];
    s32 size;
} Node;

typedef struct {
    s32 a, b, c, size;
} Hdr;

typedef struct {
    s32 x0;
    s32 x4;
    u32 lo : 8;
    u32 off : 24;
    u16 xC;
    u16 xE;
    u8 pad10[8];
    s32 x18;
} Chk;

extern FxParticle *sfx_system_sbss_00201FC0;
extern FxLink *sfx_system_sbss_00201FD4;
extern u16 sfx_system_sbss_00201FD8;
extern u8 sfx_bss_003406D0[0x10];
extern FxInstance sfx_system_bss_003407E0[];
extern s32 sound_bank_load_bss_00222B64[];
extern s8 sfx_all_bss_0042D7E0[];
extern s8 *sfx_all_sbss_00201FD0;
extern s32 *sfx_system_sbss_00201FE8;
extern s32 sfx_system_bss_003406E0[];

void Sfx_LoadSystemStam(void);
void Pool_Init(void *, void *, void *, u32);
void Arc_LoadFile(s32, s8 *, s8 ***, u32 *);
s32 Sfx_LoadStam(s32 *, Blk **, u32);

static inline s32 hend(Hdr *h) {
    return (s32)h + 0x10 + ((h->size + 0xF) & ~0xF);
}

s8 Sfx_BuildNodeTree(s8 *base, Node *n, s8 idx, FxNode *tbl) {
    Node *c = (Node *)((s8 *)n + n->child);
    s32 i;
    s8 cur;

    if (n->id != sfx_create_sdata_00201CAC && n->id != sfx_system_sdata_00201CB0) {
        return idx;
    }
    if (n->cnt != 0) {
        tbl[idx].child = idx + 1;
    }
    tbl[idx].off = hend((Hdr *)((s8 *)n + 0x10)) - (s32)base;
    idx++;
    for (i = 0; i < n->cnt; i++) {
        cur = idx;
        idx = Sfx_BuildNodeTree(base, c, idx, tbl);
        if (i != n->cnt - 1) {
            c = (Node *)((s8 *)c + c->next);
            if (c->id != sfx_system_sdata_00201CB0) {
                return idx;
            }
            tbl[cur].next = idx;
        }
    }
    return idx;
}

void Sfx_ClearAll(void) {
    s32 i;
    FxInstance *e;
    u32 j;

    for (i = 0, e = sfx_system_bss_003407E0; i < 0x100; i++, e++) {
        if (e >= sfx_system_bss_003407E0 && !(&sfx_system_bss_003407E0[0xFF] < e)) {
            Sfx_Free(e);
            e->active = 1;
            e->b4 = 1;
            e->stop = 1;
        }
    }
    Sfx_UpdateAll(1.0f);
    Sfx_UpdateAll(1.0f);
    GlowFx_StopAll();
    sceVu0CopyVector(sfx_bss_003406D0, &zero_vec_003139A0);
    memset(sfx_system_sbss_00201FC0, 0, sfx_system_sbss_00201FAC * 0x120);
    sfx_system_sbss_00201FD8 = sfx_system_sbss_00201FAC;
    for (j = 0; j < sfx_system_sbss_00201FAC; j++) {
        ((FxLink *)sfx_system_sbss_00201FD4)[j].prev = j - 1;
        ((FxLink *)sfx_system_sbss_00201FD4)[j].next = j + 1;
        ((FxLink *)sfx_system_sbss_00201FD4)[j].sibling = 0xFFFF;
    }
    ((FxLink *)sfx_system_sbss_00201FD4)[0].prev = 0xFFFF;
    (*(FxLink **)&sfx_system_sbss_00201FD4)[sfx_system_sbss_00201FAC - 1].next = 0xFFFF;
    (*(s16 *)&sfx_system_sdata_00201CA0) = 0;
    memset(sfx_system_bss_003407E0, 0, sizeof(FxInstance) * 0x100);
}

s32 Sfx_InitSystem(s32 a0, u32 a1, s32 a2) {
    s32 t;

    Pool_Init((void *)(sfx_system_bss_0042D850), (void *)(sound_bank_load_bss_00222B64[0]),
            (void *)(sound_bank_load_bss_00222B84[0]), 0x200);
    if (!(s32)Mdl_InitPool(sfx_all_bss_0042D7E0, sfx_system_bss_0042D850)) {
        return 0;
    }
    ((s8 *)sfx_system_sbss_00201FC0) = (s8 *)a0;
    sfx_system_sbss_00201FAC = a1 / 390;
    sfx_all_sbss_00201FD0 = ((s8 *)sfx_system_sbss_00201FC0) + sfx_system_sbss_00201FAC * 0x120;
    ((FxLink *)sfx_system_sbss_00201FD4) = sfx_all_sbss_00201FD0 + sfx_system_sbss_00201FAC * 0x60;
    Noise_InitWrap();
    CosTable_Init();
    Arc_LoadFile(a2, sfx_system_bss_0042D850, &sfx_system_sbss_00201FE8, &t);
    Sfx_LoadSystemStam();
    GlowFx_Init();
    Sfx_ClearAll();
    return 1;
}

void Sfx_LoadSystemStam(void) {
    Chk *b;
    Chk *p;
    u32 i;
    u32 j;

    b = *((Chk **)sfx_system_sbss_00201FE8);
    memset(sfx_all_bss_0033F6D0, 0, 0x1000);
    p = (Chk *)((u8 *)b + b->off);
    for (i = 0; i < b->xE; i++) {
        if (p->x0 == sfx_all_sdata_00201CA8) {
            break;
        }
        p = (Chk *)((u8 *)p + p->x4);
    }
    b = (Chk *)((u8 *)p + p->off);
    for (j = 0; j < p->xE; j++) {
        if (b->x0 == sfx_create_sdata_00201CAC) {
            sfx_all_bss_0033F6D0[b->x18] = (u8 *)b - (u8 *)*((Chk **)sfx_system_sbss_00201FE8);
        }
        b = (Chk *)((u8 *)b + b->x4);
    }
    Sfx_LoadStam(((Chk **)sfx_system_sbss_00201FE8), sfx_system_bss_003406E0, 0x40);
    Tex_RegisterTtix(((Chk **)sfx_system_sbss_00201FE8));
}

void Sfx_ListInsert(u16 a0, u16 id, s32 which) {
    u16 *h;
    u16 k;

    h = which ? &sfx_all_sdata_00201CA4 : &sfx_all_sdata_00201C9C;
    if (sfx_system_sbss_00201FD4[id].prev != 0xFFFF) {
        sfx_system_sbss_00201FD4[sfx_system_sbss_00201FD4[id].prev].next =
                sfx_system_sbss_00201FD4[id].next;
    }
    if (sfx_system_sbss_00201FD4[id].next != 0xFFFF) {
        sfx_system_sbss_00201FD4[sfx_system_sbss_00201FD4[id].next].prev =
                sfx_system_sbss_00201FD4[id].prev;
    }
    if (sfx_system_sbss_00201FD4[id].prev == 0xFFFF) {
        *h = sfx_system_sbss_00201FD4[id].next;
    }
    if ((*(u16 *)&(*(s16 *)&sfx_system_sdata_00201CA0)) != 0xFFFF) {
        sfx_system_sbss_00201FD4[(*(u16 *)&(*(s16 *)&sfx_system_sdata_00201CA0))].prev = id;
    }
    sfx_system_sbss_00201FD4[id].next = (*(u16 *)&(*(s16 *)&sfx_system_sdata_00201CA0));
    sfx_system_sbss_00201FD4[id].prev = 0xFFFF;
    (*(u16 *)&(*(s16 *)&sfx_system_sdata_00201CA0)) = id;
    (*(u16 *)&sfx_system_sbss_00201FD8)++;
    for (k = a0; k != 0xFFFF; k = sfx_system_sbss_00201FD4[k].sibling) {
        if (id == sfx_system_sbss_00201FD4[k].sibling) {
            sfx_system_sbss_00201FD4[k].sibling = sfx_system_sbss_00201FD4[id].sibling;
            break;
        }
    }
    sfx_system_sbss_00201FD4[id].sibling = 0xFFFF;
    ((FxParticle *)sfx_system_sbss_00201FC0)[id].active = 0;
    ((FxParticle *)sfx_system_sbss_00201FC0)[id].dead = 0;
}

u16 Sfx_ListAlloc(u16 a0, s32 which) {
    u16 *h;
    u16 id;

    h = which ? &sfx_all_sdata_00201CA4 : &sfx_all_sdata_00201C9C;
    if ((*(u16 *)&sfx_system_sbss_00201FD8) == 0) {
        return 0xFFFF;
    }
    id = sfx_system_sdata_00201CA0;
    sfx_system_sdata_00201CA0 = (*(FxLink **)&sfx_system_sbss_00201FD4)[id].next;
    if (sfx_system_sdata_00201CA0 != 0xFFFF) {
        ((FxLink *)sfx_system_sbss_00201FD4)[sfx_system_sdata_00201CA0].prev = 0xFFFF;
    }
    ((FxLink *)sfx_system_sbss_00201FD4)[id].prev = 0xFFFF;
    (*(FxLink **)&sfx_system_sbss_00201FD4)[id].next = *h;
    if (*h != 0xFFFF) {
        ((FxLink *)sfx_system_sbss_00201FD4)[*h].prev = id;
    }
    *h = id;
    (*(u16 *)&sfx_system_sbss_00201FD8)--;
    (*(FxLink **)&sfx_system_sbss_00201FD4)[id].sibling = a0;
    ((FxParticle *)sfx_system_sbss_00201FC0)[id].active = 1;
    return id;
}

void Sfx_SetOwnerFlag(FxInstance *o, int v) {
    o->header->b3 = v;
}

u16 Sfx_GetFreeSlots(void) {
    return Pool_GetBlockUsable(sfx_system_bss_0042D850) / 1728;
}

/* .bss */
s8 sfx_system_bss_0042D850[0x30];
s32 sfx_all_sdata_00201CA8 = 0x49535453;
s32 sfx_create_sdata_00201CAC = 0x61545452;
s32 sfx_system_sdata_00201CB0 = 0x61495450;
s32 *sfx_system_sbss_00201FE8;
