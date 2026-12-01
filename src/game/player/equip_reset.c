#include "game/data.h"

void Equip_Reset(s32 *unused0) {
    (*equip_draw_bss_004A28C0) = 0;
    equip_draw_sbss_002021B0 = 0;
    equip_draw_sdata_00201D48 = 6;
}
