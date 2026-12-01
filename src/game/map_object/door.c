#include "game/map_object.h"
#include "sdk/string.h"
#include "game/save.h"

typedef struct {
    s32 type;
    s32 a;
    s32 b;
    s32 c;
    u8 pad[0x20];
} Msg;

typedef struct {
    u8 pad[0x53];
    u8 f;
    u8 pad2[0x2C];
} E80_Door_CheckOpen;

typedef struct {
    u8 pad[0x18];
    u16 x18;
    u16 v;
    u8 pad1C[8];
    u8 p24 : 6;
    u8 k24 : 2;
    u8 pad25[3];
    s16 x28;
    u8 pad2A[6];
} E30_Door_UpdateLocked;

typedef struct {
    u8 pad[0x52];
    u8 a0 : 5;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
    u8 c0 : 1;
    u8 c1 : 1;
    u8 c2 : 6;
    u8 pad2[0x2C];
} E80_Door_UpdateLocked;

extern s32 map_sbss_00201E80;
extern s8 door_sbss_00202030;

s32 Event_CheckTrigger(void *);
s32 MapObj_CheckFacing(void *, s32);
void MapObj_SetAnimFrame(MapObjArea *, u32, s32, s32, f32, f32);
void MapObj_SpawnContainedItem(void *, s32, s32, void *, s32);

s32 Door_CheckOpen(s16 arg0) {
    Msg msg;
    Rec30a *e;
    MapObjArea *o;
    s32 i;
    s32 j;
    s32 m;
    s32 ret;
    s32 r;
    s32 id;
    MapObjArea ***pp;

    pp = (MapObjArea ***)&map_sbss_00201E80 + 2;
    ret = 0;
    j = 0;
    do {
        if (*pp != NULL) {
            o = **pp;
            if (o != NULL) {
                for (i = 0; i < o->entryCount; i++) {
                    e = &((Rec30a *)o->entries)[i];
                    if (((u64)((s64)((E80_Door_CheckOpen *)o->states)[i].f << 0x3E) >> 0x3F) == 0 &&
                            MapObj_CheckFacing((void *)(o), i) != 0) {
                        m = e->v % 100;
                        id = o->id;
                        if (m == 0) {
                            r = 0;
                        } else {
                            door_sbss_00202030 = arg0;
                            memset(&msg, 0, 0x30);
                            msg.type = 3;
                            msg.a = m;
                            msg.b = id;
                            msg.c = i;
                            r = Event_CheckTrigger((void *)(&msg));
                        }
                        ret |= r;
                    }
                }
            }
        }
        j++;
        pp++;
    } while (j < 2);
    return ret;
}

s32 Door_UpdateLocked(void) {
    Msg msg;
    Rec40d *t;
    MapObjArea ***pp;
    MapObjArea *o;
    s32 i;
    s32 j;
    E30_Door_UpdateLocked *e;
    E80_Door_UpdateLocked *f;
    s32 m;
    s32 id;

    pp = (MapObjArea ***)&map_sbss_00201E80 + 2;
    j = 0;
    do {
        if (*pp != NULL) {
            o = **pp;
            if (o != NULL) {
                for (i = 0; i < o->entryCount; i++) {
                    e = &((E30_Door_UpdateLocked *)o->entries)[i];
                    f = &((E80_Door_UpdateLocked *)o->states)[i];
                    t = &((Rec40d *)o->nodes)[e->x18];
                    if (f->c1 == 0 && MapObj_CheckFacing((void *)(o), i) != 0) {
                        if (t->x4 == 1 && e->k24 == 1 && !f->b6) {
                            MapObj_SetAnimFrame(o, i, 11, 0, 0.0f, 1.0f);
                            f->b6 = 1;
                            MapState_SetField(o->id, i, 1);
                        } else if (t->x4 == 3 && !f->b5) {
                            MapObj_SetAnimFrame(o, i, 10, 0, 0.0f, 1.0f);
                            f->b5 = 1;
                            MapState_SetField(o->id, i, 1);
                            MapObj_SpawnContainedItem(
                                    (void *)(o), i, e->x28, (void *)(e), (s32)(1));
                        }
                        m = e->v % 100;
                        id = o->id;
                        if (m != 0) {
                            memset(&msg, 0, 0x30);
                            msg.type = 7;
                            msg.a = m;
                            msg.b = id;
                            msg.c = i;
                            Event_CheckTrigger((void *)(&msg));
                        }
                    }
                }
            }
        }
        j++;
        pp++;
    } while (j < 2);
    return 0;
}
