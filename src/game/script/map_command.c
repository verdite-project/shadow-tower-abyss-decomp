#include "common.h"
#include "m2c.h"
#include "actor.h"
#include "game/core.h"
#include "game/input.h"
#include "game/map.h"
#include "game/map_object.h"
#include "game/player.h"
#include "game/save.h"
#include "game/script.h"
#include "game/enemy.h"
#include "game/gfx.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/data.h"
#include "game/item.h"
#include "sdk/math.h"
#include "game/math.h"

typedef void (*Fn)(ScriptCmd *);

InventoryEntry *Inventory_GetEntry(s16);

typedef struct {
    s16 id;
    s16 pad;
    s32 off;
} Ent_MapObj_FindById;

typedef struct {
    u8 pad[6];
    s16 n;
    u8 pad8[8];
    Ent_MapObj_FindById e[1];
} Tbl;

typedef struct {
    s32 id;
    u8 pad[0x160];
    Tbl *x164;
} Mdl;

typedef struct {
    u8 pad[0xC];
    s32 *xC;
} E3;

typedef struct {
    s32 i;
    s32 pad;
} W_MapCmd_SetLight;

typedef struct {
    f32 f;
    s32 pad;
} F;

/* a view of ScriptCmd, not merged */
typedef struct {
    W_MapCmd_SetLight x0;
    W_MapCmd_SetLight x8;
    W_MapCmd_SetLight x10;
    F v[15];
} Arg_MapCmd_SetLight;

typedef struct {
    char pad[0x50];
    unsigned char : 3;
    unsigned char f : 1;
} BF_50_3_1;

typedef struct {
    char pad[0x52];
    unsigned char : 7;
    unsigned char f : 1;
    char rest[0x2D];
} E_MapCmd_SetLight;

typedef struct {
    char pad[0x180];
    E_MapCmd_SetLight *e;
} T;

typedef struct {
    char p[0x1C];
    u16 x1C;
    char q[0x12];
} E_MapCmd_FindObjectNode;

typedef struct {
    char p[0x6C];
    u16 x6C;
    char q[0x134 - 0x6E];
    E_MapCmd_FindObjectNode *x134;
    char r[0x178 - 0x138];
    Rec8 *x178;
} O_MapCmd_FindObjectNode;

typedef struct {
    s32 a;
    u8 b0 : 1;
} R_MapCmd_SetObjectNode;

typedef struct {
    u8 pad[0x180];
    s8 *x180;
} C;

/* a view of ScriptCmd, not merged */
typedef struct {
    u8 pad[0x1A];
    u16 x1A;
    u8 pad1C[0x38];
} E;

typedef struct {
    u8 pad[0x70];
    u16 n;
    u8 pad72[0x26];
    u32 x98[2];
    u32 xA0[39];
    E *x13C;
} X;

typedef struct {
    u8 p[0x58];
    f32 x58;
    u8 p5c[0x24];
} N_MapCmd_GetEquip;

typedef struct {
    u8 p[0x180];
    N_MapCmd_GetEquip *n;
} Obj_MapCmd_SetObjectAlpha;

typedef struct {
    u8 p[0x52];
    Flags8 f;
    u8 p53[0x2D];
} N_MapCmd_SetObjectsAlpha;

typedef struct {
    u8 p[0x180];
    N_MapCmd_SetObjectsAlpha *n;
} Obj_MapCmd_GetEquip_;

typedef struct {
    char pad[0x53];
    unsigned char : 1;
    unsigned char f : 1;
} BF_53_1_1;

typedef struct {
    u8 pad[0x1C];
    u16 id;
    u8 pad1E[3];
    s8 x21;
    u8 pad22[0xE];
} E30;

typedef struct {
    u8 pad[0x6C];
    u16 count;
    u8 pad2[0x134 - 0x6E];
    E30 *arr;
    u8 pad3[0x178 - 0x138];
    Word2B *e8;
} Obj_MapCmd_SetObjectTexture_;

typedef struct {
    s8 pad[0x1A];
    u16 x1A;
    s8 pad2[0x10];
} Ent_MapCmd_SetFlag2034;

typedef struct {
    s32 id;
    s8 pad4[0x74];
    u16 n;
    s8 pad7A[0xD6];
    Ent_MapCmd_SetFlag2034 *ents;
    s8 pad154[0x3C];
    s32 *x190;
    s8 pad194[0x44];
    u8 x1D8;
} Chr;

extern MapObjArea **map_sbss_00201E88[2];
extern u8 door_sbss_00202030[4];
extern s32 **player_sbss_002022BC;
extern s32 map_sbss_00201E80;
extern s32 game_main_sbss_00201E94;
extern Mtx matrix_from_data_001F2170;

s32 Event_CheckTrigger(Q_Event_FindEnemyByMotion *q);
s32 Event_IsPlayerFacing(char *a0, f32 *a1, f32 *a2);
s32 MapCmd_SetObjectTexture(s32 arg0, s32 id, s32 v);
Rec10a *MapObj_GetNodeFlags(s32, s32);
s32 Script_SendEvent(s32, s32, s32);
Actor *ActorList_Next(s32 *);
void sceVu0SubVector(Vec *, Vec *, Vec *);
f32 sceVu0InnerProduct(Vec *, Vec *);
void Player_GetForwardVector(Vec *);
void ScreenFx_SetFadeTarget(f32, Vec *);
u8 EnemyScr_Event2015(Actor *, u32, u32, u32);
void *Script_GetArgPtr(void *, s32);
u32 MapState_GetWord(u8 a, s16 b);
s32 Map_GetGlowIndex(s32, s32);
void Glow_GetParams(u16, Vec *, Vec *, f32 *, f32 *);
void Glow_SetParams(u16, Vec *, Vec *, f32, f32);
s32 Snd_PlaySeAt(s32, s32, Vec *);
void *Mdl_GetFrameData(void *);
s32 Snd_PlaySeVolPan(s32, s32, void *, s32);
void Enemy_CopyRotation(void *, Vec *);
void MapObj_SpawnItem(s32, Vec *, Vec *, Vec *, u16, u16, s32);
s32 Rand_Next(void);
void Inventory_ChangeCount(s32, s32, s32);
void *PlayerData_Get(void);
void sceVu0CopyVector(Vec *, void *);
void sceVu0CopyMatrix(Mtx *, void *);
s16 Equip_GetSlotItem(s32);
void MapObj_GetNodeMatrix(s32, s32, f32 (*)[4]);
void MapObj_SetNodeMatrixB(s32, s32, f32 (*)[4]);
void sceVu0MulMatrix(void *, void *, void *);
u8 Save_GetByte2E(void);
void MapObj_SetAnimFrame(MapObjArea *, u32, s32, s32, f32, f32);
void MapObj_PlayAnim(s64 arg0, s64 arg1);
void MapObj_StopAnim(u32 arg0, u64 arg1);
void Snd_PlaySe(s32, s32);
void sceVu0RotMatrixZ(f32, Mtx *, Mtx *);
void sceVu0RotMatrixX(f32, Mtx *, Mtx *);
void sceVu0RotMatrixY(f32, Mtx *, Mtx *);
void Sfx_SetParam17C(s32, f32, Chr *, s32);
f32 Sfx_GetParam17C(s32);
void Sfx_SetParam180(f32, s32, Chr *, s32);
f32 Sfx_GetParam180(s32);

s32 map_command_sbss_00202038;
u8 map_command_sbss_00202034;
u8 door_sbss_00202030[4];

u8 *MapObj_FindById(s32 id, s32 key) {
    Tbl *t;
    Ent_MapObj_FindById *e;
    s32 i;
    Mdl **q;
    s32 j;
    Mdl ***pp;

    for (i = 0, pp = map_sbss_00201E88; i < 2; i++, pp++) {
        q = *pp;
        if (q != NULL && *q != NULL && (*q)->id == id) {
            t = (*q)->x164;
            if (t != NULL) {
                e = t->e;
                for (j = 0; j < t->n; j++, e++) {
                    if (e->id == key) {
                        return (u8 *)t + e->off;
                    }
                }
            }
        }
    }
    return NULL;
}

s32 Event_FindEnemyByMotion(s32 arg0, s32 arg1) {
    u8 *var_16;
    s32 temp_3;
    s32 temp_19;
    s32 sp5C;

    sp5C = 0;
    var_16 = (u8 *)(ActorList_Next(&sp5C));
    if (var_16 != NULL) {
loop_1:
        if (Ent_IsNull0(var_16) == 0) {
            temp_19 = Enemy_GetMotionId(var_16) & 0xFF;
            temp_3 = Enemy_GetTargetHandle(var_16) & 0xFF;
            if (((temp_19 & 0xFF) == arg1) && ((temp_3 & 0xFF) == arg0)) {
                return (s32)var_16;
            }
        }
        var_16 = (u8 *)(ActorList_Next(&sp5C));
        if (var_16 == NULL) {
            goto block_7;
        }
        goto loop_1;
    }
block_7:
    return 0;
}

s32 Event_CheckTalk(void) {
    MapObjMsg msg;

    msg.type = 4;
    msg.r = 0.0f;
    msg.c = -1;
    msg.b = -1;
    msg.a = -1;
    msg.p = 0.0f;
    msg.h = 0.0f;
    msg.w = 0.0f;
    msg.z = 0.0f;
    msg.y = 0.0f;
    msg.x = 0.0f;
    msg.f = (map_command_bss_00317238[0] & 0x2000) != 0;
    Event_CheckTrigger(&msg);
    return 0;
}

static inline s32 lt(f32 a, u32 b) {
    s32 r = 0;

    if (a < u2f(b)) {
        r = 1;
    }
    return r;
}

static inline s32 chk(s32 b, s32 a, s32 bit, s32 off) {
    s32 r = -1;

    if ((MapObj_GetNode(b, a)->id / 100) & bit) {
        r = Script_SendEvent(*((E3 *)MapObj_Find(b))->xC, a + off, 0);
    }
    return r;
}

static inline s32 h5(Q_Event_FindEnemyByMotion *q, s32 d) {
    s32 a = q->x4;
    E3 *p = MapObj_Find(q->x8);

    if (a == 0) {
        return d;
    }
    d = Script_SendEvent(*p->xC, a, 0);
    return d;
}

s32 Event_CheckTrigger(Q_Event_FindEnemyByMotion *q) {
    s32 r = -1;
    f32 f;

    switch (q->x0) {
    case 0:
        f = q->x1C;
        if (lt(f, MapObj_GetNodeFlags(q->x8, q->x4)->xE)) {
            r = chk(q->x8, q->x4, 2, 0xC8);
        }
        break;
    case 7:
        if (chk(q->x8, q->x4, 4, 0x190) != -1) {
            r = 1;
        }
        break;
    case 8:
        if (chk(q->x8, q->x4, 8, 0x320) != -1) {
            r = 1;
        }
        break;
    case 1:
        if (chk(q->x8, q->x4, 1, 0x64) != -1) {
            r = 1;
        }
        break;
    case 2:
        if (chk(q->x8, q->x4, 0x10, 0x640) != -1) {
            r = 1;
        }
        break;
    case 3: {
        s32 c = door_sbss_00202030[0];

        if ((c >= 31 && c <= 49) || (q->x4 == 99 && c == 1)) {
            if (chk(q->x8, q->x4, 0x20, 0xC80) != -1) {
                r = 1;
            }
        }
        break;
    }
    case 4: {
        f32 d;
        f32 e;
        s32 it = 0;
        s8 *a;

        for (a = ActorList_Next(&it); a; a = ActorList_Next(&it)) {
            ActorList_SetCount(a);
            if (Event_IsPlayerFacing(a, &d, &e) && Enemy_Get5B1b1(a) && q->x2C &&
                    EnemyScr_Event2014(a) == 1) {
                r = 1;
            }
        }
        break;
    }
    case 5: {
        if (h5(q, r) != -1) {
            r = 1;
        }
        break;
    }
    case 6:
        break;
    }
    return r != -1;
}

s32 Event_IsPlayerFacing(char *a0, f32 *a1, f32 *a2) {
    f32 bc;
    f32 b8;
    Vec va0;
    Vec v90;
    Vec v80;
    Vec v70;
    Vec v60;
    f32 len;
    f32 c;
    f32 d;
    u8 r = 0;

    Enemy_GetParamAngles(a0, &bc, &b8);
    Player_CopyVec(&va0);
    Enemy_CopyPosition(a0, &v90);
    va0.y = 0.0f;
    v90.y = 0.0f;
    sceVu0SubVector(&v80, &v90, &va0);
    len = sqrtf(sceVu0InnerProduct(&v80, &v80));
    if (a1) {
        *a1 = len;
    }
    if (len < bc) {
        c = cosf(1.0471976f);
        Player_GetForwardVector(&v70);
        if (!(len <= 0.0f)) {
            v80.x /= len;
            v80.y /= len;
            v80.z /= len;
        }
        d = sceVu0InnerProduct(&v80, &v70);
        if (a2) {
            *a2 = d;
        }
        if (!(d <= c)) {
            c = cosf(1.0471976f);
            v80.x = -v80.x;
            v80.y = -v80.y;
            v80.z = -v80.z;
            Enemy_GetForwardVector(a0, &v60);
            if (!(sceVu0InnerProduct(&v80, &v60) <= c)) {
                r = 1;
            }
        }
    }
    return r;
}

/* MapCmd_SetFlag2034___ */

/* MapCmd_SetFlag2034___ */
/* MapCmd_SetFlag2034__ */

/* MapCmd_SetFlag2034__ */

void MapCmd_SetFlag2034(ScriptCmd *arg0) {
    map_command_sbss_00202034 = arg0->args[0].v.uc;
}

void MapCmd_FadeTo(ScriptCmd *a0) {
    Vec v;
    f32 t;

    t = (f32)a0->args[4].v.u / 30.0f;
    v.x = u2f(a0->args[0].v.uc);
    v.y = u2f(a0->args[1].v.uc);
    v.z = u2f(a0->args[2].v.uc);
    v.w = u2f(a0->args[3].v.uc);
    ScreenFx_SetFadeTarget(t, &v);
}

void MapCmd_NotifyEnemies(ScriptCmd *o) {
    s32 it;
    s8 *p;

    it = 0;
    for (p = ActorList_Next(&it); p != NULL; p = ActorList_Next(&it)) {
        if (Ent_IsNull0(p) == 0) {
            u8 a = Enemy_GetMotionId(p);
            u8 b = Enemy_GetTargetHandle(p);

            if (a == o->args[1].v.uc && b == o->args[0].v.uc) {
                EnemyScr_Event2015(p, o->args[0].v.uc, o->args[2].v.uc, o->args[3].v.uc);
            }
        }
    }
}

void MapCmd_SetMapVar(ScriptCmd *arg0) {
    s32 temp_3;

    temp_3 = arg0->args[0].v.i;
    if (temp_3 < 0xC9) {
        Map_SetVar(temp_3, arg0->args[1].v.s);
    }
}

void MapCmd_GetFlagWord(ScriptCmd *o) {
    u8 *p = Script_GetArgPtr(o, 2);
    u8 a = o->args[0].v.uc;
    s32 b;

    if (a <= 200) {
        b = o->args[1].v.uc;
        if (b <= 32) {
            *p = MapState_GetWord(a, (u32)b >> 2) >> ((b % 4) * 8);
        }
    }
}

void MapCmd_SetFlagBits(ScriptCmd *p) {
    s32 q;
    s32 r;
    u32 m = 0;
    s32 a = p->args[0].v.uc;
    s32 b;

    if (a <= 200 && (b = p->args[1].v.uc) <= 32 && p->args[2].v.uc <= 255) {
        q = (u32)b / 4;
        r = b % 4;
        switch (r) {
        case 0:
            m = 0xFFFFFF00;
            break;
        case 1:
            m = 0xFFFF00FF;
            break;
        case 2:
            m = 0xFF00FFFF;
            break;
        case 3:
            m = 0x00FFFFFF;
            break;
        }
        MapState_SetWord(
                p->args[0].v.uc, q, (m & MapState_GetWord(a, q)) | (p->args[2].v.uc << (r * 8)));
    }
}

void MapCmd_GetPlayerStat(ScriptCmd *a0) {
    s32 *p = Script_GetArgPtr(a0, 1);
    s32 v = a0->args[0].v.i;

    if (v < 12) {
        switch (v) {
        case 0:
            *p = map_command_bss_00317238[0] & 0x10;
            break;
        case 1:
            *p = map_command_bss_00317238[0] & 0x40;
            break;
        case 2:
            *p = map_command_bss_00317238[0] & 0x80;
            break;
        case 3:
            *p = map_command_bss_00317238[0] & 0x20;
            break;
        case 4:
            *p = map_command_bss_00317238[0] & 0x1000;
            break;
        case 5:
            *p = map_command_bss_00317238[0] & 0x4000;
            break;
        case 6:
            *p = map_command_bss_00317238[0] & 0x8000;
            break;
        case 7:
            *p = map_command_bss_00317238[0] & 0x2000;
            break;
        case 8:
            *p = map_command_bss_00317238[0] & 0x400;
            break;
        case 9:
            *p = map_command_bss_00317238[0] & 0x800;
            break;
        case 10:
            *p = map_command_bss_00317238[0] & 0x100;
            break;
        case 11:
            *p = map_command_bss_00317238[0] & 0x200;
            break;
        }
    }
}

void MapCmd_NopA(void) {}

void MapCmd_NopB(void) {}

void MapCmd_GetLight(ScriptCmd *a) {
    s32 o = a->args[0].v.i;
    s32 b = a->args[1].v.i;
    f32 *p2 = Script_GetArgPtr(a, 2);
    f32 *p3 = Script_GetArgPtr(a, 3);
    f32 *p4 = Script_GetArgPtr(a, 4);
    f32 *p5 = Script_GetArgPtr(a, 5);
    f32 *p6 = Script_GetArgPtr(a, 6);
    f32 *p7 = Script_GetArgPtr(a, 7);
    f32 *p8 = Script_GetArgPtr(a, 8);
    f32 *p9 = Script_GetArgPtr(a, 9);
    f32 *p10 = Script_GetArgPtr(a, 10);
    f32 *p11 = Script_GetArgPtr(a, 11);
    f32 *p12 = Script_GetArgPtr(a, 12);
    f32 *p13 = Script_GetArgPtr(a, 13);
    f32 *p14 = Script_GetArgPtr(a, 14);
    f32 *p15 = Script_GetArgPtr(a, 15);
    f32 *d = LightGroup_Get(Map_GetLightIndex(o, b));

    if (d) {
        *p2 = d[0];
        *p3 = d[1];
        *p4 = d[2];
        *p5 = d[3];
        *p6 = 255.0f * d[4];
        *p7 = 255.0f * d[5];
        *p8 = 255.0f * d[6];
        *p9 = d[7];
        *p10 = d[8];
        *p11 = d[9];
        *p12 = d[10];
        *p13 = d[11];
        *p14 = d[12];
        *p15 = d[13];
    }
}

void MapCmd_SetLight(Arg_MapCmd_SetLight *a) {
    f32 v3 = a->v[3].f;
    f32 v7 = a->v[7].f;
    f32 v8 = a->v[8].f;
    f32 v9 = a->v[9].f;
    f32 v10 = a->v[10].f;
    f32 v11 = a->v[11].f;
    f32 v12 = a->v[12].f;
    f32 v13 = a->v[13].f;
    f32 v0 = a->v[0].f;
    f32 v1 = a->v[1].f;
    f32 v2 = a->v[2].f;
    f32 v4 = a->v[4].f / 255.0f;
    f32 v5 = a->v[5].f / 255.0f;
    f32 v6 = a->v[6].f / 255.0f;
    s32 o = ((volatile Arg_MapCmd_SetLight *)a)->x8.i;
    s32 b = ((volatile Arg_MapCmd_SetLight *)a)->x10.i;
    f32 *d = LightGroup_Get(Map_GetLightIndex(o, b));

    if (d) {
        d[0] = v0;
        d[1] = v1;
        d[2] = v2;
        d[3] = v3;
        d[4] = v4;
        d[5] = v5;
        d[6] = v6;
        d[7] = v7;
        d[8] = v8;
        d[9] = v9;
        d[10] = v10;
        d[11] = v11;
        d[12] = v12;
        d[13] = v13;
    }
}

void MapCmd_GetGlow(s32 *a0) {
    s32 x8 = a0[2];
    s32 x10 = a0[4];
    f32 *p2 = Script_GetArgPtr(a0, 2);
    f32 *p3 = Script_GetArgPtr(a0, 3);
    f32 *p4 = Script_GetArgPtr(a0, 4);
    f32 *p5 = Script_GetArgPtr(a0, 5);
    f32 *p6 = Script_GetArgPtr(a0, 6);
    f32 *p7 = Script_GetArgPtr(a0, 7);
    f32 *p8 = Script_GetArgPtr(a0, 8);
    f32 *p9 = Script_GetArgPtr(a0, 9);
    Vec a;
    Vec b;

    Glow_GetParams(Map_GetGlowIndex(x8, x10), &a, &b, p8, p9);
    *p2 = a.x;
    *p3 = a.y;
    *p4 = a.z;
    *p5 = b.x;
    *p6 = b.y;
    *p7 = b.z;
}

void MapCmd_SetGlow(ScriptCmd *o) {
    s32 i0 = o->args[0].v.i;
    f32 x = o->args[8].v.f;
    s32 i1 = o->args[1].v.i;
    f32 z = o->args[9].v.f;
    Vec a;
    Vec b;

    a.x = o->args[2].v.f;
    a.y = o->args[3].v.f;
    a.z = o->args[4].v.f;
    a.w = 1.0f;
    b.x = o->args[5].v.f;
    b.y = o->args[6].v.f;
    b.z = o->args[7].v.f;
    b.w = 0.0f;
    Glow_SetParams(Map_GetGlowIndex(i0, i1), &a, &b, x, z);
}

void MapCmd_MoveObject(ScriptCmd *s) {
    f32 t = s->args[4].v.f;
    s32 b = s->args[2].v.i;
    s32 c = s->args[3].v.i;
    s32 fl = s->args[5].v.i;
    f32 *d;
    f32 *q, *p;
    s32 h = s->args[0].v.i;
    f32 u = 1.0f - t;

    d = (void *)Map_GetFogEntry((MapObj_Find(h)), s->args[1].v.i);
    p = (void *)Map_GetFogEntry((MapObj_Find(h)), b);
    q = (void *)Map_GetFogEntry((MapObj_Find(h)), c);
    if (d != 0 && p != 0 && q != 0) {
        if (fl & 0x1) {
            d[16] = p[16] * u + q[16] * t;
            d[17] = p[17] * u + q[17] * t;
            d[18] = p[18] * u + q[18] * t;
            d[19] = p[19] * u + q[19] * t;
        }
        if (fl & 0x2) {
            d[4] = p[4] * u + q[4] * t;
            d[5] = p[5] * u + q[5] * t;
            d[6] = p[6] * u + q[6] * t;
            d[7] = p[7] * u + q[7] * t;
            d[0] = p[0] * u + q[0] * t;
            d[1] = p[1] * u + q[1] * t;
            d[2] = p[2] * u + q[2] * t;
            d[3] = p[3] * u + q[3] * t;
        }
        if (fl & 0x4) {
            d[12] = p[12] * u + q[12] * t;
            d[13] = p[13] * u + q[13] * t;
            d[14] = p[14] * u + q[14] * t;
            d[15] = p[15] * u + q[15] * t;
            d[8] = p[8] * u + q[8] * t;
            d[9] = p[9] * u + q[9] * t;
            d[10] = p[10] * u + q[10] * t;
            d[11] = p[11] * u + q[11] * t;
        }
        if (fl & 0x8) {
            d[20] = p[20] * u + q[20] * t;
        }
        if (fl & 0x10) {
            d[21] = p[21] * u + q[21] * t;
        }
        if (fl & 0x20) {
            d[22] = p[22] * u + q[22] * t;
        }
        if (fl & 0x40) {
            d[23] = p[23] * u + q[23] * t;
        }
        Map_UpdateFog((MapObj_Find(h)));
    }
}

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x4, 0x8, 0xc, 0x10, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c, 0x40, 0x44], gap at: 0x18. */
void MapCmd_RotateObject(ScriptCmd *arg0) {
    u8 *temp_2;
    s32 temp_16;
    f32 temp_f24;
    f32 temp_f23;
    f32 temp_f22;
    f32 temp_f21;
    f32 temp_f20;

    temp_f24 = arg0->args[2].v.f;
    temp_16 = arg0->args[0].v.i;
    temp_f23 = arg0->args[3].v.f;
    temp_f22 = arg0->args[4].v.f;
    temp_f21 = arg0->args[5].v.f;
    temp_f20 = arg0->args[6].v.f;
    temp_2 = (u8 *)((void *)Map_GetFogEntry((MapObj_Find(temp_16)), arg0->args[1].v.i));
    if (temp_2 != NULL) {
        M2C_FIELD(temp_2, f32 *, 0x40) = temp_f24;
        M2C_FIELD(temp_2, f32 *, 0x44) = temp_f23;
        M2C_FIELD(temp_2, f32 *, 0x48) = temp_f22;
        M2C_FIELD(temp_2, f32 *, 0x4C) = temp_f21;
        if (temp_f20 != -100.0f) {
            M2C_FIELD(temp_2, f32 *, 0x50) = temp_f20;
        }
        Map_UpdateFog((MapObj_Find(temp_16)));
    }
}

void MapCmd_StopObject(ScriptCmd *arg0) {
    s32 temp_s0;
    s8 *temp_v0;

    temp_s0 = arg0->args[0].v.i;
    temp_v0 = (void *)Map_GetFogEntry((void *)((s32)MapObj_Find(temp_s0)), arg0->args[1].v.i);
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, f32 *, 0x10) = (f32)arg0->args[2].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x14) = (f32)arg0->args[3].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x18) = (f32)arg0->args[4].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x1C) = (f32)arg0->args[5].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x30) = (f32)arg0->args[6].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x34) = (f32)arg0->args[7].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x38) = (f32)arg0->args[8].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x3C) = (f32)arg0->args[9].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x40) = (f32)arg0->args[10].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x44) = (f32)arg0->args[11].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x48) = (f32)arg0->args[12].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x4C) = (f32)arg0->args[13].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x50) = (f32)arg0->args[14].v.f;
        M2C_FIELD(temp_v0, f32 *, 0x54) = (f32)arg0->args[15].v.f;
        Map_UpdateFog((void *)((s32)MapObj_Find(temp_s0)));
    }
}

void MapCmd_GetObjectState(ScriptCmd *a0) {
    s8 *p;
    s32 s0;

    s0 = a0->args[0].v.i;
    p = (void *)Map_GetFogEntry((void *)((s32)MapObj_Find(s0)), a0->args[1].v.i);
    if (p != 0) {
        f32 f;

        f = *(f32 *)(p + 0x10);
        *(f32 *)Script_GetArgPtr(a0, 2) = f;
        f = *(f32 *)(p + 0x14);
        *(f32 *)Script_GetArgPtr(a0, 3) = f;
        f = *(f32 *)(p + 0x18);
        *(f32 *)Script_GetArgPtr(a0, 4) = f;
        f = *(f32 *)(p + 0x1C);
        *(f32 *)Script_GetArgPtr(a0, 5) = f;
        f = *(f32 *)(p + 0x30);
        *(f32 *)Script_GetArgPtr(a0, 6) = f;
        f = *(f32 *)(p + 0x34);
        *(f32 *)Script_GetArgPtr(a0, 7) = f;
        f = *(f32 *)(p + 0x38);
        *(f32 *)Script_GetArgPtr(a0, 8) = f;
        f = *(f32 *)(p + 0x3C);
        *(f32 *)Script_GetArgPtr(a0, 9) = f;
        f = *(f32 *)(p + 0x40);
        *(f32 *)Script_GetArgPtr(a0, 10) = f;
        f = *(f32 *)(p + 0x44);
        *(f32 *)Script_GetArgPtr(a0, 11) = f;
        f = *(f32 *)(p + 0x48);
        *(f32 *)Script_GetArgPtr(a0, 12) = f;
        f = *(f32 *)(p + 0x4C);
        *(f32 *)Script_GetArgPtr(a0, 13) = f;
        f = *(f32 *)(p + 0x50);
        *(f32 *)Script_GetArgPtr(a0, 14) = f;
        f = *(f32 *)(p + 0x54);
        *(f32 *)Script_GetArgPtr(a0, 15) = f;
        Map_UpdateFog((void *)((s32)MapObj_Find(s0)));
    }
}

void MapCmd_GetDoorState(ScriptCmd *o) {
    s32 a = o->args[0].v.i;
    s32 b = o->args[1].v.i;
    s32 *p = Script_GetArgPtr(o, 2);

    *p = MapObj_GetAnimState(a, b);
}

void MapCmd_SetDoor(ScriptCmd *arg0) {
    MapObj_SetAnimState((s32)arg0->args[0].v.uc, (s32)arg0->args[1].v.uc, (s32)arg0->args[2].v.uc);
}

void MapCmd_GetValue(ScriptCmd *a) {
    s32 *temp_2;
    s32 var_3;
    s32 var_5;

    temp_2 = Script_GetArgPtr((void *)a, 0);
    if (temp_2 != NULL) {
        var_5 = 0;
        if ((player_sbss_002022BC != NULL) && (*player_sbss_002022BC != NULL)) {
            var_5 = 1;
        }
        var_3 = 0;
        if (var_5 != 0) {
            var_3 = **player_sbss_002022BC;
        }
        *temp_2 = var_3;
    }
}

void MapCmd_ShowObject(ScriptCmd *arg0) {
    s32 temp_18;
    s32 temp_17;
    s32 temp_2;
    u8 *temp_2_2;
    u8 *temp_6;

    temp_18 = arg0->args[0].v.i;
    temp_17 = arg0->args[2].v.i;
    temp_2 = MapObj_GetNodeIndex(temp_18, arg0->args[1].v.i);
    if (temp_2 >= 0) {
        temp_2_2 = (u8 *)(MapObj_Find(temp_18));
        if (temp_2_2 != NULL) {
            temp_6 = (u8 *)(M2C_FIELD(temp_2_2, s32 *, 0x180) + (temp_2 << 7));
            if ((temp_6 != NULL) && (temp_6 != NULL)) {
                ((BF_50_3_1 *)temp_6)->f = temp_17;
            }
        }
    }
}

void MapCmd_HideObject(ScriptCmd *o) {
    s32 a = o->args[0].v.i;
    s32 f = o->args[2].v.i;
    s32 k = MapObj_GetNodeIndex(a, o->args[1].v.i);
    T *t;
    E_MapCmd_SetLight *e;

    if (k < 0) {
        return;
    }
    t = MapObj_Find(a);
    if (!t) {
        return;
    }
    e = &t->e[k];
    if (e) {
        e->f = f;
    }
}

Rec8 *MapCmd_FindObjectNode(s32 a, s32 id) {
    O_MapCmd_FindObjectNode *o;
    E_MapCmd_FindObjectNode *e;
    Rec8 *r;
    s32 i;

    o = MapObj_Find(a);
    if (o == NULL) {
        return NULL;
    }
    e = o->x134;
    r = o->x178;
    for (i = 0; i < o->x6C; i++) {
        if (e == NULL) {
            return NULL;
        }
        if (r == NULL) {
            return NULL;
        }
        if (e[0].x1C == id) {
            return r;
        }
        e++;
        r++;
    }
    return NULL;
}

void MapCmd_SetObjectNode(volatile ScriptCmd *arg0) {
    s32 v = arg0->args[2].v.i;
    R_MapCmd_SetObjectNode *r = MapCmd_FindObjectNode(arg0->args[0].v.i, arg0->args[1].v.i);

    if (r != 0) {
        r->b0 = v;
    }
}

void MapCmd_StartStream(void) {
    Snd_StartStream2();
}

void MapCmd_StopSe(ScriptCmd *arg0) {
    SndCh_StopNow(arg0->args[0].v.i);
}

void MapCmd_PlaySeAt(ScriptCmd *o) {
    s32 *p = Script_GetArgPtr(o, 2);
    Vec v;

    v.x = o->args[3].v.f;
    v.y = o->args[4].v.f;
    v.z = o->args[5].v.f;
    v.w = 1.0f;
    *p = Snd_PlaySeAt(o->args[0].v.i, o->args[1].v.i, &v);
}

#define CC (((C ***)&map_sbss_00201E80)[2])
#define DD (((C ***)&map_sbss_00201E80)[3])

void MapCmd_PlaySeOnObject(ScriptCmd *o) {
    C **s;
    C *c;
    s8 *t;
    s32 *w;
    s32 r;
    Rec8b v;
    s32 k;

    s = 0;
    c = MapObj_Find(o->args[3].v.uc);
    if (c) {
        if (CC) {
            C *x = *CC;

            if (x && x == c) {
                s = CC;
            }
        }
        if (DD && *DD && *DD == c) {
            s = DD;
        }
        if (s) {
            r = MapObj_GetNodeIndex(o->args[3].v.uc, o->args[4].v.us);
            if (r >= 0) {
                t = (s8 *)Mdl_GetFrameData((void *)(*(s32 *)(c->x180 + r * 0x80 + 0x40)));
                if (t) {
                    w = Script_GetArgPtr(o, 2);
                    *w = Snd_PlaySeVolPan(o->args[0].v.i, o->args[1].v.i, s, t + 0x230 - (s8 *)c);
                    k = *w;
                    v.x = o->args[5].v.f;
                    v.z = o->args[6].v.f;
                    if (o->args[5].v.f != -1.0f) {
                        SndCh_GetPosition(k, &v);
                    }
                }
            }
        }
    }
}

#undef CC
#undef DD
#undef CC
#undef DD
#undef CC
#undef DD

void MapCmd_PlaySeAtXYZ(ScriptCmd *o) {
    Vec v;

    v.x = o->args[2].v.f;
    v.y = o->args[3].v.f;
    v.z = o->args[4].v.f;
    v.w = 1.0f;
    Snd_PlaySeAt(o->args[0].v.i, o->args[1].v.i, &v);
}

#define C (((s8 ***)&map_sbss_00201E80)[2])
#define D (((s8 ***)&map_sbss_00201E80)[3])

void MapCmd_PlaySeOnObjectB(ScriptCmd *a) {
    s8 **h;
    s8 *o;
    s32 i;
    s8 *r;
    s32 q;
    Float2 p;

    h = 0;
    o = MapObj_Find(a->args[2].v.uc);
    if (o == 0) {
        return;
    }
    if (C) {
        s8 *t = *C;

        if (t && t == o) {
            h = C;
        }
    }
    if (D && *D && *D == o) {
        h = D;
    }
    if (h == 0) {
        return;
    }
    i = MapObj_GetNodeIndex(a->args[2].v.uc, a->args[3].v.us);
    if (i < 0) {
        return;
    }
    r = (s8 *)Mdl_GetFrameData((void *)(*(s32 *)(*(s8 **)(o + 0x180) + i * 128 + 0x40)));
    if (r == 0) {
        return;
    }
    q = Snd_PlaySeVolPan(a->args[0].v.i, a->args[1].v.i, h, r + 0x230 - o);
    p.a = a->args[4].v.f;
    p.b = a->args[5].v.f;
    if (a->args[4].v.f != -1.0f) {
        SndCh_GetPosition(q, &p);
    }
}

#undef C
#undef D
#undef C
#undef D

void MapCmd_SpawnSfxOnObject(ScriptCmd *arg0) {
    f32 t = arg0->args[4].v.f;
    s32 b = arg0->args[2].v.i;
    s32 c = arg0->args[3].v.i;
    s32 h = arg0->args[0].v.i;
    f32 u = 1.0f - t;
    f32 *d, *p, *q;

    d = (f32 *)Map_FindSfxEntry(MapObj_Find(h), arg0->args[1].v.i);
    p = (f32 *)Map_FindSfxEntry(MapObj_Find(h), b);
    q = (f32 *)Map_FindSfxEntry(MapObj_Find(h), c);
    if (d != 0 && p != 0 && q != 0) {
        d[0] = p[0] * u + q[0] * t;
        d[1] = p[1] * u + q[1] * t;
        d[2] = p[2] * u + q[2] * t;
        d[3] = p[3] * u + q[3] * t;
        d[4] = p[4] * u + q[4] * t;
        d[5] = p[5] * u + q[5] * t;
        d[6] = p[6] * u + q[6] * t;
        d[7] = p[7] * u + q[7] * t;
        d[8] = p[8] * u + q[8] * t;
        d[9] = p[9] * u + q[9] * t;
        d[10] = p[10] * u + q[10] * t;
        d[11] = p[11] * u + q[11] * t;
        d[12] = p[12] * u + q[12] * t;
        d[13] = p[13] * u + q[13] * t;
    }
}

#undef C
#undef D

void MapCmd_SpawnSfxOnObjectB(ScriptCmd *arg0) {
    s32 h = arg0->args[0].v.i;
    s32 k = arg0->args[1].v.i;
    f32 *p2 = Script_GetArgPtr(arg0, 2);
    f32 *p3 = Script_GetArgPtr(arg0, 3);
    f32 *p4 = Script_GetArgPtr(arg0, 4);
    f32 *p5 = Script_GetArgPtr(arg0, 5);
    f32 *p6 = Script_GetArgPtr(arg0, 6);
    f32 *p7 = Script_GetArgPtr(arg0, 7);
    f32 *p8 = Script_GetArgPtr(arg0, 8);
    f32 *p9 = Script_GetArgPtr(arg0, 9);
    f32 *p10 = Script_GetArgPtr(arg0, 10);
    f32 *p11 = Script_GetArgPtr(arg0, 11);
    f32 *p12 = Script_GetArgPtr(arg0, 12);
    f32 *p13 = Script_GetArgPtr(arg0, 13);
    f32 *p14 = Script_GetArgPtr(arg0, 14);
    f32 *p15 = Script_GetArgPtr(arg0, 15);
    f32 *d = Map_FindSfxEntry(MapObj_Find(h), k);

    if (d != 0) {
        *p2 = d[0];
        *p3 = d[1];
        *p4 = d[2];
        *p5 = d[3];
        *p6 = 255.0f * d[4];
        *p7 = 255.0f * d[5];
        *p8 = 255.0f * d[6];
        *p9 = d[7];
        *p10 = d[8];
        *p11 = d[9];
        *p12 = d[10];
        *p13 = d[11];
        *p14 = d[12];
        *p15 = d[13];
    }
}

#undef C
#undef D

void MapCmd_SetObjectAnim(O_MapCmd_PlaySeAtXYZ *o) {
    f32 a;
    f32 e;
    f32 g;
    f32 h;
    f32 i;
    f32 j;
    f32 k;
    f32 l;
    f32 b;
    f32 c;
    f32 d;
    f32 *p;
    f32 tb;
    f32 tc;
    f32 td;

    tb = o->f[2];
    tc = o->f[4];
    a = o->f[0];
    e = o->f[8];
    g = o->f[10];
    h = o->f[12];
    i = o->f[14];
    j = o->f[16];
    k = o->f[18];
    l = o->f[20];
    td = o->f[6];
    b = tb / 255.0f;
    c = tc / 255.0f;
    d = td / 255.0f;
    p = Map_FindSfxEntry(MapObj_Find(o->x8), o->x10);
    if (p) {
        p[3] = a;
        p[4] = b;
        p[5] = c;
        p[6] = d;
        p[7] = e;
        p[8] = g;
        p[9] = h;
        p[10] = i;
        p[11] = j;
        p[12] = k;
        p[13] = l;
    }
}

#undef C
#undef D

void MapCmd_GetTimer(ScriptCmd *a) {
    s32 *p = Script_GetArgPtr((void *)a, 0);

    *p = game_main_sbss_00201E94;
}

#undef C
#undef D

void MapCmd_WaitEvent(ScriptCmd *p) {
    s32 dummy;
    s32 *r;
    s32 mode;
    u8 m;
    s32 kind;

    m = p->args[0].v.uc;
    kind = p->args[1].v.i;
    r = Script_GetArgPtr(p, 2);
    if (r == NULL) {
        *r = 0;
        r = &dummy;
    } else {
        *r = 1;
    }
    mode = m;
    if (mode < 0 || mode >= 2) {
        *r = 0;
        return;
    }
    switch (kind) {
    case 0:
        switch (mode) {
        case 0:
            if (map_command_sbss_00202038 <= 0) {
                *r = 0;
            } else {
                map_command_sbss_00202038--;
                *r = 1;
            }
            break;
        case 1:
            if (map_command_sbss_00202038 >= 0xFF) {
                *r = 0;
            } else {
                map_command_sbss_00202038++;
                *r = 1;
            }
            break;
        }
        break;
    case 1:
        switch (mode) {
        case 0:
            if (map_command_sbss_00202038 <= 0) {
                *r = 0;
            } else {
                map_command_sbss_00202038--;
                *r = 1;
            }
            break;
        case 1:
            if (map_command_sbss_00202038 != 0) {
                *r = 0;
            } else {
                map_command_sbss_00202038++;
                *r = 1;
            }
            break;
        }
        break;
    case 2:
        switch (mode) {
        case 0:
            break;
        case 1:
            if (map_command_sbss_00202038 >= 0xFF) {
                *r = 0;
            } else {
                map_command_sbss_00202038++;
                *r = 1;
            }
            break;
        }
        break;
    default:
        *r = 0;
        break;
    }
    if (map_command_sbss_00202038 == 0) {
        Game_SetBusy(0);
    } else if (map_command_sbss_00202038 > 0) {
        Game_SetBusy(1);
    }
}

#undef C
#undef D

void MapCmd_SetCameraPath(ScriptCmd *s) {
    MapObj_SetCamera(
            s->args[0].v.u, s->args[1].v.f, s->args[2].v.f, s->args[3].v.f, s->args[4].v.f);
}

#undef C
#undef D

void MapCmd_GetCameraState(ScriptCmd *o) {
    s32 a = o->args[0].v.i;
    void *p = Script_GetArgPtr(o, 1);
    void *q = Script_GetArgPtr(o, 2);
    void *r = Script_GetArgPtr(o, 3);

    MapObj_GetCamera(a, p, q, r, Script_GetArgPtr(o, 4));
}

#undef C
#undef D

void MapCmd_GetEnemyRotation(ScriptCmd *a) {
    f32 *p2 = Script_GetArgPtr(a, 2);
    f32 *p3 = Script_GetArgPtr(a, 3);
    f32 *p4 = Script_GetArgPtr(a, 4);
    void *o;
    Vec v;

    if ((o = (void *)Event_FindEnemyByMotion(a->args[0].v.uc, a->args[1].v.uc)) == 0) {
        *p2 = 0.0f;
        *p3 = 0.0f;
        *p4 = 0.0f;
    } else {
        Enemy_CopyRotation(o, &v);
        *p2 = 180.0f * v.x / PI;
        *p3 = 180.0f * v.y / PI;
        *p4 = 180.0f * v.z / PI;
    }
}

#undef C
#undef D

void MapCmd_GetEnemyPosition(ScriptCmd *o) {
    f32 *x = Script_GetArgPtr(o, 2);
    f32 *y = Script_GetArgPtr(o, 3);
    f32 *z = Script_GetArgPtr(o, 4);
    void *p;
    f32 v[4];

    if (!(p = (void *)Event_FindEnemyByMotion(o->args[0].v.uc, o->args[1].v.uc))) {
        *x = 0.0f;
        *y = 0.0f;
        *z = 0.0f;
        return;
    }
    Enemy_CopyPosition(p, v);
    *x = v[0];
    *y = v[1];
    *z = v[2];
}

#undef C
#undef D

void MapCmd_SetObjParam(ScriptCmd *arg0) {
    MapObj_SetNodeFlag(arg0->args[0].v.i, arg0->args[1].v.i, arg0->args[2].v.i);
}

#undef C
#undef D

void MapCmd_FadeLight(volatile ScriptCmd *a) {
    f32 t;
    f32 u;
    s32 b;
    s32 c;
    s32 o;
    f32 *d;
    f32 *e;
    f32 *f;

    t = a->args[4].v.f;
    b = a->args[2].v.i;
    c = a->args[3].v.i;
    o = a->args[0].v.i;
    u = 1.0f - t;
    d = LightGroup_Get(Map_GetLightIndex(o, a->args[1].v.i));
    e = LightGroup_Get(Map_GetLightIndex(o, b));
    f = LightGroup_Get(Map_GetLightIndex(o, c));
    if (d && e && f) {
        d[3] = e[3] * u + f[3] * t;
        d[4] = e[4] * u + f[4] * t;
        d[5] = e[5] * u + f[5] * t;
        d[6] = e[6] * u + f[6] * t;
        d[7] = e[7] * u + f[7] * t;
        d[8] = e[8] * u + f[8] * t;
        d[9] = e[9] * u + f[9] * t;
        d[10] = e[10] * u + f[10] * t;
        d[11] = e[11] * u + f[11] * t;
        d[12] = e[12] * u + f[12] * t;
        d[13] = e[13] * u + f[13] * t;
    }
}

#undef C
#undef D

void MapCmd_RequestEvent(ScriptCmd *arg0) {
    s32 temp_16;

    temp_16 = arg0->args[0].v.i;
    if (temp_16 == 1) {
        Game_TryRequestEvent(0xA);
    }
    if (temp_16 == 2) {
        Game_TryRequestEvent(0x1F);
    }
    if (temp_16 == 3) {
        Game_TryRequestEvent(0x80);
    }
    if (temp_16 == 4) {
        Game_TryRequestEvent(0x81);
    }
    if (temp_16 == 0xF) {
        Game_TryRequestEvent(0x25);
    }
}

#undef C
#undef D

void MapCmd_ResetObjects(ScriptCmd *s) {
    X *x;
    u32 i;
    E *e;

    x = MapObj_Find(s->args[0].v.uc);
    if (x) {
        i = 0;
        if (i < x->n) {
            e = x->x13C;
            do {
                if (e->x1A == s->args[1].v.us) {
                    u32 v = e->x1A;
                    u32 w = v >> 5;
                    u32 bit = 1 << ((s32)v % 32);

                    if (s->args[2].v.uc) {
                        x->xA0[w] |= bit;
                        x->x98[w] &= ~bit;
                        return;
                    } else {
                        x->xA0[w] &= ~bit;
                        return;
                    }
                }
                i++;
                e++;
            } while (i < x->n);
        }
    }
}

#undef C
#undef D

void MapCmd_IsBusy(ScriptCmd *a) {
    u8 *p = Script_GetArgPtr((void *)a, 0);
    u8 x = Game_GetBusy();

    *p = x | (u8)Player_IsActionLocked();
}

#undef C
#undef D

void MapCmd_SetFloat(ScriptCmd *o) {
    f32 v = o->args[0].v.f;
    f32 *p = Script_GetArgPtr(o, 1);

    *p = sqrtf(v);
}

#undef C
#undef D

void MapCmd_SetTexScroll(ScriptCmd *s) {
    TexAnim_SetScroll(s->args[0].v.u, s->args[1].v.u, s->args[2].v.f, s->args[3].v.f);
}

#undef C
#undef D

void MapCmd_SetEffectPos(ScriptCmd *o) {
    Vec a, b, c;
    s32 id = o->args[0].v.i;
    u16 x58 = o->args[10].v.us;
    u16 x60 = o->args[11].v.us;
    s32 x68 = o->args[12].v.i;

    a.x = o->args[1].v.f;
    a.y = o->args[2].v.f;
    a.z = o->args[3].v.f;
    a.w = 1.0f;
    b.x = o->args[4].v.f;
    b.y = o->args[5].v.f;
    b.z = o->args[6].v.f;
    b.w = 1.0f;
    c.x = o->args[7].v.f;
    c.y = o->args[8].v.f;
    c.z = o->args[9].v.f;
    c.w = 1.0f;
    MapObj_SpawnItem(id, &a, &b, &c, x58, x60, x68);
}

#undef C
#undef D

void MapCmd_Random(ScriptCmd *a) {
    s32 *p = Script_GetArgPtr((void *)a, 0);
    s32 v = Rand_Next();

    if (v < 0) {
        v = -v;
    }
    *p = v;
}

#undef C
#undef D

void MapCmd_GetWeather(ScriptCmd *arg0) {
    s32 mode;
    f32 x, y, z;
    f32 *a;
    f32 *b;
    f32 *c;
    f32 *p;

    mode = arg0->args[0].v.i;
    x = arg0->args[1].v.f;
    y = arg0->args[2].v.f;
    z = arg0->args[3].v.f;
    a = Script_GetArgPtr(arg0, 4);
    b = Script_GetArgPtr(arg0, 5);
    c = Script_GetArgPtr(arg0, 6);
    p = Weather_GetState();
    if (p != NULL) {
        if (mode == 0) {
            p[0] = x;
            p[1] = y;
            p[2] = z;
        } else if (a != NULL && b != NULL && c != NULL) {
            *a = p[0];
            *b = p[1];
            *c = p[2];
        }
    }
}

#undef C
#undef D

void MapCmd_SetItemFlag(ScriptCmd *arg0) {
    MapObj_DropItem((s32)arg0->args[0].v.us, (s32)arg0->args[1].v.us);
}

#undef C
#undef D

void MapCmd_GetPlayerVar(ScriptCmd *arg0) {
    s16 *temp_16;
    s32 *temp_2;

    temp_16 = PlayerData_Get();
    temp_2 = Script_GetArgPtr((void *)arg0, 0);
    if (temp_16 != NULL) {
        *temp_2 = (s32)*temp_16;
    }
}

#undef C
#undef D

void MapCmd_SetPlayerVar4(ScriptCmd *arg0) {
    Player_ApplyDamage(arg0->args[0].v.i, arg0->args[1].v.i, arg0->args[2].v.i, arg0->args[3].v.i);
}

#undef C
#undef D
#undef CC
#undef DD
#undef C
#undef D

void MapCmd_SetPlayerVar3(ScriptCmd *s) {
    Player_AddStatus(s->args[0].v.i, s->args[1].v.i, s->args[2].v.us);
}

void MapCmd_GetPlayerStat2(ScriptCmd *o) {
    s32 v = o->args[0].v.i;
    s32 *p = Script_GetArgPtr(o, 1);

    *p = PlayerData_GetStatusLevel(v);
}

void MapCmd_SetPlayerFlags(ScriptCmd *a0) {
    u32 v[7];
    s32 n = a0->args[0].v.i;
    f32 f = a0->args[1].v.f;
    s32 m = a0->args[2].v.i;

    v[6] = 0;
    v[5] = 0;
    v[4] = 0;
    v[3] = 0;
    v[2] = 0;
    v[1] = 0;
    v[0] = 0;
    if (n < 0 || n >= 7) {
        return;
    }
    if (m == 1) {
        v[n] = 1000000;
    } else {
        v[n] = f;
    }
    Player_RollStatusEffect(v);
}

void MapCmd_WarpPlayer(ScriptCmd *o) {
    Vec v;
    f32 y = o->args[1].v.f;
    f32 z = o->args[2].v.f;

    v.x = o->args[0].v.f;
    v.y = y;
    v.z = z;
    v.w = 1.0f;
    Player_Warp(&v);
}

void MapCmd_RemoveItem(ScriptCmd *arg0) {
    Inventory_ChangeCount((s64)arg0->args[0].v.s, -1, 0);
}

void MapCmd_AddItem(ScriptCmd *arg0) {
    Inventory_ChangeCount((s64)arg0->args[0].v.s, 1, 0);
}

void MapCmd_GetPlayerPos(ScriptCmd *a) {
    ActorCtl *q = &player_sbss_002022E4->body->ctl;
    f32 *px = Script_GetArgPtr((void *)a, 0);
    f32 *py = Script_GetArgPtr((void *)a, 1);
    f32 *pz = Script_GetArgPtr((void *)a, 2);

    if (q != NULL) {
        *px = 180.0f * q->body->rot.x / PI;
        *py = 180.0f * q->body->rot.y / PI;
        *pz = 180.0f * q->body->rot.z / PI;
    }
}

void MapCmd_SetPlayerPos(ScriptCmd *o) {
    ActorCtl *t = &player_sbss_002022E4->body->ctl;

    if (t) {
        t->body->rot.x = PI * o->args[0].v.f / 180.0f;
        t->body->rot.y = PI * o->args[1].v.f / 180.0f;
        t->body->rot.z = PI * o->args[2].v.f / 180.0f;
    }
}

void MapCmd_SetPlayerPosVec(ScriptCmd *o) {
    Vec v;

    Player_GetPosB(&v);
    v.x = o->args[0].v.f;
    v.y = o->args[1].v.f;
    v.z = o->args[2].v.f;
    v.w = 1.0f;
    Player_SetPosAndGround(&v);
}

void MapCmd_GetDistToObject(ScriptCmd *a0) {
    Vec b;
    Mtx m;
    Vec a;
    f32 *out;
    s32 idx;
    s8 *o;
    s8 *e;
    s8 *mm;
    ActorCtl *p;

    out = Script_GetArgPtr(a0, 2);
    idx = MapObj_GetNodeIndex(a0->args[0].v.i, a0->args[1].v.i);
    if (idx >= 0) {
        o = MapObj_Find(a0->args[0].v.i);
        if (o != NULL) {
            e = *(s8 **)(o + 0x180) + idx * 0x80;
            if (e != NULL) {
                mm = (s8 *)Mdl_GetFrameData((void *)(*(s32 *)(e + 0x40)));
                if (mm != NULL) {
                    p = &player_sbss_002022E4->body->ctl;
                    if (p != NULL) {
                        sceVu0CopyVector(&b, &p->pos);
                        sceVu0CopyMatrix(&m, mm + 0x200);
                        sceVu0SubVector(&a, &m.m[3], &b);
                        *out = sqrtf(sceVu0InnerProduct(&a, &a));
                    }
                }
            }
        }
    }
}

void MapCmd_GetPlayerFlag(ScriptCmd *a) {
    u8 *p = Script_GetArgPtr((void *)a, 0);
    ActorCtl *t = (ActorCtl *)Player_GetBodyState();

    if (t) {
        *p = t->unk_3A1.f.b5;
    } else {
        *p = 0;
    }
}

#undef CC
#undef DD
#undef C
#undef D

void MapCmd_GetEquip(ScriptCmd *o) {
    s32 *p = Script_GetArgPtr(o, 1);

    *p = Equip_GetSlotItem(o->args[0].v.s);
}

void MapCmd_GetEffectState(ScriptCmd *o) {
    u8 *p = Script_GetArgPtr(o, 1);
    u8 *t = Inventory_GetEntry(o->args[0].v.s);

    if (t) {
        *p = t[2];
    } else {
        *p = 0;
    }
}

void MapCmd_CopyVar(ScriptCmd *a0) {
    s32 *p = Script_GetArgPtr(a0, 0);
    s32 *q = Script_GetArgPtr(a0, 1);
    s32 m = a0->args[2].v.i;

    if (m == 0) {
        *p = *(f32 *)q;
    }
    if (m == 1) {
        *(f32 *)q = *p;
    }
}

void MapCmd_GetPlayerRot(ScriptCmd *a) {
    ActorCtl *s = &((Actor *)player_sbss_002022E4)->body->ctl;
    f32 *p = (f32 *)Script_GetArgPtr((void *)a, 0);
    f32 t;

    if (s != NULL) {
        t = PI + s->body->rot.y;
        *p = 180.0f * ((t - TWO_PI * (s32)(INV_TWO_PI * t)) + (t < 0.0f ? TWO_PI : 0.0f) - PI) / PI;
    }
}

void MapCmd_GetPlayerVarB(ScriptCmd *arg0) {
    s32 *temp_2;
    void *temp_16;

    temp_16 = PlayerData_Get();
    temp_2 = Script_GetArgPtr((void *)arg0, 0);
    if (temp_16 != NULL) {
        *temp_2 = (s32)M2C_FIELD(temp_16, s16 *, 4);
    }
}

void MapCmd_GetPlayerPosB(ScriptCmd *o) {
    f32 *x = Script_GetArgPtr(o, 0);
    f32 *y = Script_GetArgPtr(o, 1);
    f32 *z = Script_GetArgPtr(o, 2);
    f32 v[4];

    Player_GetPosB(v);
    *x = v[0];
    *y = v[1];
    *z = v[2];
}

void MapCmd_SetObjectAlpha(ScriptCmd *a) {
    f32 f;
    s32 id;
    s32 i;
    Obj_MapCmd_SetObjectAlpha *o;
    N_MapCmd_GetEquip *n;

    f = a->args[2].v.f;
    id = a->args[0].v.i;
    i = MapObj_GetNodeIndex(id, a->args[1].v.i);
    if (i >= 0) {
        o = MapObj_Find(id);
        if (o != NULL) {
            n = &o->n[i];
            if (n != NULL) {
                if (f < 0.0f || f > 255.0f) {
                    return;
                }
                n->x58 = f / 255.0f;
            }
        }
    }
}

void MapCmd_SetObjectsAlpha(ScriptCmd *a) {
    s32 i;
    Obj_MapCmd_GetEquip_ *o;
    N_MapCmd_SetObjectsAlpha *n;

    i = MapObj_GetNodeIndex(a->args[0].v.uc, a->args[1].v.us);
    if (i >= 0) {
        o = MapObj_Find(a->args[0].v.uc);
        if (o != NULL) {
            n = &o->n[i];
            if (n != NULL) {
                if (a->args[2].v.uc == 0) {
                    n->f.f.b3 = 0;
                    n->f.f.b4 = 0;
                }
                if (a->args[2].v.uc == 1) {
                    n->f.f.b3 = 1;
                    n->f.f.b4 = 0;
                }
                if (a->args[2].v.uc == 2) {
                    n->f.f.b3 = 1;
                    n->f.f.b4 = 1;
                }
            }
        }
    }
}

void MapCmd_RotateNode(ScriptCmd *arg0) {
    f32 f[4][4];
    f32 d[4][4];
    f32 c[4];
    f32 a[4][4];
    f32 b[4][4];
    s32 s1;
    s32 s0;
    f32 ang;
    f32 x, y, z;
    s32 i;
    f32 *p;
    f32 *q;

    s0 = arg0->args[1].v.i;
    s1 = arg0->args[0].v.i;
    x = arg0->args[2].v.f;
    y = arg0->args[3].v.f;
    z = arg0->args[4].v.f;
    ang = arg0->args[5].v.f;
    c[0] = x;
    c[1] = y;
    c[2] = z;
    c[3] = 1.0f;
    MapObj_GetNodeMatrix(s1, s0, a);
    i = 0;
    p = a[0];
    q = f[0];
    do {
        i++;
        q[0] = p[0];
        q[1] = p[1];
        q[2] = p[2];
        q[3] = p[3];
        p += 4;
        q += 4;
    } while (i < 4);
    Mtx_AxisAngle(d, c, ang);
    d[3][0] = f[3][0];
    d[3][1] = f[3][1];
    d[3][2] = f[3][2];
    d[3][3] = f[3][3];
    i = 0;
    p = d[0];
    q = b[0];
    do {
        i++;
        q[0] = p[0];
        q[1] = p[1];
        q[2] = p[2];
        q[3] = p[3];
        p += 4;
        q += 4;
    } while (i < 4);
    MapObj_SetNodeMatrixB(s1, s0, b);
}

void MapCmd_RotateNodeRel(ScriptCmd *arg0) {
    f32 f[4][4];
    f32 d[4][4];
    f32 c[4];
    f32 a[4][4];
    f32 b[4][4];
    s32 s1;
    s32 s0;
    f32 ang;
    f32 x, y, z;
    s32 i;
    f32 *p;
    f32 *q;
    f32 *r;
    s32 j;

    s0 = arg0->args[1].v.i;
    s1 = arg0->args[0].v.i;
    x = arg0->args[2].v.f;
    y = arg0->args[3].v.f;
    z = arg0->args[4].v.f;
    ang = arg0->args[5].v.f;
    c[0] = x;
    c[1] = y;
    c[2] = z;
    c[3] = 1.0f;
    MapObj_GetNodeMatrix(s1, s0, a);
    r = f[0];
    i = 0;
    p = a[0];
    q = r;
    do {
        i++;
        q[0] = p[0];
        q[1] = p[1];
        q[2] = p[2];
        q[3] = p[3];
        p += 4;
        q += 4;
    } while (i < 4);
    Mtx_AxisAngle(d, c, ang);
    sceVu0MulMatrix(f, f, d);
    j = 0;
    q = b[0];
    do {
        j++;
        q[0] = r[0];
        q[1] = r[1];
        q[2] = r[2];
        q[3] = r[3];
        r += 4;
        q += 4;
    } while (j < 4);
    MapObj_SetNodeMatrixB(s1, s0, b);
}

void MapCmd_TranslateNode(ScriptCmd *arg0) {
    f32 b[4][4];
    f32 a[4][4];
    f32 c[4][4];
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 s1 = arg0->args[1].v.i;
    f32 x = arg0->args[2].v.f;
    f32 y = arg0->args[3].v.f;
    s32 s0 = arg0->args[0].v.i;
    f32 z = arg0->args[4].v.f;

    MapObj_GetNodeMatrix(s0, s1, a);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            b[i][j] = a[i][j];
        }
    }
    b[3][0] += x;
    b[3][1] += y;
    b[3][2] += z;
    for (k = 0; k < 4; k++) {
        for (l = 0; l < 4; l++) {
            c[k][l] = b[k][l];
        }
    }
    MapObj_SetNodeMatrixB(s0, s1, c);
}

void MapCmd_GetGlobal(ScriptCmd *a) {
    s8 *p = Script_GetArgPtr((void *)a, 0);

    *p = Save_GetByte2E();
}

void MapCmd_TranslateNodeRel(ScriptCmd *arg0) {
    f32 b[4][4];
    f32 a[4][4];
    f32 c[4][4];
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    s32 s1 = arg0->args[1].v.i;
    f32 x = arg0->args[2].v.f;
    f32 y = arg0->args[3].v.f;
    s32 s0 = arg0->args[0].v.i;
    f32 z = arg0->args[4].v.f;

    MapObj_GetNodeMatrix(s0, s1, a);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            b[i][j] = a[i][j];
        }
    }
    b[3][0] = x;
    b[3][1] = y;
    b[3][2] = z;
    for (k = 0; k < 4; k++) {
        for (l = 0; l < 4; l++) {
            c[k][l] = b[k][l];
        }
    }
    MapObj_SetNodeMatrixB(s0, s1, c);
}

void MapCmd_GetNodePos(ScriptCmd *arg0) {
    f32 f[4][4];
    f32 a[4][4];
    s32 s1;
    s32 s0;
    f32 *px;
    f32 *py;
    f32 *pz;
    s32 i;
    f32 *p;
    f32 *q;

    s1 = arg0->args[0].v.i;
    s0 = arg0->args[1].v.i;
    px = Script_GetArgPtr(arg0, 2);
    py = Script_GetArgPtr(arg0, 3);
    pz = Script_GetArgPtr(arg0, 4);
    MapObj_GetNodeMatrix(s1, s0, a);
    i = 0;
    p = a[0];
    q = f[0];
    do {
        i++;
        q[0] = p[0];
        q[1] = p[1];
        q[2] = p[2];
        q[3] = p[3];
        p += 4;
        q += 4;
    } while (i < 4);
    *px = f[3][0];
    *py = f[3][1];
    *pz = f[3][2];
}

#undef CC
#undef DD
#undef C
#undef D

void MapCmd_SetCameraTarget(ScriptCmd *s) {
    Camera_SetParams(s->args[0].v.f, s->args[1].v.f, s->args[2].v.f, s->args[3].v.f);
}

void MapCmd_Vibrate(ScriptCmd *a) {
    s32 m = a->args[5].v.i;
    f32 f = a->args[0].v.f;
    f32 e = a->args[1].v.f;
    f32 d = a->args[2].v.f;
    f32 c = a->args[3].v.f;
    f32 b = a->args[4].v.f;

    if (m == 0) {
        Vibe_StartB(f, e, d, c, b);
    }
    if (m == 1) {
        Vibe_StartA(f, e, d, c, b);
    }
}

void MapCmd_SetLightPos(ScriptCmd *o) {
    Vec a;
    Vec b;
    s16 i = o->args[0].v.s;
    s16 j = o->args[1].v.s;
    f32 ax = o->args[2].v.f, ay = o->args[3].v.f, az = o->args[4].v.f;
    f32 bx = o->args[5].v.f, by = o->args[6].v.f, bz = o->args[7].v.f;

    a.x = ax;
    a.y = ay;
    a.z = az;
    a.w = 1.0f;
    b.x = bx;
    b.y = by;
    b.z = bz;
    b.w = 1.0f;
    MapObj_SpawnSfx(i, j, &a, &b);
}

void MapCmd_GetObjectVar(ScriptCmd *s) {
    int *r = Script_GetArgPtr(s, 0);
    int id = s->args[1].v.i;
    int t = -1;

    *r = MapObj_GetCount(&t);
    if (t != id) {
        *r = -1;
    }
}

void MapCmd_GetObjectVarB(ScriptCmd *o) {
    s32 *p = Script_GetArgPtr(o, 0);
    s32 v = o->args[1].v.i;

    *p = MapObj_GetCountB(&v);
}

void MapCmd_SetObjectFlag(ScriptCmd *arg0) {
    u8 *temp_6;
    u8 *temp_2;
    s32 temp_17;
    s32 temp_16_2;
    s32 temp_16;

    temp_16 = arg0->args[0].v.i;
    temp_17 = arg0->args[2].v.i;
    temp_16_2 = MapObj_GetNodeIndex(temp_16, arg0->args[1].v.i);
    temp_2 = (u8 *)(MapObj_Find(temp_16));
    if (temp_2 != NULL) {
        temp_6 = (u8 *)(M2C_FIELD(temp_2, s32 *, 0x180) + (temp_16_2 << 7));
        if (temp_6 != NULL) {
            ((BF_53_1_1 *)temp_6)->f = temp_17;
        }
    }
}

void MapCmd_GetObjectFlag(ScriptCmd *o) {
    s32 a;
    s32 b;
    s32 t;
    f32 *p;
    f32 *q;
    f32 *r;
    Mtx m;

    a = o->args[0].v.i;
    b = o->args[1].v.i;
    t = o->args[2].v.i;
    p = Script_GetArgPtr(o, 3);
    q = Script_GetArgPtr(o, 4);
    r = Script_GetArgPtr(o, 5);
    MapObj_SetNodeMatrix(a, b, t, &m);
    *p = m.m[3].x;
    *q = m.m[3].y;
    *r = m.m[3].z;
}

void MapCmd_PlayObjectAnim(ScriptCmd *o) {
    s32 a = o->args[0].v.i;
    s32 b = (s32)MapObj_Find(a);

    MapObj_SetAnimFrame((MapObjArea *)(b), MapObj_GetNodeIndex(a, o->args[1].v.i), o->args[2].v.i,
            o->args[3].v.i, o->args[4].v.f, o->args[5].v.f);
}

void MapCmd_SetObjectAnimB(ScriptCmd *s) {
    MapObj_PlayAnim(s->args[0].v.i, s->args[1].v.i);
}

void MapCmd_SetObjectAnimC(ScriptCmd *s) {
    MapObj_StopAnim(s->args[0].v.i, s->args[1].v.i);
}

void MapCmd_GetObjectAnim(ScriptCmd *o) {
    s32 a = o->args[0].v.i;
    s32 b = o->args[1].v.i;
    s32 c = o->args[2].v.i;
    f32 *p = Script_GetArgPtr(o, 3);

    *p = MapObj_GetAnimFrameB(a, b, c);
}

void MapCmd_SpawnItem(ScriptCmd *a0) {
    s32 type;
    f32 dx;
    s32 id;
    f32 dy;
    s32 sub;
    f32 dz;
    s32 *out;
    Vec v;

    type = a0->args[0].v.i;
    dx = a0->args[4].v.f;
    id = a0->args[1].v.i;
    dy = a0->args[9].v.f;
    sub = a0->args[2].v.i;
    dz = a0->args[10].v.f;
    out = Script_GetArgPtr(a0, 5);
    Script_GetArgPtr(a0, 6);
    Script_GetArgPtr(a0, 7);
    Script_GetArgPtr(a0, 8);
    if (type == 0) {
        *out = Save_TestItemBit(id);
    }
    if (type == 1) {
        *out = 0;
        *out = ItemObj_OffsetAll(id, sub, &v);
        if (*out != 0) {
            v.x += dx;
            v.y += dy;
            v.z += dz;
            v.w = 1.0f;
            *out = ItemMdl_SetTransform(id, sub, &v);
            if (*out == 0) {
                return;
            }
        }
    }
}

void MapCmd_PlayBgm(ScriptCmd *arg0) {
    s32 mode;
    s32 a;
    s32 b;
    s32 c;

    mode = arg0->args[0].v.i;
    a = arg0->args[1].v.i;
    b = arg0->args[2].v.i;
    c = arg0->args[3].v.i;
    if (mode == 2) {
        PlayerData_ClearStatus(a);
    }
    if (mode == 3) {
        Inventory_AddItem(a, b);
    }
    if (mode == 4) {
        Item_ClearNewFlag(a);
    }
    if (mode == 5) {
        Msg_Close();
    }
    if (mode == 6) {
        MapCmd_SetObjectTexture(a, b, c);
    }
    if (mode == 7) {
        Snd_PlaySe(a, b);
    }
    if (mode == 8) {
        SndCh_Stop(a);
    }
    if (mode == 9) {
        MapSheet_Open(a);
    }
}

#undef CC
#undef DD
#undef C
#undef D

/* MapCmd_SetObjectTexture__ */

/* MapCmd_SetObjectTexture__ */

s32 MapCmd_SetObjectTexture(s32 arg0, s32 id, s32 v) {
    Obj_MapCmd_SetObjectTexture_ *o = MapObj_Find(arg0);
    E30 *p;
    Word2B *q;
    s32 i;

    if (o == NULL) {
        return 0;
    }
    p = o->arr;
    q = o->e8;
    if (v < -1 || v > 31) {
        return 0;
    }
    for (i = 0; i < o->count; i++, p++, q++) {
        if (p == NULL) {
            return 0;
        }
        if (q == NULL) {
            return 0;
        }
        if (p->id == id) {
            p->x21 = v;
        }
    }
    return 1;
}

/* cf. KFIV's LinkedPoint_StartDefault (kfiv-decomp src/game/model/linked_point.c). */

void MapCmd_QueryEnemies(ScriptCmd *p) {
    if (p->args[0].v.i == 1) {
        EnemyScr_BroadcastQuery(0x80, 0);
    }
}

void MapCmd_GetSfxState(ScriptCmd *o) {
    s32 a;
    s32 b;
    s32 t;
    f32 *p;
    f32 *q;
    f32 *r;
    s32 g;
    s32 h;
    Mtx m;

    a = o->args[0].v.i;
    b = o->args[1].v.i;
    t = o->args[2].v.i;
    p = Script_GetArgPtr(o, 3);
    q = Script_GetArgPtr(o, 4);
    r = Script_GetArgPtr(o, 5);
    g = o->args[6].v.i;
    h = o->args[7].v.i;
    MapObj_GetSfxMatrix(a, b, &m);
    switch (t) {
    case 1:
        m.m[3].x = *p;
        m.m[3].y = *q;
        m.m[3].z = *r;
        break;
    case 2:
        MapObj_SetNodeMatrix(a, g, h, &m);
        break;
    }
    MapObj_SetSfxMatrix(a, b, &m);
}

void MapCmd_SetSfx(ScriptCmd *arg0) {
    MapObj_SetSfxFlag(arg0->args[0].v.i, arg0->args[1].v.i, arg0->args[2].v.i);
}

#define DEG(d) (PI * (d) / 180.0f)

void MapCmd_SetSfxTransform(ScriptCmd *o) {
    Mtx m;

    sceVu0CopyMatrix(&m, &matrix_from_data_001F2170);
    sceVu0RotMatrixZ(WRAP(DEG(o->args[5].v.f)), &m, &m);
    sceVu0RotMatrixX(WRAP(DEG(o->args[6].v.f)), &m, &m);
    sceVu0RotMatrixY(WRAP(DEG(o->args[7].v.f)), &m, &m);
    m.m[3].x = o->args[2].v.f;
    m.m[3].y = o->args[3].v.f;
    m.m[3].z = o->args[4].v.f;
    MapObj_SetSfxMatrix(o->args[0].v.uc, o->args[1].v.us, &m);
    MapObj_SetSfxFlag(o->args[0].v.uc, o->args[1].v.us, 1);
}

static inline s32 ok_MapCmd_SetObjectTexture(Chr **p) {
    s32 r;

    if (p != 0) {
        r = ((*p)->x1D8 & 1) != 0;
    } else {
        r = 0;
    }
    return r;
}

static inline Chr *find_MapCmd_SetObjectTexture(s32 id) {
    Chr *r = 0;

    if (ok_MapCmd_SetObjectTexture(((Chr ***)&map_sbss_00201E80)[2]) &&
            (*((Chr ***)&map_sbss_00201E80)[2])->id == id) {
        r = *((Chr ***)&map_sbss_00201E80)[2];
    }
    if (ok_MapCmd_SetObjectTexture(((Chr ***)&map_sbss_00201E80)[3]) &&
            (*((Chr ***)&map_sbss_00201E80)[3])->id == id) {
        r = *((Chr ***)&map_sbss_00201E80)[3];
    }
    return r;
}

static inline s32 lookup_MapCmd_SetObjectTexture(Chr *c, s32 key) {
    s32 i;
    Ent_MapCmd_SetFlag2034 *e;

    if (c == 0) {
        return -1;
    }
    for (i = 0; i < c->n; i++) {
        if (key == c->ents[i].x1A % 100) {
            return i;
        }
    }
    return -1;
}

void MapCmd_SetSfxParamA(ScriptCmd *a) {
    f32 fl = a->args[2].v.f;
    s32 id = a->args[0].v.i;
    s32 key = a->args[1].v.i;
    Chr *t = find_MapCmd_SetObjectTexture(id);
    s32 idx = lookup_MapCmd_SetObjectTexture(find_MapCmd_SetObjectTexture(id), key);

    if (t != 0 && idx != -1) {
        Sfx_SetParam17C(t->x190[idx * 2], fl, t, key);
    }
}

static inline s32 ok_MapCmd_GetSfxParamA(Chr **p) {
    s32 r;

    if (p != 0) {
        r = ((*p)->x1D8 & 1) != 0;
    } else {
        r = 0;
    }
    return r;
}

static inline Chr *find_MapCmd_GetSfxParamA(s32 id) {
    Chr *r = 0;
    Chr **p;

    p = ((Chr ***)&map_sbss_00201E80)[2];
    if (ok_MapCmd_GetSfxParamA(p) && (*p)->id == id) {
        r = *p;
    }
    if (ok_MapCmd_GetSfxParamA(((Chr ***)&map_sbss_00201E80)[3]) &&
            (*((Chr ***)&map_sbss_00201E80)[3])->id == id) {
        r = *((Chr ***)&map_sbss_00201E80)[3];
    }
    return r;
}

static inline s32 lookup_MapCmd_GetSfxParamA(Chr *c, s32 key) {
    s32 i;

    if (c == 0) {
        return -1;
    }
    for (i = 0; i < c->n; i++) {
        if (key == c->ents[i].x1A % 100) {
            return i;
        }
    }
    return -1;
}

void MapCmd_GetSfxParamA(ScriptCmd *a) {
    s32 id = a->args[0].v.i;
    s32 key = a->args[1].v.i;
    f32 *out = Script_GetArgPtr(a, 2);
    Chr *t = find_MapCmd_GetSfxParamA(id);
    s32 idx = lookup_MapCmd_GetSfxParamA(find_MapCmd_GetSfxParamA(id), key);

    if (t == 0) {
        *out = -1.0f;
    } else if (idx == -1) {
        *out = -1.0f;
    } else {
        *out = Sfx_GetParam17C(t->x190[idx * 2]);
    }
}

static inline s32 ok_MapCmd_SetFlag2034(Chr **p) {
    s32 r;

    if (p != 0) {
        r = ((*p)->x1D8 & 1) != 0;
    } else {
        r = 0;
    }
    return r;
}

static inline Chr *find_MapCmd_SetFlag2034(s32 id) {
    Chr *r = 0;

    if (ok_MapCmd_SetFlag2034(((Chr ***)&map_sbss_00201E80)[2]) &&
            (*((Chr ***)&map_sbss_00201E80)[2])->id == id) {
        r = *((Chr ***)&map_sbss_00201E80)[2];
    }
    if (ok_MapCmd_SetFlag2034(((Chr ***)&map_sbss_00201E80)[3]) &&
            (*((Chr ***)&map_sbss_00201E80)[3])->id == id) {
        r = *((Chr ***)&map_sbss_00201E80)[3];
    }
    return r;
}

static inline s32 lookup_MapCmd_SetFlag2034(Chr *c, s32 key) {
    s32 i;
    Ent_MapCmd_SetFlag2034 *e;

    if (c == 0) {
        return -1;
    }
    for (i = 0; i < c->n; i++) {
        if (key == c->ents[i].x1A % 100) {
            return i;
        }
    }
    return -1;
}

void MapCmd_SetSfxParamB(ScriptCmd *a) {
    f32 fl = a->args[2].v.f;
    s32 id = a->args[0].v.i;
    s32 key = a->args[1].v.i;
    Chr *t = find_MapCmd_SetFlag2034(id);
    s32 idx = lookup_MapCmd_SetFlag2034(find_MapCmd_SetFlag2034(id), key);

    if (t != 0 && idx != -1) {
        Sfx_SetParam180(fl, t->x190[idx * 2], t, key);
    }
}

#undef CC
#undef DD
#undef C
#undef D

static inline s32 ok_MapCmd_GetSfxParamB(Chr **p) {
    s32 r;

    if (p != 0) {
        r = ((*p)->x1D8 & 1) != 0;
    } else {
        r = 0;
    }
    return r;
}

static inline Chr *find_MapCmd_GetSfxParamB(s32 id) {
    Chr *r = 0;
    Chr **p;

    p = ((Chr ***)&map_sbss_00201E80)[2];
    if (ok_MapCmd_GetSfxParamB(p) && (*p)->id == id) {
        r = *p;
    }
    if (ok_MapCmd_GetSfxParamB(((Chr ***)&map_sbss_00201E80)[3]) &&
            (*((Chr ***)&map_sbss_00201E80)[3])->id == id) {
        r = *((Chr ***)&map_sbss_00201E80)[3];
    }
    return r;
}

static inline s32 lookup_MapCmd_GetSfxParamB(Chr *c, s32 key) {
    s32 i;

    if (c == 0) {
        return -1;
    }
    for (i = 0; i < c->n; i++) {
        if (key == c->ents[i].x1A % 100) {
            return i;
        }
    }
    return -1;
}

void MapCmd_GetSfxParamB(ScriptCmd *a) {
    s32 id = a->args[0].v.i;
    s32 key = a->args[1].v.i;
    f32 *out = Script_GetArgPtr(a, 2);
    Chr *t = find_MapCmd_GetSfxParamB(id);
    s32 idx = lookup_MapCmd_GetSfxParamB(find_MapCmd_GetSfxParamB(id), key);

    if (t == 0) {
        *out = -1.0f;
    } else if (idx == -1) {
        *out = -1.0f;
    } else {
        *out = Sfx_GetParam180(t->x190[idx * 2]);
    }
}

#undef CC
#undef DD
#undef C
#undef D

Fn script_op_data_001F2400[0x64] = { (Fn)MapCmd_GetObjectName, (Fn)MapCmd_GetItemName,
    (Fn)MapCmd_GetSfxParamB, (Fn)MapCmd_SetSfxParamB, (Fn)MapCmd_SetSfxParamA,
    (Fn)MapCmd_SetSfxTransform, (Fn)MapCmd_GetSfxState, (Fn)MapCmd_SetSfx, (Fn)MapCmd_GetSfxParamA,
    (Fn)MapCmd_QueryEnemies, (Fn)MapCmd_PlayBgm, (Fn)MapCmd_GetObjectAnim,
    (Fn)MapCmd_SetObjectAnimC, (Fn)MapCmd_SetObjectAnimB, (Fn)MapCmd_PlayObjectAnim,
    (Fn)MapCmd_GetObjectFlag, (Fn)MapCmd_SetObjectFlag, (Fn)MapCmd_GetObjectVarB,
    (Fn)MapCmd_GetObjectVar, (Fn)MapCmd_SetLightPos, (Fn)MapCmd_Vibrate, (Fn)MapCmd_SetCameraTarget,
    (Fn)MapCmd_GetNodePos, (Fn)MapCmd_TranslateNodeRel, (Fn)MapCmd_GetGlobal,
    (Fn)MapCmd_TranslateNode, (Fn)MapCmd_RotateNodeRel, (Fn)MapCmd_RotateNode,
    (Fn)MapCmd_SetObjectsAlpha, (Fn)MapCmd_SetObjectAlpha, (Fn)MapCmd_GetPlayerPosB,
    (Fn)MapCmd_GetPlayerVarB, (Fn)MapCmd_GetPlayerRot, (Fn)MapCmd_CopyVar,
    (Fn)MapCmd_GetEffectState, (Fn)MapCmd_GetEquip, (Fn)MapCmd_GetPlayerFlag,
    (Fn)MapCmd_GetDistToObject, (Fn)MapCmd_SetPlayerPosVec, (Fn)MapCmd_SetPlayerPos,
    (Fn)MapCmd_NopC, (Fn)MapCmd_GetPlayerPos, (Fn)MapCmd_AddItem, (Fn)MapCmd_RemoveItem,
    (Fn)MapCmd_WarpPlayer, (Fn)MapCmd_SetPlayerFlags, (Fn)MapCmd_GetPlayerStat2,
    (Fn)MapCmd_SetPlayerVar3, (Fn)MapCmd_SetPlayerVar4, (Fn)MapCmd_GetPlayerVar,
    (Fn)MapCmd_SetItemFlag, (Fn)MapCmd_GetWeather, (Fn)MapCmd_Random, (Fn)MapCmd_SetEffectPos,
    (Fn)MapCmd_SetTexScroll, (Fn)MapCmd_SetFloat, (Fn)MapCmd_IsBusy, (Fn)MapCmd_ResetObjects,
    (Fn)MapCmd_RequestEvent, (Fn)MapCmd_FadeLight, (Fn)MapCmd_SetObjParam,
    (Fn)MapCmd_GetEnemyPosition, (Fn)MapCmd_GetEnemyRotation, (Fn)MapCmd_GetCameraState,
    (Fn)MapCmd_SetCameraPath, (Fn)MapCmd_WaitEvent, (Fn)MapCmd_GetTimer, (Fn)MapCmd_SetObjectAnim,
    (Fn)MapCmd_SpawnSfxOnObjectB, (Fn)MapCmd_SpawnSfxOnObject, (Fn)MapCmd_PlaySeOnObjectB,
    (Fn)MapCmd_PlaySeAtXYZ, (Fn)MapCmd_PlaySeOnObject, (Fn)MapCmd_PlaySeAt, (Fn)MapCmd_StopSe,
    (Fn)MapCmd_StartStream, (Fn)MapCmd_SetObjectNode, (Fn)MapCmd_HideObject, (Fn)MapCmd_ShowObject,
    (Fn)MapCmd_GetValue, (Fn)MapCmd_SetDoor, (Fn)MapCmd_GetDoorState, (Fn)MapCmd_RotateObject,
    (Fn)MapCmd_MoveObject, (Fn)MapCmd_SetGlow, (Fn)MapCmd_GetGlow, (Fn)MapCmd_SetLight,
    (Fn)MapCmd_GetLight, (Fn)MapCmd_NopB, (Fn)MapCmd_NopA, (Fn)MapCmd_GetObjectState,
    (Fn)MapCmd_StopObject, (Fn)MapCmd_GetPlayerStat, (Fn)MapCmd_SpawnItem, (Fn)MapCmd_SetFlagBits,
    (Fn)MapCmd_GetFlagWord, (Fn)MapCmd_SetMapVar, (Fn)MapCmd_NotifyEnemies, (Fn)MapCmd_FadeTo,
    (Fn)MapCmd_SetFlag2034 };
