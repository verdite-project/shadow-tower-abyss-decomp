#include "common.h"

/* bss_003139E0: the game's .bss from 0x003139E0, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: fx, input_init, input_update, lightning, map_collision,
   map_command, menu, message, noise_eval, noise_fbm, pad, player, player_se,
   vibration */

#ifndef NONMATCHING /* the NONMATCHING build defines these in their owners */
u8 gVibrationBss_003174F0[0x27010];
u8 gVibrationBss_003174E0[0x10];
u8 gVibrationBss_003172E0[0x200];
u8 gPlayerBss_00317274[0x6c] __attribute__((aligned(4))); /* also D_00317278 */
f32 gPlayerBss_00317270[0x1];
f32 gPlayerBss_0031726C[0x1];
u8 gPlayerBss_00317254[0x18] __attribute__((aligned(4))); /* also D_00317258 */
f32 gPlayerBss_00317250[0x1];
f32 gPlayerBss_0031724C[0x1];
f32 gPlayerBss_00317248[0x1];
f32 gPlayerBss_00317244[0x1];
f32 gPlayerBss_00317240[0x1];
f32 gPlayerBss_0031723C[0x1];
u8 gMapCommandBss_00317238[0x4]; /* also D_0031723A */
u16 gMenuBss_00317230[0x4];
s32 gNoiseFbmBss_00316A20[0x204];
u8 gNoiseFbmBss_00315200[0x1820];
u8 gNoiseFbmBss_003141F0[0x1010];
f32 gNoiseFbmBss_003139E0[0x204];
#endif
