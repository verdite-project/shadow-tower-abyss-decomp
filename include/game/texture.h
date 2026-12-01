#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include "common.h"

typedef struct {
    u64 TBP0 : 14, TBW : 6, PSM : 6, TW : 4, TH : 4, TCC : 1, TFX : 2;
    u64 CBP : 14, CPSM : 4, CSM : 1, CSA : 5, CLD : 3;
} GsTexture0;

typedef struct {
    u64 LCM : 1, pad01 : 1, MXL : 3, MMAG : 1, MMIN : 3, MTBA : 1, pad10 : 9;
    u64 L : 2, pad21 : 11, K : 12, pad44 : 20;
} GsTexture1;

typedef struct {
    GsTexture0 tex0;
    GsTexture1 tex1;
    u32 vramBase;
    u16 size;
    u8 pad16[6];
    s16 next, prev;
    u16 index20;
    u16 block;
    s32 offset24;
    u8 kind : 3;
    u8 flags : 5;
    u8 pad29;
    u16 imageSize;
    u16 pad2C;
    u16 paletteSize;
} ResidentTexture;

ResidentTexture *Tex_Resident(u16 size, const GsTexture0 *tex0, const GsTexture1 *tex1);
#endif
