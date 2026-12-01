#include <libdev_internal.h>

int sceDevVif0GetRegs(sceDevVif0Cnd *cnd) {
    unsigned int cycle = *VIF0_CYCLE;
    int stat = sceDevVif0GetStat();

    if (stat != 0 && stat != 1) {
        return 0;
    }
    cnd->row[0] = *VIF0_R0;
    cnd->row[1] = *VIF0_R1;
    cnd->row[2] = *VIF0_R2;
    cnd->row[3] = *VIF0_R3;
    cnd->col[0] = *VIF0_C0;
    cnd->col[1] = *VIF0_C1;
    cnd->col[2] = *VIF0_C2;
    cnd->col[3] = *VIF0_C3;
    cnd->mask = *VIF0_MASK;
    cnd->code = *VIF0_CODE;
    cnd->stat = *VIF0_STAT;
    cnd->itop = *VIF0_ITOP;
    cnd->itops = *VIF0_ITOPS;
    cnd->mark = *VIF0_MARK;
    cnd->num = *VIF0_NUM;
    cnd->error = *VIF0_ERR;
    cnd->cycle_length = cycle;
    cnd->write_length = cycle >> 8;
    cnd->mode = *VIF0_MODE;
    return 1;
}
