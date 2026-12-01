#include "m2c.h"
#include "actor.h"
#include "common.h"
#include "game/data.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/sound.h"
#include "game/core.h"
#include "game/fx.h"
#include "sdk/libvu0.h"
#include "sdk/stdio.h"
#include "game/model.h"
#include "game/player.h"

typedef struct {
    u8 t : 3;
    u8 r : 5;
    u8 pad[3];
    u8 c0 : 4;
    u8 c4 : 1;
    u8 c5 : 3;
} S_Sfx_DrawAll;

typedef struct {
    u8 a : 2;
    u8 b : 1;
    u8 c : 5;
} BF;

typedef struct {
    u8 pad0[0x2D];
    Flags8 f2D;
} X;

typedef struct {
    u8 pad0[0xC];
    s8 *fC;
    u8 pad10[0x1D];
    Flags8 f2D;
    u8 pad2E[0x32];
} E_Sfx_UpdateInstance;

typedef struct {
    u8 pad[0xBA];
    u16 xBA;
} T;

typedef struct {
    u8 pad[0x158];
    T *p158;
} S_Sfx_UpdateTransforms;

typedef struct {
    u8 pad[0x2D];
    Flags8 f2D;
    Flags8 f2E;
    u8 pad2[0x30 - 0x2F];
} M3_Sfx_UpdateAll;

typedef struct {
    M3_Sfx_UpdateAll m[2];
} E_Sfx_UpdateAll;

typedef struct {
    f32 v[12];
} M3_Sfx_CullFinished;

typedef struct Node_Sfx_SpawnFromStam {
    s32 id;
    s32 size;
    u32 lo : 8;
    u32 off : 24;
    u16 pad;
    u16 count;
    s32 x10, x14, x18;
} Node_Sfx_SpawnFromStam;

typedef ResNode Node_Sfx_LoadStam;

extern FxParticle *sfx_system_sbss_00201FC0;
extern FxLink *sfx_system_sbss_00201FD4;
extern BF D_00222A50[];
extern FxInstance sfx_system_bss_003407E0[];
extern E_Sfx_UpdateInstance *sfx_all_sbss_00201FD0;
extern u8 sfx_all_bss_0042D7E0[0x70];
extern s8 matrix_from_data_001F2160[];
extern s8 matrix_from_data_001F2170[];
extern S_Sfx_UpdateTransforms **player_sbss_002022BC;
extern s32 *sfx_system_sbss_00201FE8;
extern s32 sfx_system_bss_003406E0[];

s32 Sfx_UpdateNode(FxInstance *o, f32 dt);
void Sfx_ResetTree(FxInstance *t, FxNode *n);
void Sfx_DrawBillboard(void *, void *, void *, void *);
void Sfx_DrawMesh(void *, void *, void *, void *);
void Fx_GetWorldMatrix(FxParticle *, Mtx *);
void Mdl_DestroyInstance(void *, s8 *);
void Fx_UpdateChildren(FxInstance *, f32, s8);
void *Node_FindById(void *, s32);
Blk *Mdl_LoadChunk(u8 *, s32 *, Node_Sfx_LoadStam *);

void Sfx_DrawAll(void) {
    s32 i;
    s32 j;
    s32 saved;
    FxInstance *e;
    u16 idx;

    if (sfx_all_sbss_00201FE0 == 1) {
        saved = sfx_all_sbss_00201F2C;
        sfx_all_sbss_00201F2C = sfx_all_sbss_00201FE4;
    } else if (sfx_all_sbss_00201FE0 == 2) {
        if (sfx_all_sbss_00201F2C == !(sfx_all_sbss_00201FE4 != 0)) {
            return;
        }
    }
    D_00222A50[0].b = 1;
    Sfx_SortByDepth(sfx_all_sdata_00201CA4);
    for (idx = sfx_all_sdata_00201CA4; idx != 0xFFFF; idx = sfx_system_sbss_00201FD4[idx].next) {
        volatile FxParticle *b = &sfx_system_sbss_00201FC0[idx];
        FxEmitter *m = b->inst->emitters[b->node];
        S_Sfx_DrawAll *s = (S_Sfx_DrawAll *)&m->x10;
        FxInstance *be = b->inst;

        if (be->h1 && be->b16) {
            switch (s->t) {
            case 0:
            case 1:
                Sfx_DrawBillboard(
                        (void *)(be), (void *)(&be->nodes[b->node]), (void *)(m), (void *)(s));
                break;
            case 2:
                Sfx_DrawMesh((void *)(be), (void *)(&be->nodes[b->node]), (void *)(m), (void *)(s));
                break;
            }
        }
    }
    for (i = 0, e = sfx_system_bss_003407E0; i < 0x100; i++, e++) {
        if (e->h0 && !e->h4) {
            GsPkt_CloseChain();
            if (e->header->b3) {
                GsPkt_SetLayer(5, 0);
            } else {
                GsPkt_SetLayerB(5, 0);
            }
            for (j = 1; j < e->nodeCount; j++) {
                FxNode *sub = &e->nodes[j];
                FxEmitter *m = e->emitters[j];
                S_Sfx_DrawAll *s = (S_Sfx_DrawAll *)&m->x10;

                if (e->h1 && e->b16 && !s->c4) {
                    switch (s->t) {
                    case 0:
                    case 1:
                        Sfx_DrawBillboard((void *)(e), (void *)(sub), (void *)(m), (void *)(s));
                        break;
                    case 2:
                        Sfx_DrawMesh((void *)(e), (void *)(sub), (void *)(m), (void *)(s));
                        break;
                    }
                }
            }
            GsPkt_EndLayer();
        }
    }
    D_00222A50[0].b = 0;
    if (sfx_all_sbss_00201FE0 == 1) {
        sfx_all_sbss_00201F2C = saved;
    }
}

s32 Sfx_UpdateInstance(u16 id, FxParticle *o, X *x) {
    f32 v[4];
    f32 m[16];
    FxEmitter *d;
    FxNode *ch;
    E_Sfx_UpdateInstance *e;

    d = o->inst->emitters[o->node];
    x->f2D.f.b3 = 0;
    if ((d->x10 & 7) == 2) {
        sfx_all_sbss_00201FD0[id].f2D.f.b2 = 0;
        fx_spawn_sbss_00201FDC--;
    }
    if (o->dead) {
        o->active = 0;
        o->b1 = 0;
        o->dead = 0;
        ch = &o->inst->nodes[o->node];
        ch->count--;
        if (id == ch->head) {
            ch->head = (*(FxLink **)&sfx_system_sbss_00201FD4)[ch->head].sibling;
        }
        Sfx_ListInsert(ch->head, id, d->x14b4);
        return 0;
    }
    FxTable_CallA(d->proc, o);
    if (o->sound != -1) {
        if (o->local) {
            Fx_GetWorldMatrix(o, m);
            sceVu0CopyVector(v, &m[12]);
        } else {
            sceVu0CopyVector(v, o);
        }
        SndCh_SetPositionStatic(o->sound, v);
        SndCh_Stop(o->sound);
    }
    Attack_TriggerSfxEvent(o, 1);
    o->dead = 1;
    o->life = (u32)(o->b1 = 0);
    if ((d->x10 & 7) == 2) {
        e = &sfx_all_sbss_00201FD0[id];
        if (e->fC) {
            Mdl_DestroyInstance(sfx_all_bss_0042D7E0, e->fC);
            e->fC = 0;
        }
    }
    return 1;
}

static inline s32 busy(FxInstance *e) {
    u32 n;
    u32 j;
    s32 found = 0;

    n = e->nodeCount;
    for (j = 1; j < n; j++) {
        if (0 < e->nodes[j].count) {
            found = 1;
            break;
        }
    }
    return found;
}

static inline void reloc(FxInstance *e) {
    if (e != NULL) {
        s32 n;
        s8 *base;
        s32 j;

        n = e->nodeCount;
        base = *e->xE70 + e->xE7C;
        for (j = 0; j < n; j++) {
            e->emitters[j] = (FxEmitter *)(base + e->nodes[j].off);
        }
    }
}

s32 Sfx_UpdateTransforms(f32 f) {
    s32 i;
    s32 n;
    FxInstance *e;
    s32 v;
    f32 d;
    f32 r;
    Mtx m1;
    Mtx m2;

    n = 0;
    for (i = 0, e = sfx_system_bss_003407E0; i < 0x100; i++, e++) {
        if (!e->h0) {
            continue;
        }
        n++;
        if (e->h5) {
            e->b16 = 1;
        } else {
            if (sfx_all_sdata_00201C98 == 0) {
                v = 1;
            } else {
                d = Vec_Distance(&e->m.m[3],
                        (player_sbss_002022E4 != NULL && player_sbss_002022E4->body != NULL)
                                ? &player_sbss_002022E4->body->ctl.pos
                                : matrix_from_data_001F2160);
                if (player_sbss_002022BC != NULL && (*player_sbss_002022BC)->p158 != NULL) {
                    r = u2f((*player_sbss_002022BC)->p158->xBA);
                } else {
                    r = 0.0f;
                }
                v = d < r;
            }
            e->b16 = v;
        }
        if (e->h5) {
            sceVu0CopyMatrix(&m1, matrix_from_data_001F2170);
            m1.m[3].x = e->emitters[0]->x4C.v[0];
            m1.m[3].y = e->emitters[0]->x4C.v[1];
            m1.m[3].z = e->emitters[0]->x4C.v[2];
            *(s32 *)&m1.m[3].w = 0;
            m1.m[3].w = 1.0f;
            Camera_Update(&m2);
            sceVu0InversMatrix(&m2, &m2);
            sceVu0MulMatrix(e, &m2, &m1);
        }
        if (e->h3) {
            if (!busy(e)) {
                Sfx_Free(e);
            }
        } else {
            reloc(e);
            if (Sfx_UpdateNode(e, f)) {
                e->h3 = 1;
            }
            sceVu0CopyVector(&e->xEC0, &e->m.m[3]);
        }
    }
    return n;
}

void Sfx_UpdateAll(f32 dt) {
    u16 i;
    u16 idx;
    u16 next;
    FxParticle *o;
    M3_Sfx_UpdateAll *e;
    s32 r;

    if (sfx_all_sbss_00201FE0 == 1) {
        return;
    }
    sfx_all_sbss_00201FB0 = Sfx_UpdateTransforms(dt);
    {
        u16 h[2] = { 0 };

        h[0] = sfx_all_sdata_00201C9C;
        h[1] = sfx_all_sdata_00201CA4;
        for (i = 0; i < 2; i++) {
            idx = h[i];
            while (idx != 0xFFFF) {
                o = &sfx_system_sbss_00201FC0[idx];
                next = sfx_system_sbss_00201FD4[idx].next;
                if (o->active) {
                    e = &((E_Sfx_UpdateAll *)sfx_all_sbss_00201FD0)[idx].m[sfx_all_sbss_00201F2C];
                    if (o->inst->b4 || o->dead) {
                        r = 1;
                        e->f2D.f.b3 = 0;
                    } else {
                        if (e->f2E.f.b1) {
                            e->f2D.f.b3 = 1;
                            e->f2E.f.b1 = 0;
                        }
                        r = Fx_UpdateEmitter(o, e, dt);
                    }
                    if (r) {
                        Sfx_UpdateInstance(idx, o, e);
                    }
                }
                idx = next;
            }
        }
    }
    GlowFx_Update(dt);
    if (sfx_all_sbss_00201FE0 == 2 && sfx_all_sbss_00201FE4 == sfx_all_sbss_00201F2C) {
        sfx_all_sbss_00201FE0 = 1;
    }
}

void Sfx_CullFinished(void) {
    u16 h[2] = { 0 };
    s32 i;
    s32 idx;
    s32 next;

    h[0] = sfx_all_sdata_00201C9C;
    h[1] = sfx_all_sdata_00201CA4;
    for (i = 0; i < 2; i++) {
        idx = h[i];
        while (idx != 0xFFFF) {
            next = sfx_system_sbss_00201FD4[idx].next;
            if (((FxParticle *)sfx_system_sbss_00201FC0)[idx].active) {
                *(M3_Sfx_CullFinished *)((s32)&sfx_all_sbss_00201FD0[idx] +
                                         sfx_all_sbss_00201F2C * 0x30) =
                        *(M3_Sfx_CullFinished *)((s32)&sfx_all_sbss_00201FD0[idx] +
                                                 !(sfx_all_sbss_00201F2C != 0) * 0x30);
            }
            idx = next;
        }
    }
}

void Sfx_CompactPool(void) {
    Pool_Compact(sfx_system_bss_0042D850);
}

void Sfx_PlanCompactPool(void) {
    Pool_PlanCompact(sfx_system_bss_0042D850, -1U);
}

s32 Sfx_UpdateNode(FxInstance *o, f32 dt) {
    FxHeader *p;
    f32 lim;

    p = o->header;
    lim = 0.033333335f * u2f(p->period);
    if (p == NULL) {
        return 0;
    }
    if (o->stop) {
        return 0;
    }
    if (lim < o->time + dt) {
        if (!(p->flags & 1)) {
            o->time = lim;
            return 1;
        }
        o->time = 0.0f;
        Sfx_ResetTree(o, o->nodes);
    }
    if (o->b2 && o->b16 && o->nodes[0].child != 0) {
        Fx_UpdateChildren(o, dt, o->nodes[0].child);
    }
    if (o->b2) {
        o->time += dt;
    }
    return 0;
}

static inline void g2(FxInstance *t, FxNode *n) {
    n->emitted = 0.0f;
    if (n->child) {
        Sfx_ResetTree(t, &t->nodes[n->child]);
    }
    if (n->next) {
        Sfx_ResetTree(t, &t->nodes[n->next]);
    }
}

static inline void g1(FxInstance *t, FxNode *n) {
    n->emitted = 0.0f;
    if (n->child) {
        g2(t, &t->nodes[n->child]);
    }
    if (n->next) {
        g2(t, &t->nodes[n->next]);
    }
}

void Sfx_ResetTree(FxInstance *t, FxNode *n) {
    n->emitted = 0.0f;
    if (n->child) {
        g1(t, &t->nodes[n->child]);
    }
    if (n->next) {
        g1(t, &t->nodes[n->next]);
    }
}

s32 Sfx_Spawn(s32 id, s32 a1, s32 a2, s32 a3) {
    if (id == 0) {
        return 0;
    }
    return (s32)Sfx_Create((s8 **)(sfx_system_sbss_00201FE8), sfx_all_bss_0033F6D0[id],
            (s32 *)((s32)sfx_system_bss_003406E0), a1, a2, a3, id);
}

s32 Sfx_IsLoaded(s32 i) {
    return sfx_all_bss_0033F6D0[i] != 0;
}

s32 Sfx_SpawnFromStam(s32 id, s32 *a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    Node_Sfx_SpawnFromStam *h;
    Node_Sfx_SpawnFromStam *p;
    u32 i;
    s8 buf[256];

    h = (Node_Sfx_SpawnFromStam *)Node_FindById(
            (void *)((Node_Sfx_SpawnFromStam *)*a1), sfx_all_sdata_00201CA8);
    if (id == 0) {
        return 0;
    }
    if (h == NULL) {
        return 0;
    }
    p = (Node_Sfx_SpawnFromStam *)((s8 *)h + h->off);
    for (i = 0; i < h->count; i++) {
        if (p->id == sfx_create_sdata_00201CAC && p->x18 == id) {
            return (s32)Sfx_Create((s8 **)(a1), (s32)p - *a1, (s32 *)(a2), a3, a4, a5, id);
        }
        p = (Node_Sfx_SpawnFromStam *)((s8 *)p + p->size);
    }
    sprintf(buf, "SFX(%d) not found from STAM", id);
    return 0;
}

void Sfx_RegisterList(void *p_in, s32 n_in) {
    s32 *p = (s32 *)p_in;
    u32 n = (u32)n_in;
    u32 i;

    for (i = 0; i < n; i++) {
        if (p[i]) {
            Mdl_Free((s32 *)(sfx_all_bss_0042D7E0), (MdlRes **)(p[i]));
            p[i] = 0;
        }
    }
}

s32 Sfx_LoadStam(s32 *a0, Blk **a1, u32 n) {
    Node_Sfx_LoadStam *h;
    s32 cnt;
    Node_Sfx_LoadStam *p;
    u32 i;
    Blk *b;

    h = (Node_Sfx_SpawnFromStam *)Node_FindById(
            (void *)((Node_Sfx_LoadStam *)*a0), sfx_all_sdata_00201CB8);
    for (i = 0; i < n; i++) {
        a1[i] = 0;
    }
    if (h == NULL) {
        return 0;
    }
    cnt = 0;
    p = (Node_Sfx_LoadStam *)((s8 *)h + h->off);
    for (i = 0; i < h->count; i++) {
        if (p->id == ("STAM"[0] | (("STAM")[1] << 8) | (("STAM")[2] << 16) | (("STAM")[3] << 24))) {
            b = Mdl_LoadChunk(sfx_all_bss_0042D7E0, a0, p);
            b->obj->x22++;
            *a1++ = b;
            cnt++;
        }
        p = (Node_Sfx_LoadStam *)((s8 *)p + p->size);
    }
    return cnt;
}

/* .rodata */

/* .bss */
u8 sfx_all_bss_0042D7E0[0x70];
s32 sfx_all_sdata_00201C98 = 1;
