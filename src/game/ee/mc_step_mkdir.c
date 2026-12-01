#include "game/ee.h"
#include "sdk/libmc.h"

s32 sceMcMkdir(s32, s32, s32);

s32 Mc_StepMkdir(void) {
    McState *m = &mc_state_004B63B8;
    s32 res;
    s32 a = m->port;
    s32 b = m->slot;

    switch (m->step) {
    case 0:
        m->step = 1;
        m->retry = 0;
        break;
    case 1:
        if (sceMcMkdir(a, b, m->name) != 0) {
            if (m->retry == 2) {
                m->err = 100;
                return -10;
            }
            m->retry++;
        } else {
            m->step++;
        }
        break;
    case 2:
        if (sceMcSync(1, 0, &res) != 0) {
            if (res == 0) {
                m->err = 0;
                m->cmd = 0;
                return 1;
            }
            if (m->retry == 2) {
                m->cmd = 0;
                m->err = 100;
                return res;
            }
            m->retry++;
            m->step--;
        }
        break;
    }
    return 0;
}
