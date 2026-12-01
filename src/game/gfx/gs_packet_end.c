#include "game/data.h"
#include "game/effect.h"
#include "game/gfx.h"

extern s32 game_main_bss_002F194C[];

/* .bss, from the top down (CodeWarrior writes it in reverse) */
s32 D_002F1950[0x10];

extern s32 gs_packet_bss_002F1994[];
extern s32 gs_packet_bss_002F19A8[];

void GsPkt_EndLayer(void) {
    s32 d;
    s32 q;

    if (gs_packet_bss_002F1994[0] != 0) {
        GsPkt_CloseChain();
    }
    game_main_bss_002F1948[0]--;
    game_main_bss_002F194C[0] = D_002F1950[game_main_bss_002F1948[0]];
    d = game_main_bss_002F194C[0] - gs_packet_bss_002F19A8[0];
    q = d / 32;
    if ((u32)q < 0x660) {
        gs_packet_sbss_00201F28 = 1;
    } else {
        gs_packet_sbss_00201F28 = 0;
    }
    Fx_ResetSpriteCount();
}

static inline s32 used(void) {
    return (((volatile s32 *)game_main_bss_002F194C)[0] -
                   ((volatile s32 *)gs_packet_bss_002F19A8)[0]) /
           32;
}

void GsPkt_EndLayerEx(s32 a) {
    s32 d;
    s32 q;
    u32 u;

    if (gs_packet_bss_002F1994[0] != 0) {
        GsPkt_CloseChain();
    }
    d = a * 32;
    ((volatile s32 *)game_main_bss_002F194C)[0] = ((volatile s32 *)gs_packet_bss_002F19A8)[0] + d;
    D_002F1950[game_main_bss_002F1948[0]] = ((volatile s32 *)game_main_bss_002F194C)[0];
    game_main_bss_002F1948[0]++;
    d = ((volatile s32 *)game_main_bss_002F194C)[0] - ((volatile s32 *)gs_packet_bss_002F19A8)[0];
    q = d / 32;
    if ((u32)q < 0x660) {
        gs_packet_sbss_00201F28 = 1;
    } else {
        gs_packet_sbss_00201F28 = 0;
    }
}

s32 GsPkt_GetLayerCount(void) {
    return (game_main_bss_002F194C[0] - gs_packet_bss_002F19A8[0]) / 32;
}
