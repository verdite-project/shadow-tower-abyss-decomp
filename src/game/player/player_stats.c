#include "game/item.h"
#include "game/player.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/ui.h"
#include "game/sound.h"
#include "game/item_id.h"

s32 Player_GetEquipEffect(s32 effect, u8 *out, s32 hand_only, s32 want_max) {
    PlayerData *pd = PlayerData_Get();
    ItemDefinition *items = Item_GetTable();
    s16 item_id;
    s16 *slots;
    s32 found;
    u8 value;
    s32 i, j;

    found = 0;
    value = want_max ? 0 : 0xFF;
    slots = pd->equip;
    if (hand_only) {
        item_id = slots[pd->flags.f.left_hand];
        if (item_id > 0) {
            for (j = 0; j < 2; j++) {
                if ((u8)effect == items[item_id].effect_id[j]) {
                    if (want_max) {
                        value = (items[item_id].effect_value[j] < value)
                                        ? value
                                        : items[item_id].effect_value[j];
                    } else {
                        value = (value < items[item_id].effect_value[j])
                                        ? value
                                        : items[item_id].effect_value[j];
                    }

                    found = 1;
                }
            }
        }

        if (out) {
            *out = value;
        }

        return found;
    }

    for (i = 0; i < 2; i++) {
        item_id = slots[i];
        if (item_id > 0) {
            for (j = 0; j < 2; j++) {
                if ((u8)effect == items[item_id].effect_id[j]) {
                    if (want_max) {
                        value = (items[item_id].effect_value[j] < value)
                                        ? value
                                        : items[item_id].effect_value[j];
                    } else {
                        value = (value < items[item_id].effect_value[j])
                                        ? value
                                        : items[item_id].effect_value[j];
                    }

                    found = 1;
                }
            }
        }
    }

    for (i = 2; i < 9; i++) {
        item_id = slots[i];
        if (item_id > 0) {
            for (j = 0; j < 2; j++) {
                if ((u8)effect == items[item_id].effect_id[j]) {
                    if (want_max) {
                        value = (items[item_id].effect_value[j] < value)
                                        ? value
                                        : items[item_id].effect_value[j];
                    } else {
                        value = (value < items[item_id].effect_value[j])
                                        ? value
                                        : items[item_id].effect_value[j];
                    }

                    found = 1;
                }
            }
        }
    }

    if (out) {
        *out = value;
    }

    return found;
}

void Player_UpdateEquipEffects(void) {
    u8 value;
    PlayerData *pd;

    if (Player_GetEquipEffect(EFFECT_HP_REGEN, &value, 0, 0) && value &&
            frame_counter % value == 0) {
        Player_AddHp(1);
    }

    if (Player_GetEquipEffect(EFFECT_HP_LOSS, &value, 0, 0) && value &&
            frame_counter % value == 0) {
        Player_AddHp(-1);
    }

    if (Player_GetEquipEffect(EFFECT_MP_REGEN, &value, 0, 0) && value &&
            frame_counter % value == 0) {
        pd = PlayerData_Get();
        pd->summary.mp++;
        if (pd->summary.mp < 0) {
            pd->summary.mp = 0;
        }

        if (pd->summary.mp_max < pd->summary.mp) {
            pd->summary.mp = pd->summary.mp_max;
        }
    }

    if (Player_GetEquipEffect(EFFECT_MP_LOSS, &value, 0, 0) && value &&
            frame_counter % value == 0) {
        pd = PlayerData_Get();
        pd->summary.mp--;
        if (pd->summary.mp < 0) {
            pd->summary.mp = 0;
        }

        if (pd->summary.mp_max < pd->summary.mp) {
            pd->summary.mp = pd->summary.mp_max;
        }
    }

    if (Player_GetEquipEffect(EFFECT_SELF_POISON, NULL, 0, 1)) {
        Player_AddStatus(STATUS_POISON, 1, 0);
    }

    if (Player_GetEquipEffect(EFFECT_SELF_PARALYZE, NULL, 0, 1)) {
        Player_AddStatus(STATUS_PARALYZE, 1, 0);
    }

    if (Player_GetEquipEffect(EFFECT_SELF_DARK, NULL, 0, 1)) {
        Player_AddStatus(STATUS_DARK, 1, 0);
    }

    if (Player_GetEquipEffect(EFFECT_SELF_CURSE, NULL, 0, 1)) {
        Player_AddStatus(STATUS_CURSE, 1, 0);
    }

    if (Player_GetEquipEffect(EFFECT_SELF_GRAVITY, NULL, 0, 1)) {
        Player_AddStatus(STATUS_GRAVITY, 1, 0);
    }

    if (Player_GetEquipEffect(EFFECT_SELF_SEAL, NULL, 0, 1)) {
        Player_AddStatus(STATUS_SEAL, 1, 0);
    }
}

static inline s32 Player_OverweightStageInline(void) {
    ActorCtl *ctl = Player_GetCtl();
    u16 limit;
    u16 carried;

    if (ctl == NULL) {
        return 0;
    }

    limit = ctl->weight_limit;
    carried = ctl->weight;
    if (limit < carried) {
        if (!(100.0f * (f32)(carried - limit) / (f32)(u32)limit < 10.0f)) {
            return 2;
        }

        return 1;
    }

    return 0;
}

s32 Player_GetWorstStatus(s8 *status, s8 *level) {
    if (status == NULL || level == NULL) {
        return 0;
    }

    *level = Player_StatusLevelInline(STATUS_PARALYZE);
    if (*level >= 2) {
        *status = 1;

        return 1;
    }

    *level = Player_StatusLevelInline(STATUS_POISON);
    if (*level >= 2) {
        *status = 0;

        return 1;
    }

    *level = Player_StatusLevelInline(STATUS_CURSE);
    if (*level >= 2) {
        *status = 4;

        return 1;
    }

    *level = Player_StatusLevelInline(STATUS_SEAL);
    if (*level >= 2) {
        *status = 5;

        return 1;
    }

    *level = Player_StatusLevelInline(STATUS_GRAVITY);
    if (*level >= 2) {
        *status = 3;

        return 1;
    }

    if (!game_settings.no_overweight) {
        *level = Player_OverweightStageInline();
        if (*level >= 2) {
            *status = 7;

            return 1;
        }
    }

    *level = Player_StatusLevelInline(STATUS_PARALYZE);
    if (*level > 0) {
        *status = 1;

        return 1;
    }

    *level = Player_StatusLevelInline(STATUS_POISON);
    if (*level > 0) {
        *status = 0;

        return 1;
    }

    *level = Player_StatusLevelInline(STATUS_CURSE);
    if (*level > 0) {
        *status = 4;

        return 1;
    }

    *level = Player_StatusLevelInline(STATUS_SEAL);
    if (*level > 0) {
        *status = 5;

        return 1;
    }

    *level = Player_StatusLevelInline(STATUS_GRAVITY);
    if (*level > 0) {
        *status = 3;

        return 1;
    }

    if (!game_settings.no_overweight) {
        *level = Player_OverweightStageInline();
        if (*level > 0) {
            *status = 7;

            return 1;
        }
    }

    return 0;
}

s32 Player_GetOverweightStage(void) {
    ActorCtl *ctl = Player_GetCtl();
    u16 limit, carried;

    if (ctl == NULL) {
        return 0;
    }

    limit = ctl->weight_limit;
    carried = ctl->weight;
    if (limit < carried) {
        if (100.0f * (s32)(carried - limit) / u2f(limit) >= 10.0f) {
            return 2;
        }

        return 1;
    }

    return 0;
}

static inline u32 Player_PoisonLevelInline(void) {
    PlayerData *pd = PlayerData_Get();

    if (pd->immunity[STATUS_POISON] == 0 && pd->status[STATUS_POISON] != 0) {
        return pd->status[STATUS_POISON] >> 24;
    }

    return 0;
}

static inline u32 Player_CurseLevelInline(void) {
    PlayerData *pd = PlayerData_Get();

    if (pd->immunity[STATUS_CURSE] == 0 && pd->status[STATUS_CURSE] != 0) {
        return pd->status[STATUS_CURSE] >> 24;
    }

    return 0;
}

void Player_UpdateStatusDamage(void) {
    ActorCtl *ctl;
    s16 hp_loss;
    s16 mp_loss;
    PlayerData *pd;

    ctl = Player_GetCtl();
    hp_loss = 0;
    mp_loss = 0;
    if (frame_counter % 30 == 0 && ctl != NULL) {
        switch (Player_PoisonLevelInline()) {
        case 1:
            hp_loss = 3;
            break;
        case 2:
            hp_loss = 6;
            break;
        }

        if ((s32)Player_CurseLevelInline() >= 2) {
            hp_loss = (hp_loss <= 0) ? 1 : hp_loss;
            mp_loss = 1;
        }

        if (!game_settings.no_overweight) {
            switch (Player_OverweightStageInline()) {
            case 2:
                hp_loss = (hp_loss < 5) ? 5 : hp_loss;
                break;
            }
        }

        Player_AddHp(-hp_loss);
        pd = PlayerData_Get();
        pd->summary.mp += (s16)-mp_loss;
        if (pd->summary.mp < 0) {
            pd->summary.mp = 0;
        }

        if (pd->summary.mp_max < pd->summary.mp) {
            pd->summary.mp = pd->summary.mp_max;
        }
    }
}

s32 PlayerData_GetStatusLevel(s32 status) {
    PlayerData *pd = PlayerData_Get();

    if (status < 0 || status >= 7) {
        return 0;
    }

    if (pd->immunity[status] == 0 && pd->status[status] != 0) {
        return pd->status[status] >> 24;
    }

    return 0;
}

void PlayerData_ClearStatus(s32 status) {
    PlayerData *pd = PlayerData_Get();

    if (status < 0 || status >= 7) {
        return;
    }

    pd->immunity[status] = 150;
    pd->status[status] = 0;
}

void PlayerData_TickStatus(void) {
    PlayerData *pd = PlayerData_Get();
    u32 *status;
    s32 *immunity;
    u32 i;
    s32 *imm;
    u32 j;
    u32 frames;
    u32 level;

    immunity = pd->immunity;
    status = pd->status;
    i = 0;
    imm = immunity;
    do {
        if (*imm != 0) {
            *imm = *imm - 1;
        }

        i++;
        imm++;
    } while (i < 7);

    j = 0;
    do {
        frames = *status & 0xFFFFFF;
        level = *status >> 24;
        if (frames != 0) {
            frames--;
            *status = frames | (level << 24);
            if (frames == 0) {
                *immunity = 150;
                *status = 0;
            }
        }

        j++;
        status++;
        immunity++;
    } while (j < 7);
}

void Player_FillMagicGauge(ActorCtl *ctl) {
    u16 *stats;
    PlayerData *pd;
    ItemDefinition *items;
    ItemDefinition *ring;
    s16 ring_id;
    s16 unused1;
    u16 unused2;

    stats = ctl->stats;
    pd = PlayerData_Get();
    items = Item_GetTable();
    ring_id = pd->equip[EQUIP_RING];
    if (ring_id != -1) {
        ring = &items[ring_id];
        if (ctl->magic_gauge < ctl->magic_gauge_max && ctl->cast_delay <= 0.0f) {
            if (ctl->magic_gauge_timer >
                    (s32)(30.0f * (0.03f * (f32)ring->armour_ex.mp_cost -
                                          0.00003f * (f32)(stats[STAT_CONCENTRATION] *
                                                             ring->armour_ex.mp_cost)))) {
                ctl->magic_gauge++;
                ctl->magic_gauge_timer = 0;
            }

            ctl->magic_gauge_timer++;
        }
    }
}

/* Needs mwcps2-3.0b38 (config/game_cflags.txt): b52 emits addiu at the switch range check. */
void Player_FillAttackGauge(ActorCtl *ctl) {
    u16 *stats = ctl->stats;
    PlayerData *pd;
    ItemDefinition *items;
    s32 item_id;
    u16 weight;

    pd = PlayerData_Get();
    items = Item_GetTable();
    if (ItemType_GetRangedKindInline(ctl->weapon_type) == WEAPON_RANGED_NONE) {
        item_id = pd->equip[pd->flags.f.left_hand];
        if (item_id == -1 || item_id == 0) {
            weight = (u16)3;
        } else {
            weight = items[item_id].weight;
        }

        if (ctl->attack_gauge < ctl->attack_gauge_max) {
            if (ctl->attack_gauge_timer >
                    (s32)((0.3f + 0.05f * weight -
                                  0.00004f * (stats[STAT_DEXTERITY] * (u16)weight)) *
                            30.0f)) {
                ctl->attack_gauge++;
                ctl->attack_gauge_timer = 0;
            }

            ctl->attack_gauge_timer++;
        }
    }
}

void Player_SetupMagicGauge(ActorCtl *ctl, s32 reset) {
    u16 *stats;
    PlayerData *pd;
    ItemDefinition *items;
    ItemDefinition *ring;
    s16 ring_id;
    u16 mp_cost;

    stats = ctl->stats;
    pd = PlayerData_Get();
    items = Item_GetTable();
    ring_id = pd->equip[EQUIP_RING];
    if (ring_id == -1) {
        ctl->magic_gauge_timer = 0;
        ctl->magic_gauge_max = 0;
        ctl->magic_gauge = 0;

        return;
    }

    ring = &items[ring_id];
    if (ring->armour_ex.spell == 0) {
        ctl->magic_gauge_timer = 0;
        ctl->magic_gauge_max = 0;
        ctl->magic_gauge = 0;

        return;
    }

    mp_cost = ring->armour_ex.mp_cost;
    if (mp_cost >= 100) {
        ctl->magic_gauge_max = 1;
    } else if (mp_cost >= 50) {
        ctl->magic_gauge_max = 2;
    } else {
        ctl->magic_gauge_max = 3;
    }

    ctl->magic_gauge_max += (s8)(stats[STAT_MIND] / 300);
    if (ctl->magic_gauge_max > 6) {
        ctl->magic_gauge_max = 6;
    }

    if (reset) {
        ctl->magic_gauge_timer = 0;
        ctl->magic_gauge = 0;

        return;
    }

    if (ctl->magic_gauge < 0) {
        ctl->magic_gauge = 0;
    }

    if (ctl->magic_gauge_max < ctl->magic_gauge) {
        ctl->magic_gauge = ctl->magic_gauge_max;
    }
}

void Player_SetupAttackGauge(ActorCtl *ctl, s32 reset) {
    u16 *stats = ctl->stats;
    PlayerData *pd;
    ItemDefinition *items;
    ItemDefinition *weapon;
    s32 item_id;
    s32 ranged;
    u16 weight;
    InventoryEntry entry;

    pd = PlayerData_Get();
    items = Item_GetTable();
    if (reset) {
        ctl->attack_gauge_timer = 0;
    }

    item_id = (pd->flags.f.left_hand) ? pd->equip[EQUIP_WEAPON_L] : pd->equip[EQUIP_WEAPON_R];
    if (item_id == -1 || item_id == 0) {
        ctl->attack_gauge_max = 1;
        if (reset) {
            ctl->attack_gauge = 0;
        } else {
            if (ctl->attack_gauge < 0) {
                ctl->attack_gauge = 0;
            }

            if (ctl->attack_gauge_max < ctl->attack_gauge) {
                ctl->attack_gauge = ctl->attack_gauge_max;
            }
        }

        return;
    }

    weapon = &items[item_id];
    entry = pd->inventory[item_id];
    ranged = ItemType_GetRangedKindInline(weapon->type);
    switch (ranged) {
    case WEAPON_RANGED_NONE:
        weight = weapon->weight;
        if (weight >= 30) {
            ctl->attack_gauge_max = 1;
        } else if (weight >= 15) {
            ctl->attack_gauge_max = 2;
        } else {
            ctl->attack_gauge_max = 3;
        }

        ctl->attack_gauge_max += (s8)(stats[STAT_VITALITY] / 300);
        if (ctl->attack_gauge_max > 6) {
            ctl->attack_gauge_max = 6;
        }

        if (reset) {
            ctl->attack_gauge = 0;
        } else {
            if (ctl->attack_gauge < 0) {
                ctl->attack_gauge = 0;
            }

            if (ctl->attack_gauge_max < ctl->attack_gauge) {
                ctl->attack_gauge = ctl->attack_gauge_max;
            }
        }

        break;
    case WEAPON_RANGED_GUN:
        ctl->attack_gauge_max = weapon->magazine_size;
        ctl->attack_gauge = entry.rounds;
        break;
    case WEAPON_RANGED_BOW:
        ctl->attack_gauge_max = weapon->magazine_size;
        ctl->attack_gauge = 0;
        break;
    }
}

void Player_SetupGauges(s32 reset) {
    ActorCtl *ctl;

    ctl = Player_GetCtl();
    if (ctl != NULL) {
        Player_SetupAttackGauge(ctl, reset);
        Player_SetupMagicGauge(ctl, reset);
    }
}

void Player_AddHp(s32 amount) {
    PlayerData *pd;
    ActorCtl *ctl;

    pd = PlayerData_Get();
    ctl = Player_GetCtl();
    if (ctl && pd->summary.hp > 0 && !Game_GetBusy()) {
        pd->summary.hp += (s16)amount;
        if (pd->summary.hp < 0) {
            pd->summary.hp = 0;
        }

        if (pd->summary.hp_max < pd->summary.hp) {
            pd->summary.hp = pd->summary.hp_max;
        }

        if (pd->summary.hp <= 0) {
            Menu_Request(MENU_NONE);
            Snd_PlaySe((u32)Rand_Next() % 3 + SE_PLAYER_DEATH, SE_VOLUME_MAX);
            ctl->death_time = 0;
            ctl->dead = 1;
        }
    }
}

void PlayerData_TickBuffs(void) {
    PlayerData *pd = PlayerData_Get();
    s32 i;

    for (i = 0; i < 6; i++) {
        if (pd->buffs[i]) {
            pd->buffs[i]--;
        }
    }
}

void Player_CalcAttack(Attack *attack, u32 *inflict, s32 attack_kind) {
    PlayerData *pd;
    ActorCtl *ctl;
    InventoryEntry entries[10];
    s32 i;

    pd = PlayerData_Get();
    ctl = Player_GetCtl();
    if (ctl == NULL) {
        return;
    }

    memset(entries, 0, sizeof(entries));
    for (i = 0; i < EQUIP_SLOT_COUNT; i++) {
        if (pd->equip[i] != -1) {
            entries[i] = pd->inventory[pd->equip[i]];
        }
    }

    Stats_CalcAttack(&attack->hit, inflict, ctl->stats, pd->equip, entries, pd->flags.f.left_hand,
            attack_kind);
    for (i = 0; i < 6; i++) {
        if (pd->buffs[i]) {
            attack->hit.damage[i] += (u16)(0.5f * u2f(attack->hit.damage[i]));
            if ((s16)attack->hit.damage[i] < 0) {
                attack->hit.damage[i] = 0;
            }

            if ((s16)attack->hit.damage[i] > STAT_MAX) {
                attack->hit.damage[i] = STAT_MAX;
            }
        }
    }
}

static inline s32 Stats_PercentInline(u16 *value, f32 fraction) {
    return (u32)(fraction * (f32)(u32)*value);
}

static inline u32 Player_CurseLevelInlineB(PlayerData *pd) {
    if (pd->immunity[STATUS_CURSE] == 0 && pd->status[STATUS_CURSE] != 0) {
        return pd->status[STATUS_CURSE] >> 24;
    }

    return 0;
}

void Player_RecalcStats(s32 hands) {
    PlayerData *pd;
    ActorCtl *ctl;
    PlayerData *pd2;
    ItemDefinition *items;
    s32 i;
    s32 item_id;
    s32 weight;
    u32 n;
    s32 idx;
    s32 id;
    u16 max;
    u8 reduction;
    s16 *equip;
    InventoryEntry entries[10];

    pd = PlayerData_Get();
    ctl = Player_GetCtl();
    if (ctl == NULL) {
        return;
    }

    memset(entries, 0, sizeof(entries));
    for (i = 0; i < EQUIP_SLOT_COUNT; i++) {
        item_id = pd->equip[i];
        if (item_id != -1) {
            entries[i] = pd->inventory[item_id];
        }
    }

    Stats_CalcBase(ctl->stats, ctl->resist, pd->equip, entries);
    equip = pd->equip;
    if ((equip[EQUIP_HEAD] == ITEM_IRON_STAR_HELM || equip[EQUIP_HEAD] == ITEM_SILVER_STAR_HELM) &&
            equip[EQUIP_BODY] == ITEM_BLACK_PLATE_CUIRASS &&
            (equip[EQUIP_ARMS] == ITEM_SCARLET_CORD_GAUNTLETS ||
                    equip[EQUIP_ARMS] == ITEM_BLUE_CORD_GAUNTLETS) &&
            (equip[EQUIP_LEGS] == ITEM_SCARLET_CORD_GREAVES ||
                    equip[EQUIP_LEGS] == ITEM_BLUE_CORD_GREAVES)) {
        for (i = 0; i < 8; i++) {
            /* Read through a pointer cast: a plain element read compiles to other code. */
            ctl->stats[i] = *(u16 *)&ctl->stats[i] + Stats_PercentInline(&ctl->stats[i], 0.1f);
            if ((s16)ctl->stats[i] < 0) {
                ctl->stats[i] = 0;
            }

            if ((s16)ctl->stats[i] > STAT_MAX) {
                ctl->stats[i] = STAT_MAX;
            }
        }
    }

    pd2 = PlayerData_Get();
    if (Player_CurseLevelInlineB(pd2)) {
        ctl->stats[0] >>= 1;
        ctl->stats[1] >>= 1;
        ctl->stats[2] >>= 1;
        ctl->stats[3] >>= 1;
        ctl->stats[4] >>= 1;
        ctl->stats[5] >>= 1;
        ctl->stats[6] >>= 1;
        ctl->stats[7] >>= 1;
    }

    Stats_CalcHandsAttack(ctl->attack, ctl->inflict, ctl->stats, pd->equip, entries, hands);
    for (i = 0; i < 6; i++) {
        if (pd->buffs[i] != 0) {
            /* Read through a pointer cast: a plain element read compiles to other code. */
            ctl->attack[i] = *(u16 *)&ctl->attack[i] + Stats_PercentInline(&ctl->attack[i], 0.5f);
            if ((s16)ctl->attack[i] < 0) {
                ctl->attack[i] = 0;
            }

            if ((s16)ctl->attack[i] > STAT_MAX) {
                ctl->attack[i] = STAT_MAX;
            }
        }
    }

    ctl->weight_limit = (u32)(500.0f + 0.04f * u2f((u16)pd->summary.hp_max));
    pd2 = PlayerData_Get();
    items = Item_GetTable();
    weight = 0;
    for (n = 0; n < ITEM_MAX; n++) {
        weight += pd2->inventory[n].count * items[n].weight;
    }

    if (Player_GetEquipEffect(EFFECT_WEIGHT_CUT, &reduction, 0, 1)) {
        weight -= weight * reduction / 100;
    }

    if (weight < 0) {
        weight = 0;
    }

    if (weight > STAT_MAX) {
        weight = STAT_MAX;
    }

    ctl->weight = weight;
    max = ctl->stats[STAT_STAMINA] * 4 + 500 +
          (ctl->stats[STAT_VITALITY] + ctl->stats[STAT_STRENGTH] + ctl->stats[STAT_DEXTERITY]) * 2;
    if ((s16)max < 0) {
        max = 0;
    }

    if ((s16)max > 9999) {
        max = 9999;
    }

    pd->summary.hp_max = max;
    max = ctl->stats[STAT_MAGIC] * 4 + 500 +
          (ctl->stats[STAT_CONCENTRATION] + ctl->stats[STAT_MENTALITY] + ctl->stats[STAT_MIND]) * 2;
    if ((s16)max < 0) {
        max = 0;
    }

    if ((s16)max > 9999) {
        max = 9999;
    }

    pd->summary.mp_max = max;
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

    id = Equip_SlotItemInline(pd->flags.f.left_hand);
    items = Item_GetTable();
    idx = (s16)id;
    ctl->weapon_type = (idx == -1) ? WEAPON_NONE : items[idx].type;
}

void Player_CalcStatsFor(u16 *stats, u32 *resist, u16 *attack, u32 *inflict, s16 *equip,
        InventoryEntry *entries, u32 hands) {
    Stats_CalcBase(stats, resist, equip, entries);
    Stats_CalcHandsAttack(attack, inflict, stats, equip, entries, hands);
}
