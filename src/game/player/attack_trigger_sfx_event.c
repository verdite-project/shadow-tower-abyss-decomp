#include "game/fx.h"

typedef struct {
    u16 id;
    u8 pad[0x26];
} X;

void Fx_GetWorldMatrix(FxParticle *, Mtx *);
void Attack_HandleSfxEvent(void *, s32, void *, void *, s32, s32, s32);

/* The entry is fetched through this accessor at each use (test and address);
 * the CSE'd repeated use is what gives the retail register allocation. */
static inline FxEmitter *ent(FxParticle *o) {
    return *(FxEmitter **)((s32)o->inst + 0x210 + (o->node << 2));
}

void Attack_TriggerSfxEvent(FxParticle *o, s32 id) {
    Mtx m;
    X *x;
    s32 i;

    if (ent(o)->b2) {
        x = (X *)((ent(o)->b1 ? 4 : 0) * 16 +
                  (ent(o)->x6 * 12 +
                          (ent(o)->x5 * 4 + (s32)((u8 *)(ent(o)->x4 * 20) + (s32)ent(o)))) +
                  0x108);
        Fx_GetWorldMatrix(o, &m);
        for (i = 0; i < 4; i++, x++) {
            if (x->id == id) {
                Attack_HandleSfxEvent(
                        (void *)(o), id, (void *)(x), (void *)(&m), (s32)(0), (s32)(0), (s32)(0));
            }
        }
    }
}
