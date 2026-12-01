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

void Ui_DrawElem(UiElem *e, UiSpriteGroup *g) {
    u8 color[4];
    f32 pos[4];
    M2 identity;
    M2 rotation;
    M2 transform;
    u32 i;
    u32 offset;
    s16 r, gr, b, a;

    i = 0;
    if (i < g->count) {
        offset = 0;
        do {
            r = e->color.c.r;
            gr = e->color.c.g;
            b = e->color.c.b;
            a = e->color.c.a;
            PACK_CHANNEL(r, 0);
            PACK_CHANNEL(gr, 1);
            PACK_CHANNEL(b, 2);
            PACK_CHANNEL(a, 3);
            {
                UiSprite *sp = (UiSprite *)((u8 *)g->sprites + offset);
                f32 scaledLeft, scaledTop, scaledRight, scaledBottom;
                f32 stretchX = e->scale_x;
                f32 stretchY = e->scale_y;
                f32 scaleY = e->zoom_y;
                f32 scaleX = e->zoom_x;
                f32 left = sp->rect[0];
                f32 top = sp->rect[1];
                f32 right = sp->rect[2];
                f32 bottom = sp->rect[3];

                scaledLeft = stretchX * (left * scaleX);
                scaledTop = stretchY * (top * scaleY);
                scaledRight = stretchX * (right * scaleX);
                scaledBottom = stretchY * (bottom * scaleY);
                pos[0] = scaledLeft + e->ofs_x;
                pos[1] = scaledTop + e->ofs_y;
                pos[2] = scaledRight + e->ofs_x;
                pos[3] = scaledBottom + e->ofs_y;
            }
            identity = ui_draw_elem_data_001F2790.matrix;
            Mtx2_Rotate(&rotation, e->angle);
            Mtx2_Mul(&transform, &identity, &rotation);
            transform.a[4] = e->x;
            transform.a[5] = e->y;
            Ui_DrawSprite(((UiSprite *)((u8 *)g->sprites + offset))->tex, pos,
                    ((UiSprite *)((u8 *)g->sprites + offset))->uv.v, color, transform.a,
                    ((UiSprite *)((u8 *)g->sprites + offset))->mode);
            i++;
            offset += sizeof(UiSprite);
        } while (i < g->count);
    }
}
