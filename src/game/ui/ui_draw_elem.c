#include "common.h"
#include "game/math.h"

typedef struct {
    u32 count;
    u8 *entries;
} UiElementList;

typedef struct { M2 matrix; f32 padding[2]; } UiIdentityData;

#ifndef NONMATCHING
extern UiIdentityData gUiDrawElemData_001F2790 __attribute__((aligned(16)));
#else
/* data twins (src/game/data/menu_draw_wrap_data.c): gUiDrawElemData_001F2790 */
static UiIdentityData gUiDrawElemData_001F2790 __attribute__((aligned(16))) = {
    {{1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f}}, {0.0f, 0.0f}
};
#endif

M2 *Mtx2_Rotate_1_00182860(M2 *, f32);
M2 *Mtx2_Mul_1_001828F0(M2 *, M2 *, M2 *);
void Ui_DrawSprite_2_00181680(s32, f32 *, f32 *, u8 *, f32 *, s32);

#define PACK_CHANNEL(channel, index) do {                       \
    if ((channel) < 0) (channel) = 0;                           \
    if ((channel) > 255) (channel) = 255;                       \
    color[index] = ((channel) >> 1) | ((channel) >= 128);       \
} while (0)

void Ui_DrawElem_1_00182C10(u8 *element, UiElementList *list) {
    u8 color[4];
    f32 pos[4];
    M2 identity __attribute__((aligned(16)));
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
            identity = gUiDrawElemData_001F2790.matrix;
            Mtx2_Rotate_1_00182860(&rotation, *(f32 *)(element + 0x24));
            Mtx2_Mul_1_001828F0(&transform, &identity, &rotation);
            transform.a[4] = *(f32 *)(element + 0x2C);
            transform.a[5] = *(f32 *)(element + 0x30);
            Ui_DrawSprite_2_00181680(*(s32 *)(list->entries + offset + 4), pos,
                (f32 *)(list->entries + offset + 0x20), color, transform.a, *(s32 *)(list->entries + offset));
            i++;
            offset += 0x30;
        } while (i < list->count);
    }
}
