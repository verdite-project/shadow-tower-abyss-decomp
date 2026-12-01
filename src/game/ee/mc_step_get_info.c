#include "game/ee.h"
#include "sdk/libmc.h"

s32 sceMcGetInfo(s32, s32);

s32 Mc_StepGetInfo(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, u32 st) {
    s32 v;

    switch (st) {
    case 0:
    case 2:
    case 4:
        if (sceMcGetInfo(a0, a1) != 0) {
            if (st == 4) {
                return -100;
            }
            st += 2;
        } else {
            st += 1;
        }
        break;
    case 1:
    case 3:
        if (sceMcSync(1, 0, &v) != 0) {
            if (v == 0) {
                st += 1;
            } else {
                return v;
            }
        }
        break;
    case 5:
        if (sceMcSync(1, 0, &v) != 0) {
            mc_state_004B63B8.res[a0][a1] = v;
            return v;
        }
        break;
    }
    return st;
}
