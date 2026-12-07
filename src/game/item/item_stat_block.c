#include "game/item.h"
#include "game/save.h"
#include "sdk/string.h"
#include "game/item_id.h"

static inline u16 Item_ScaleStat(u16 value, u8 durability, u8 max) {
    s32 base;

    if (max == 0) {
        return 0;
    }

    base = value * 70 / 100;

    return base + (value - base) * durability / max;
}

void Item_GetStatBlock(ItemDefinition *out, s16 item_id, u8 durability) {
    ItemDefinition *items;

    items = Item_GetTable();
    memset(out, 0, sizeof(ItemDefinition));
    if (item_id <= 0 || item_id >= ITEM_LOW_SWORD) {
        out->weapon_ex.attack_scale[0] = out->weapon_ex.attack_scale[1] =
                out->weapon_ex.attack_scale[2] = out->weapon_ex.attack_scale[3] = 1.0f;
    }

    if (item_id <= 0 || durability == 0) {
        return;
    }

    {
        *out = items[item_id];
        if (out->category == ITEM_CATEGORY_ARMOUR) {
            out->armour.stat_bonus[STAT_STAMINA] = Item_ScaleStat(
                    out->armour.stat_bonus[STAT_STAMINA], durability, out->max_durability);
            out->armour.stat_bonus[STAT_VITALITY] = Item_ScaleStat(
                    out->armour.stat_bonus[STAT_VITALITY], durability, out->max_durability);
            out->armour.stat_bonus[STAT_STRENGTH] = Item_ScaleStat(
                    out->armour.stat_bonus[STAT_STRENGTH], durability, out->max_durability);
            out->armour.stat_bonus[STAT_DEXTERITY] = Item_ScaleStat(
                    out->armour.stat_bonus[STAT_DEXTERITY], durability, out->max_durability);
            out->armour.stat_bonus[STAT_MAGIC] = Item_ScaleStat(
                    out->armour.stat_bonus[STAT_MAGIC], durability, out->max_durability);
            out->armour.stat_bonus[STAT_CONCENTRATION] = Item_ScaleStat(
                    out->armour.stat_bonus[STAT_CONCENTRATION], durability, out->max_durability);
            out->armour.stat_bonus[STAT_MENTALITY] = Item_ScaleStat(
                    out->armour.stat_bonus[STAT_MENTALITY], durability, out->max_durability);
            out->armour.stat_bonus[STAT_MIND] = Item_ScaleStat(
                    out->armour.stat_bonus[STAT_MIND], durability, out->max_durability);
            if (out->type == WEAPON_WAR_HAMMER) {
                out->armour_ex.defense[ATTACK_DAMAGE_SLASH] =
                        Item_ScaleStat(out->armour_ex.defense[ATTACK_DAMAGE_SLASH], durability,
                                out->max_durability);
                out->armour_ex.defense[ATTACK_DAMAGE_BREAK] =
                        Item_ScaleStat(out->armour_ex.defense[ATTACK_DAMAGE_BREAK], durability,
                                out->max_durability);
                out->armour_ex.defense[ATTACK_DAMAGE_PIERCE] =
                        Item_ScaleStat(out->armour_ex.defense[ATTACK_DAMAGE_PIERCE], durability,
                                out->max_durability);
                out->armour_ex.defense[ATTACK_DAMAGE_ELEMENT] =
                        Item_ScaleStat(out->armour_ex.defense[ATTACK_DAMAGE_ELEMENT], durability,
                                out->max_durability);
                out->armour_ex.defense[ATTACK_DAMAGE_SOLVENT] =
                        Item_ScaleStat(out->armour_ex.defense[ATTACK_DAMAGE_SOLVENT], durability,
                                out->max_durability);
                out->armour_ex.defense[ATTACK_DAMAGE_SPIRIT] =
                        Item_ScaleStat(out->armour_ex.defense[ATTACK_DAMAGE_SPIRIT], durability,
                                out->max_durability);
            }
        } else if (out->category == ITEM_CATEGORY_WEAPON) {
            out->weapon.attack[ATTACK_DAMAGE_SLASH] = Item_ScaleStat(
                    out->weapon.attack[ATTACK_DAMAGE_SLASH], durability, out->max_durability);
            out->weapon.attack[ATTACK_DAMAGE_BREAK] = Item_ScaleStat(
                    out->weapon.attack[ATTACK_DAMAGE_BREAK], durability, out->max_durability);
            out->weapon.attack[ATTACK_DAMAGE_PIERCE] = Item_ScaleStat(
                    out->weapon.attack[ATTACK_DAMAGE_PIERCE], durability, out->max_durability);
            out->weapon.attack[ATTACK_DAMAGE_ELEMENT] = Item_ScaleStat(
                    out->weapon.attack[ATTACK_DAMAGE_ELEMENT], durability, out->max_durability);
            out->weapon.attack[ATTACK_DAMAGE_SOLVENT] = Item_ScaleStat(
                    out->weapon.attack[ATTACK_DAMAGE_SOLVENT], durability, out->max_durability);
            out->weapon.attack[ATTACK_DAMAGE_SPIRIT] = Item_ScaleStat(
                    out->weapon.attack[ATTACK_DAMAGE_SPIRIT], durability, out->max_durability);
        }
    }
}

s32 ItemType_IsTwoHanded(s32 type) {
    switch (type) {
    case WEAPON_GREATSWORD:
    case WEAPON_WAR_HAMMER:
    case WEAPON_GREAT_AXE:
    case WEAPON_BOW:
    case WEAPON_SHOTGUN:
    case WEAPON_SNIPER_RIFLE:
    case WEAPON_GRENADE_LAUNCHER:
    case WEAPON_SMG:
    case WEAPON_MACHINE_GUN:
    case WEAPON_RIFLE:
    case WEAPON_PANZERFAUST:
    case WEAPON_CROSSBOW:
        return 1;
    }

    return 0;
}

/* Needs mwcps2-3.0b38 (config/game_cflags.txt): b52 emits addiu at the switch range check. */
s32 ItemType_GetRangedKind(s32 type) {
    switch (type) {
    case WEAPON_REVOLVER:
    case WEAPON_DERRINGER:
    case WEAPON_PISTOL:
    case WEAPON_SHOTGUN:
    case WEAPON_SNIPER_RIFLE:
    case WEAPON_GRENADE_LAUNCHER:
    case WEAPON_FLINTLOCK:
    case WEAPON_SMG:
    case WEAPON_MACHINE_GUN:
    case WEAPON_RIFLE:
    case WEAPON_PANZERFAUST:
        return WEAPON_RANGED_GUN;
    case WEAPON_BOW:
    case WEAPON_CROSSBOW:
        return WEAPON_RANGED_BOW;
    }

    return WEAPON_RANGED_NONE;
}

s32 ItemType_IsBow(s32 type) {
    if (type == WEAPON_BOW || type == WEAPON_CROSSBOW) {
        return 1;
    }

    return 0;
}

s32 ItemType_IsFullAuto(s32 type) {
    if (type == WEAPON_SMG || type == WEAPON_MACHINE_GUN) {
        return 1;
    }

    return 0;
}

s32 ItemType_IsSniperRifle(s32 type) {
    return type == WEAPON_SNIPER_RIFLE;
}
