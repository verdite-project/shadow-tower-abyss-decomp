#include "game/data.h"

void Mc_SetErrorStatus(s32 a) {
    if (a >= 0) {
        mc_set_error_status_bss_004B6450[0] = 0;
    } else if (a == -2) {
        mc_set_error_status_bss_004B6450[0] = 3;
    } else if (a == -3) {
        mc_set_error_status_bss_004B6450[0] = 30;
    } else if (a == -4) {
        mc_set_error_status_bss_004B6450[0] = 100;
    } else if (a == -5) {
        mc_set_error_status_bss_004B6450[0] = 100;
    } else if (a == -7) {
        mc_set_error_status_bss_004B6450[0] = 100;
    } else if (a < -10) {
        mc_set_error_status_bss_004B6450[0] = 1;
    } else {
        mc_set_error_status_bss_004B6450[0] = 100;
    }
}
