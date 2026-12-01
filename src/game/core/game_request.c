#include "game/data.h"
#include "game/input.h"
#include "game/ui.h"
#include "game/core.h"
#include "game/player.h"

extern u8 D_00222A53[];

s32 Game_GetBusy(void) {
    return game_request_sbss_00201EA0;
}

s32 Game_SetBusy(s32 arg0) {
    s32 temp_2;

    temp_2 = game_request_sbss_00201EA0;
    game_request_sbss_00201EA0 = arg0;
    return temp_2;
}

void Game_RequestTitle(void) {
    game_main_sbss_00201EA4 = 0;
    game_request_sdata_00201C28 = 0x29;
    game_request_sbss_00201E9C = 0;
    game_request_sbss_00201EA8 = 2;
    game_main_sbss_00201E98 = 1;
    Vibe_StopAll();
}

/* Start a fade: mode 3 when `out`, else 6, and reset the fade flags.
 * cf. KFIV's Game_StartFadeOut (kfiv-decomp src/game/core/game.c). */

void Game_RequestExit(int out) {
    if (out) {
        game_request_sdata_00201C28 = 3;
    } else {
        game_request_sdata_00201C28 = 6;
    }
    game_main_sbss_00201EA4 = 0;
    game_request_sbss_00201EA8 = 0;
    game_main_sbss_00201E98 = 1;
    game_request_sbss_00201E9C = 0;
}

/* Enter mode 0x12 with every fade flag set. cf. Game_RequestExit. */

void Game_RequestMode12A(void) {
    game_request_sdata_00201C28 = 0x12;
    game_main_sbss_00201EA4 = 1;
    game_request_sbss_00201EA8 = 1;
    game_main_sbss_00201E98 = 1;
    game_request_sbss_00201E9C = 1;
}

/* Enter mode 0x12 with only the third fade flag set. cf. Game_RequestExit. */

void Game_RequestMode12B(void) {
    game_request_sdata_00201C28 = 0x12;
    game_main_sbss_00201EA4 = 0;
    game_request_sbss_00201EA8 = 0;
    game_main_sbss_00201E98 = 1;
    game_request_sbss_00201E9C = 0;
}

s32 Game_IsNotFlag19A790(void) {
    return !Hud_IsHidden();
}

s32 Game_TryRequestEvent(s32 arg0) {
    if ((((u64)((s64)(*D_00222A53) << 0x3B) >> 0x3F) != 0) &&
            (((s64)(Player_GetHpS16() << 0x30) >> 0x30) <= 0) && (arg0 != 0x28)) {
        return 0;
    }
    if (game_request_sbss_00201EA0 != 0) {
        return 0;
    }
    Menu_SetSubMode(arg0 & 0xFF);
    return 1;
}
