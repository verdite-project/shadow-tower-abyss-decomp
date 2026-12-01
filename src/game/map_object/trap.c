#include "m2c.h"
#include "game/map_object.h"

typedef struct {
    u8 pad[8];
    u16 h8;
} AttackRec;

extern u8 *map_object_all_sbss_002022D4;

void MapObj_SetAnimFrame(MapObjArea *, u32, s32, s32, f32, f32);
s32 Rand_Next(void);
void Attack_PlaySe(s32, s32, AttackRec *, s32, s32);
void Attack_SpawnSfx(s32, u8 *, s32, s32, AttackRec *, s32, s32);

static inline MapObjNode *getT(MapObjArea *p, MapObjEntry *e30, MapObjState *e) {
    MapObjNode *base = p->nodes;
    MapObjNode *t = &base[e30->node_index];

    if (e->status && t->flags.f.b3) {
        return &base[t->alternate_node_index];
    }
    return t;
}

void Trap_UpdateIdle(MapObjArea *p, s32 i_in, f32 dt, f32 unused3) {
    u32 i = (u32)i_in;
    MapObjEntry *e30;
    MapObjState *e;
    MapObjNode *t;
    s32 st;

    e = &p->states[i];
    e30 = &p->entries[i];
    t = getT(p, e30, e);
    st = e->status;
    switch ((u8)st) {
    case 0:
        Trap_SetState(p, i, dt);
        break;
    case 1:
        if (e->b2) {
            break;
        }
        if (t->flags.f.b7) {
            e->status = 2;
            e->timer = 1.0f;
            break;
        }
        e->status = 3;
        e->b20 = 1;
        break;
    case 2:
        e->timer -= dt;
        if (e->timer < 0.0f) {
            e->status = 3;
            e->b19 = 0;
            e->b20 = 1;
            break;
        }
        e->alpha = e->timer;
        break;
    case 3:
        e->b20 = 1;
        break;
    }
}

void Trap_SetState(MapObjArea *p, u32 i, f32 dt) {
    MapObjEntry *e30;
    MapObjState *e;
    MapObjNode *t;
    s8 ****pp;

    e30 = &p->entries[i];
    e = &p->states[i];
    t = &p->nodes[e30->node_index];
    if (e->status && t->flags.f.b3) {
        pp = (s8 ****)e->alternate_model;
    } else {
        pp = (s8 ****)e->model;
    }
    if (pp == NULL || *pp == NULL) {
        return;
    }
    if (**pp == NULL || ***pp == NULL || *(u16 *)(***pp + 0x16) <= 0) {
        return;
    }
    if (!e->b23 || e30->flags.mode != 2) {
        return;
    }
    if (e->b2) {
        return;
    }
    e->timer -= dt;
    if (e->timer <= 0.0f) {
        MapObj_SetAnimFrame(p, i, 0, 0, 0.0f, 1.0f);
        e->timer = 1.0f + 2.0f * (0.000015259022f * (f32)((u32)Rand_Next() & 0xFFFF));
    }
}

void Trap_Attack(s32 a0, s32 a1, s32 a2, AttackRec *a3, s32 t0, s32 t1) {
    if (t1 != 0) {
        switch (a3->h8) {
        case 0:
            Attack_PlaySe(a0, a2, a3, t0, t1);
            break;
        case 1:
            Attack_SpawnSfx(a0, map_object_all_sbss_002022D4 + 0xB4, a1, a2, a3, t0, t1);
            break;
        }
    }
}
