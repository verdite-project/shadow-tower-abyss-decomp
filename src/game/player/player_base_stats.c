#include "game/player.h"
#include "game/item.h"
#include "game/map_object.h"
#include "game/effect.h"
#include "game/sound.h"
#include "game/item_id.h"

/* Retail passes Player_UseItem's s16 id untouched; an s32 prototype would sign-extend it. */
void Inventory_ChangeCount(s16 id, s32 n, s32 durability);

static inline void Player_ClearStatusInline(s32 status) {
    PlayerData *pd = PlayerData_Get();

    pd->immunity[status] = 150;
    pd->status[status] = 0;
}

static inline void Player_RepairInline(
        PlayerData *pd, ItemDefinition *items, s32 item_id, s32 refill) {
    pd->inventory[item_id].durability += (u8)(refill / 100);
    if (refill % 100) {
        pd->inventory[item_id].durability++;
    }

    if (items[item_id].max_durability < pd->inventory[item_id].durability) {
        pd->inventory[item_id].durability = items[item_id].max_durability;
    }

    pd->inventory[item_id].wear = 0;
}

s16 Player_UseItem(s16 id) {
    u8 *slot;
    u8 *use_type;
    s32 result;
    PlayerData *pd;
    ItemDefinition *items;
    ItemUseFlags *use_flags;
    ItemDefinition *item;
    ItemDefinition *equipped;
    s32 i;
    s32 refill;
    s32 item_id;
    ItemBuffFlags *buff_flags;

    Player_GetCtl();
    pd = PlayerData_Get();
    items = Item_GetTable();
    if (id < 0 || id >= ITEM_MAX) {
        return 0;
    }

    if (items[id].category != ITEM_CATEGORY_CONSUMABLE) {
        return 0;
    }

    use_flags = &items[id].use.use_flags;
    if (!use_flags->f.usable) {
        return 0;
    }

    use_type = &items[id].use.use_type;
    if (*use_type == ITEM_USE_AMMO) {
        if (pd->inventory[id].count <= 0 && pd->inventory[id].rounds <= 0) {
            return 0;
        }
    } else {
        if (pd->inventory[id].count <= 0) {
            return 0;
        }
    }

    result = MapObj_UseItem(id);
    if (result != 0) {
        return 1;
    }

    switch (*use_type) {
    case ITEM_USE_RESTORE:
        if (items[id].use.restore_hp != 0 && pd->summary.hp < pd->summary.hp_max) {
            result |= 1;
        }

        if (items[id].use.restore_mp != 0 && pd->summary.mp < pd->summary.mp_max) {
            result |= 2;
        }

        if (items[id].use.use_flags.f.cure_poison && Player_StatusLevelInline(STATUS_POISON)) {
            result |= 4;
        }

        if (items[id].use.use_flags.f.cure_paralyze && Player_StatusLevelInline(STATUS_PARALYZE)) {
            result |= 4;
        }

        if (items[id].use.use_flags.f.cure_dark && Player_StatusLevelInline(STATUS_DARK)) {
            result |= 4;
        }

        if (items[id].use.use_flags.f.cure_curse && Player_StatusLevelInline(STATUS_CURSE)) {
            result |= 4;
        }

        if (items[id].use.use_flags.f.cure_gravity && Player_StatusLevelInline(STATUS_GRAVITY)) {
            result |= 4;
        }

        if (items[id].use.use_flags.f.cure_seal && Player_StatusLevelInline(STATUS_SEAL)) {
            result |= 4;
        }

        if (result == 0) {
            Msg_ShowById(MSG_NOTHING_HAPPENED);

            return 1;
        }

        pd->summary.hp += (s16)items[id].use.restore_hp;
        pd->summary.mp += (s16)items[id].use.restore_mp;
        if (pd->summary.hp < 0) {
            pd->summary.hp = 0;
        }

        if (pd->summary.hp_max < pd->summary.hp) {
            pd->summary.hp = pd->summary.hp_max;
        }

        if (pd->summary.mp < 0) {
            pd->summary.mp = 0;
        }

        if (pd->summary.mp_max < pd->summary.mp) {
            pd->summary.mp = pd->summary.mp_max;
        }

        if (items[id].use.use_flags.f.cure_poison) {
            Player_ClearStatusInline(STATUS_POISON);
        }

        if (items[id].use.use_flags.f.cure_paralyze) {
            Player_ClearStatusInline(STATUS_PARALYZE);
        }

        if (items[id].use.use_flags.f.cure_dark) {
            Player_ClearStatusInline(STATUS_DARK);
        }

        if (items[id].use.use_flags.f.cure_curse) {
            Player_ClearStatusInline(STATUS_CURSE);
        }

        if (items[id].use.use_flags.f.cure_gravity) {
            Player_ClearStatusInline(STATUS_GRAVITY);
        }

        if (items[id].use.use_flags.f.cure_seal) {
            Player_ClearStatusInline(STATUS_SEAL);
        }

        Inventory_ChangeCount(id, -1, 0);
        Msg_Close();
        Snd_PlaySe(SE_RECOVER, SE_VOLUME_MAX);
        for (i = 0; i < 3; i++) {
            if (result & (1 << i)) {
                Sfx_Spawn(FX_RECOVER_HP + i, 0, 1, 0);
            }
        }

        return 1;
    case ITEM_USE_BUFF:
        if (items[id].use.use_flags.f.buff_slash) {
            pd->buffs[ATTACK_DAMAGE_SLASH] = 900;
        }

        buff_flags = &items[id].use.buff_flags;
        if (buff_flags->f.buff_break) {
            pd->buffs[ATTACK_DAMAGE_BREAK] = 900;
        }

        if (buff_flags->f.buff_pierce) {
            pd->buffs[ATTACK_DAMAGE_PIERCE] = 900;
        }

        if (buff_flags->f.buff_element) {
            pd->buffs[ATTACK_DAMAGE_ELEMENT] = 900;
        }

        if (buff_flags->f.buff_solvent) {
            pd->buffs[ATTACK_DAMAGE_SOLVENT] = 900;
        }

        if (buff_flags->f.buff_spirit) {
            pd->buffs[ATTACK_DAMAGE_SPIRIT] = 900;
        }

        Inventory_ChangeCount(id, -1, 0);
        Msg_Close();
        Snd_PlaySe(SE_BUFF, SE_VOLUME_MAX);
        Sfx_Spawn(FX_BUFF, 0, 1, 0);

        return 1;
    case ITEM_USE_REPAIR:
        for (i = 0, slot = (u8 *)pd; i <= EQUIP_RING; i++, slot += sizeof(s16)) {
            item_id = *(s16 *)(slot + 0x80);
            if (item_id == -1) {
                continue;
            }

            if (i == EQUIP_WEAPON_L && ItemType_IsTwoHandedInline(items[item_id].type)) {
                continue;
            }

            equipped = &items[item_id];
            if (equipped->category == ITEM_CATEGORY_ARMOUR) {
                if (pd->inventory[item_id].durability < equipped->max_durability) {
                    result = 1;
                }
            } else if (equipped->category == ITEM_CATEGORY_WEAPON) {
                if (pd->inventory[item_id].durability < equipped->max_durability) {
                    result = 1;
                }
            }
        }

        if (result == 0) {
            Msg_ShowById(MSG_NOTHING_HAPPENED);

            return 1;
        }

        for (i = 0; i <= EQUIP_RING; i++) {
            item_id = pd->equip[i];
            if (item_id == -1) {
                continue;
            }

            if (i == EQUIP_WEAPON_L && ItemType_IsTwoHandedInline(items[item_id].type)) {
                continue;
            }

            item = &items[item_id];
            if (item->category == ITEM_CATEGORY_ARMOUR) {
                refill = items[item_id].max_durability * 50;
                Player_RepairInline(pd, items, item_id, refill);
            } else if (item->category == ITEM_CATEGORY_WEAPON) {
                refill = items[item_id].max_durability * 50;
                Player_RepairInline(pd, items, item_id, refill);
            }
        }

        Inventory_ChangeCount(id, -1, 0);
        Msg_Close();
        Snd_PlaySe(SE_RECOVER, SE_VOLUME_MAX);
        Sfx_Spawn(FX_REPAIR, 0, 1, 0);

        return 1;
    }

    Msg_ShowById(MSG_NOTHING_HAPPENED);

    return result;
}

void Player_AddBaseStats(u16 *add) {
    ActorCtl *ctl;
    PlayerData *pd;
    s32 i;

    pd = PlayerData_Get();
    for (i = 0; i < 8; i++) {
        pd->stats[i] += add[i];
        if ((s16)pd->stats[i] < 0) {
            pd->stats[i] = 0;
        }

        if ((s16)pd->stats[i] > STAT_MAX) {
            pd->stats[i] = STAT_MAX;
        }
    }

    Player_RecalcStats(STATS_HAND_RIGHT | STATS_HAND_LEFT);
    ctl = Player_GetCtl();
    if (ctl != NULL) {
        Player_SetupAttackGauge(ctl, 0);
        Player_SetupMagicGauge(ctl, 0);
    }
}

s32 PlayerData_GetCunes(void) {
    return (s16)PlayerData_Get()->inventory[ITEM_CUNES].count;
}
