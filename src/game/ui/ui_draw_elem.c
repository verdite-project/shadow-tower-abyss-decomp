#include "game/math.h"
#include "game/ui.h"

typedef struct {
    M2 matrix;
    f32 padding[2];
} UiIdentityData;

extern UiIdentityData ui_draw_elem_data_001F2790;

#define PACK_CHANNEL(channel, index)                          \
    do {                                                      \
        if ((channel) < 0)                                    \
            (channel) = 0;                                    \
        if ((channel) > 255)                                  \
            (channel) = 255;                                  \
        color[index] = ((channel) >> 1) | ((channel) >= 128); \
    } while (0)

void Ui_DrawElem(u8 *element, UiElementList *list) {
    u8 color[4];
    f32 pos[4];
    M2 identity;
    M2 rotation;
    M2 transform;
    u32 i;
    u32 offset;
    s16 r, g, b, a;

    i = 0;
    if (i < list->count) {
        offset = 0;
        do {
            r = element[0x3C];
            g = element[0x3D];
            b = element[0x3E];
            a = element[0x3F];
            PACK_CHANNEL(r, 0);
            PACK_CHANNEL(g, 1);
            PACK_CHANNEL(b, 2);
            PACK_CHANNEL(a, 3);
            {
                u8 *entry = list->entries + offset;
                f32 scaledLeft, scaledTop, scaledRight, scaledBottom;
                f32 stretchX = *(f32 *)(element + 0x14);
                f32 stretchY = *(f32 *)(element + 0x18);
                f32 scaleY = *(f32 *)(element + 0x38);
                f32 scaleX = *(f32 *)(element + 0x34);
                f32 left = *(f32 *)(entry + 0x10);
                f32 top = *(f32 *)(entry + 0x14);
                f32 right = *(f32 *)(entry + 0x18);
                f32 bottom = *(f32 *)(entry + 0x1C);

                scaledLeft = stretchX * (left * scaleX);
                scaledTop = stretchY * (top * scaleY);
                scaledRight = stretchX * (right * scaleX);
                scaledBottom = stretchY * (bottom * scaleY);
                pos[0] = scaledLeft + *(f32 *)(element + 0xC);
                pos[1] = scaledTop + *(f32 *)(element + 0x10);
                pos[2] = scaledRight + *(f32 *)(element + 0xC);
                pos[3] = scaledBottom + *(f32 *)(element + 0x10);
            }
            identity = ui_draw_elem_data_001F2790.matrix;
            Mtx2_Rotate(&rotation, *(f32 *)(element + 0x24));
            Mtx2_Mul(&transform, &identity, &rotation);
            transform.a[4] = *(f32 *)(element + 0x2C);
            transform.a[5] = *(f32 *)(element + 0x30);
            Ui_DrawSprite(*(s32 *)(list->entries + offset + 4), pos,
                    (f32 *)(list->entries + offset + 0x20), color, transform.a,
                    *(s32 *)(list->entries + offset));
            i++;
            offset += 0x30;
        } while (i < list->count);
    }
}
