#include "m2c.h"
#include "game/item.h"
#include "sdk/string.h"

static inline u16 sc(u16 v, u8 k, u8 n) {
    s32 b;

    if (n == 0) {
        return 0;
    }
    b = v * 70 / 100;
    return b + (v - b) * k / n;
}

void Item_GetStatBlock(ItemDefinition *d, s16 idx, u8 k) {
    ItemDefinition *src;

    src = Item_GetTable();
    memset(d, 0, sizeof(ItemDefinition));
    if (idx <= 0 || idx >= 800) {
        d->weapon_ex.unk_40[0] = d->weapon_ex.unk_40[1] = d->weapon_ex.unk_40[2] =
                d->weapon_ex.unk_40[3] = 1.0f;
    }
    if (idx <= 0 || k == 0) {
        return;
    }
    {
        *d = src[idx];
        if (d->category == 1) {
            d->armour.stat_bonus[0] = sc(d->armour.stat_bonus[0], k, d->max_durability);
            d->armour.stat_bonus[1] = sc(d->armour.stat_bonus[1], k, d->max_durability);
            d->armour.stat_bonus[2] = sc(d->armour.stat_bonus[2], k, d->max_durability);
            d->armour.stat_bonus[3] = sc(d->armour.stat_bonus[3], k, d->max_durability);
            d->armour.stat_bonus[4] = sc(d->armour.stat_bonus[4], k, d->max_durability);
            d->armour.stat_bonus[5] = sc(d->armour.stat_bonus[5], k, d->max_durability);
            d->armour.stat_bonus[6] = sc(d->armour.stat_bonus[6], k, d->max_durability);
            d->armour.stat_bonus[7] = sc(d->armour.stat_bonus[7], k, d->max_durability);
            if (d->type == 4) {
                d->armour_ex.defense[0] = sc(d->armour_ex.defense[0], k, d->max_durability);
                d->armour_ex.defense[1] = sc(d->armour_ex.defense[1], k, d->max_durability);
                d->armour_ex.defense[2] = sc(d->armour_ex.defense[2], k, d->max_durability);
                d->armour_ex.defense[3] = sc(d->armour_ex.defense[3], k, d->max_durability);
                d->armour_ex.defense[4] = sc(d->armour_ex.defense[4], k, d->max_durability);
                d->armour_ex.defense[5] = sc(d->armour_ex.defense[5], k, d->max_durability);
            }
        } else if (d->category == 2) {
            d->weapon.attack[0] = sc(d->weapon.attack[0], k, d->max_durability);
            d->weapon.attack[1] = sc(d->weapon.attack[1], k, d->max_durability);
            d->weapon.attack[2] = sc(d->weapon.attack[2], k, d->max_durability);
            d->weapon.attack[3] = sc(d->weapon.attack[3], k, d->max_durability);
            d->weapon.attack[4] = sc(d->weapon.attack[4], k, d->max_durability);
            d->weapon.attack[5] = sc(d->weapon.attack[5], k, d->max_durability);
        }
    }
}

s32 ItemType_IsTwoHanded(s32 x) {
    switch (x) {
    case 2:
    case 4:
    case 6:
    case 9:
    case 11:
    case 12:
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        return 1;
    }
    return 0;
}

/* MATCH only with MWCC=mwcps2-3.0b38-030307 (b52 emits addiu at the switch range check) */
s32 ItemType_GetRangedKind(s32 x) {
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

s32 ItemType_IsBow(s32 v) {
    if (v == 9 || v == 19) {
        return 1;
    }
    return 0;
}

s32 ItemType_IsFullAuto(s32 v) {
    if (v == 15 || v == 16) {
        return 1;
    }
    return 0;
}

s32 ItemType_IsSniperRifle(s32 arg0) {
    return arg0 == 0xC;
}
