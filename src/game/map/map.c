#include "m2c.h"
#include "game/core.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "game/map.h"
#include "game/item.h"
#include "game/math.h"
#include "game/effect.h"

typedef struct {
    u8 pad[0x14];
    s32 x14;
    u8 b0 : 1;
    u8 b1 : 1;
} G2C4;

typedef struct {
    u8 lo : 3;
    u8 f3 : 3;
} BF;

typedef struct {
    f32 v[4];
    s32 x10;
    u8 b14;
    char p15[3];
    s32 x18;
} Out;

typedef struct {
    u8 pad[0x1C];
    u16 x1C;
    u8 p[0xA];
} T_Map_StreamUpdate;

/* a view of MapObjArea, not merged */
typedef struct {
    s32 id;
    u8 pad[0x6E];
    u16 x72;
    u8 p74[0xCC];
    T_Map_StreamUpdate *x140;
    u8 p144[0x40];
    Word2 *x184;
} O_MapObj_DropItem;

typedef struct {
    s32 x0;
    char p[0x8A];
    s16 x8E;
} U_Map_FindLoaded;

typedef struct {
    s32 id;
} O_Map_GetLightIndex;

typedef struct {
    char pad[0x1D8];
    u8 b0 : 1;
} O2;

typedef struct {
    u8 pad[0x20];
    u16 x20;
    u8 pad2[0x30 - 0x22];
} Ent;

/* a view of MapObjArea, not merged */
typedef struct {
    s32 id;
    u8 pad[0x72];
    u16 x76;
    u8 pad2[0x148 - 0x78];
    Ent *x148;
    u8 pad3[0x18C - 0x14C];
    u32 *x18C;
    u8 pad4[0x1D8 - 0x190];
    u8 x1D8;
} O_Map_GetGlowIndex;

extern G2C4 *D_002022C4;
extern BF D_00222A54[];
extern u8 load_buf_00270F40[0x80000];
extern f32 map_bss_004B4B90[0x8];
extern s16 map_bss_004B4BBC[];
extern s16 D_004B4BBE[];
extern s32 map_bss_004B4BB4[];
extern s32 map_bss_004B4BC4[];
extern s32 map_bss_004B4BC8[];
extern s32 map_bss_004B4BCC[];
extern s32 map_bss_004B4BB8[];
extern f32 map_bss_004B4B94[];

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
s32 map_bss_004B4BC0[0x4];
s32 map_bss_004B4BB0[0x4];

extern f32 D_004B4B98[];
extern s32 D_004B4B9C[];

typedef struct {
    f32 v[4];
    char p10[0x14];
    s32 x24;
    char p28[8];
    s32 h;
    s32 x34;
} View_Map_StreamGetResult;

extern MapObjArea **map_sbss_00201E80[2];
extern MapObjArea **map_sbss_00201E88;
extern MapObjArea **map_sbss_00201E8C;

s32 Task_KillWrap(s32);
s32 Task_SetPriorityWrap(u8 *, s32, u8 *);
void Dma_SprCopy(u8 *, u8 *, s32);
s32 Obj_SetTimerEx(s32, s32, s32, s32);
void Map_FreeArea(void *);
void Task_Register(void (*)());
void ItemObj_DropToGround(MapObjArea **, s32, MapObjArea *);
void *ItemObj_Drop(void *, s16, void *, void *, s32, s32);
void Script_SendEvent(s32, s32, s32);

void Map_StreamUpdate(void) {
    u8 buf[0x100];
    s32 n;
    s32 q;
    s32 off;
    s32 r;
    s32 x;

    if (D_002022C4 == 0) {
        return;
    }
    if (D_002022C4->b1 && D_002022C4->x14 != 0) {
        return;
    }
    if (map_bss_004B4BB0[0] != -1) {
        if (map_bss_004B4BC0[0] != 0) {
            if ((u8)Task_KillWrap(map_bss_004B4BC0[0])) {
                Task_AddWrap(map_bss_004B4BC0[0]);
            } else {
                Task_RunWrap(map_bss_004B4BC0[0]);
                map_bss_004B4BC0[0] = 0;
            }
        }
        if (map_bss_004B4BC0[0] != 0) {
            return;
        }
        map_bss_004B4BBC[0] = 0;
        map_bss_004B4BB4[0] = map_bss_004B4BB0[0];
        map_bss_004B4B90[0] = map_bss_004B4B90[0];
        map_bss_004B4B90[1] = map_bss_004B4B90[1];
        map_bss_004B4B90[2] = map_bss_004B4B90[2];
        map_bss_004B4B90[3] = map_bss_004B4B90[3];
        map_bss_004B4BB0[0] = -1;
        Map_GetFile(map_bss_004B4BB4[0], buf, map_bss_004B4BC8);
        map_bss_004B4BC4[0] = (s32)Map_AllocAreaBuf(map_bss_004B4BB4[0]);
        map_bss_004B4BCC[0] = 0;
        map_bss_004B4BC0[0] = Task_SetPriorityWrap(buf, 0x100, load_buf_00270F40);
        map_bss_004B4BCC[0] = Obj_FreeTimer(map_bss_004B4BC0[0]);
        D_004B4BBE[0] = 0;
        Task_FlushWrap(map_bss_004B4BC0[0], 0);
    } else if (map_bss_004B4BB4[0] != -1) {
        switch ((u8)Task_KillWrap(map_bss_004B4BC0[0])) {
        case 0:
            break;
        case 5:
            n = map_bss_004B4BC8[0] - map_bss_004B4BCC[0];
            n = umin(n, 0x80000);
            q = n >> 4;
            off = q << 4;
            r = n - off;
            FlushCache(0);
            Dma_SprCopy(
                    (u8 *)(**(s32 **)(*(s32 *)map_bss_004B4BC4[0] + 0x24) + map_bss_004B4BCC[0]),
                    load_buf_00270F40, q);
            if (r > 0) {
                memcpy((u8 *)(**(s32 **)(*(s32 *)map_bss_004B4BC4[0] + 0x24) +
                               map_bss_004B4BCC[0]) +
                                off,
                        load_buf_00270F40 + off, r);
            }
            map_bss_004B4BCC[0] += n;
            Task_RemoveWrap(map_bss_004B4BC0[0]);
            break;
        case 3:
        case 6:
            if (map_bss_004B4BBC[0] == 0) {
                x = **(s32 **)(*(s32 *)map_bss_004B4BC4[0] + 0x24);
                if (D_004B4BBE[0] == 0) {
                    if (Obj_SetTimerEx(map_bss_004B4BC0[0], x, x, map_bss_004B4BC8[0])) {
                        D_004B4BBE[0] = 1;
                    }
                }
                if (D_004B4BBE[0]) {
                    if (Obj_SetTimer(map_bss_004B4BC0[0], 2)) {
                        break;
                    }
                }
                D_004B4BBE[0] = 0;
                Map_LoadTextures(map_bss_004B4BC4[0]);
                Map_SetOrigin(*(s32 *)map_bss_004B4BC4[0], map_bss_004B4B90);
                map_bss_004B4BBC[0] = 1;
            }
            break;
        case 1:
        case 2:
        case 4:
            D_00222A54[0].f3 = 1;
            break;
        }
    }
}

void Map_StreamFlush(void) {
    if ((*map_bss_004B4BC0) != 0) {
        Task_AddWrap((*map_bss_004B4BC0));
        (*map_bss_004B4BC0) = 0;
    }
    (*map_bss_004B4BB8) = 0;
    (*map_bss_004B4BC0) = 0;
    (*map_bss_004B4BB4) = -1;
    (*map_bss_004B4BB0) = -1;
    (*map_bss_004B4BBC) = 0;
    (*map_bss_004B4BC4) = 0;
    (*D_004B4BBE) = 0;
}

static inline void reset(void) {
    if (map_bss_004B4BC0[0] != 0) {
        Task_AddWrap(map_bss_004B4BC0[0]);
        map_bss_004B4BC0[0] = 0;
    }
    map_bss_004B4BB8[0] = 0;
    map_bss_004B4BC0[0] = 0;
    map_bss_004B4BB4[0] = -1;
    map_bss_004B4BB0[0] = -1;
    map_bss_004B4BBC[0] = 0;
    map_bss_004B4BC4[0] = 0;
    D_004B4BBE[0] = 0;
}

static inline s32 status(void) {
    s32 r = 0;

    if (map_bss_004B4BC0[0] != 0) {
        r = Task_KillWrap(map_bss_004B4BC0[0]);
    }
    return r;
}

void Map_StreamStart(void) {
    s8 *p;
    s32 x;

    if (map_bss_004B4BB4[0] != -1) {
        if ((u8)status() != 3 && (u8)status() != 6) {
            while (!map_bss_004B4BBC[0]) {
                Task_InitWrap();
            }
        } else if (map_bss_004B4BBC[0] == 0) {
            x = **(s32 **)(*(s8 **)map_bss_004B4BC4[0] + 0x24);
            if (D_004B4BBE[0] == 0) {
                if (Obj_SetTimerEx(map_bss_004B4BC0[0], x, x, map_bss_004B4BC8[0])) {
                    D_004B4BBE[0] = 1;
                }
            }
            if (D_004B4BBE[0]) {
                while (Obj_SetTimer(map_bss_004B4BC0[0], 2)) {
                }
            }
            Map_LoadTextures(map_bss_004B4BC4[0]);
            Map_SetOrigin(*(s32 *)map_bss_004B4BC4[0], map_bss_004B4B90);
        }
        p = *(s8 **)map_bss_004B4BC4[0];
        Map_OnAreaLoadedWrap(map_bss_004B4BC4[0]);
        ((Flags8_6x2 *)(**(s8 ***)*(s8 **)(p + 0x178) + 0x24))->f.b6 = 1;
        reset();
    }
}

s32 Map_StreamGetResult(Out *o) {
    s32 r = 0;

    if (((View_Map_StreamGetResult *)map_bss_004B4B90)->h) {
        r = Task_KillWrap(((View_Map_StreamGetResult *)map_bss_004B4B90)->h);
    }
    if (o) {
        sceVu0CopyVector(o->v, ((View_Map_StreamGetResult *)map_bss_004B4B90)->v);
        o->x10 = ((View_Map_StreamGetResult *)map_bss_004B4B90)->x24;
        o->b14 = r;
        o->x18 = ((View_Map_StreamGetResult *)map_bss_004B4B90)->x34;
    }
    return r;
}

void Map_RequestArea(s32 arg0, f32 *arg1, s32 arg2) {
    if (map_bss_004B4BB4[0] != arg0 && (map_bss_004B4BB8[0] == 0 || arg2 != 0)) {
        if (map_bss_004B4BBC[0] == 0 && map_bss_004B4BB4[0] != -1) {
            Map_FreeArea((void *)(map_bss_004B4BC4[0]));
        }
        map_bss_004B4BB0[0] = arg0;
        map_bss_004B4B90[0] = -arg1[0];
        map_bss_004B4B94[0] = -arg1[1];
        D_004B4B98[0] = -arg1[2];
        map_bss_004B4BB8[0] = arg2;
        D_004B4B9C[0] = 0;
    }
}

void Map_StreamInit(void) {
    if ((*map_bss_004B4BC0) != 0) {
        Task_AddWrap((*map_bss_004B4BC0));
        (*map_bss_004B4BC0) = 0;
    }
    (*map_bss_004B4BB8) = 0;
    (*map_bss_004B4BC0) = 0;
    (*map_bss_004B4BB4) = -1;
    (*map_bss_004B4BB0) = -1;
    (*map_bss_004B4BBC) = 0;
    (*map_bss_004B4BC4) = 0;
    (*D_004B4BBE) = 0;
    (*map_bss_004B4B90) = 0;
    (*map_bss_004B4B94) = 0;
    (*D_004B4B98) = 0;
    (*D_004B4B9C) = 0;
    Task_Register(Map_StreamUpdate);
    memset(map_bss_004B4B90, 0, 0x40);
    (*map_bss_004B4BB4) = -1;
    (*map_bss_004B4BB0) = -1;
}

#define C (map_sbss_00201E80[2])
#define D (map_sbss_00201E80[3])

void MapObj_DropItem(u16 a0, u16 a1) {
    O_MapObj_DropItem **h;
    s32 i;
    O_MapObj_DropItem *o;

    h = 0;
    if (C) {
        O_MapObj_DropItem *t = *C;

        if (t && t->id == a0) {
            h = C;
        }
    }
    if (D) {
        O_MapObj_DropItem *t = *D;

        if (t && t->id == a0) {
            h = D;
        }
    }
    if (h == 0) {
        return;
    }
    i = 0;
    if (0 < (*h)->x72) {
        do {
            Word2 *u;
            T_Map_StreamUpdate *t;

            t = &(*h)->x140[i];
            u = &(*h)->x184[i];
            if (t->x1C == a1) {
                ItemObj_DropToGround(h, u->x0, *h);
            }
            i++;
        } while (i < (*h)->x72);
    }
}

#undef C
#undef D

void MapObj_SpawnItem(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, u16 id, s32 t2) {
    Rec4 *o;
    Rec4 *p;

    o = 0;
    p = map_sbss_00201E80[2];
    if (p && p->p && *p->p == id) {
        o = p;
    }
    p = map_sbss_00201E80[3];
    if (p && p->p && *p->p == id) {
        o = p;
    }
    if (o && (u32)a0 < 0x400 && id < 200 && Inventory_CountItem(a0, 1)) {
        ItemObj_Drop((void *)(o), a0, (void *)(a1), (void *)(a2), t2, (s32)(0));
    }
}

void MapObj_SendEvent(void *arg0, s32 arg1) {
    s32 *temp_6;

    if (arg0 != NULL) {
        temp_6 = M2C_FIELD(arg0, s32 **, 0xC);
        if ((temp_6 != NULL) && (M2C_FIELD(arg0, u8 *, 0x1D8) & 1)) {
            Script_SendEvent(*temp_6, (arg1 != 0) ? 0x7FFE : 0x7FFD, 0);
        }
    }
}

#undef C
#undef D
#undef C
#undef D

s32 *Map_FindLoaded(s32 arg0) {
    if ((M2C_FIELD(&map_sbss_00201E80, s32 **, 8) != NULL) &&
            (*M2C_FIELD(&map_sbss_00201E80, s32 **, 8) == arg0)) {
        return M2C_FIELD(&map_sbss_00201E80, s32 **, 8);
    }
    if ((M2C_FIELD(&map_sbss_00201E80, s32 **, 0xC) != NULL) &&
            (*M2C_FIELD(&map_sbss_00201E80, s32 **, 0xC) == arg0)) {
        return M2C_FIELD(&map_sbss_00201E80, s32 **, 0xC);
    }
    return NULL;
}

void Map_SetVar(s32 arg0, s16 arg1) {
    U_Map_FindLoaded *r = 0;

    if ((map_sbss_00201E88 ? (*map_sbss_00201E88)->x1D8.b0 != 0 : 0) &&
            ((U_Map_FindLoaded *)*map_sbss_00201E88)->x0 == arg0) {
        r = (U_Map_FindLoaded *)*map_sbss_00201E88;
    }
    if ((map_sbss_00201E8C ? (*map_sbss_00201E8C)->x1D8.b0 != 0 : 0) &&
            ((U_Map_FindLoaded *)*map_sbss_00201E8C)->x0 == arg0) {
        r = (U_Map_FindLoaded *)*map_sbss_00201E8C;
    }
    if (r) {
        r->x8E = arg1;
    }
}

static inline s32 act(O_Map_GetLightIndex **p) {
    return p ? (((O2 *)*p)->b0 != 0) : 0;
}

s16 Map_GetLightIndex(s32 id, s32 base) {
    s32 r = -1;

    if (act(((O_Map_GetLightIndex **)map_sbss_00201E88)) &&
            (*((O_Map_GetLightIndex **)map_sbss_00201E88))->id == id) {
        r = 0;
    }
    if (act(((O_Map_GetLightIndex **)map_sbss_00201E8C)) &&
            (*((O_Map_GetLightIndex **)map_sbss_00201E8C))->id == id) {
        r = 1;
    }
    if (r == -1) {
        return r;
    }
    return base + r * 64;
}

#define TB ((O_Map_GetGlowIndex ***)&map_sbss_00201E80)

static inline O_Map_GetGlowIndex *get(s32 arg0) {
    s32 var_v1;
    s32 var_v1_2;
    O_Map_GetGlowIndex *t;
    O_Map_GetGlowIndex *t2;
    O_Map_GetGlowIndex *r;

    r = NULL;
    if (TB[2] != NULL) {
        var_v1 = ((*TB[2])->x1D8 & 1) != 0;
    } else {
        var_v1 = 0;
    }
    if (var_v1 != 0) {
        t = *TB[2];
        if (t->id == arg0) {
            r = t;
        }
    }
    var_v1_2 = TB[3] != NULL ? ((*TB[3])->x1D8 & 1) != 0 : 0;
    if (var_v1_2 != 0) {
        t2 = *TB[3];
        if (t2->id == arg0) {
            r = t2;
        }
    }
    return r;
}

u16 Map_GetGlowIndex(s32 arg0, s32 arg1) {
    O_Map_GetGlowIndex *p;
    Ent *e;
    s32 i;

    p = get(arg0);
    if (p != NULL) {
        for (i = 0; i < p->x76; i++) {
            if (arg1 == p->x148[i].x20 % 100) {
                return p->x18C[i];
            }
        }
    }
    return 0;
}

#undef TB
#undef TB
#undef C
#undef D
#undef TB

void MapObj_SpawnSfx(s16 arg0, s16 arg1, Vec *arg2_in, Vec *arg3_in) {
    s32 arg2 = (s32)arg2_in;
    s32 arg3 = (s32)arg3_in;
    f32 mtx[16];
    f32 scale[4];
    s32 var_v1;
    s32 var_v1_2;
    s8 *temp_a1;
    s8 *temp_a1_2;
    s8 *o;
    s32 h;

    o = NULL;
    if (M2C_FIELD(&map_sbss_00201E80, s8 ***, 8) != NULL) {
        var_v1 = (M2C_FIELD(*M2C_FIELD(&map_sbss_00201E80, s8 ***, 8), u8 *, 0x1D8) & 1) != 0;
    } else {
        var_v1 = 0;
    }
    if (var_v1 != 0) {
        temp_a1 = *M2C_FIELD(&map_sbss_00201E80, s8 ***, 8);
        if (M2C_FIELD(temp_a1, s32 *, 0) == arg0) {
            o = temp_a1;
        }
    }
    if (M2C_FIELD(&map_sbss_00201E80, s8 ***, 0xC) != NULL) {
        var_v1_2 = (M2C_FIELD(*M2C_FIELD(&map_sbss_00201E80, s8 ***, 0xC), u8 *, 0x1D8) & 1) != 0;
    } else {
        var_v1_2 = 0;
    }
    if (var_v1_2 != 0) {
        temp_a1_2 = *M2C_FIELD(&map_sbss_00201E80, s8 ***, 0xC);
        if (M2C_FIELD(temp_a1_2, s32 *, 0) == arg0) {
            o = temp_a1_2;
        }
    }
    if (arg1 <= 0 || arg1 > 0x3FF) {
        return;
    }
    h = Sfx_Spawn(arg1, 0, 0, 0);
    if (h != 0) {
        if (o != NULL) {
            sceVu0AddVector((void *)arg2, (void *)arg2, o + 0x10);
        }
        scale[2] = 1.0f;
        scale[1] = 1.0f;
        scale[0] = 1.0f;
        Mtx_Compose((Mtx *)(mtx), (Vec *)(arg2), (Vec *)(arg3), (Vec *)(scale));
        Sfx_SetTransform((s8 *)(h), (s8 *)(mtx));
    }
}

/* .bss */
f32 map_bss_004B4B90[0x8];
const s32 map_area_load_rodata_001FDA5C[0x1] = { 0 };
