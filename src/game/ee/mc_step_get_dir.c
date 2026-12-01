#include "game/ee.h"
#include "sdk/libmc.h"

s32 sceMcGetDir(s32, s32, s32, s32, s32, s32);

s32 Mc_StepGetDir(void) {
    McState *t = &mc_state_004B63B8;
    s32 r;
    s32 port = t->port;
    s32 slot = t->slot;

    switch (t->step) {
    case 0:
        t->step = 1;
        t->retry = 0;
        break;
    case 1:
        if (sceMcGetDir(port, slot, t->name, t->size, t->xAC, t->xB0) != 0) {
            if (t->retry == 2) {
                t->cmd = 0;
                t->err = 100;
                return -1;
            }
            t->retry++;
        } else {
            t->step++;
        }
        break;
    case 2:
        if (sceMcSync(1, 0, &r) != 0) {
            if (r >= 0) {
                t->result = r;
                t->err = 0;
                t->cmd = 0;
                return 1;
            }
            if (t->retry == 2) {
                if (r == -2) {
                    t->err = 3;
                } else if (r == -4) {
                    t->err = 100;
                } else {
                    t->err = 100;
                }
                return r;
            }
            t->retry++;
            t->step--;
        }
        break;
    default:
        if (sceMcSync(1, 0, &r) != 0) {
            mc_state_004B63B8.err = 100;
            mc_state_004B63B8.cmd = 0;
            return -1;
        }
        break;
    }
    return 0;
}
