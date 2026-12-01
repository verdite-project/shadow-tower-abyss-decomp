#include "game/data.h"
#include "game/ee.h"

s32 Mc_Update(void) {
    s32 r = -1;
    s32 s;

    switch (mc_state_004B63B8.cmd) {
    case 3:
        r = Mc_StepCheck();
        break;
    case 4:
        r = Mc_StepGetDir();
        break;
    case 5:
        r = Mc_StepWriteChecked();
        break;
    case 6:
        r = Mc_StepReadChecked();
        break;
    case 7:
        r = Mc_StepWrite();
        break;
    case 8:
        r = Mc_StepCopyFile();
        break;
    case 9:
        r = Mc_StepFormat();
        break;
    case 10:
        r = Mc_StepChdir();
        break;
    case 11:
        r = Mc_StepMkdir();
        break;
    case 12:
        r = Mc_StepRead();
        break;
    case 13:
        r = Mc_StepFindFile();
        break;
    case 0:
        return 0;
    case 1:
    case 2:
        r = -1;
        break;
    }
    if (r < 0) {
        r = -mc_state_004B63B8.cmd;
        mc_state_004B63B8.step = 0;
        mc_state_004B63B8.cmd = 0;
        s = -100;
        if (r != 0) {
            s = r;
        }
        return s;
    }
    if (r > 0) {
        mc_state_004B63B8.cmd = 0;
        mc_state_004B63B8.step = 0;
        return 0;
    }
    return mc_state_004B63B8.cmd;
}
