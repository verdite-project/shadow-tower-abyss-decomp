#include "sdk/string.h"
#include "game/map_object.h"
#include "game/entity.h"
#include "game/effect.h"

typedef struct {
    Float4 a;
    Float8a b;
    union {
        u32 w;
        u8 c[4];
    } u;
    u8 pad[0xC];
} Buf;

typedef struct {
    u8 pad[4];
    u32 w;
    u8 pad2[8];
    Float4 a;
    Float8a b;
} Src;

Src *EnemyType_Get(u16);
void Combat_ProcessHitWrap(s32, void *, s32, s32);

void Proj_SpawnFromSource(void *o_in, Quad4 *a1_in, s32 id_in) {
    s8 *o = (s8 *)o_in;
    s32 a1 = (s32)a1_in;
    u32 id = (u32)id_in;
    Src *s;
    void *p;
    Buf buf;

    if (((Rec1b *)(o + 0x18A))->b1) {
        p = o + 0xE80;
    } else {
        s = EnemyType_Get(id);
        memset(&buf, 0, 0x40);
        if (s) {
            buf.a = s->a;
            buf.b = s->b;
            buf.u.w = s->w;
        }
        p = &buf;
    }
    MapObj_Hit((void *)(p), (void *)(a1));
}

void Proj_SpawnAttack(s8 *o, s32 a1, s32 a2, u32 id) {
    Src *s;
    void *p;
    Buf buf;

    if (((Rec1b *)(o + 0x18A))->b1) {
        p = o + 0xE80;
    } else {
        s = EnemyType_Get(id);
        memset(&buf, 0, 0x40);
        if (s) {
            buf.a = s->a;
            buf.b = s->b;
            buf.u.w = s->w;
        }
        p = &buf;
    }
    Combat_ProcessHitWrap(Sfx_GetOwner(o), p, a1, a2);
}
