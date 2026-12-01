#include "game/ui.h"
#include "game/save.h"
#include "game/map_object.h"
#include "game/item.h"

typedef Bits8 B8;

/* a view of MapObjNode, not merged */

extern MapObjArea **map_sbss_00201E80[2];

s32 MapObj_CheckFacing(void *, s32);
void MapObj_SetAnimFrame(f32, f32, MapObjArea *, s32, s32, s32);

Obj3D *Chest_CheckOpen(void) {
    MapObjArea *o;
    s32 i;
    s32 k;
    MapObjEntry *a;
    MapObjState *b;
    MapObjNode *c;
    s8 *p;
    Obj3D *r;
    Vec v;
    MapObjArea ***pp;

    for (k = 0, pp = &map_sbss_00201E80[2]; k < 2; k++, pp++) {
        if (*pp == NULL) {
            continue;
        }
        o = **pp;
        if (o == NULL) {
            continue;
        }
        for (i = 0; i < o->entry_count; i++) {
            a = &o->entries[i];
            b = &o->states[i];
            c = &o->nodes[a->node_index];
            p = (s8 *)Mdl_GetFrameData((void *)(b->model));
            if (c->type != 5) {
                continue;
            }
            if (b->b25) {
                continue;
            }
            if (!MapObj_CheckFacing((void *)(o), i)) {
                continue;
            }
            if (!b->b27) {
                MapObj_SetAnimFrame(0.0f, 1.0f, o, i, 10, 0);
                b->b27 = 1;
                MapState_SetField(o->id, i, 1);
            }
            if (MapState_GetField(o->id, i) & 2) {
                Msg_ShowById(0xCA);
                return NULL;
            }
            if (!Inventory_CountItem(a->item_id, 0)) {
                Msg_ShowById(0xCA);
                return NULL;
            }
            if (!Inventory_CanCarry(a->item_id)) {
                Msg_ShowById(0xCC);
                return NULL;
            }
            v.x = 0.00024414062f * a->unk_0C;
            v.y = 0.00024414062f * a->unk_0E;
            v.z = 0.00024414062f * a->unk_10;
            v.w = 0.0f;
            r = ItemObj_SpawnAt(a->item_id, (void *)(p + 0x230), (void *)(&v));
            if (r == NULL) {
                return NULL;
            }
            r->area = map_sbss_00201E80[k + 2];
            r->unk_AC = i;
            r->unk_A9.f.b2 = 1;
            return r;
        }
    }
    return NULL;
}
