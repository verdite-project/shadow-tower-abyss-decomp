#include "game/ui.h"
#include "game/save.h"
#include "game/map_object.h"
#include "game/item.h"

typedef Bits8 B8;

/* a view of MapObjEntry, not merged */
typedef struct {
    u8 pad[0xC];
    s16 xC, xE, x10;
    u8 pad12[6];
    u16 x18;
    u8 pad1A[0xE];
    s16 x28;
    u8 pad2A[6];
} A;

/* a view of MapObjState, not merged */
typedef struct {
    u8 pad[0x40];
    s32 x40;
    u8 pad44[0xF];
    B8 x53;
    u8 pad54[0x2C];
} B;

/* a view of MapObjNode, not merged */
/* a view of MapObjArea, not merged */
typedef struct {
    s32 x0;
    u8 pad4[0x6A];
    u16 x6E;
    u8 pad70[0xC8];
    A *x138;
    u8 pad13C[0x34];
    Rec40d *x170;
    u8 pad174[0xC];
    B *x180;
} O;

typedef struct {
    u8 pad[0x8C];
    O **x8C;
    u8 pad90[0x19];
    B8 xA9;
    u8 padAA[2];
    s16 xAC;
} R;

extern O **map_sbss_00201E80[2];

void *Mdl_GetFrameData(void *);
s32 MapObj_CheckFacing(void *, s32);
void MapObj_SetAnimFrame(f32, f32, O *, s32, s32, s32);

R *Chest_CheckOpen(void) {
    O *o;
    s32 i;
    s32 k;
    A *a;
    B *b;
    Rec40d *c;
    s8 *p;
    R *r;
    Vec v;
    O ***pp;

    for (k = 0, pp = &map_sbss_00201E80[2]; k < 2; k++, pp++) {
        if (*pp == NULL) {
            continue;
        }
        o = **pp;
        if (o == NULL) {
            continue;
        }
        for (i = 0; i < o->x6E; i++) {
            a = &o->x138[i];
            b = &o->x180[i];
            c = &o->x170[a->x18];
            p = (s8 *)Mdl_GetFrameData((void *)(b->x40));
            if (c->x4 != 5) {
                continue;
            }
            if (b->x53.b1) {
                continue;
            }
            if (!MapObj_CheckFacing((void *)(o), i)) {
                continue;
            }
            if (!b->x53.b3) {
                MapObj_SetAnimFrame(0.0f, 1.0f, o, i, 10, 0);
                b->x53.b3 = 1;
                MapState_SetField(o->x0, i, 1);
            }
            if (MapState_GetField(o->x0, i) & 2) {
                Msg_ShowById(0xCA);
                return NULL;
            }
            if (!Inventory_CountItem(a->x28, 0)) {
                Msg_ShowById(0xCA);
                return NULL;
            }
            if (!Inventory_CanCarry(a->x28)) {
                Msg_ShowById(0xCC);
                return NULL;
            }
            v.x = 0.00024414062f * a->xC;
            v.y = 0.00024414062f * a->xE;
            v.z = 0.00024414062f * a->x10;
            v.w = 0.0f;
            r = (R *)ItemObj_SpawnAt(a->x28, (void *)(p + 0x230), (void *)(&v));
            if (r == NULL) {
                return NULL;
            }
            r->x8C = map_sbss_00201E80[k + 2];
            r->xAC = i;
            r->xA9.b2 = 1;
            return r;
        }
    }
    return NULL;
}
