#include "m2c.h"
#include "game/item.h"
#include "game/player.h"
#include "sdk/stdlib.h"

typedef struct {
    u8 hp;
    u8 rem;
    u8 c;
    u8 pad1;
} Byte4a;

typedef struct {
    s16 h0;
    u8 pad[0x7E];
    s16 h80[2];
    s16 h84;
    s16 h86;
    s16 h88;
    s16 h8A;
    s16 h8C;
    u8 pad2[0x12];
    Byte4a t[1];
} X_Equip_WearRing;

typedef struct {
    s16 h0;
    u8 pad[0x7E];
    s16 h80[10];
    u8 pad2[0x0C];
    Byte4a t[1];
} X_Equip_WearActiveWeapon;

typedef struct {
    s16 h0;
    u8 pad[0x7E];
    s16 h80[2];
    s16 h84;
    s16 h86;
    s16 h88;
    s16 h8A;
    s16 h8C;
    u8 pad8E[6];
    u8 x94;
    u8 pad95[0xB];
    Byte4a t[1];
} X_Equip_DamageOnHit;

typedef struct {
    s16 h0;
    u8 pad[0x7E];
    s16 h80[2];
    s16 h84;
    s16 h86;
    s16 h88;
    s16 h8A;
    u8 pad2[0x14];
    Byte4a t[1];
} X_Equip_DamageArmor;

typedef struct {
    u8 pad[0xA];
    u16 a;
    u8 pad2[0x32];
    u8 div;
    u8 pad3[0x90 - 0x3F];
} S_Equip_AddWear;

typedef struct {
    u8 pad[0xA0];
    Byte4a t[1];
} X_Equip_AddWear;

typedef struct {
    char p[4];
} E;

typedef struct {
    char pad[0x80];
    s16 idx[10];
    char p94[0xC];
    E e[1];
} T_Equip_GetSlotEntry;

typedef struct {
    char pad[0x80];
    s16 v[10];
} T_Equip_GetSlotItem;

s32 Equip_AddWear(s16 id, s32 arg1);
X_Equip_WearRing *PlayerData_Get(void);
ItemDefinition *Item_GetTable(void);
void Player_RecalcStats(s32);
s32 Snd_PlaySe(s32, s8);

static inline Byte4a *getT_Equip_WearRing(s32 i) {
    X_Equip_WearRing *x = PlayerData_Get();

    if (i >= 0 && i < 10 && x->h80[i] != -1) {
        return &x->t[x->h80[i]];
    }
    return 0;
}

void Equip_WearRing(u32 a0) {
    ItemDefinition *s;
    s32 n;
    s32 i;
    Byte4a *t;

    s = Item_GetTable();
    n = PlayerData_Get()->h8C;
    if (n > 0) {
        if (Equip_AddWear(n, (1.0f - 0.0007f * u2f(a0)) * u2f(s[n].x3F))) {
            Snd_PlaySe(0x141, 0x7F);
        }
        for (i = 0; i <= 6; i++) {
            t = getT_Equip_WearRing(i);
            if (t && t->hp <= 0) {
                Equip_Assign(PlayerData_Get()->h80, i, -1);
                Player_RecalcStats(3);
            }
        }
    }
}

static inline s16 slot(s32 i) {
    X_Equip_WearActiveWeapon *x = PlayerData_Get();

    if (i >= 0 && i < 10) {
        return x->h80[i];
    }
    return -1;
}

static inline Byte4a *getT_Equip_WearActiveWeapon(s32 i) {
    X_Equip_WearActiveWeapon *x = PlayerData_Get();

    if (i >= 0 && i < 10 && x->h80[i] != -1) {
        return &x->t[x->h80[i]];
    }
    return 0;
}

void Equip_WearActiveWeapon(void) {
    s32 i;
    Byte4a *t;

    if (Equip_AddWear(slot(((u8 *)PlayerData_Get())[0x94] & 1), 1)) {
        Snd_PlaySe(0x141, 0x7F);
    }
    for (i = 0; i <= 6; i++) {
        t = getT_Equip_WearActiveWeapon(i);
        if (t && t->hp <= 0) {
            Equip_Assign(PlayerData_Get()->h80, i, -1);
            Player_RecalcStats(3);
        }
    }
}

static inline Byte4a *getT_Equip_DamageOnHit(s32 i) {
    X_Equip_DamageOnHit *x = PlayerData_Get();

    if (i >= 0 && i < 10 && x->h80[i] != -1) {
        return &x->t[x->h80[i]];
    }
    return 0;
}

static inline s16 getH(s32 i) {
    X_Equip_DamageOnHit *x = PlayerData_Get();

    if (i >= 0 && i < 10) {
        return x->h80[i];
    }
    return -1;
}

void Equip_DamageOnHit(s32 a0, s32 a1) {
    X_Equip_DamageOnHit *x;
    s32 k;
    s32 i;
    Byte4a *t;

    x = PlayerData_Get();
    if (a1 == 1) {
        k = 1;
    } else if (a1 == 0) {
        k = 2;
    } else {
        k = 4;
    }
    a0 *= k;
    if (Equip_AddWear(getH(x->x94 & 1), a0)) {
        Snd_PlaySe(0x141, 0x7F);
    }
    for (i = 0; i <= 6; i++) {
        t = getT_Equip_DamageOnHit(i);
        if (t && t->hp <= 0) {
            Equip_Assign(PlayerData_Get()->h80, i, -1);
            Player_RecalcStats(3);
        }
    }
}

static inline Byte4a *getT_Equip_DamageArmor(s32 i) {
    X_Equip_DamageArmor *x = PlayerData_Get();

    if (i >= 0 && i < 10 && x->h80[i] != -1) {
        return &x->t[x->h80[i]];
    }
    return 0;
}

void Equip_DamageArmor(s32 a0, u32 a1, s32 a2, s32 a3) {
    X_Equip_DamageArmor *x;
    s32 hit;
    s32 m;
    s32 k;
    s32 v;
    s32 i;
    Byte4a *t;

    x = PlayerData_Get();
    hit = 0;
    if (a3 == 4) {
        a3 = rand() % 4;
    }
    if (a0 * 100 / x->h0 >= 5) {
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
    if (Equip_AddWear(PlayerData_Get()->h84, v)) {
        hit = 1;
    }
    if (a3 == 0) {
        v = a1 * 0.01f + m * 3 * k;
    } else {
        v = a1 * 0.01f + m * k;
    }
    if (Equip_AddWear(PlayerData_Get()->h86, v)) {
        hit = 1;
    }
    if (a3 == 2) {
        v = a1 * 0.01f + m * 3 * k;
    } else {
        v = a1 * 0.01f + m * k;
    }
    if (Equip_AddWear(PlayerData_Get()->h88, v)) {
        hit = 1;
    }
    if (a3 == 1) {
        v = a1 * 0.01f + m * 3 * k;
    } else {
        v = a1 * 0.01f + m * k;
    }
    if (Equip_AddWear(PlayerData_Get()->h8A, v)) {
        hit = 1;
    }
    for (i = 0; i <= 6; i++) {
        t = getT_Equip_DamageArmor(i);
        if (t && t->hp <= 0) {
            Equip_Assign(PlayerData_Get()->h80, i, -1);
            Player_RecalcStats(3);
        }
    }
    if (hit) {
        Snd_PlaySe(0x141, 0x7F);
    }
}

s32 Equip_AddWear(s16 id, s32 arg1) {
    X_Equip_AddWear *x;
    S_Equip_AddWear *s;
    s32 sum;
    s32 d;
    s32 q;

    x = PlayerData_Get();
    s = Item_GetTable();
    if (id < 0 || id >= 0x400) {
        return 0;
    }
    if (s[id].a == 0) {
        return 0;
    }
    if (x->t[id].c <= 0) {
        return 0;
    }
    d = s[id].div;
    sum = x->t[id].rem + arg1;
    if (d <= 0) {
        d = 1;
    }
    q = sum / d;
    if (x->t[id].hp >= q) {
        x->t[id].hp -= q;
    } else {
        x->t[id].hp = 0;
    }
    x->t[id].rem = sum % d;
    return (u8)!x->t[id].hp;
}

u8 *Equip_GetSlotEntry(s32 i) {
    T_Equip_GetSlotEntry *t = PlayerData_Get();

    if (i >= 0 && i < 10) {
        s16 k = t->idx[i];

        if (k != -1) {
            return &t->e[k];
        }
    }
    return NULL;
}

s16 Equip_GetSlotItem(s32 i) {
    T_Equip_GetSlotItem *t = PlayerData_Get();

    if (i >= 0 && i < 10) {
        return t->v[i];
    }
    return -1;
}
