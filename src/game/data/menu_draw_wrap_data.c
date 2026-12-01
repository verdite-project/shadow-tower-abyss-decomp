#include "game/math.h"
#include "game/core.h"
#include "game/ui.h"
#include "game/player.h"

/* data_001F2790: the game's data at 0x001F2790..., one object per label. */
/* used by: ending_draw, item_menu_draw, map_sheet, menu, ui_draw_elem,
   ui_gauge */

void Option_Update(void);
void Pause_HandleEvent(void);
void GameOver_DrawFrame(void);
void GameOver_Update(void);
void Credits_Update(void);
void Ending_Update(void);
void Ending_HandleEvent(void);

M2 ui_draw_elem_data_001F2790 = { { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f } };
f32 menu_data_001F27B0[0x4] = { 0.0f, 0.0f, 640.0f, 448.0f };
f32 menu_data_001F27C0[0x4] = { 0.0f, 0.0f, 256.0f, 256.0f };

s32 menu_data_001F27D0[0x2c] = { (s32)MenuProc_CheckReady, (s32)Title_LoadGame, 0,
    (s32)Title_UpdateWrap, (s32)Title_ResetOnEvent, (s32)Credits_Update, (s32)TitleMenu_Update,
    (s32)Title_StartNewGame, 0, (s32)SaveMenu_Open, (s32)LoadMenu_Open, (s32)SaveMenu_HandleEvent,
    (s32)LoadMenu_HandleEvent, (s32)Option_Update, 0, 0, 0, (s32)MapSheet_Update, (s32)Hud_Update,
    (s32)Pause_HandleEvent, (s32)PauseMenu_Open, (s32)ItemMenu_Open, (s32)Equip_Open, 0,
    (s32)Databook_UpdateWrap, (s32)DbMap_UpdateWrap, (s32)DbChar_UpdateWrap, (s32)DbItem_Open, 0, 0,
    0, (s32)Storage_Open, 0, 0, (s32)Shop_Open, 0, (s32)Ending_Update, (s32)Ending_HandleEvent, 0,
    (s32)Loading_Nop, (s32)GameOver_Update, (s32)Ending_OpenLoadMenu, 0, 0 };

s32 menu_data_001F2880[0x14] = { (s32)MenuProc_DrawList, (s32)Title_Nop, 0, (s32)Title_DrawLogo,
    (s32)Title_PlayOpening, (s32)Credits_DrawFrame, (s32)Title_Draw, (s32)Title_PlayPrologue, 0,
    (s32)SaveMenu_DrawFrame, (s32)LoadMenu_DrawFrame, (s32)MenuProc_DrawItemList,
    (s32)LoadMenu_DrawList, (s32)Hud_Draw, 0, 0, 0, (s32)MapSheet_Draw, (s32)Hud_DrawMain,
    (s32)Pause_DrawText };

s32 item_menu_draw_data_001F28D0[0x18] = { (s32)Status_Draw, (s32)ItemMenu_Draw, (s32)Equip_Draw, 0,
    (s32)Databook_Draw, (s32)DbMap_Draw, (s32)DbChar_Draw, (s32)DbItem_Draw, 0, 0, 0,
    (s32)Storage_Draw, 0, 0, (s32)Shop_Draw, 0, (s32)Ending_DrawText, (s32)Ending_Draw, 0,
    (s32)Loading_DrawFrame, (s32)GameOver_DrawFrame, (s32)Ending_PlayMovie, 0, 0 };
