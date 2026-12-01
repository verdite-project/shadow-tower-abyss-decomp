#include "game/ee.h"
#include "sdk/libmc.h"

s32 sceMcGetInfo(s32, s32, s32 *, s32 *, s32 *);

s32 Mc_StepCheck(void) {
    McState *t = &mc_state_004B63B8;
    s32 step = t->step;
    s32 i = t->port;
    s32 j = t->slot;
    s32 r;
    s32 e;

    switch (step) {
    case 0:
        t->step = 1;
        t->retry = 0;
        break;
    case 1:
        if (sceMcGetInfo(i, j, &mc_state_004B63B8.type[i][j], &mc_state_004B63B8.free[i][j],
                    &mc_state_004B63B8.format[i][j]) != 0) {
            if (t->retry == 2) {
                t->err = 100;
                return -10;
            }
            t->retry++;
            break;
        }
        t->step++;
        break;
    case 2:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        t->res[i][j] = r;
        if (r < 0) {
            if (t->retry == 2) {
                t->err = Mc_GetInfoStatus(r);
                return -10;
            }
        } else {
            t->cmd = 0;
            e = Mc_GetInfoStatus(r);
            t->err = e;
            return e == 0 ? 1 : -10;
        }
        t->retry++;
        t->step--;
        break;
    default:
        if (sceMcSync(1, 0, &r) == 0) {
            break;
        }
        mc_state_004B63B8.err = 100;
        mc_state_004B63B8.cmd = 0;
        return -10;
    }
    return 0;
}
