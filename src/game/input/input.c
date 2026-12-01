#include "game/input_port.h"
#include "game/input.h"

void Input_Poll(void) {
    s32 var_16;

    Pad_UpdateAll();
    var_16 = 0;
    do {
        Pad_SetEnabled(var_16, 0, 1);
        Input_Update(var_16);
        var_16 += 1;
    } while ((u32)var_16 < 2U);
}
