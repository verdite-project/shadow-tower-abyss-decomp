#include "game/ee.h"
#include "sdk/libmc.h"

extern s32 mc_dir_buf_004B68C0[];

s32 sceMcGetDir(s32, s32, s32, u32, s32, s32 *);

s32 Mc_StepFindFile(void) {
    McState *m;
    s32 st;
    s32 res;
    s32 x, y;

    m = &mc_state_004B63B8;
    st = m->step;
    x = m->port;
    y = m->slot;
    switch (st) {
    case 0:
        m->step = 1;
        m->retry = 0;
        break;
    case 1:
        if (sceMcGetDir(x, y, m->name, 0, 1, mc_dir_buf_004B68C0) != 0) {
            if (m->retry == 2) {
                m->cmd = 0;
                m->err = 100;
                return -1;
            }
            m->retry++;
            break;
        }
        m->step++;
        break;
    case 2:
        if (sceMcSync(1, 0, &res) == 0) {
            break;
        }
        if (res < 0) {
            if (m->retry == 2) {
                if (res == -2) {
                    m->err = 3;
                } else if (res == -4) {
                    m->err = 100;
                } else {
                    m->err = 100;
                }
                return res;
            }
            m->retry++;
            m->step--;
            break;
        }
        if (res > 0) {
            m->err = 0x2E;
        }
        if (res == 0) {
            m->err = 0x2D;
        }
        m->cmd = 0;
        return 1;
    default:
        return 0;
    }
    return 0;
}
