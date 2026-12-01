#include "m2c.h"
#include "game/item.h"
#include "game/player.h"

typedef struct {
    char pad[0x80];
    char sub[1];
} T;

typedef struct {
    u8 pad0[0xA];
    u16 xA;
    u8 pad1[0x1A];
    u8 s[6];
    u8 pad2[0x90 - 0x2C];
} E_Equip_IsStatusImmune;

void *PlayerData_Get(void);
void Player_RecalcStats(s32 v);
ItemDefinition *Item_GetTable(void);

void Equip_SetSlot(s32 a, s16 b) {
    T *t = PlayerData_Get();

    Equip_Assign(t->sub, a, b);
    Player_RecalcStats(3);
}

static inline s32 two(ItemDefinition *e) {
    switch (e->x20) {
    case 2:
    case 4:
    case 6:
    case 9:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
        return 1;
    }
    return 0;
}

void Equip_Assign(s16 *slots, s32 idx, s16 id) {
    ItemDefinition *base = Item_GetTable();
    s32 cur;

    if (idx < 0 || idx >= 10) {
        return;
    }
    if (slots == NULL) {
        return;
    }
    if (idx >= 2) {
        if (id == slots[idx]) {
            slots[idx] = -1;
        } else {
            slots[idx] = id;
        }
        return;
    }
    cur = slots[idx];
    if (id == -1 || id == cur) {
        if (cur <= 0) {
            return;
        }
        if (two(&base[cur])) {
            slots[idx] = -1;
            slots[!idx] = -1;
        } else {
            slots[idx] = -1;
        }
        return;
    }
    if (two(&base[id])) {
        slots[idx] = id;
        slots[!idx] = id;
        return;
    }
    if (cur > 0 && two(&base[cur])) {
        slots[idx] = -1;
        slots[!idx] = -1;
    }
    slots[idx] = id;
    if (slots[!idx] == id) {
        slots[!idx] = -1;
    }
}

static inline s16 slot(s32 arg0) {
    s8 *v = PlayerData_Get();

    if (arg0 >= 0 && arg0 < 10) {
        return *(s16 *)(v + 0x80 + arg0 * 2);
    }
    return -1;
}

s32 Equip_IsStatusImmune(s32 a0) {
    E_Equip_IsStatusImmune *base = (E_Equip_IsStatusImmune *)Item_GetTable();
    s32 i;
    s16 idx;

    for (i = 2; i <= 8; i++) {
        idx = slot(i);
        if (idx > 0 && base[idx].xA == 1) {
            switch (a0) {
            case 0:
                if (base[idx].s[0] >= 100) {
                    return 1;
                }
                break;
            case 1:
                if (base[idx].s[1] >= 100) {
                    return 1;
                }
                break;
            case 2:
                if (base[idx].s[2] >= 100) {
                    return 1;
                }
                break;
            case 3:
                if (base[idx].s[4] >= 100) {
                    return 1;
                }
                break;
            case 4:
                if (base[idx].s[3] >= 100) {
                    return 1;
                }
                break;
            case 5:
                if (base[idx].s[5] >= 100) {
                    return 1;
                }
                break;
            }
        }
    }
    return 0;
}
