#include "game/ee.h"

s32 Mc_StartRead(u32 a, u32 b, const void *c, s32 d, s32 e, const void *f) {
    if (mc_state_004B63B8.cmd != 0) {
        return 1;
    }
    if (a >= 3) {
        return -1;
    }
    if (b >= 5) {
        return -1;
    }
    mc_state_004B63B8.xB0 = f;
    mc_state_004B63B8.port = a;
    mc_state_004B63B8.slot = b;
    mc_state_004B63B8.name = c;
    mc_state_004B63B8.size = d;
    mc_state_004B63B8.cmd = 4;
    mc_state_004B63B8.xAC = e;
    mc_state_004B63B8.step = 0;
    return 0;
}
