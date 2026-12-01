#include "sdk/string.h"
#include "game/map_object.h"
#include "game/entity.h"
#include "game/enemy.h"
#include "game/effect.h"

void Combat_ProcessHitWrap(s32, void *, s32, s32);

void Proj_SpawnFromSource(void *o_in, Quad4 *a1_in, s32 id_in) {
    s8 *o = (s8 *)o_in;
    s32 a1 = (s32)a1_in;
    u32 id = (u32)id_in;
    EnemyType *s;
    void *p;
    Attack buf;

    if (((Rec1b *)(o + 0x18A))->b1) {
        p = o + 0xE80;
    } else {
        s = EnemyType_Get((u16)id);
        memset(&buf, 0, 0x40);
        if (s) {
            buf.hit.head = s->hit.head;
            buf.hit.tail = s->hit.tail;
            buf.flags = s->flags;
        }
        p = &buf;
    }
    MapObj_Hit((void *)(p), (void *)(a1));
}

void Proj_SpawnAttack(s8 *o, s32 a1, s32 a2, u32 id) {
    EnemyType *s;
    void *p;
    Attack buf;

    if (((Rec1b *)(o + 0x18A))->b1) {
        p = o + 0xE80;
    } else {
        s = EnemyType_Get((u16)id);
        memset(&buf, 0, 0x40);
        if (s) {
            buf.hit.head = s->hit.head;
            buf.hit.tail = s->hit.tail;
            buf.flags = s->flags;
        }
        p = &buf;
    }
    Combat_ProcessHitWrap(Sfx_GetOwner(o), p, a1, a2);
}
