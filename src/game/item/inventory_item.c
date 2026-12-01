#include "m2c.h"
#include "game/item.h"
#include "game/save.h"
#include "sdk/string.h"

typedef struct {
    u8 x0, x1, hi, lo;
} BE;

typedef struct {
    s8 pad[0xA0];
    BE e[1];
} B_Inventory_Consume;

typedef struct {
    u8 b0, b1, b2, b3;
} F;

typedef struct {
    char pad[0xA0];
    F f[0x400];
} T_Inventory_HasItem;

typedef struct {
    u8 pad0[0xA0];
    Color col[1];
} V;

typedef struct {
    s8 pad[0xA0];
    BE e[1];
} B_Inventory_CanCarry;

typedef struct {
    s8 pad[0xC];
    u16 xC;
    s8 padE[0xA0 - 0xE];
    BE e[1];
} B_Inventory_ChangeCount;

typedef struct {
    char p[2];
    u8 b;
    char q;
} E_Inventory_GetFlag;

typedef struct {
    char pad[0xA0];
    E_Inventory_GetFlag e[0x400];
} T_Inventory_GetFlag;

typedef struct {
    u8 a, b, c, d;
} T4;

void Inventory_ChangeCount(s32 idx, s32 n, s32 v);
void *PlayerData_Get(void);
void Player_RecalcStats(s32);
void Save_SetItemBit(s32);

void Inventory_RemoveOne(s16 x) {
    Inventory_ChangeCount(1, x, 0);
}

static inline s32 getVal(s16 idx) {
    ItemDefinition *a = Item_GetTable();
    B_Inventory_Consume *b = PlayerData_Get();

    if (idx < 0 || idx >= 0x400) {
        return 0;
    }
    if (a[idx].category == 0 && a[idx].use.use_type == 5) {
        return b->e[idx].lo + b->e[idx].hi * a[idx].use.rounds_per_unit;
    }
    return 0;
}

void Inventory_Consume(s16 idx, u8 n) {
    ItemDefinition *a = Item_GetTable();
    B_Inventory_Consume *b = PlayerData_Get();
    s32 v;

    if (idx < 0 || idx >= 0x400) {
        return;
    }
    if (a[idx].category == 0 && a[idx].use.use_type == 5 && a[idx].use.rounds_per_unit > 0) {
        if (n != 0) {
            v = getVal(idx) - n;
            if (v < 0) {
                v = 0;
            }
            b->e[idx].hi = v / a[idx].use.rounds_per_unit;
            b->e[idx].lo = v % a[idx].use.rounds_per_unit;
            Inventory_Recount();
        }
    }
}

s32 Inventory_HasItem(s16 i) {
    ItemDefinition *e = Item_GetTable();
    T_Inventory_HasItem *t = PlayerData_Get();

    if (i < 0 || i >= 0x400) {
        return 0;
    }
    if (e[i].category == 0 && e[i].use.use_type == 5) {
        return t->f[i].b3 + t->f[i].b2 * e[i].use.rounds_per_unit;
    }
    return 0;
}

/* MATCH only with MWCC=mwcps2-3.0b38-030307 (b52 emits addiu at the switch range check) */
static inline s32 cls(s32 x) {
    switch (x) {
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        return 1;
    case 9:
    case 19:
        return 2;
    }
    return 0;
}

static inline Color *getcol(s16 idx) {
    V *v = PlayerData_Get();

    if (idx >= 0 && idx < 0x400) {
        return &v->col[idx];
    }
    return NULL;
}

void Inventory_Give(s32 a0) {
    ItemDefinition *t = Item_GetTable();
    s16 idx = a0;
    s32 v = 0;

    if (idx < 0 || idx >= 0x400) {
        return;
    }
    switch (t[idx].category) {
    case 0:
        break;
    case 1:
        v = t[idx].max_durability;
        break;
    case 2:
        v = t[idx].max_durability;
        break;
    }
    Inventory_ChangeCount(a0, 1, v);
    if (t[idx].category != 2) {
        return;
    }
    if (cls(t[idx].type) == 1) {
        Color *p = getcol(idx);

        p->a = t[idx].magazine_size;
    }
}

static inline s32 get(s16 i) {
    B_Inventory_CanCarry *b = PlayerData_Get();
    s32 t;

    if (i < 0 || i >= 0x400) {
        return 0;
    }
    t = b->e[i].hi + 1;
    return !(t < 0) && t < 100;
}

s32 Inventory_CanCarry(s32 i_in) {
    s16 i = (s16)i_in;
    ItemDefinition *a = Item_GetTable();

    if (i < 0 || i >= 0x400) {
        return 0;
    }
    return get(i);
}

void Inventory_ChangeCount(s32 idx, s32 n, s32 v) {
    B_Inventory_ChangeCount *b;
    ItemDefinition *a;
    s16 i;

    b = PlayerData_Get();
    a = Item_GetTable();
    i = idx;
    if (i < 0 || i >= 0x400) {
        return;
    }
    Save_SetItemBit(idx);
    b->e[i].x0 = v;
    b->e[i].hi += (u8)n;
    if (b->e[i].hi <= 0) {
        b->e[i].hi = 0;
    }
    if (b->e[i].hi > 99) {
        b->e[i].hi = 99;
    }
    if (b->e[i].hi == 0) {
        memset(&b->e[i], 0, 4);
        b->e[i].x0 = 0;
        b->e[i].x1 = 0;
        if (a[i].category != 0) {
            b->e[i].lo = 0;
        }
    }
    if (a[i].category == 1 || a[i].category == 2) {
        if (b->e[i].hi > 1) {
            b->e[i].hi = 1;
        }
    }
    Inventory_Recount();
    Player_RecalcStats(3);
    if (i == 1) {
        b->xC = ((u8 *)b)[0xA6];
    }
}

s32 Inventory_GetFlag(s16 i) {
    T_Inventory_GetFlag *t = PlayerData_Get();

    if (i < 0 || i >= 0x400) {
        return 0;
    }
    return t->e[i].b;
}

static inline ItemDefinition *gt(ItemDefinition *b, s32 i) {
    return &b[i];
}

s32 Inventory_CountItem(s32 arg0, s32 arg1) {
    s8 *a;
    ItemDefinition *b;
    ItemDefinition *e;
    s32 sum;
    u8 *lim;

    a = PlayerData_Get();
    b = Item_GetTable();
    sum = 0;
    if (arg0 <= 0 || !(arg0 < 0x400)) {
        return 0;
    }
    e = &b[arg0];
    if (b[arg0].category == 0) {
        lim = &b[arg0].use.max_count;
        if (*lim == 0) {
            return 1;
        }
        sum += ((T4 *)(a + 0xA0))[arg0].c;
        sum += Inventory_GetSlotCount(arg0);
        sum += Inventory_GetSlotFlag(arg0);
        if (arg1) {
            sum += Inventory_FindItem(arg0);
        }
        if (sum < *lim) {
            return 1;
        }
        return 0;
    }
    if (((T4 *)(a + 0xA0))[arg0].c > 0) {
        return 0;
    }
    if (Inventory_GetSlotCount(arg0)) {
        return 0;
    }
    if (Inventory_GetSlotFlag(arg0)) {
        return 0;
    }
    if (arg1 && Inventory_FindItem(arg0)) {
        return 0;
    }
    return 1;
}
