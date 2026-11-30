#include "common.h"

typedef struct { u16 id; u8 pad[0x26]; } X;
typedef struct { u8 pad[4]; u8 a, b, c; Flags8 f7; u8 pad8[0x100]; f32 t[1][5]; } E;
typedef struct { u8 pad[0x210]; E *e[1]; } T;
typedef struct { u8 pad[0x90]; T *x90; u16 x94; } O;
void Fx_GetWorldMatrix_1_00163C80(O *, Mtx *);
void Attack_HandleSfxEvent_1_001D3810(O *, s32, X *, Mtx *, s32, s32, s32);

/* The entry is fetched through this accessor at each use (test and address);
 * the CSE'd repeated use is what gives the retail register allocation. */
static inline E *ent(O *o) { return *(E **)((s32)o->x90 + 0x210 + (o->x94 << 2)); }

void Attack_TriggerSfxEvent_0_001D21E0(O *o, s32 id) {
    Mtx m;
    X *x;
    s32 i;

    if (ent(o)->f7.f.b2) {
        x = (X *)((ent(o)->f7.f.b1 ? 4 : 0) * 16 + (ent(o)->c * 12 + (ent(o)->b * 4 + (s32)((u8 *)(ent(o)->a * 20) + (s32)ent(o)))) + 0x108);
        Fx_GetWorldMatrix_1_00163C80(o, &m);
        for (i = 0; i < 4; i++, x++) {
            if (x->id == id) Attack_HandleSfxEvent_1_001D3810(o, id, x, &m, 0, 0, 0);
        }
    }
}
