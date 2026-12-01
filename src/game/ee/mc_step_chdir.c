#include "game/ee.h"
#include "sdk/libmc.h"

s32 sceMcChdir(s32, s32, s32, s32);

s32 Mc_StepChdir(void) {
    s32 r;
    s32 port = mc_state_004B63B8.port;
    s32 slot = mc_state_004B63B8.slot;

    switch (mc_state_004B63B8.step) {
    case 0:
        mc_state_004B63B8.step = 1;
        mc_state_004B63B8.retry = 0;
        break;
    case 1:
        if (sceMcChdir(port, slot, mc_state_004B63B8.name, mc_state_004B63B8.xA4) != 0) {
            if (mc_state_004B63B8.retry == 2) {
                mc_state_004B63B8.err = 100;
                return -10;
            }
            mc_state_004B63B8.retry++;
        } else {
            mc_state_004B63B8.step++;
        }
        break;
    case 2:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        if (r == 0) {
            mc_state_004B63B8.cmd = 0;
            mc_state_004B63B8.err = 0;
            return 1;
        }
        if (mc_state_004B63B8.retry == 2) {
            mc_state_004B63B8.cmd = 0;
            if (r == -2) {
                mc_state_004B63B8.err = 3;
            } else {
                mc_state_004B63B8.err = 100;
            }
            return r;
        }
        mc_state_004B63B8.retry++;
        mc_state_004B63B8.step--;
        break;
    }
    return 0;
}
