#include "game/item.h"
#include "game/map_object.h"
#include "game/ui.h"
#include "game/player.h"
#include "game/effect.h"

void Inventory_ChangeCount(s16, s32, s32);
s32 Snd_PlaySe(s32, s8);

static inline s32 isTwoHanded(ItemDefinition *e) {
    switch (e->type) {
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

static inline u32 activeStatus(s32 status) {
    PlayerData *p = (PlayerData *)PlayerData_Get();

    if (p->immunity[status] == 0 && p->status[status] != 0) {
        return p->status[status] >> 24;
    }
    return 0;
}

static inline void clearStatus(s32 status) {
    PlayerData *p = (PlayerData *)PlayerData_Get();

    p->immunity[status] = 150;
    p->status[status] = 0;
}

static inline void refillEquipment(
        PlayerData *player, ItemDefinition *items, s32 itemId, s32 refill) {
    player->inventory[itemId].durability += (u8)(refill / 100);
    if (refill % 100) {
        player->inventory[itemId].durability++;
    }
    if (items[itemId].max_durability < player->inventory[itemId].durability) {
        player->inventory[itemId].durability = items[itemId].max_durability;
    }
    player->inventory[itemId].wear = 0;
}

s16 Player_UseItem(s16 id) {
    u8 *slot;
    u8 *useType;
    s32 result;
    PlayerData *player;
    ItemDefinition *items;
    Flags8 *useFlags;
    ItemDefinition *e;
    ItemDefinition *equipped;
    s32 i;
    s32 refill;
    s32 itemId;
    Flags8 *statusFlags;

    (s32) Player_GetBodyState();
    player = (PlayerData *)PlayerData_Get();
    items = Item_GetTable();
    if (id < 0 || id >= 0x400) {
        return 0;
    }
    if (items[id].category != 0) {
        return 0;
    }
    useFlags = &items[id].use.use_flags;
    if (!(useFlags->b & 1)) {
        return 0;
    }
    useType = &items[id].use.use_type;
    if (*useType == 5) {
        if (player->inventory[id].count <= 0 && player->inventory[id].rounds <= 0) {
            return 0;
        }
    } else {
        if (player->inventory[id].count <= 0) {
            return 0;
        }
    }
    result = Door_CheckOpen(id);
    if (result != 0) {
        return 1;
    }
    switch (*useType) {
    case 3:
        if (items[id].use.restore_hp != 0 && player->hp < player->hp_max) {
            result |= 1;
        }
        if (items[id].use.restore_mp != 0 && player->mp < player->mp_max) {
            result |= 2;
        }
        if (items[id].use.use_flags.f.b1 && activeStatus(0)) {
            result |= 4;
        }
        if (items[id].use.use_flags.f.b2 && activeStatus(1)) {
            result |= 4;
        }
        if (items[id].use.use_flags.f.b3 && activeStatus(2)) {
            result |= 4;
        }
        if (items[id].use.use_flags.f.b4 && activeStatus(4)) {
            result |= 4;
        }
        if (items[id].use.use_flags.f.b5 && activeStatus(3)) {
            result |= 4;
        }
        if (items[id].use.use_flags.f.b6 && activeStatus(5)) {
            result |= 4;
        }
        if (result == 0) {
            Msg_ShowById(200);
            return 1;
        }
        player->hp += (s16)items[id].use.restore_hp;
        player->mp += (s16)items[id].use.restore_mp;
        if (player->hp < 0) {
            player->hp = 0;
        }
        if (player->hp_max < player->hp) {
            player->hp = player->hp_max;
        }
        if (player->mp < 0) {
            player->mp = 0;
        }
        if (player->mp_max < player->mp) {
            player->mp = player->mp_max;
        }
        if (items[id].use.use_flags.f.b1) {
            clearStatus(0);
        }
        if (items[id].use.use_flags.f.b2) {
            clearStatus(1);
        }
        if (items[id].use.use_flags.f.b3) {
            clearStatus(2);
        }
        if (items[id].use.use_flags.f.b4) {
            clearStatus(4);
        }
        if (items[id].use.use_flags.f.b5) {
            clearStatus(3);
        }
        if (items[id].use.use_flags.f.b6) {
            clearStatus(5);
        }
        Inventory_ChangeCount(id, -1, 0);
        Msg_Close();
        Snd_PlaySe(0x13C, 0x7F);
        for (i = 0; i < 3; i++) {
            if (result & (1 << i)) {
                Sfx_Spawn(i + 0x1EA, 0, 1, 0);
            }
        }
        return 1;
    case 4:
        if (items[id].use.use_flags.f.b7) {
            player->buffs[0] = 900;
        }
        statusFlags = &items[id].use.buff_flags;
        if (statusFlags->f.b0) {
            player->buffs[1] = 900;
        }
        if (statusFlags->f.b1) {
            player->buffs[2] = 900;
        }
        if (statusFlags->f.b2) {
            player->buffs[3] = 900;
        }
        if (statusFlags->f.b3) {
            player->buffs[4] = 900;
        }
        if (statusFlags->f.b4) {
            player->buffs[5] = 900;
        }
        Inventory_ChangeCount(id, -1, 0);
        Msg_Close();
        Snd_PlaySe(0x140, 0x7F);
        (s32) Sfx_Spawn(0x1ED, 0, 1, 0);
        return 1;
    case 2:
        for (i = 0, slot = (u8 *)player; i <= 6; i++, slot += sizeof(s16)) {
            itemId = *(s16 *)(slot + 0x80);
            if (itemId == -1) {
                continue;
            }
            if (i == 1 && isTwoHanded(&items[itemId])) {
                continue;
            }
            equipped = &items[itemId];
            if (equipped->category == 1) {
                if (player->inventory[itemId].durability < equipped->max_durability) {
                    result = 1;
                }
            } else if (equipped->category == 2) {
                if (player->inventory[itemId].durability < equipped->max_durability) {
                    result = 1;
                }
            }
        }
        if (result == 0) {
            Msg_ShowById(200);
            return 1;
        }
        for (i = 0; i <= 6; i++) {
            itemId = player->equip[i];
            if (itemId == -1) {
                continue;
            }
            if (i == 1 && isTwoHanded(&items[itemId])) {
                continue;
            }
            e = &items[itemId];
            if (e->category == 1) {
                refill = items[itemId].max_durability * 50;
                refillEquipment(player, items, itemId, refill);
            } else if (e->category == 2) {
                refill = items[itemId].max_durability * 50;
                refillEquipment(player, items, itemId, refill);
            }
        }
        Inventory_ChangeCount(id, -1, 0);
        Msg_Close();
        Snd_PlaySe(0x13C, 0x7F);
        (s32) Sfx_Spawn(0x1EE, 0, 1, 0);
        return 1;
    }
    Msg_ShowById(200);
    return result;
}
