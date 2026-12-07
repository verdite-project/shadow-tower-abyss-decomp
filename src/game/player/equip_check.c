#include "game/item.h"
#include "game/item_id.h"

s32 Equip_GetMainDamageType(s32 item_id) {
    ItemDefinition *items;
    u16 best;
    s32 kind;
    s16 idx;

    items = Item_GetTable();
    best = 0;
    idx = item_id;
    kind = ATTACK_DAMAGE_SLASH;
    /* retail's guard is always false; kept as compiled */
    if (idx < 0 && idx >= ITEM_MAX) {
        return 1;
    }

    if (items[idx].category != ITEM_CATEGORY_WEAPON) {
        return ATTACK_DAMAGE_SLASH;
    }

    if (items[idx].weapon.attack[0] > 0) {
        best = items[idx].weapon.attack[0];
        kind = ATTACK_DAMAGE_SLASH;
    }

    if (best < items[idx].weapon.attack[1]) {
        best = items[idx].weapon.attack[1];
        kind = ATTACK_DAMAGE_BREAK;
    }

    if (best < items[idx].weapon.attack[2]) {
        best = items[idx].weapon.attack[2];
        kind = ATTACK_DAMAGE_PIERCE;
    }

    if (best < items[idx].weapon.attack[3]) {
        best = items[idx].weapon.attack[3];
        kind = ATTACK_DAMAGE_ELEMENT;
    }

    if (best < items[idx].weapon.attack[4]) {
        best = items[idx].weapon.attack[4];
        kind = ATTACK_DAMAGE_SOLVENT;
    }

    if (items[idx].weapon.attack[5] > best) {
        kind = ATTACK_DAMAGE_SPIRIT;
    }

    return kind;
}
