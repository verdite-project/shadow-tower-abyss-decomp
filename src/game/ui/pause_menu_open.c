#include "game/data.h"
#include "game/ui.h"

typedef UiArg Arg;

s32 UiAnim_SetTarget(f32, s32, s32);

extern f32 D_004A32CC[];

void PauseMenu_Open(Word1 *arg0) {
    Qword2 q;
    Arg a;

    switch (arg0->x0) {
    case 0x19:
        pause_menu_entry_bss_004A32C8[0] = 0;
        pause_menu_entry_sbss_00202208 = 0;
        q = pause_menu_open_data_001F31C0;
        a.p = (s32)pause_menu_open_data_001F3160;
        a.n = 5;
        a.fn = PauseMenu_GetEntry;
        a.f = -3.0f;
        a.a = 0;
        a.b = 0;
        a.cb = 0;
        UiAnim_SetColor(0, &q, &a);
        UiAnim_SetVisible(0, 1, 1);
        UiAnim_SetTarget(pause_menu_entry_bss_004A32C8[0], 0, 1);
        break;
    case 0x16:
        if (!(D_004A32CC[0] <= 0.0f)) {
            D_004A32CC[0] -= 1.0f;
        } else {
            PauseMenu_Update(arg0);
        }
        break;
    }
}
