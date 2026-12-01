#include "game/texture.h"
#include "../../sce/libgraph/libgraph.h"
#include "sdk/eekernel.h"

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
