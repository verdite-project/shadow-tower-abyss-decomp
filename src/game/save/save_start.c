#include "common.h"
#include "game/save.h"

u8 map_state_bss_004AA440[0x2160];
u8 save_byte_bss_004A5A60[0x49e0];
/* .bss, from the top down (CodeWarrior writes it in reverse) */
s32 D_004A4980[0x438];

void Save_StartNewGame(s32 unused0) {
    Save_BuildGame(D_004A4980);
    PlayerData_InitNew();
    PlayTime_Reset();
}
