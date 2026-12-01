#include "game/input.h"
#include "game/player.h"

typedef union {
    u64 d;
    u32 w[2];
} T;

void *PlayerData_Get(void);
void Snd_PlaySe(s32, s32);

extern T player_status_sdata_00201E30;
extern u32 game_main_sbss_00201E94;

void Player_UpdateStatusEffects(void) {
    T t;
    s8 *s0;
    s8 *p;
    u32 v;
    s8 a;
    s16 *q;
    s32 n;
    s32 m;
    s32 vol;

    s0 = (s8 *)Player_GetBodyState();
    t = player_status_sdata_00201E30;
    if (s0 != 0) {
        p = PlayerData_Get();
        if (*(s32 *)(p + 0x58) == 0 && *(u32 *)(p + 0x38) != 0) {
            v = *(u32 *)(p + 0x38) >> 24;
        } else {
            v = 0;
        }
        if (v != 0 && game_main_sbss_00201E94 % t.w[v - 1] == 0) {
            Player_PlayStatusSe(2);
        }
        a = s0[0x420];
        if (a != -1) {
            if (game_main_sbss_00201E94 % t.w[s0[0x421] - 1] == 0) {
                Player_PlayStatusSe(a);
            }
        }
        q = *(s16 **)(s0 + 0x390);
        n = 0.3f * q[0];
        if (n == 0) {
            n = 1;
        }
        m = q[2];
        if (m <= n) {
            vol = 0x7F - (m << 6) / n;
            if (game_main_sbss_00201E94 % (m * 10 / n + 20) == 0) {
                Snd_PlaySe(300, vol);
                Vibe_StartA(0.8f, 1.0f, 0.0f, 0.2f, 2.0f);
            }
        }
    }
}
