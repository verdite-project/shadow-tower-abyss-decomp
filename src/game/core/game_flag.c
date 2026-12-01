#include "common.h"
#include "game/save.h"

s32 MapState_GetWord(s32, s16);

void GameFlag_GetWordWrap(u8 a, u8 b, u16 unused2) {
    MapState_GetWord(a, (u8)b >> 5);
}

u16 GameFlag_GetHalf(s32 a, u8 b) {
    u16 r;

    if (b & 0x10) {
        r = (u32)MapState_GetWord((u8)a, b >> 5) >> 16;
    } else {
        r = MapState_GetWord((u8)a, b >> 5);
    }
    return r;
}

void GameFlag_SetBit(u8 a, u8 b) {
    s32 bb = b & 0xFF;
    s32 hi = bb >> 5;
    s32 aa = a & 0xFF;
    u32 v = MapState_GetWord(aa, hi);

    v |= 1 << (bb & 0x1F);
    MapState_SetWord(aa, hi, v);
}

s32 GameFlag_TestBit(u8 a, u8 b) {
    return (MapState_GetWord(a, b >> 5) & (1 << (b & 0x1F))) != 0;
}
