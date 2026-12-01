#include "game/input.h"
#include "game/player.h"

void Snd_PlaySe(s32, s32);

extern u32 game_main_sbss_00201E94;

void Player_UpdateStatusEffects(void) {
    StatusSeInterval t;
    ActorCtl *s0;
    PlayerData *p;
    u32 v;
    s8 a;
    PlayerData *q;
    s32 n;
    s32 m;
    s32 vol;

    s0 = Player_GetBodyState();
    t = player_status_sdata_00201E30;
    if (s0 != 0) {
        p = PlayerData_Get();
        if (p->immunity[2] == 0 && p->status[2] != 0) {
            v = p->status[2] >> 24;
        } else {
            v = 0;
        }
        if (v != 0 && game_main_sbss_00201E94 % t.w[v - 1] == 0) {
            Player_PlayStatusSe(2);
        }
        a = s0->worst_status;
        if (a != -1) {
            if (game_main_sbss_00201E94 % t.w[s0->worst_status_level - 1] == 0) {
                Player_PlayStatusSe(a);
            }
        }
        q = s0->status;
        n = 0.3f * q->hp_max;
        if (n == 0) {
            n = 1;
        }
        m = q->hp;
        if (m <= n) {
            vol = 0x7F - (m << 6) / n;
            if (game_main_sbss_00201E94 % (m * 10 / n + 20) == 0) {
                Snd_PlaySe(300, vol);
                Vibe_StartA(0.8f, 1.0f, 0.0f, 0.2f, 2.0f);
            }
        }
    }
}
