#include "m2c.h"
#include "game/item.h"
#include "game/player.h"
#include "sdk/stdlib.h"

s32 Equip_AddWear(s16 id, s32 arg1);
void Player_RecalcStats(s32);
s32 Snd_PlaySe(s32, s8);

static inline InventoryEntry *getT_Equip_WearRing(s32 i) {
    PlayerData *x = PlayerData_Get();

    if (i >= 0 && i < 10 && x->equip[i] != -1) {
        return &x->inventory[x->equip[i]];
    }
    return 0;
}

void Equip_WearRing(u32 a0) {
    ItemDefinition *s;
    s32 n;
    s32 i;
    InventoryEntry *t;

    s = Item_GetTable();
    n = PlayerData_Get()->equip[6];
    if (n > 0) {
        if (Equip_AddWear(n, (1.0f - 0.0007f * u2f(a0)) * u2f(s[n].magazine_size))) {
            Snd_PlaySe(0x141, 0x7F);
        }
        for (i = 0; i <= 6; i++) {
            t = getT_Equip_WearRing(i);
            if (t && t->durability <= 0) {
                Equip_Assign(PlayerData_Get()->equip, i, -1);
                Player_RecalcStats(3);
            }
        }
    }
}

static inline s16 slot(s32 i) {
    PlayerData *x = PlayerData_Get();

    if (i >= 0 && i < 10) {
        return x->equip[i];
    }
    return -1;
}

static inline InventoryEntry *getT_Equip_WearActiveWeapon(s32 i) {
    PlayerData *x = PlayerData_Get();

    if (i >= 0 && i < 10 && x->equip[i] != -1) {
        return &x->inventory[x->equip[i]];
    }
    return 0;
}

void Equip_WearActiveWeapon(void) {
    s32 i;
    InventoryEntry *t;

    if (Equip_AddWear(slot(((u8 *)PlayerData_Get())[0x94] & 1), 1)) {
        Snd_PlaySe(0x141, 0x7F);
    }
    for (i = 0; i <= 6; i++) {
        t = getT_Equip_WearActiveWeapon(i);
        if (t && t->durability <= 0) {
            Equip_Assign(PlayerData_Get()->equip, i, -1);
            Player_RecalcStats(3);
        }
    }
}

static inline InventoryEntry *getT_Equip_DamageOnHit(s32 i) {
    PlayerData *x = PlayerData_Get();

    if (i >= 0 && i < 10 && x->equip[i] != -1) {
        return &x->inventory[x->equip[i]];
    }
    return 0;
}

static inline s16 getH(s32 i) {
    PlayerData *x = PlayerData_Get();

    if (i >= 0 && i < 10) {
        return x->equip[i];
    }
    return -1;
}

void Equip_DamageOnHit(s32 a0, s32 a1) {
    PlayerData *x;
    s32 k;
    s32 i;
    InventoryEntry *t;

    x = PlayerData_Get();
    if (a1 == 1) {
        k = 1;
    } else if (a1 == 0) {
        k = 2;
    } else {
        k = 4;
    }
    a0 *= k;
    if (Equip_AddWear(getH(x->flags.b & 1), a0)) {
        Snd_PlaySe(0x141, 0x7F);
    }
    for (i = 0; i <= 6; i++) {
        t = getT_Equip_DamageOnHit(i);
        if (t && t->durability <= 0) {
            Equip_Assign(PlayerData_Get()->equip, i, -1);
            Player_RecalcStats(3);
        }
    }
}

static inline InventoryEntry *getT_Equip_DamageArmor(s32 i) {
    PlayerData *x = PlayerData_Get();

    if (i >= 0 && i < 10 && x->equip[i] != -1) {
        return &x->inventory[x->equip[i]];
    }
    return 0;
}

void Equip_DamageArmor(s32 a0, u32 a1, s32 a2, s32 a3) {
    PlayerData *x;
    s32 hit;
    s32 m;
    s32 k;
    s32 v;
    s32 i;
    InventoryEntry *t;

    x = PlayerData_Get();
    hit = 0;
    if (a3 == 4) {
        a3 = rand() % 4;
    }
    if (a0 * 100 / x->hp_max >= 5) {
        m = 3;
    } else {
        m = 1;
    }
    if (a2 == 1) {
        k = 1;
    } else if (a2 == 0) {
        k = 2;
    } else {
        k = 4;
    }
    if (a3 == 3) {
        v = a1 * 0.01f + m * 3 * k;
    } else {
        v = a1 * 0.01f + m * k;
    }
    if (Equip_AddWear(PlayerData_Get()->equip[2], v)) {
        hit = 1;
    }
    if (a3 == 0) {
        v = a1 * 0.01f + m * 3 * k;
    } else {
        v = a1 * 0.01f + m * k;
    }
    if (Equip_AddWear(PlayerData_Get()->equip[3], v)) {
        hit = 1;
    }
    if (a3 == 2) {
        v = a1 * 0.01f + m * 3 * k;
    } else {
        v = a1 * 0.01f + m * k;
    }
    if (Equip_AddWear(PlayerData_Get()->equip[4], v)) {
        hit = 1;
    }
    if (a3 == 1) {
        v = a1 * 0.01f + m * 3 * k;
    } else {
        v = a1 * 0.01f + m * k;
    }
    if (Equip_AddWear(PlayerData_Get()->equip[5], v)) {
        hit = 1;
    }
    for (i = 0; i <= 6; i++) {
        t = getT_Equip_DamageArmor(i);
        if (t && t->durability <= 0) {
            Equip_Assign(PlayerData_Get()->equip, i, -1);
            Player_RecalcStats(3);
        }
    }
    if (hit) {
        Snd_PlaySe(0x141, 0x7F);
    }
}

s32 Equip_AddWear(s16 id, s32 arg1) {
    PlayerData *x;
    ItemDefinition *s;
    s32 sum;
    s32 d;
    s32 q;

    x = PlayerData_Get();
    s = Item_GetTable();
    if (id < 0 || id >= 0x400) {
        return 0;
    }
    if (s[id].category == 0) {
        return 0;
    }
    if (x->inventory[id].count <= 0) {
        return 0;
    }
    d = s[id].wear_divisor;
    sum = x->inventory[id].wear + arg1;
    if (d <= 0) {
        d = 1;
    }
    q = sum / d;
    if (x->inventory[id].durability >= q) {
        x->inventory[id].durability -= q;
    } else {
        x->inventory[id].durability = 0;
    }
    x->inventory[id].wear = sum % d;
    return (u8)!x->inventory[id].durability;
}

u8 *Equip_GetSlotEntry(s32 i) {
    PlayerData *t = PlayerData_Get();

    if (i >= 0 && i < 10) {
        s16 k = t->equip[i];

        if (k != -1) {
            return &t->inventory[k];
        }
    }
    return NULL;
}

s16 Equip_GetSlotItem(s32 i) {
    PlayerData *t = PlayerData_Get();

    if (i >= 0 && i < 10) {
        return t->equip[i];
    }
    return -1;
}
