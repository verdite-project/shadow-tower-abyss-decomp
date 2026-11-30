#include "common.h"

/* bss_0030C440: the game's .bss from 0x0030C440, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: enemy_list, fog, glow, glow_add, glow_init, item_object,
   map_area, map_object_draw, player, point_light */

#ifndef NONMATCHING /* the NONMATCHING build defines these in their owners */
u8 gGlowInitBss_0030D588[0x208] __attribute__((aligned(8))); /* also D_0030D58A, D_0030D60A, D_0030D68C, D_0030D70E */
u8 gGlowInitBss_0030D184[0x404] __attribute__((aligned(4))); /* also D_0030D188 */
u8 gGlowInitBss_0030D180[0x4];
u8 gGlowInitBss_0030D170[0x10];
u8 gGlowInitBss_0030D0E8[0x88] __attribute__((aligned(8))); /* also D_0030D0EC */
u8 gGlowInitBss_0030D0E4[0x4];
u8 gGlowInitBss_0030D0E0[0x4];
u8 gPointLightBss_0030C4C0[0xc20]; /* also D_0030C4C2, D_0030C4C3, D_0030D0D4 */
u8 gPointLightBss_0030C4BC[0x4]; /* also D_0030C4BD, D_0030C4BE, D_0030C4BF */
u8 gPointLightBss_0030C4B8[0x4];
u8 gPointLightBss_0030C4B4[0x4];
u8 gPointLightBss_0030C4B0[0x4];
u8 gPointLightBss_0030C4A0[0x10];
u8 gPointLightBss_0030C490[0x10];
u8 gPointLightBss_0030C48C[0x4];
u8 gPointLightBss_0030C470[0x1c];
u8 gPointLightBss_0030C440[0x30];
#endif
