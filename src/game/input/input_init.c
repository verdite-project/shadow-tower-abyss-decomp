#include "game/input_port.h"
#include "game/ee.h"
#include "sdk/string.h"

static inline InputPort *getPort(s32 port) {
    return &menu_bss_00317230[port];
}

void Input_Init(void) {
    u32 port;

    memset(menu_bss_00317230, 0, sizeof(menu_bss_00317230));
    Pad_Init(0);
    Pad_UpdateAll();
    for (port = 0; port < 2; port++) {
        getPort(port)->mode = 3;
        getPort(port)->settleFrames = 10;
        Pad_PortOpen(port, 0);
    }
    for (port = 0; port < 2; port++) {
        getPort(port)->repeatMask = 0xF0;
        getPort(port)->repeatDelay = 0xF;
        getPort(port)->repeatInterval = 4;
        Pad_ClearRepeat(port, 0, 0xFFFF);
        Pad_SetRepeat(port, 0, 0xF0, 0xF, 4);
    }
}
