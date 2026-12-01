#include "game/map_object.h"
#include "game/ui.h"
#include "game/player.h"
#include "game/effect.h"

typedef struct {
    u8 pad[0xA];
    u16 category;
    u8 pad0C[0x14];
    u16 x20;
    u16 x22;
    u16 x24;
    Flags8 x26;
    Flags8 x27;
    u8 x28;
    u8 useType;
    u8 pad2A[0x12];
    u8 capacity;
    u8 pad3D[0x53];
} UseItemEntry;

typedef struct {
    u8 a0, a1, a2, a3;
} UseItemSlot;

typedef struct {
    s16 x0, x2, x4, x6;
    u8 pad8[0x28];
    u32 x30[6];
    u8 pad48[8];
    s32 x50[6];
    u8 pad68[8];
    s16 x70[8];
    s16 equipment[8];
    u8 pad90[0x10];
    UseItemSlot inventory[0x400];
} UseItemPlayer;

void *PlayerData_Get(void);
void *Item_GetTable(void);
void Inventory_ChangeCount(s16, s32, s32);
s32 Snd_PlaySe(s32, s8);

static inline s32 isTwoHanded(UseItemEntry *e) {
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

static inline u32 activeStatus(s32 status) {
    UseItemPlayer *p = (UseItemPlayer *)PlayerData_Get();

    if (p->x50[status] == 0 && p->x30[status] != 0) {
        return p->x30[status] >> 24;
    }
    return 0;
}

static inline void clearStatus(s32 status) {
    UseItemPlayer *p = (UseItemPlayer *)PlayerData_Get();

    p->x50[status] = 150;
    p->x30[status] = 0;
}

static inline void refillEquipment(
        UseItemPlayer *player, UseItemEntry *items, s32 itemId, s32 refill) {
    player->inventory[itemId].a0 += (u8)(refill / 100);
    if (refill % 100) {
        player->inventory[itemId].a0++;
    }
    if (items[itemId].capacity < player->inventory[itemId].a0) {
        player->inventory[itemId].a0 = items[itemId].capacity;
    }
    player->inventory[itemId].a1 = 0;
}

s16 Player_UseItem(s16 id) {
    u8 *slot;
    u8 *useType;
    s32 result;
    UseItemPlayer *player;
    UseItemEntry *items;
    Flags8 *useFlags;
    UseItemEntry *e;
    UseItemEntry *equipped;
    s32 i;
    s32 refill;
    s32 itemId;
    Flags8 *statusFlags;

    (s32) Player_GetBodyState();
    player = (UseItemPlayer *)PlayerData_Get();
    items = (UseItemEntry *)(s32)Item_GetTable();
    if (id < 0 || id >= 0x400) {
        return 0;
    }
    if (items[id].category != 0) {
        return 0;
    }
    useFlags = &items[id].x26;
    if (!(useFlags->b & 1)) {
        return 0;
    }
    useType = &items[id].useType;
    if (*useType == 5) {
        if (player->inventory[id].a2 <= 0 && player->inventory[id].a3 <= 0) {
            return 0;
        }
    } else {
        if (player->inventory[id].a2 <= 0) {
            return 0;
        }
    }
    result = Door_CheckOpen(id);
    if (result != 0) {
        return 1;
    }
    switch (*useType) {
    case 3:
        if (items[id].x22 != 0 && player->x4 < player->x0) {
            result |= 1;
        }
        if (items[id].x24 != 0 && player->x6 < player->x2) {
            result |= 2;
        }
        if (items[id].x26.f.b1 && activeStatus(0)) {
            result |= 4;
        }
        if (items[id].x26.f.b2 && activeStatus(1)) {
            result |= 4;
        }
        if (items[id].x26.f.b3 && activeStatus(2)) {
            result |= 4;
        }
        if (items[id].x26.f.b4 && activeStatus(4)) {
            result |= 4;
        }
        if (items[id].x26.f.b5 && activeStatus(3)) {
            result |= 4;
        }
        if (items[id].x26.f.b6 && activeStatus(5)) {
            result |= 4;
        }
        if (result == 0) {
            Msg_ShowById(200);
            return 1;
        }
        player->x4 += (s16)items[id].x22;
        player->x6 += (s16)items[id].x24;
        if (player->x4 < 0) {
            player->x4 = 0;
        }
        if (player->x0 < player->x4) {
            player->x4 = player->x0;
        }
        if (player->x6 < 0) {
            player->x6 = 0;
        }
        if (player->x2 < player->x6) {
            player->x6 = player->x2;
        }
        if (items[id].x26.f.b1) {
            clearStatus(0);
        }
        if (items[id].x26.f.b2) {
            clearStatus(1);
        }
        if (items[id].x26.f.b3) {
            clearStatus(2);
        }
        if (items[id].x26.f.b4) {
            clearStatus(4);
        }
        if (items[id].x26.f.b5) {
            clearStatus(3);
        }
        if (items[id].x26.f.b6) {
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
        if (items[id].x26.f.b7) {
            player->x70[0] = 900;
        }
        statusFlags = &items[id].x27;
        if (statusFlags->f.b0) {
            player->x70[1] = 900;
        }
        if (statusFlags->f.b1) {
            player->x70[2] = 900;
        }
        if (statusFlags->f.b2) {
            player->x70[3] = 900;
        }
        if (statusFlags->f.b3) {
            player->x70[4] = 900;
        }
        if (statusFlags->f.b4) {
            player->x70[5] = 900;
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
                if (player->inventory[itemId].a0 < equipped->capacity) {
                    result = 1;
                }
            } else if (equipped->category == 2) {
                if (player->inventory[itemId].a0 < equipped->capacity) {
                    result = 1;
                }
            }
        }
        if (result == 0) {
            Msg_ShowById(200);
            return 1;
        }
        for (i = 0; i <= 6; i++) {
            itemId = player->equipment[i];
            if (itemId == -1) {
                continue;
            }
            if (i == 1 && isTwoHanded(&items[itemId])) {
                continue;
            }
            e = &items[itemId];
            if (e->category == 1) {
                refill = items[itemId].capacity * 50;
                refillEquipment(player, items, itemId, refill);
            } else if (e->category == 2) {
                refill = items[itemId].capacity * 50;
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
