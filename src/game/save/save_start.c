#include "common.h"
#include "game/save.h"

SaveData save_image_004A4980;

void Save_StartNewGame(s32 unused0) {
    Save_BuildGame(&save_image_004A4980);
    PlayerData_InitNew();
    PlayTime_Reset();
}
