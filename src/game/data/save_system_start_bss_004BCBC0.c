#include "common.h"

/* bss_004BD310: the game's .bss from 0x004BD310, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: movie, movie_params, save_system_step, save_system_update,
   text_001E8C50.s */

u8 movie_params_bss_004BD320[0x60];
s32 movie_bss_004BD318[0x2];
s32 movie_bss_004BD314[0x1];
u8 movie_bss_004BD310[0x4]; /* also D_004BD311, D_004BD312, D_004BD313 */
