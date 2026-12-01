#include "game/item.h"
#include "m2c.h"
#include "game/player.h"
#include "sdk/string.h"
#include "game/core.h"
#include "game/ui.h"

extern u32 game_main_sbss_00201E94;
extern u8 D_00222A54[];

s32 Rand_Next(void);
s32 Snd_PlaySe(s32, s8);

s32 Player_GetEquipEffect(s32 a0, u8 *out, s32 a2, s32 a3) {
    PlayerData *p = PlayerData_Get();
    ItemDefinition *base = Item_GetTable();
    s16 idx;
    s16 *slots;
    s32 found;
    u8 val;
    s32 i, j;

    found = 0;
    val = a3 ? 0 : 0xFF;
    slots = p->equip;
    if (a2) {
        idx = slots[p->flags.b & 1];
        if (idx > 0) {
            for (j = 0; j < 2; j++) {
                if ((u8)a0 == base[idx].effect_id[j]) {
                    if (a3) {
                        val = (base[idx].effect_value[j] < val) ? val : base[idx].effect_value[j];
                    } else {
                        val = (val < base[idx].effect_value[j]) ? val : base[idx].effect_value[j];
                    }
                    found = 1;
                }
            }
        }
        if (out) {
            *out = val;
        }
        return found;
    }
    for (i = 0; i < 2; i++) {
        idx = slots[i];
        if (idx > 0) {
            for (j = 0; j < 2; j++) {
                if ((u8)a0 == base[idx].effect_id[j]) {
                    if (a3) {
                        val = (base[idx].effect_value[j] < val) ? val : base[idx].effect_value[j];
                    } else {
                        val = (val < base[idx].effect_value[j]) ? val : base[idx].effect_value[j];
                    }
                    found = 1;
                }
            }
        }
    }
    for (i = 2; i < 9; i++) {
        idx = slots[i];
        if (idx > 0) {
            for (j = 0; j < 2; j++) {
                if ((u8)a0 == base[idx].effect_id[j]) {
                    if (a3) {
                        val = (base[idx].effect_value[j] < val) ? val : base[idx].effect_value[j];
                    } else {
                        val = (val < base[idx].effect_value[j]) ? val : base[idx].effect_value[j];
                    }
                    found = 1;
                }
            }
        }
    }
    if (out) {
        *out = val;
    }
    return found;
}

void Player_UpdateEquipEffects(void) {
    u8 c;
    PlayerData *p;

    if (Player_GetEquipEffect(8, &c, 0, 0) && c && game_main_sbss_00201E94 % c == 0) {
        Player_AddHp(1);
    }
    if (Player_GetEquipEffect(9, &c, 0, 0) && c && game_main_sbss_00201E94 % c == 0) {
        Player_AddHp(-1);
    }
    if (Player_GetEquipEffect(0xB, &c, 0, 0) && c && game_main_sbss_00201E94 % c == 0) {
        p = PlayerData_Get();
        p->mp++;
        if (p->mp < 0) {
            p->mp = 0;
        }
        if (p->mp_max < p->mp) {
            p->mp = p->mp_max;
        }
    }
    if (Player_GetEquipEffect(0xC, &c, 0, 0) && c && game_main_sbss_00201E94 % c == 0) {
        p = PlayerData_Get();
        p->mp--;
        if (p->mp < 0) {
            p->mp = 0;
        }
        if (p->mp_max < p->mp) {
            p->mp = p->mp_max;
        }
    }
    if (Player_GetEquipEffect(1, NULL, 0, 1)) {
        Player_AddStatus(0, 1, 0);
    }
    if (Player_GetEquipEffect(2, NULL, 0, 1)) {
        Player_AddStatus(1, 1, 0);
    }
    if (Player_GetEquipEffect(3, NULL, 0, 1)) {
        Player_AddStatus(2, 1, 0);
    }
    if (Player_GetEquipEffect(4, NULL, 0, 1)) {
        Player_AddStatus(4, 1, 0);
    }
    if (Player_GetEquipEffect(5, NULL, 0, 1)) {
        Player_AddStatus(3, 1, 0);
    }
    if (Player_GetEquipEffect(6, NULL, 0, 1)) {
        Player_AddStatus(5, 1, 0);
    }
}

static inline u32 lvl(s32 k) {
    PlayerData *b = PlayerData_Get();

    if (b->immunity[k] == 0 && b->status[k] != 0) {
        return b->status[k] >> 24;
    }
    return 0;
}

static inline s32 hpState_Player_GetWorstStatus(void) {
    ActorCtl *c = Player_GetBodyState();
    u16 hp;
    u16 max;

    if (c == NULL) {
        return 0;
    }
    hp = c->weight_limit;
    max = c->weight;
    if (hp < max) {
        if (!(100.0f * (f32)(max - hp) / (f32)(u32)hp < 10.0f)) {
            return 2;
        }
        return 1;
    }
    return 0;
}

s32 Player_GetWorstStatus(s8 *out, s8 *lv) {
    if (out == NULL || lv == NULL) {
        return 0;
    }
    *lv = lvl(1);
    if (*lv >= 2) {
        *out = 1;
        return 1;
    }
    *lv = lvl(0);
    if (*lv >= 2) {
        *out = 0;
        return 1;
    }
    *lv = lvl(4);
    if (*lv >= 2) {
        *out = 4;
        return 1;
    }
    *lv = lvl(5);
    if (*lv >= 2) {
        *out = 5;
        return 1;
    }
    *lv = lvl(3);
    if (*lv >= 2) {
        *out = 3;
        return 1;
    }
    if (!(D_00222A54[0] & 1)) {
        *lv = hpState_Player_GetWorstStatus();
        if (*lv >= 2) {
            *out = 7;
            return 1;
        }
    }
    *lv = lvl(1);
    if (*lv > 0) {
        *out = 1;
        return 1;
    }
    *lv = lvl(0);
    if (*lv > 0) {
        *out = 0;
        return 1;
    }
    *lv = lvl(4);
    if (*lv > 0) {
        *out = 4;
        return 1;
    }
    *lv = lvl(5);
    if (*lv > 0) {
        *out = 5;
        return 1;
    }
    *lv = lvl(3);
    if (*lv > 0) {
        *out = 3;
        return 1;
    }
    if (!(D_00222A54[0] & 1)) {
        *lv = hpState_Player_GetWorstStatus();
        if (*lv > 0) {
            *out = 7;
            return 1;
        }
    }
    return 0;
}

s32 Player_GetOverweightStage(void) {
    ActorCtl *p = Player_GetBodyState();
    u16 a, b;

    if (p == NULL) {
        return 0;
    }
    a = p->weight_limit;
    b = p->weight;
    if (a < b) {
        if (100.0f * (s32)(b - a) / u2f(a) >= 10.0f) {
            return 2;
        }
        return 1;
    }
    return 0;
}

static inline u32 lvlA(void) {
    PlayerData *b = PlayerData_Get();

    if (b->immunity[0] == 0 && b->status[0] != 0) {
        return b->status[0] >> 24;
    }
    return 0;
}

static inline u32 lvlB(void) {
    PlayerData *b = PlayerData_Get();

    if (b->immunity[4] == 0 && b->status[4] != 0) {
        return b->status[4] >> 24;
    }
    return 0;
}

static inline s32 hpState_Player_UpdateStatusDamage(void) {
    ActorCtl *c = Player_GetBodyState();
    u16 hp;
    u16 max;

    if (c == NULL) {
        return 0;
    }
    hp = c->weight_limit;
    max = c->weight;
    if (hp < max) {
        if (!(100.0f * (f32)(max - hp) / (f32)(u32)hp < 10.0f)) {
            return 2;
        }
        return 1;
    }
    return 0;
}

void Player_UpdateStatusDamage(void) {
    ActorCtl *r;
    s16 n;
    s16 d;
    PlayerData *b;

    r = Player_GetBodyState();
    n = 0;
    d = 0;
    if (game_main_sbss_00201E94 % 30 == 0 && r != NULL) {
        switch (lvlA()) {
        case 1:
            n = 3;
            break;
        case 2:
            n = 6;
            break;
        }
        if ((s32)lvlB() >= 2) {
            n = (n <= 0) ? 1 : n;
            d = 1;
        }
        if (!(D_00222A54[0] & 1)) {
            switch (hpState_Player_UpdateStatusDamage()) {
            case 2:
                n = (n < 5) ? 5 : n;
                break;
            }
        }
        Player_AddHp(-n);
        b = PlayerData_Get();
        b->mp += (s16)-d;
        if (b->mp < 0) {
            b->mp = 0;
        }
        if (b->mp_max < b->mp) {
            b->mp = b->mp_max;
        }
    }
}

s32 PlayerData_GetStatusLevel(s32 x) {
    PlayerData *p = PlayerData_Get();

    if (x < 0 || x >= 7) {
        return 0;
    }
    if (p->immunity[x] == 0 && p->status[x] != 0) {
        return p->status[x] >> 24;
    }
    return 0;
}

void PlayerData_ClearStatus(s32 i) {
    PlayerData *t = PlayerData_Get();

    if (i < 0 || i >= 7) {
        return;
    }
    t->immunity[i] = 150;
    t->status[i] = 0;
}

void PlayerData_TickStatus(void) {
    PlayerData *b = PlayerData_Get();
    u32 *t;
    s32 *c;
    u32 i;
    s32 *p;
    u32 j;
    u32 n;
    u32 w;

    c = b->immunity;
    t = b->status;
    i = 0;
    p = c;
    do {
        if (*p != 0) {
            *p = *p - 1;
        }
        i++;
        p++;
    } while (i < 7);
    j = 0;
    do {
        n = *t & 0xFFFFFF;
        w = *t >> 24;
        if (n != 0) {
            n--;
            *t = n | (w << 24);
            if (n == 0) {
                *c = 150;
                *t = 0;
            }
        }
        j++;
        t++;
        c++;
    } while (j < 7);
}

void Player_ApplyEquipVisualA(ActorCtl *arg0) {
    u16 *q;
    PlayerData *a;
    ItemDefinition *b;
    ItemDefinition *e;
    s16 idx;
    s16 t;
    u16 v;
    f32 x, y, z;

    q = arg0->stats;
    a = PlayerData_Get();
    b = Item_GetTable();
    idx = a->equip[6];
    if (idx != -1) {
        e = &b[idx];
        if (arg0->magic_gauge < arg0->magic_gauge_max && arg0->unk_374 <= 0.0f) {
            if (arg0->magic_gauge_timer >
                    (s32)(30.0f * (0.03f * (f32)e->armour_ex.mp_cost -
                                          0.00003f * (f32)(q[5] * e->armour_ex.mp_cost)))) {
                arg0->magic_gauge++;
                arg0->magic_gauge_timer = 0;
            }
            arg0->magic_gauge_timer++;
        }
    }
}

/* MATCH only with MWCC=mwcps2-3.0b38-030307 (b52 emits addiu at the switch range check) */
static inline s32 cls_Player_ApplyEquipVisualB(s32 x) {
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

void Player_ApplyEquipVisualB(ActorCtl *a0) {
    u16 *q = a0->stats;
    PlayerData *v;
    ItemDefinition *t;
    s32 idx;
    u16 h;

    v = PlayerData_Get();
    t = Item_GetTable();
    if (cls_Player_ApplyEquipVisualB(a0->unk_39C) == 0) {
        idx = v->equip[v->flags.b & 1];
        if (idx == -1 || idx == 0) {
            h = (u16)3;
        } else {
            h = t[idx].weight;
        }
        if (a0->attack_gauge < a0->attack_gauge_max) {
            if (a0->attack_gauge_timer >
                    (s32)((0.3f + 0.05f * h - 0.00004f * (q[3] * (u16)h)) * 30.0f)) {
                a0->attack_gauge++;
                a0->attack_gauge_timer = 0;
            }
            a0->attack_gauge_timer++;
        }
    }
}

void Player_UpdateEquipModelA(ActorCtl *arg0, s32 arg1) {
    u16 *q;
    PlayerData *a;
    ItemDefinition *b;
    ItemDefinition *e;
    s16 idx;
    u16 v;

    q = arg0->stats;
    a = PlayerData_Get();
    b = Item_GetTable();
    idx = a->equip[6];
    if (idx == -1) {
        arg0->magic_gauge_timer = 0;
        arg0->magic_gauge_max = 0;
        arg0->magic_gauge = 0;
        return;
    }
    e = &b[idx];
    if (e->armour_ex.spell == 0) {
        arg0->magic_gauge_timer = 0;
        arg0->magic_gauge_max = 0;
        arg0->magic_gauge = 0;
        return;
    }
    v = e->armour_ex.mp_cost;
    if (v >= 100) {
        arg0->magic_gauge_max = 1;
    } else if (v >= 50) {
        arg0->magic_gauge_max = 2;
    } else {
        arg0->magic_gauge_max = 3;
    }
    arg0->magic_gauge_max += (s8)(q[7] / 300);
    if (arg0->magic_gauge_max > 6) {
        arg0->magic_gauge_max = 6;
    }
    if (arg1) {
        arg0->magic_gauge_timer = 0;
        arg0->magic_gauge = 0;
        return;
    }
    if (arg0->magic_gauge < 0) {
        arg0->magic_gauge = 0;
    }
    if (arg0->magic_gauge_max < arg0->magic_gauge) {
        arg0->magic_gauge = arg0->magic_gauge_max;
    }
}

/* MATCH only with MWCC=mwcps2-3.0b38-030307 (b52 emits addiu at the switch range check) */
static inline s32 cls_Player_UpdateEquipModel(s32 x) {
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

void Player_UpdateEquipModel(ActorCtl *a0, s32 a1) {
    u16 *q = a0->stats;
    PlayerData *v;
    ItemDefinition *t;
    ItemDefinition *e;
    s32 idx;
    s32 m;
    u16 h;
    InventoryEntry c;

    v = PlayerData_Get();
    t = Item_GetTable();
    if (a1) {
        a0->attack_gauge_timer = 0;
    }
    idx = (v->flags.b & 1) ? v->equip[1] : v->equip[0];
    if (idx == -1 || idx == 0) {
        a0->attack_gauge_max = 1;
        if (a1) {
            a0->attack_gauge = 0;
        } else {
            if (a0->attack_gauge < 0) {
                a0->attack_gauge = 0;
            }
            if (a0->attack_gauge_max < a0->attack_gauge) {
                a0->attack_gauge = a0->attack_gauge_max;
            }
        }
        return;
    }
    e = &t[idx];
    c = v->inventory[idx];
    m = cls_Player_UpdateEquipModel(e->type);
    switch (m) {
    case 0:
        h = e->weight;
        if (h >= 30) {
            a0->attack_gauge_max = 1;
        } else if (h >= 15) {
            a0->attack_gauge_max = 2;
        } else {
            a0->attack_gauge_max = 3;
        }
        a0->attack_gauge_max += (s8)(q[1] / 300);
        if (a0->attack_gauge_max > 6) {
            a0->attack_gauge_max = 6;
        }
        if (a1) {
            a0->attack_gauge = 0;
        } else {
            if (a0->attack_gauge < 0) {
                a0->attack_gauge = 0;
            }
            if (a0->attack_gauge_max < a0->attack_gauge) {
                a0->attack_gauge = a0->attack_gauge_max;
            }
        }
        break;
    case 1:
        a0->attack_gauge_max = e->magazine_size;
        a0->attack_gauge = c.rounds;
        break;
    case 2:
        a0->attack_gauge_max = e->magazine_size;
        a0->attack_gauge = 0;
        break;
    }
}

void Player_RefreshEquipModel(s32 arg0) {
    ActorCtl *c;

    c = Player_GetBodyState();
    if (c != NULL) {
        Player_UpdateEquipModel(c, arg0);
        Player_UpdateEquipModelA(c, arg0);
    }
}

void Player_AddHp(s32 d) {
    PlayerData *s;
    ActorCtl *o;

    s = PlayerData_Get();
    o = Player_GetBodyState();
    if (o && s->hp > 0 && !Game_GetBusy()) {
        s->hp += (s16)d;
        if (s->hp < 0) {
            s->hp = 0;
        }
        if (s->hp_max < s->hp) {
            s->hp = s->hp_max;
        }
        if (s->hp <= 0) {
            Menu_SetSubMode(0);
            Snd_PlaySe((u32)Rand_Next() % 3 + 0x128, 0x7F);
            o->unk_41E = 0;
            o->unk_3A2.f.b4 = 1;
        }
    }
}

void PlayerData_TickBuffs(void) {
    PlayerData *t = PlayerData_Get();
    s32 i;

    for (i = 0; i < 6; i++) {
        if (t->buffs[i]) {
            t->buffs[i]--;
        }
    }
}

void Player_CalcAttack(Attack *p, u32 *a1, s32 a2) {
    PlayerData *b;
    ActorCtl *c;
    InventoryEntry buf[10];
    s32 i;

    b = PlayerData_Get();
    c = Player_GetBodyState();
    if (c == NULL) {
        return;
    }
    memset(buf, 0, 0x28);
    for (i = 0; i < 10; i++) {
        if (b->equip[i] != -1) {
            buf[i] = b->inventory[b->equip[i]];
        }
    }
    Stats_CalcAttack(&p->hit, a1, c->stats, b->equip, buf, b->flags.b & 1, a2);
    for (i = 0; i < 6; i++) {
        if (b->buffs[i]) {
            p->hit.damage[i] += (u16)(0.5f * u2f(p->hit.damage[i]));
            if ((s16)p->hit.damage[i] < 0) {
                p->hit.damage[i] = 0;
            }
            if ((s16)p->hit.damage[i] > 999) {
                p->hit.damage[i] = 999;
            }
        }
    }
}

static inline s32 getid(s32 i) {
    PlayerData *r = PlayerData_Get();

    if (i >= 0 && i < 10) {
        return r->equip[i];
    }
    return -1;
}

static inline s32 pct(u16 *p, f32 k) {
    return (u32)(k * (f32)(u32)*p);
}

static inline u32 fl(PlayerData *r) {
    if (r->immunity[4] == 0 && r->status[4] != 0) {
        return r->status[4] >> 24;
    }
    return 0;
}

void Player_RecalcStats(s32 hands) {
    PlayerData *s;
    ActorCtl *q;
    PlayerData *r;
    ItemDefinition *tbl;
    s32 i;
    s32 k;
    s32 sum;
    u32 n;
    s32 idx;
    s32 id;
    u16 v;
    u8 c;
    s16 *h;
    InventoryEntry buf[10];

    s = PlayerData_Get();
    q = Player_GetBodyState();
    if (q == NULL) {
        return;
    }
    memset(buf, 0, 0x28);
    for (i = 0; i < 10; i++) {
        k = s->equip[i];
        if (k != -1) {
            buf[i] = s->inventory[k];
        }
    }
    Stats_CalcBase(q->stats, q->resist, s->equip, buf);
    h = s->equip;
    if ((h[2] == 0x84 || h[2] == 0x85) && h[3] == 0xEF && (h[4] == 0x14B || h[4] == 0x14C) &&
            (h[5] == 0x1B0 || h[5] == 0x1B1)) {
        for (i = 0; i < 8; i++) {
            q->stats[i] = *(volatile u16 *)&q->stats[i] + pct(&q->stats[i], 0.1f);
            if ((s16)q->stats[i] < 0) {
                q->stats[i] = 0;
            }
            if ((s16)q->stats[i] > 999) {
                q->stats[i] = 999;
            }
        }
    }
    r = PlayerData_Get();
    if (fl(r)) {
        q->stats[0] >>= 1;
        q->stats[1] >>= 1;
        q->stats[2] >>= 1;
        q->stats[3] >>= 1;
        q->stats[4] >>= 1;
        q->stats[5] >>= 1;
        q->stats[6] >>= 1;
        q->stats[7] >>= 1;
    }
    Stats_CalcDefense(q->attack, q->inflict, q->stats, s->equip, buf, hands);
    for (i = 0; i < 6; i++) {
        if (s->buffs[i] != 0) {
            q->attack[i] = *(volatile u16 *)&q->attack[i] + pct(&q->attack[i], 0.5f);
            if ((s16)q->attack[i] < 0) {
                q->attack[i] = 0;
            }
            if ((s16)q->attack[i] > 999) {
                q->attack[i] = 999;
            }
        }
    }
    q->weight_limit = (u32)(500.0f + 0.04f * u2f((u16)s->hp_max));
    r = PlayerData_Get();
    tbl = Item_GetTable();
    sum = 0;
    for (n = 0; n < 0x400; n++) {
        sum += r->inventory[n].count * tbl[n].weight;
    }
    if (Player_GetEquipEffect(0xF, &c, 0, 1)) {
        sum -= sum * c / 100;
    }
    if (sum < 0) {
        sum = 0;
    }
    if (sum > 999) {
        sum = 999;
    }
    q->weight = sum;
    v = q->stats[0] * 4 + 500 + (q->stats[1] + q->stats[2] + q->stats[3]) * 2;
    if ((s16)v < 0) {
        v = 0;
    }
    if ((s16)v > 9999) {
        v = 9999;
    }
    s->hp_max = v;
    v = q->stats[4] * 4 + 500 + (q->stats[5] + q->stats[6] + q->stats[7]) * 2;
    if ((s16)v < 0) {
        v = 0;
    }
    if ((s16)v > 9999) {
        v = 9999;
    }
    s->mp_max = v;
    if (s->hp < 0) {
        s->hp = 0;
    }
    if (s->hp_max < s->hp) {
        s->hp = s->hp_max;
    }
    if (s->mp < 0) {
        s->mp = 0;
    }
    if (s->mp_max < s->mp) {
        s->mp = s->mp_max;
    }
    id = getid(s->flags.b & 1);
    tbl = Item_GetTable();
    idx = (s16)id;
    q->unk_39C = (idx == -1) ? 0 : tbl[idx].type;
}

void Player_CalcStatsFor(u16 *stats, u32 *resist, u16 *attack, u32 *inflict, s16 *equip,
        InventoryEntry *entries, u32 hands) {
    Stats_CalcBase(stats, resist, equip, entries);
    Stats_CalcDefense(attack, inflict, stats, equip, entries, hands);
}
