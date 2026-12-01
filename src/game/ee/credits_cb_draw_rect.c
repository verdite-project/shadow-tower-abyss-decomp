#include "game/ee.h"
#include "sdk/string.h"

typedef struct {
    s32 x, y;
} ScreenPoint;

typedef struct {
    CreditsPoint first, last;
} UvCorners;

typedef union {
    UvCorners corners;
    u32 words[4];
} UvPacket;

static inline void setRect(Rect *rect, s32 x0, s32 y0, s32 x1, s32 y1) {
    struct {
        ScreenPoint first, last;
        /* The zero-size aggregate boundary preserves ee-gcc's float
         * register allocation for the two rectangle copies. */
        struct {
            u8 bytes[0];
        } end;
    } corners = { { x0, y0 }, { x1, y1 }, { {} } };

    memcpy(rect, &corners, sizeof(*rect));
}

void CreditsCb_DrawRect(CreditsNode *node) {
    Rect rect;

    setRect(&rect, node->image.position[0].x, node->image.position[0].y, node->image.position[3].x,
            node->image.position[3].y);
    {
        UvPacket uv;

        uv.corners = (UvCorners){ { node->image.uv[0].x, node->image.uv[0].y },
            { node->image.uv[3].x, node->image.uv[3].y } };
        Gs_DrawSpriteDirect(&rect, uv.words, node);
    }
}
