#include "game/data.h"

void memset(s32 *, s32, s32); /* extern */

extern u8 movie_bss_004BD310[];
extern u8 D_004BD311[];
extern u8 D_004BD312[];
extern u8 D_004BD313[];
extern s32 movie_params_bss_004BD31C[];

void Movie_SetParams(s8 arg0, s8 arg1, s8 arg2, s32 arg3) {
    (*movie_bss_004BD314) = arg3;
    (*movie_bss_004BD310) = arg0;
    (*D_004BD311) = arg1;
    (*D_004BD312) = arg2;
    (*D_004BD313) = 0;
    (*movie_bss_004BD318) = 0;
    memset(movie_params_bss_004BD31C, 0, 0x28);
}
