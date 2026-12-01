#include "common.h"

typedef struct {
    s32 off[8];
    s32 sz[8];
} T;

extern T sound_bank_load_bss_00222B50;
extern s32 map_sbss_00201E80[2];

void Mem_LayoutRegions(s32 *unused0) {
    s32 v = map_sbss_00201E80[0];

    sound_bank_load_bss_00222B50.off[0] = v;
    v += sound_bank_load_bss_00222B50.sz[0];
    sound_bank_load_bss_00222B50.off[1] = v;
    v += sound_bank_load_bss_00222B50.sz[1];
    sound_bank_load_bss_00222B50.off[2] = v;
    v += sound_bank_load_bss_00222B50.sz[2];
    sound_bank_load_bss_00222B50.off[3] = v;
    v += sound_bank_load_bss_00222B50.sz[3];
    sound_bank_load_bss_00222B50.off[4] = v;
    v += sound_bank_load_bss_00222B50.sz[4];
    sound_bank_load_bss_00222B50.off[5] = v;
    v += sound_bank_load_bss_00222B50.sz[5];
    sound_bank_load_bss_00222B50.off[6] = v;
}

s32 map_sbss_00201E80[2];
