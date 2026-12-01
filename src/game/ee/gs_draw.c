#include "common.h"
#include "game/ee.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "game/texture.h"

u32 *GifTag_SetAd(u64 *p, u16 a, s32 b) {
    p[1] = 0;
    p[0] = ((b & 7) << 28) | a;
    return p + 2;
}

typedef struct {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 30;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS;
} G;

static inline G *set(G *p, u64 nloop, u64 eop, u64 pre, u64 prim, u64 flg, u64 nreg, u64 regs) {
    p->NLOOP = nloop;
    p->EOP = eop;
    p->pad16 = 0;
    p->PRE = pre;
    p->PRIM = prim;
    p->FLG = flg;
    p->NREG = nreg;
    p->REGS = regs;
    return p + 1;
}

u32 *GifTag_Build(void *p, s32 nloop, s32 eop, s32 prim, s32 flg, s32 nreg, u64 regs) {
    return set(p, nloop, eop, prim != 0, prim, flg, nreg, regs);
}

u32 *GifTag_SetReg(void *arg0, s64 arg1, s64 arg2) {
    M2C_FIELD(arg0, s64 *, 0) = arg2;
    M2C_FIELD(arg0, s64 *, 8) = arg1;
    return arg0 + 0x10;
}

typedef unsigned int u32;

/* Append four words to a packet. */
u32 *Vec4i_Set(void *p_in, u32 a, u32 b, u32 c, u32 d) {
    u32 *p = (u32 *)p_in;

    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    return p + 4;
}

void Gs_DrawSpriteDirect(Rect *r, u32 *uv, CreditsNode *node) {
    u64 t;
    u32 *p;

    if (r->x0 < 0x280 && r->y0 < 0xE0 && r->x1 >= 0 && r->y1 >= 0 && r->x0 != r->x1 &&
            r->y0 != r->y1) {
        Gs_UploadTim(node->imageResource, &t, 0);
        p = GifTag_SetAd((void *)0x70000000, 0xA, 7);
        p = GifTag_Build(p, 1, 1, 0x5E, 0, 9, 0x52521EEEEULL);
        p = GifTag_SetReg(p, 8, 5);
        p = GifTag_SetReg(p, 0x47, 0x71001);
        p = GifTag_SetReg(p, 0x42, 0x44);
        p = GifTag_SetReg(p, 6, t);
        p = Vec4i_Set(p, (u32)node->image.color[0], (u32)node->image.color[1],
                (u32)node->image.color[2], (u32)node->image.color[3]);
        p = Vec4i_Set(p, uv[0], uv[1], 0x3F800000, 0);
        p = Vec4i_Set(p, (r->x0 + 0x6C0) << 4, (r->y0 / 2 + 0x790) << 4, 0x1000000, 0);
        p = Vec4i_Set(p, uv[2], uv[3], 0x3F800000, 0);
        p = Vec4i_Set(p, (r->x1 + 0x6C0) << 4, (r->y1 / 2 + 0x790) << 4, 0x1000000, 0);
        sceGsSyncPath(0, 0);
        *(volatile s32 *)0x1000A020 = 0;
        *(volatile s32 *)0x1000A010 = 0;
        *(volatile s32 *)0x1000A030 = 0xF0000000;
        FlushCache(0);
        *(volatile s32 *)0x1000A000 = 0x145;
        sceGsSyncPath(0, 0);
    }
}

typedef struct {
    u8 pad0[4];
    s32 paletteOffset;
    u8 pad8[8];
    union {
        GsTexture0 fields;
        u64 bits;
    } tex0;
    u64 tex1;
} TimHeader;

enum {
    PSMT8 = 0x13,
    PSMT8H = 0x1B,
    PSMT4 = 0x14,
    PSMT4HH = 0x2C,
    PSMT4HL = 0x24
};

#define D2_CHCR ((volatile u32 *)0x1000A000)
#define GIF_STAT ((volatile u32 *)0x10003020)

static inline void waitForGifDma(void) {
    do {
        while (*D2_CHCR & 0x100) {
        }
    } while (*GIF_STAT & 0xC00);
}

static inline void uploadPalette(sceGsLoadImage *packet, TimHeader *image, s16 width, s16 height) {
    sceGsSetDefLoadImage(
            packet, image->tex0.fields.CBP, 1, image->tex0.fields.CPSM, 0, 0, width, height);
    FlushCache(0);
    sceGsExecLoadImage(packet, (u8 *)image + image->paletteOffset + 0x20);
    waitForGifDma();
}

void Gs_UploadTim(void *imageData, u64 *tex0, u64 *tex1) {
    TimHeader *image = imageData;
    sceGsLoadImage packet __attribute__((aligned(16)));
    u16 width;
    u16 height;
    s32 psm;
    s32 nibblesPerPixel;
    u64 tex0Bits;

    tex0Bits = image->tex0.bits;
    width = 1 << (s32)((tex0Bits >> 26) & 0xF);
    height = 1 << (s32)((tex0Bits >> 30) & 0xF);
    psm = (s32)((tex0Bits >> 20) & 0x3F);
    if (psm == PSMT8) {
        nibblesPerPixel = 2;
    } else if (psm == PSMT8H) {
        nibblesPerPixel = 2;
    } else if (psm == PSMT4) {
        nibblesPerPixel = 1;
    } else if (psm == PSMT4HH) {
        nibblesPerPixel = 1;
    } else if (psm == PSMT4HL) {
        nibblesPerPixel = 1;
    } else {
        nibblesPerPixel = 8;
    }
    /* Split transfers at 256 KiB. A half image contains width * height
     * times the number of nibbles per pixel, divided by four, in bytes. */
    if (width * height * nibblesPerPixel > 0x7FFFF) {
        sceGsSetDefLoadImage(&packet, image->tex0.fields.TBP0, image->tex0.fields.TBW,
                image->tex0.fields.PSM, 0, 0, width, height >> 1);
        FlushCache(0);
        sceGsExecLoadImage(&packet, (u8 *)image + 0x20);
        waitForGifDma();
        sceGsSetDefLoadImage(&packet, image->tex0.fields.TBP0, image->tex0.fields.TBW,
                image->tex0.fields.PSM, 0, height >> 1, width, height >> 1);
        FlushCache(0);
        sceGsExecLoadImage(&packet, (u8 *)image + width * height * nibblesPerPixel / 4 + 0x20);
        waitForGifDma();
    } else {
        sceGsSetDefLoadImage(&packet, image->tex0.fields.TBP0, image->tex0.fields.TBW,
                image->tex0.fields.PSM, 0, 0, width, height);
        FlushCache(0);
        sceGsExecLoadImage(&packet, (u8 *)image + 0x20);
        waitForGifDma();
    }
    psm = image->tex0.fields.PSM;
    if (psm == PSMT8) {
        uploadPalette(&packet, image, 16, 16);
    } else if (psm == PSMT8H) {
        uploadPalette(&packet, image, 16, 16);
    } else if (psm == PSMT4) {
        uploadPalette(&packet, image, 8, 2);
    } else if (psm == PSMT4HH) {
        uploadPalette(&packet, image, 8, 2);
    } else if (psm == PSMT4HL) {
        uploadPalette(&packet, image, 8, 2);
    }
    if (tex0) {
        *tex0 = image->tex0.bits;
    }
    if (tex1) {
        *tex1 = image->tex1;
    }
}
