#include "game/ee.h"
#include "sdk/libmc.h"

s32 sceMcFormat(s32, s32);

s32 Mc_StepFormat(void) {
    McState *p = &mc_state_004B63B8;
    s32 a = p->port;
    s32 b = p->slot;
    s32 res;

    switch (p->step) {
    case 0:
        p->step = 1;
        p->retry = 0;
        break;
    case 1:
        if (sceMcFormat(a, b) != 0) {
            if (p->retry == 2) {
                p->err = 0x32;
                return -10;
            }
            p->retry++;
        } else {
            p->step++;
        }
        break;
    case 2:
        if (sceMcSync(1, 0, &res) != 0) {
            if (res == 0) {
                p->cmd = 0;
                p->err = 0x34;
                return 1;
            }
            if (p->retry == 2) {
                p->cmd = 0;
                p->err = 0x32;
                return res;
            }
            p->retry++;
            p->step--;
        }
        break;
    default:
        return 0;
    }
    return 0;
}
