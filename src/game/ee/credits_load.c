/* Keys: switch case order 0/default,1,2,3 + volatile credits_load_sdata_00201B88/8C, t[2][3] 2D array,
   p via credits_load_bss_004BC2F0.data, q via *(&credits_load_bss_004BC2F0.data) (permuter find). */
/* round 2 near-miss: ee-gcc, s1/s2 swap, switch store merging, &g->data in own register */
#include "game/ee.h"
#include "game/ee_types.h"
#include "game/data.h"
#include "sdk/string.h"

extern CreditsState credits_load_bss_004BC2F0;

s32 Credits_Load(s32 data_in, s32 size) {
    u8 *data = (u8 *)data_in;
    CreditsState *g;
    s32 i;
    u32 *h;
    u32 a, b;

    memset(&credits_load_bss_004BC2F0, 0, 0x80);
    if (data != NULL && size != 0) {
        credits_load_bss_004BC2F0.x14 = size;
        credits_load_bss_004BC2F0.x8 = data;
        switch (data[0xB]) {
        case 0:
        default:
            credits_load_bss_004BC2F0.x4 = credits_load_sdata_00201B88;
            break;
        case 1:
            credits_load_bss_004BC2F0.x4 = 20.0f;
            break;
        case 2:
            credits_load_bss_004BC2F0.x4 = credits_load_sdata_00201B8C;
            break;
        case 3:
            credits_load_bss_004BC2F0.x4 = 40.0f;
            break;
        }
        g = &credits_load_bss_004BC2F0;
        if (*(u32 *)(g->x8 + 0xC) != 0) {
            h = (u32 *)(g->x8 + *(u32 *)(g->x8 + 0xC));
            for (i = 0; i < 3; i++) {
                if ((a = h[i + 4]) != 0 && (b = h[i]) != 0) {
                    u8 *p = credits_load_bss_004BC2F0.x8 + a;
                    u8 *q = *(&credits_load_bss_004BC2F0.x8) + b;

                    g->x1C[0][i] = p;
                    g->x1C[1][i] = q;
                }
            }
            Credits_Setup();
        }
        Credits_SetSpeed(0);
        return Credits_Run();
    }
    return -1;
}
