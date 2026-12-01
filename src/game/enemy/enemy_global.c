#include "actor.h"
#include "game/data.h"
#include "game/enemy.h"

typedef struct {
    u8 b0 : 3;
    u8 b3 : 1;
    u8 b4 : 4;
} F;

extern F D_00222A53[];

s8 enemy_global_sbss_00201F1C;
s8 enemy_global_sbss_00201F18;

void Enemy_SetGlobalFlagF1C(s32 arg0) {
    enemy_global_sbss_00201F1C = arg0;
}

u8 Enemy_GetGlobalFlagF1C(void) {
    return enemy_global_sbss_00201F1C;
}

void Enemy_SetAiDisabled(s32 arg0) {
    enemy_global_sbss_00201F18 = arg0;
}

u8 Enemy_IsAiDisabled(void) {
    return enemy_global_sbss_00201F18;
}

f32 Enemy_CalcSpeedScale(Actor *a) {
    f32 r;

    if (D_00222A53[0].b3) {
        r = (1.0f - (1.0f - a->def->move.unk_0) * (1.0f - a->unk_5B8[7])) *
            (a->unk_5B8[1] * a->unk_5B8[2]);
    } else {
        r = a->unk_5B8[1] * a->unk_5B8[2];
    }
    if (r > 1.0f) {
        r = 1.0f;
    }
    if (r < 0.0f) {
        r = 0.0f;
    }
    return r;
}

void Enemy_UpdateFade(Actor *o, f32 dt) {
    f32 v;
    f32 t;
    f32 d;

    t = o->unk_5B8[8];
    v = o->unk_5B8[7];
    if (t > dt) {
        t -= dt;
    } else {
        t = 0.0f;
    }
    o->unk_5B8[8] = t;
    if (t > 0.0f) {
        v = 1.0f;
    } else if (o->unk_5B4.f.b6 || o->unk_5B4.f.b7 || !(u8)EnemyScr_Event2020(o)) {
        v += dt / 1.5f;
        if (v > 1.0f) {
            v = 1.0f;
        }
    } else {
        d = o->def->move.fade_time;
        if (d == 0.0f) {
            v = 0.0f;
        } else {
            v -= dt / d;
            if (v < 0.0f) {
                v = 0.0f;
            }
        }
    }
    o->unk_5B8[7] = v;
}
