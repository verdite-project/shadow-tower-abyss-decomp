#include "game/data.h"

void Ui_Nop(void) {}

void Ui_SetScrollSpeed(f32 fparg0) {
    ui_scroll_sdata_00201CD0 = 4.266667f * (fparg0 / 30.0f);
}

f32 ui_scroll_sdata_00201CD0 = 16.0f;
