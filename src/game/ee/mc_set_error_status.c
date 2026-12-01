#include "game/ee.h"

void Mc_SetErrorStatus(s32 a) {
    if (a >= 0) {
        mc_state_004B63B8.err = 0;
    } else if (a == -2) {
        mc_state_004B63B8.err = 3;
    } else if (a == -3) {
        mc_state_004B63B8.err = 30;
    } else if (a == -4) {
        mc_state_004B63B8.err = 100;
    } else if (a == -5) {
        mc_state_004B63B8.err = 100;
    } else if (a == -7) {
        mc_state_004B63B8.err = 100;
    } else if (a < -10) {
        mc_state_004B63B8.err = 1;
    } else {
        mc_state_004B63B8.err = 100;
    }
}
