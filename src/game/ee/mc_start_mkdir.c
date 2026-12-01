#include "game/ee.h"

s32 Mc_StartMkdir(u32 a, u32 b, s32 c) {
    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.name = c;
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.step = 0;
    mc_state_004B63B8.cmd = 0xD;
    return 0;
}
