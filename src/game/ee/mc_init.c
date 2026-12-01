#include "game/ee.h"
#include "sdk/libmc.h"

s32 Mc_Init(void) {
    s32 r = sceMcInit();
    s32 i;

    if (r == 0) {
        mc_state_004B63B8.cmd = 0;
        mc_state_004B63B8.step = 0;
        for (i = 0; i < 4; i++) {
            mc_state_004B63B8.res[0][i] = 0;
            mc_state_004B63B8.res[1][i] = 0;
        }
    }
    return r;
}
