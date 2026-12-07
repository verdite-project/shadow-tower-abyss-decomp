#include "sdk/string.h"
#include "game/item.h"
#include "game/player.h"
#include "game/item_id.h"

u8 stats_unused[160];
ItemDefinition stats_equip_blocks[EQUIP_SHORTCUT];

static inline void Stats_AddWeaponAttackInline(AttackDamage *out, ItemDefinition *item, f32 scale) {
    out->damage[0] = out->damage[0] + (s32)(u32)(scale * u2f(item->weapon.attack[0]));
    out->damage[1] = out->damage[1] + (s32)(u32)(scale * u2f(item->weapon.attack[1]));
    out->damage[2] = out->damage[2] + (s32)(u32)(scale * u2f(item->weapon.attack[2]));
    out->damage[3] = out->damage[3] + (s32)(u32)(scale * u2f(item->weapon.attack[3]));
    out->damage[4] = out->damage[4] + (s32)(u32)(scale * u2f(item->weapon.attack[4]));
    out->damage[5] = out->damage[5] + (s32)(u32)(scale * u2f(item->weapon.attack[5]));
}

void Stats_CalcAttack(AttackDamage *out, u32 *inflict, u16 *stats, s16 *equip,
        InventoryEntry *entries, s32 hand, s32 attack_kind) {
    ItemDefinition *unused;
    s32 value;

    memset(&out->head, 0, sizeof(out->head));
    memset(inflict, 0, 0x20);
    Item_GetStatBlock(&stats_equip_blocks[EQUIP_WEAPON_R], equip[EQUIP_WEAPON_R],
            entries[EQUIP_WEAPON_R].durability);
    Item_GetStatBlock(&stats_equip_blocks[EQUIP_WEAPON_L], equip[EQUIP_WEAPON_L],
            entries[EQUIP_WEAPON_L].durability);
    Item_GetStatBlock(
            &stats_equip_blocks[EQUIP_RING], equip[EQUIP_RING], entries[EQUIP_RING].durability);
    out->scale = stats_equip_blocks[hand].weapon_ex.attack_scale[attack_kind - 1];
    Stats_AddWeaponAttackInline(out, &stats_equip_blocks[hand], 1.0f);
    inflict[0] += stats_equip_blocks[hand].weapon.inflict[0];
    inflict[1] += stats_equip_blocks[hand].weapon.inflict[1];
    inflict[2] += stats_equip_blocks[hand].weapon.inflict[2];
    /* The weapon's inflict slots 3 and 4 land swapped; Stats_CalcHandsAttack does the same. */
    inflict[3] += stats_equip_blocks[hand].weapon.inflict[4];
    inflict[4] += stats_equip_blocks[hand].weapon.inflict[3];
    inflict[5] += stats_equip_blocks[hand].weapon.inflict[5];
    if (!ItemType_IsTwoHandedInline(stats_equip_blocks[hand].type)) {
        hand = !hand;
        Stats_AddWeaponAttackInline(out, &stats_equip_blocks[hand], 0.1f);
    }

    if (equip[EQUIP_RING] != -1) {
        value = stats_equip_blocks[EQUIP_RING].armour_ex.defense[0];
        out->damage[0] += value;
        value = stats_equip_blocks[EQUIP_RING].armour_ex.defense[1];
        out->damage[1] += value;
        value = stats_equip_blocks[EQUIP_RING].armour_ex.defense[2];
        out->damage[2] += value;
        value = stats_equip_blocks[EQUIP_RING].armour_ex.defense[3];
        out->damage[3] += value;
        value = stats_equip_blocks[EQUIP_RING].armour_ex.defense[4];
        out->damage[4] += value;
        value = stats_equip_blocks[EQUIP_RING].armour_ex.defense[5];
        out->damage[5] += value;
    }

    Stats_AddWeighted(out->damage, stats);
    if ((s16)inflict[0] < 0) {
        inflict[0] = 0;
    }

    if ((s16)inflict[0] > 100) {
        inflict[0] = 100;
    }

    if ((s16)inflict[1] < 0) {
        inflict[1] = 0;
    }

    if ((s16)inflict[1] > 100) {
        inflict[1] = 100;
    }

    if ((s16)inflict[2] < 0) {
        inflict[2] = 0;
    }

    if ((s16)inflict[2] > 100) {
        inflict[2] = 100;
    }

    if ((s16)inflict[3] < 0) {
        inflict[3] = 0;
    }

    if ((s16)inflict[3] > 100) {
        inflict[3] = 100;
    }

    if ((s16)inflict[4] < 0) {
        inflict[4] = 0;
    }

    if ((s16)inflict[4] > 100) {
        inflict[4] = 100;
    }

    if ((s16)inflict[5] < 0) {
        inflict[5] = 0;
    }

    if ((s16)inflict[5] > 100) {
        inflict[5] = 100;
    }
}

void Stats_CalcHandsAttack(
        u16 *attack, u32 *inflict, u16 *stats, s16 *equip, InventoryEntry *entries, u32 hands) {
    s32 right;
    s32 left;
    s32 value;

    memset(attack, 0, 0x10);
    Item_GetStatBlock(&stats_equip_blocks[EQUIP_WEAPON_R], equip[EQUIP_WEAPON_R],
            entries[EQUIP_WEAPON_R].durability);
    Item_GetStatBlock(&stats_equip_blocks[EQUIP_WEAPON_L], equip[EQUIP_WEAPON_L],
            entries[EQUIP_WEAPON_L].durability);
    Item_GetStatBlock(
            &stats_equip_blocks[EQUIP_RING], equip[EQUIP_RING], entries[EQUIP_RING].durability);
    right = hands & STATS_HAND_RIGHT;
    if (right) {
        value = stats_equip_blocks[EQUIP_WEAPON_R].weapon.attack[0];
        attack[0] += value;
        value = stats_equip_blocks[EQUIP_WEAPON_R].weapon.attack[1];
        attack[1] += value;
        value = stats_equip_blocks[EQUIP_WEAPON_R].weapon.attack[2];
        attack[2] += value;
        value = stats_equip_blocks[EQUIP_WEAPON_R].weapon.attack[3];
        attack[3] += value;
        value = stats_equip_blocks[EQUIP_WEAPON_R].weapon.attack[4];
        attack[4] += value;
        value = stats_equip_blocks[EQUIP_WEAPON_R].weapon.attack[5];
        attack[5] += value;
    }

    left = hands & STATS_HAND_LEFT;
    if (left) {
        value = stats_equip_blocks[EQUIP_WEAPON_L].weapon.attack[0];
        attack[0] += value;
        value = stats_equip_blocks[EQUIP_WEAPON_L].weapon.attack[1];
        attack[1] += value;
        value = stats_equip_blocks[EQUIP_WEAPON_L].weapon.attack[2];
        attack[2] += value;
        value = stats_equip_blocks[EQUIP_WEAPON_L].weapon.attack[3];
        attack[3] += value;
        value = stats_equip_blocks[EQUIP_WEAPON_L].weapon.attack[4];
        attack[4] += value;
        value = stats_equip_blocks[EQUIP_WEAPON_L].weapon.attack[5];
        attack[5] += value;
    }

    if (ItemType_IsTwoHandedInline(stats_equip_blocks[EQUIP_WEAPON_R].type)) {
        attack[0] = stats_equip_blocks[EQUIP_WEAPON_R].weapon.attack[0];
        attack[1] = stats_equip_blocks[EQUIP_WEAPON_R].weapon.attack[1];
        attack[2] = stats_equip_blocks[EQUIP_WEAPON_R].weapon.attack[2];
        attack[3] = stats_equip_blocks[EQUIP_WEAPON_R].weapon.attack[3];
        attack[4] = stats_equip_blocks[EQUIP_WEAPON_R].weapon.attack[4];
        attack[5] = stats_equip_blocks[EQUIP_WEAPON_R].weapon.attack[5];
    }

    if (equip[EQUIP_RING] != -1) {
        value = stats_equip_blocks[EQUIP_RING].armour_ex.defense[0];
        attack[0] += value;
        value = stats_equip_blocks[EQUIP_RING].armour_ex.defense[1];
        attack[1] += value;
        value = stats_equip_blocks[EQUIP_RING].armour_ex.defense[2];
        attack[2] += value;
        value = stats_equip_blocks[EQUIP_RING].armour_ex.defense[3];
        attack[3] += value;
        value = stats_equip_blocks[EQUIP_RING].armour_ex.defense[4];
        attack[4] += value;
        value = stats_equip_blocks[EQUIP_RING].armour_ex.defense[5];
        attack[5] += value;
    }

    Stats_AddWeighted(attack, stats);
    if (inflict != NULL) {
        memset(inflict, 0, 0x20);
        if (right) {
            inflict[0] += stats_equip_blocks[EQUIP_WEAPON_R].weapon.inflict[0];
            inflict[1] += stats_equip_blocks[EQUIP_WEAPON_R].weapon.inflict[1];
            inflict[2] += stats_equip_blocks[EQUIP_WEAPON_R].weapon.inflict[2];
            inflict[3] += stats_equip_blocks[EQUIP_WEAPON_R].weapon.inflict[4];
            inflict[4] += stats_equip_blocks[EQUIP_WEAPON_R].weapon.inflict[3];
            inflict[5] += stats_equip_blocks[EQUIP_WEAPON_R].weapon.inflict[5];
        }

        if (left) {
            inflict[0] += stats_equip_blocks[EQUIP_WEAPON_L].weapon.inflict[0];
            inflict[1] += stats_equip_blocks[EQUIP_WEAPON_L].weapon.inflict[1];
            inflict[2] += stats_equip_blocks[EQUIP_WEAPON_L].weapon.inflict[2];
            inflict[3] += stats_equip_blocks[EQUIP_WEAPON_L].weapon.inflict[4];
            inflict[4] += stats_equip_blocks[EQUIP_WEAPON_L].weapon.inflict[3];
            inflict[5] += stats_equip_blocks[EQUIP_WEAPON_L].weapon.inflict[5];
        }

        if (ItemType_IsTwoHandedInline(stats_equip_blocks[EQUIP_WEAPON_R].type)) {
            inflict[0] = stats_equip_blocks[EQUIP_WEAPON_R].weapon.inflict[0];
            inflict[1] = stats_equip_blocks[EQUIP_WEAPON_R].weapon.inflict[1];
            inflict[2] = stats_equip_blocks[EQUIP_WEAPON_R].weapon.inflict[2];
            inflict[3] = stats_equip_blocks[EQUIP_WEAPON_R].weapon.inflict[4];
            inflict[4] = stats_equip_blocks[EQUIP_WEAPON_R].weapon.inflict[3];
            inflict[5] = stats_equip_blocks[EQUIP_WEAPON_R].weapon.inflict[5];
        }

        if ((s16)inflict[0] < 0) {
            inflict[0] = 0;
        }

        if ((s16)inflict[0] > 100) {
            inflict[0] = 100;
        }

        if ((s16)inflict[1] < 0) {
            inflict[1] = 0;
        }

        if ((s16)inflict[1] > 100) {
            inflict[1] = 100;
        }

        if ((s16)inflict[2] < 0) {
            inflict[2] = 0;
        }

        if ((s16)inflict[2] > 100) {
            inflict[2] = 100;
        }

        if ((s16)inflict[3] < 0) {
            inflict[3] = 0;
        }

        if ((s16)inflict[3] > 100) {
            inflict[3] = 100;
        }

        if ((s16)inflict[4] < 0) {
            inflict[4] = 0;
        }

        if ((s16)inflict[4] > 100) {
            inflict[4] = 100;
        }

        if ((s16)inflict[5] < 0) {
            inflict[5] = 0;
        }

        if ((s16)inflict[5] > 100) {
            inflict[5] = 100;
        }
    }
}

void Stats_AddWeighted(u16 *damage, u16 *stats) {
    damage[ATTACK_DAMAGE_SLASH] += (stats[STAT_STAMINA] + stats[STAT_DEXTERITY] +
                                           ((stats[STAT_VITALITY] + stats[STAT_STRENGTH]) >> 1)) /
                                   15;
    damage[ATTACK_DAMAGE_BREAK] +=
            ((stats[STAT_VITALITY] >> 1) +
                    ((stats[STAT_STAMINA] >> 1) + stats[STAT_STRENGTH] * 2)) /
            15;
    damage[ATTACK_DAMAGE_PIERCE] +=
            ((stats[STAT_VITALITY] >> 1) +
                    ((stats[STAT_STAMINA] >> 1) + stats[STAT_DEXTERITY] * 2)) /
            15;
    damage[ATTACK_DAMAGE_ELEMENT] += (stats[STAT_MAGIC] + stats[STAT_CONCENTRATION] +
                                             ((stats[STAT_MENTALITY] + stats[STAT_MIND]) >> 1)) /
                                     15;
    damage[ATTACK_DAMAGE_SOLVENT] +=
            ((stats[STAT_MIND] >> 1) + ((stats[STAT_MAGIC] >> 1) + stats[STAT_MENTALITY] * 2)) / 15;
    damage[ATTACK_DAMAGE_SPIRIT] +=
            ((stats[STAT_MIND] >> 1) + ((stats[STAT_MAGIC] >> 1) + stats[STAT_CONCENTRATION] * 2)) /
            15;
    if ((s16)damage[0] < 0) {
        damage[0] = 0;
    }

    if ((s16)damage[0] > STAT_MAX) {
        damage[0] = STAT_MAX;
    }

    if ((s16)damage[1] < 0) {
        damage[1] = 0;
    }

    if ((s16)damage[1] > STAT_MAX) {
        damage[1] = STAT_MAX;
    }

    if ((s16)damage[2] < 0) {
        damage[2] = 0;
    }

    if ((s16)damage[2] > STAT_MAX) {
        damage[2] = STAT_MAX;
    }

    if ((s16)damage[3] < 0) {
        damage[3] = 0;
    }

    if ((s16)damage[3] > STAT_MAX) {
        damage[3] = STAT_MAX;
    }

    if ((s16)damage[4] < 0) {
        damage[4] = 0;
    }

    if ((s16)damage[4] > STAT_MAX) {
        damage[4] = STAT_MAX;
    }

    if ((s16)damage[5] < 0) {
        damage[5] = 0;
    }

    if ((s16)damage[5] > STAT_MAX) {
        damage[5] = STAT_MAX;
    }
}

#define SH(i)                                                                            \
    out[i] = base[i] + (stats_equip_blocks[EQUIP_HEAD].armour.stat_bonus[i] +            \
                               stats_equip_blocks[EQUIP_BODY].armour.stat_bonus[i] +     \
                               stats_equip_blocks[EQUIP_ARMS].armour.stat_bonus[i] +     \
                               stats_equip_blocks[EQUIP_LEGS].armour.stat_bonus[i] +     \
                               stats_equip_blocks[EQUIP_RING].armour.stat_bonus[i] +     \
                               stats_equip_blocks[EQUIP_BRACELET].armour.stat_bonus[i] + \
                               stats_equip_blocks[EQUIP_AMULET].armour.stat_bonus[i])
#define SB(i, k)                                                  \
    st[i] = stats_equip_blocks[EQUIP_HEAD].armour.resist[k] +     \
            stats_equip_blocks[EQUIP_BODY].armour.resist[k] +     \
            stats_equip_blocks[EQUIP_ARMS].armour.resist[k] +     \
            stats_equip_blocks[EQUIP_LEGS].armour.resist[k] +     \
            stats_equip_blocks[EQUIP_RING].armour.resist[k] +     \
            stats_equip_blocks[EQUIP_BRACELET].armour.resist[k] + \
            stats_equip_blocks[EQUIP_AMULET].armour.resist[k]
#define CH(i)                   \
    if ((s16)out[i] < 0)        \
        out[i] = 0;             \
    if ((s16)out[i] > STAT_MAX) \
    out[i] = STAT_MAX
#define CB(i)                 \
    if (*(s16 *)&st[i] < 0)   \
        st[i] = 0;            \
    if (*(s16 *)&st[i] > 100) \
    st[i] = 100

void Stats_CalcBase(u16 *out, u32 *st, s16 *equip, InventoryEntry *entries) {
    u16 *base;
    s32 i;

    base = PlayerData_Get()->stats;
    memset(out, 0, 0x10);
    for (i = 2; i < 9; i++) {
        Item_GetStatBlock(&stats_equip_blocks[i], equip[i], entries[i].durability);
    }

    SH(0);
    SH(1);
    SH(2);
    SH(3);
    SH(4);
    SH(5);
    SH(6);
    SH(7);
    CH(0);
    CH(1);
    CH(2);
    CH(3);
    CH(4);
    CH(5);
    CH(6);
    CH(7);
    if (st != 0) {
        memset(st, 0, 0x20);
        SB(0, 0);
        SB(1, 1);
        SB(2, 2);
        SB(3, 4);
        SB(4, 3);
        SB(5, 5);
        CB(0);
        CB(1);
        CB(2);
        CB(3);
        CB(4);
        CB(5);
    }
}

u16 Stats_CalcMaxMp(u16 *stats) {
    u16 max = stats[STAT_MAGIC] * 4 + 500 +
              (stats[STAT_MIND] + (stats[STAT_CONCENTRATION] + stats[STAT_MENTALITY])) * 2;

    if ((s16)max < 0) {
        max = 0;
    }

    if ((s16)max > 9999) {
        max = 9999;
    }

    return max;
}

u16 Stats_CalcMaxHp(u16 *stats) {
    u16 max = stats[STAT_STAMINA] * 4 + 500 +
              (stats[STAT_DEXTERITY] + (stats[STAT_VITALITY] + stats[STAT_STRENGTH])) * 2;

    if ((s16)max < 0) {
        max = 0;
    }

    if ((s16)max > 9999) {
        max = 9999;
    }

    return max;
}

s32 Stats_CalcWeight(void) {
    PlayerData *pd;
    ItemDefinition *items;
    u32 i;
    s32 weight;

    pd = PlayerData_Get();
    items = Item_GetTable();
    weight = 0;
    for (i = 0; i < ITEM_MAX; i++) {
        weight += pd->inventory[i].count * items[i].weight;
    }

    return weight;
}
