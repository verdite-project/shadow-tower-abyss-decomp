#include "game/save.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "game/item.h"

typedef struct {
    s32 v[0x70];
} Word112;

typedef AreaRec Grp;
typedef InvSlot Slot;

typedef struct {
    char b[8];
} E;

typedef struct {
    char pad[0x5C00];
    E e[0x400];
} S;

typedef struct {
    u8 pad[0x60];
    s16 x60[16];
    Vec x80[16];
    u8 pad2[0x40];
} G_MapState_OffsetObjects;

typedef struct {
    s8 pad[0x60];
    s16 h[16];
    Vec v[20];
} Rec;

typedef struct {
    char pad[0x5B60];
    u32 bits[1];
} S_MapState_OffsetObjects;

typedef struct {
    u8 pad[0x40];
    u32 x40[8];
    u8 pad2[0x160];
} G_MapState_TestBit;

typedef struct {
    s8 pad[0x40];
    u32 bits[(0x1C0 - 0x40) / 4];
} Rec_MapState_SetBit;

typedef struct {
    s8 pad[0x180];
    u32 bits[16];
} Rec_MapState_GetField;

typedef struct {
    u8 pad[0x180];
    s32 w[16];
} Rec_MapState_SetField;

typedef struct {
    unsigned int : 1;
    unsigned int f : 1;
} B_Bestiary_IsSeen;

typedef struct {
    unsigned char : 0;
    unsigned char f : 1;
} B_Bestiary_SetKilled;

typedef struct {
    u8 pad[0x499E];
    u16 t[1];
} Rec_MapState_GetKillCount;

typedef struct {
    u8 pad[0x497E];
    u16 t[1];
} S_MapState_GetKillCount;

typedef struct {
    u8 pad[0x4980];
    u16 a[16];
    u16 b[16];
} Big;

typedef struct {
    s32 v[8];
    u32 n[0x68];
} E_MapState_GetCounter;

typedef struct {
    s8 pad[0x20];
    u32 bits[(0x1C0 - 0x20) / 4];
} Rec_MapState_IncCounter;

typedef struct {
    u8 pad[0x50];
    Flags8 x50;
    u8 pad2[0x16F];
} G_MapState_OffsetObjects_;

typedef struct {
    s8 pad[0x50];
    u8 b0 : 1;
    u8 r : 7;
    s8 rest[0x1C0 - 0x51];
} Rec_MapState_SetVisited;

typedef struct {
    u8 pad[0x60];
    s16 v[16];
    u8 pad2[0x1C0 - 0x80];
} G_Inventory_FindItem;

typedef struct {
    u8 b;
    char pad[7];
} E_Inventory_GetSlotFlag;

typedef struct {
    char pad[0x5C04];
    E_Inventory_GetSlotFlag e[1];
} S_Inventory_GetSlotFlag;

typedef struct {
    char p0[2];
    u8 b2;
    char p3[2];
    u8 b5;
    char p6[2];
} E_Inventory_GetSlotCount;

typedef struct {
    char pad[0x5C00];
    E_Inventory_GetSlotCount e[1];
} S_Inventory_GetSlotCount;

extern S_MapState_OffsetObjects *player_data_00201DC0;

s16 D_001F37B0[0x30] = { 0xa, 0xb, 0xc, 0xd, 0x16, 0x21, 0x28, 0x29, 0x2a, 0x2b, 0x32, 0x33, 0x34,
    0x35, 0x3c, 0x3d, 0x3e, 0x3f, 0x40, 0x46, 0x47, 0x50, 0x51, 0x52, 0x53, 0x5a, 0x5b, 0x5c, 0x64,
    0x65, 0x6e, 0x6f, 0x70, 0x78, 0x79, 0x7a, 0x7b, 0x82, 0x83, 0x84, 0x8c, 0x96, 0, 0, 0, 0, 0,
    0 };

static inline u32 MapState_FindSlot(s32 id) {
    u32 i;

    for (i = 0; i < 42; i++) {
        if (id == D_001F37B0[i]) {
            return i;
        }
    }
    return -1;
}

extern u8 *map_state_sdata_00201DC8;

typedef union {
    S_MapState_GetKillCount *a;
    Rec_MapState_GetKillCount *b;
} U_gSaveByteSdata_00201DC4;

extern U_gSaveByteSdata_00201DC4 save_byte_sdata_00201DC4;

void Inventory_AddItem(s16 id, u8 n) {
    ItemDefinition *base;
    Slot *slot;
    Grp *g;
    s32 j;
    s32 k;
    s32 cnt;

    base = Item_GetTable();
    if (0 > id || id >= 0x400) {
        slot = NULL;
    } else {
        slot = &((SaveData *)player_data_00201DC0)->slot[id];
    }
    if (n == 0 || slot == NULL) {
        return;
    }
    if (base[id].category != 0) {
        if (Inventory_GetFlag(id) != 0) {
            return;
        }
        if (((*(SaveData **)&player_data_00201DC0)->slot[id].b5
                            ? ((SaveData *)player_data_00201DC0)->slot[id].b2
                            : 0) != 0) {
            return;
        }
        if ((*(SaveData **)&player_data_00201DC0)->slot[id].b4 != 0) {
            return;
        }
        cnt = 0;
        g = (*(SaveData **)&player_data_00201DC0)->grp;
        for (j = 0; j < 0x2A; j++, g++) {
            for (k = 0; k < 0x10; k++) {
                if (id == g->ids[k]) {
                    cnt++;
                }
            }
        }
        if (cnt != 0) {
            return;
        }
    }
    switch (base[id].category) {
    case 0:
        slot->b2 += n;
        if (slot->b2 > 99) {
            slot->b2 = 99;
        }
        slot->b5 = 3;
        break;
    case 1:
        slot->b0 = base[id].max_durability;
        slot->b1 = 0;
        slot->b2 = 1;
        slot->b3 = 0;
        slot->b4 = 0;
        slot->b5 = 3;
        break;
    case 2:
        slot->b0 = base[id].max_durability;
        slot->b1 = 0;
        slot->b2 = 1;
        slot->b3 = 0;
        slot->b4 = 0;
        slot->b5 = 3;
        if (ItemType_GetRangedKind(base[id].type) == 1) {
            slot->b3 = base[id].magazine_size;
        }
        break;
    }
}

E *Inventory_GetSlot(s16 i) {
    if (0 > i || i >= 0x400) {
        return NULL;
    }
    return &((S *)((SaveData *)player_data_00201DC0))->e[i];
}

void MapState_OffsetObjects(s32 k) {
    s32 i;
    s32 j;

    i = MapState_FindSlot(k);
    if (i != -1) {
        for (j = 0; j < 16; j++) {
            (*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a)[i].x60[j] = -1;
            sceVu0CopyVector(&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a)[i].x80[j],
                    &zero_vec_003139A0);
        }
    }
}

s16 MapState_GetObjectPos(s32 id, u32 k, Vec *a, Vec *b) {
    u32 i = MapState_FindSlot(id);

    if (i == -1) {
        return 0;
    }
    if (a) {
        a->x = (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k].x;
        a->y = (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k].y;
        a->z = (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k].z;
        a->w = 1.0f;
    }
    if (b) {
        b->y = (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k].w;
        b->w = 0.0f;
        b->z = 0.0f;
        b->x = 0.0f;
    }
    return (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].h[k];
}

void MapState_SetObjectPos(s32 id, s32 k, s16 h, Vec *a, Vec *b) {
    u32 i = MapState_FindSlot(id);

    if (i == -1) {
        return;
    }
    (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].h[k] = h;
    if (h != -1) {
        (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k].x = a->x;
        (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k].y = a->y;
        (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k].z = a->z;
        (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k].w = b->y;
    } else {
        (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k].w = 0.0f;
        (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k].z = 0.0f;
        (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k].y = 0.0f;
        (*(Rec **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k].x = 0.0f;
    }
}

s32 Save_TestItemBit(s16 i) {
    return (player_data_00201DC0->bits[i / 32] & (1 << (i % 32))) != 0;
}

void Save_SetItemBit(s32 id) {
    s16 i = id;

    player_data_00201DC0->bits[i / 32] |= 1 << (i % 32);
}

s32 MapState_TestBit(s32 k, s16 b) {
    s32 i = MapState_FindSlot(k);

    if (i == -1) {
        return 0;
    }
    return ((*(G_MapState_TestBit **)&(
                    *(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i]
                           .x40[b / 32] &
                   (1 << (b % 32))) != 0;
}

void MapState_SetBit(s32 id, s16 k) {
    u32 idx = MapState_FindSlot(id);

    if (idx != -1) {
        (*(Rec_MapState_SetBit **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[idx]
                .bits[k / 32] |= 1 << (k % 32);
    }
}

s32 MapState_GetField(u32 id, u16 k) {
    u32 i = MapState_FindSlot(id);
    s32 sh;
    s32 n;

    if (i == -1) {
        return 0;
    }
    n = k * 2;
    sh = n % 32;
    return ((3 << sh) & (*(Rec_MapState_GetField **)&(
                                *(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i]
                                .bits[n / 32]) >>
           sh;
}

void MapState_SetField(s32 id, u16 k, u8 v) {
    u32 i = MapState_FindSlot(id);

    if (i != -1) {
        s32 b = k * 2;

        (*(Rec_MapState_SetField **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i]
                .w[b / 32] |= (v & 3) << (b % 32);
    }
}

s32 Bestiary_IsSeen(s16 i) {
    if (0 > i || i > 0x80) {
        return 0;
    }
    return ((B_Bestiary_IsSeen *)&map_state_sdata_00201DC8[i])->f;
}

void Bestiary_SetSeen(s16 i) {
    if (0 > i || i > 0x80) {
        return;
    }
    ((Rec1 *)&map_state_sdata_00201DC8[i])->f = 1;
}

s32 Bestiary_IsKilled(s16 i) {
    if (0 > i || i > 0x80) {
        return 0;
    }
    return map_state_sdata_00201DC8[i] & 1;
}

void Bestiary_SetKilled(s16 i) {
    if (0 > i || i > 0x80) {
        return;
    }
    ((B_Bestiary_SetKilled *)&map_state_sdata_00201DC8[i])->f = 1;
}

u16 MapState_GetKillCount(s32 id) {
    u32 i = MapState_FindSlot(id);

    if (i == -1) {
        return 0;
    }
    return save_byte_sdata_00201DC4.b->t[id / 10];
}

u16 MapState_GetBestKillRate(s32 a) {
    if (MapState_FindSlot(a) == -1) {
        return 0;
    }
    return save_byte_sdata_00201DC4.a->t[a / 10];
}

void MapState_IncVisits(s32 id) {
    u32 i = MapState_FindSlot(id);

    if (i != -1) {
        s32 k = id / 10 - 1;

        (*(Big **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))->a[k]++;
        if ((*(Big **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))->b[k] <
                (*(Big **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))->a[k]) {
            (*(Big **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))->b[k] =
                    (*(Big **)&(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))->a[k];
        }
    }
}

u32 MapState_GetCounter(s32 arg0, s16 arg1) {
    s32 i = MapState_FindSlot(arg0);

    if (i == -1) {
        return 0;
    }
    return ((*(E_MapState_GetCounter **)&(
                    *(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i]
                           .n[arg1 / 8] >>
                   (arg1 % 8 * 4)) &
           0xF;
}

static inline u32 get(s32 id, s16 k) {
    u32 i = MapState_FindSlot(id);

    if (i == -1) {
        return 0;
    }
    return ((*(Rec_MapState_IncCounter **)&(
                    *(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i]
                           .bits[k / 8] >>
                   (k % 8 * 4)) &
           0xF;
}

void MapState_IncCounter(s32 id, s16 k) {
    u32 idx = MapState_FindSlot(id);
    u32 v = get(id, k) + 1;

    if (idx != -1) {
        if (v > 16) {
            v = 16;
        }
        (*(Rec_MapState_IncCounter **)&(
                *(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[idx]
                .bits[k / 8] &= ~(0xF << (k % 8 * 4));
        (*(Rec_MapState_IncCounter **)&(
                *(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[idx]
                .bits[k / 8] |= v << (k % 8 * 4);
    }
}

s32 MapState_IsVisited(s32 k) {
    s32 i = MapState_FindSlot(k);

    if (i == -1) {
        return 0;
    }
    return ((G_MapState_OffsetObjects_ *)(*(
            G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i]
            .x50.f.b0;
}

void MapState_SetVisited(s32 id) {
    u32 i = MapState_FindSlot(id);

    if (i != -1) {
        ((Rec_MapState_SetVisited *)(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i]
                .b0 = 1;
    }
}

s32 MapState_GetWord(s32 arg0, s16 arg1) {
    s32 i = MapState_FindSlot(arg0);

    if (i == -1) {
        return 0;
    }
    return ((Word112 *)(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[arg1];
}

void MapState_SetWord(s32 id, s16 k, u32 v) {
    u32 i = MapState_FindSlot(id);

    if (i != -1) {
        ((Word112 *)(*(G_MapState_OffsetObjects **)&save_byte_sdata_00201DC4.a))[i].v[k] = v;
    }
}

s32 Inventory_FindItem(s16 arg0) {
    s16 *p;
    G_Inventory_FindItem *g;
    s32 j;
    s32 i;
    s32 n;

    n = 0;
    g = (G_Inventory_FindItem *)(((u8 *)((SaveData *)player_data_00201DC0)) + 0x10E0);
    for (j = 0; j < 0x2A; j++) {
        for (i = 0; i < 0x10; i++) {
            if (arg0 == g[j].v[i]) {
                n++;
            }
        }
    }
    return n;
}

s32 Inventory_GetSlotFlag(s16 i) {
    return (*(S_Inventory_GetSlotFlag **)&player_data_00201DC0)->e[i].b;
}

s32 Inventory_GetSlotCount(s16 i) {
    if ((*(S_Inventory_GetSlotCount **)&player_data_00201DC0)->e[i].b5) {
        return ((S_Inventory_GetSlotCount *)player_data_00201DC0)->e[i].b2;
    }
    return 0;
}

S_MapState_OffsetObjects *player_data_00201DC0 = (S_MapState_OffsetObjects *)D_004A4980;
