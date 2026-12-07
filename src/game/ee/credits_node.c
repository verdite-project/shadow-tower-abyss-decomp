#include "game/ee.h"
#include "common.h"
#include "sdk/string.h"

void Credits_InitImageNode(CreditsNode *node) {
    CreditsEntry *entry = node->entry;
    u8 *rect_keys;
    u8 *tim;
    f32 coord;

    rect_keys = (u8 *)entry + (sptr)entry->keys[0];
    tim = (u8 *)entry + entry->data_offset;
    node->update = CreditsCb_UpdateImage;
    node->draw = CreditsCb_DrawImage;
    node->hidden = 1;
    node->rect_keys = rect_keys;
    node->data.tim = tim;
    coord = (f32)entry->u.image_uv.x / 1000.0f;
    node->u.image.uv[2].x = coord;
    node->u.image.uv[0].x = coord;
    coord = (f32)(entry->u.image_uv.x + entry->u.image_uv.width) / 1000.0f;
    node->u.image.uv[3].x = coord;
    node->u.image.uv[1].x = coord;
    coord = (f32)entry->u.image_uv.y / 1000.0f;
    node->u.image.uv[1].y = coord;
    node->u.image.uv[0].y = coord;
    coord = (f32)(entry->u.image_uv.y + entry->u.image_uv.height) / 1000.0f;
    node->u.image.uv[3].y = coord;
    node->u.image.uv[2].y = coord;
}

void CreditsCb_UpdateImage(CreditsNode *node) {
    CreditsVertex verts[4];

    if (!Credits_EvalAnim(credits_state.time, node->entry, verts)) {
        node->hidden = 1;
    } else {
        node->hidden = 0;
    }

    node->u.image.position[0] = verts[0].pos;
    node->u.image.position[1] = verts[1].pos;
    node->u.image.position[2] = verts[2].pos;
    node->u.image.position[3] = verts[3].pos;
    node->u.image.color[0][0] = verts[0].color;
    node->u.image.color[0][1] = verts[0].color >> 8;
    node->u.image.color[0][2] = verts[0].color >> 16;
    node->u.image.color[0][3] = verts[0].color >> 24;
    node->u.image.color[1][0] = verts[1].color;
    node->u.image.color[1][1] = verts[1].color >> 8;
    node->u.image.color[1][2] = verts[1].color >> 16;
    node->u.image.color[1][3] = verts[1].color >> 24;
    node->u.image.color[2][0] = verts[2].color;
    node->u.image.color[2][1] = verts[2].color >> 8;
    node->u.image.color[2][2] = verts[2].color >> 16;
    node->u.image.color[2][3] = verts[2].color >> 24;
    node->u.image.color[3][0] = verts[3].color;
    node->u.image.color[3][1] = verts[3].color >> 8;
    node->u.image.color[3][2] = verts[3].color >> 16;
    node->u.image.color[3][3] = verts[3].color >> 24;
}

void CreditsCb_UpdateText(CreditsNode *node) {
    CreditsVertex verts[4];
    s32 i;

    if (Credits_EvalAnim(credits_state.time, node->entry, verts) == 0) {
        node->hidden = 1;

        return;
    }

    node->hidden = 0;
    if (node->entry->u.text.key_pos != 0) {
        node->u.text.pos.bytes = *(CreditsPointBytes *)&verts[0].pos;
    } else {
        node->u.text.pos.pt.x = (*node->data.text == '\n') ? verts[0].pos.x : credits_state.pen.x;
        node->u.text.pos.pt.y = credits_state.pen.y;
    }

    if (!(node->u.text.flags & 1)) {
        node->u.text.flags |= 1;
        for (i = 0; i < 8; i++) {
            node->u.text.trail[i] = node->u.text.pos.bytes;
        }
    }

    node->u.text.color[0] = verts[0].color;
    node->u.text.color[1] = verts[0].color >> 8;
    node->u.text.color[2] = verts[0].color >> 16;
    node->u.text.color[3] = verts[0].color >> 24;
}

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

static inline void Credits_SetRect(Rect *rect, s32 x0, s32 y0, s32 x1, s32 y1) {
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

void CreditsCb_DrawImage(CreditsNode *node) {
    Rect rect;

    Credits_SetRect(&rect, node->u.image.position[0].x, node->u.image.position[0].y,
            node->u.image.position[3].x, node->u.image.position[3].y);
    {
        UvPacket uv;

        uv.corners = (UvCorners){ { node->u.image.uv[0].x, node->u.image.uv[0].y },
            { node->u.image.uv[3].x, node->u.image.uv[3].y } };
        Gs_DrawSpriteDirect(&rect, uv.words, node);
    }
}

void CreditsCb_DrawText(CreditsNode *node) {
    CreditsPen pos;
    CreditsPen ghost;
    u32 font;
    s32 align = GS_TEXT_ALIGN_LEFT;
    u16 *text;
    f32 w, h;
    u8 alpha;
    s32 i;
    s32 spread;
    f32 spacing;

    ghost.x = node->u.text.pos.pt.x;
    ghost.y = node->u.text.pos.pt.y;
    pos = ghost;
    font = node->entry->u.text.font;
    if (font >= 3) {
        font = 2;
    }

    GsText_SetFont(credits_state.fonts[font]);
    GsText_SetQword(0, credits_state.tex0[font], credits_state.tex1[font]);
    GsText_Begin();
    switch (node->entry->align & 0xF) {
    case CREDITS_ALIGN_CENTER:
        align = GS_TEXT_ALIGN_CENTER;
        break;
    case CREDITS_ALIGN_LEFT:
        break;
    case CREDITS_ALIGN_RIGHT:
        align = GS_TEXT_ALIGN_RIGHT;
        break;
    }

    GsText_SetAlign((node->entry->align >> 4) ? align : (align | GS_TEXT_ALIGN_MIDDLE));
    GsText_SetLineSpacing(node->entry->u.text.line_spacing);
    text = node->data.text;
    if (*text != '\n') {
        h = w = 0.0f;
        GsText_Measure(text, &w, &h, 1);
        if (pos.x > 640.0f || pos.x + (s32)w < 0.0f || pos.y > 448.0f || pos.y + (s32)h < 0.0f) {
            GsText_DrawString(&pos.x, credits_empty_text);
        } else {
            u8 col[] = { node->u.text.color[0], node->u.text.color[1], node->u.text.color[2],
                node->u.text.color[3] };

            alpha = col[3];
            if (credits_state.speed != 0) {
                col[3] = alpha / (u8)(credits_state.speed + 1);
                GsText_SetColor(*(s32 *)&col);
                i = credits_state.speed - 1;
                if (i >= 0) {
                    spacing = credits_trail_spacing;
                    spread = credits_state.speed + 1;
                    do {
                        {
                            CreditsPen base;

                            base.x = pos.x;
                            base.y = pos.y;
                            ghost = base;
                        }
                        if (!(i & 1)) {
                            ghost.y += (spread / 2) * spacing;
                            GsText_DrawString(&ghost.x, text);
                        } else {
                            ghost.y -= (spread / 2) * spacing;
                            GsText_DrawString(&ghost.x, text);
                        }

                        i--;
                        spread--;
                    } while (i >= 0);
                }

                col[3] = alpha - col[3] * credits_state.speed;
            }

            GsText_SetColor(*(s32 *)&col);
            GsText_DrawString(&pos.x, text);
        }

        for (i = credits_state.speed - 1; i >= 0; i--) {
            if (i == 0) {
                node->u.text.trail[0] = *(CreditsPointBytes *)&pos;
            } else {
                /* trail[i] = trail[i - 1], spelled from the node: retail's loop steps one
                 * pointer from the node */
                *(CreditsPointBytes *)((u8 *)node + i * 8 + 0x40) =
                        *(CreditsPointBytes *)((u8 *)node + i * 8 + 0x38);
            }
        }

        GsText_GetPos(&credits_state.pen.x);
    } else {
        GsText_DrawString(&pos.x, text);
        GsText_GetPos(&credits_state.pen.x);
        credits_state.pen.x = pos.x;
    }

    GsText_End();
}

sptr AlignUpB(sptr value, s32 align) {
    return ((s32)((value + align) - 1) / align) * align;
}

s32 Credits_EvalAnim(u32 time, CreditsEntry *entry, CreditsVertex *v) {
    s32 i;
    s32 n;
    CreditsKey *key;
    s32 key_off;

    if (time < entry->start) {
        return 0;
    }

    time -= entry->start;
    for (i = 0; i < 2; i++) {
        key_off = (sptr)entry->keys[i];
        if (key_off == 0) {
            continue;
        }

        key = (CreditsKey *)((u8 *)entry + key_off);
        key++;
        n = entry->key_count[i] - 1;
        while (n != 0 && time >= key->time) {
            n--;
            key++;
        }

        key--;
        if (n == 0) {
            return 0;
        }

        if (key->hidden == 1) {
            return 0;
        }

        if (i == 0) {
            Credits_EvalRect(time, key, v, entry->align);
        } else {
            Credits_EvalColor(time, key, v);
        }
    }

    return 1;
}

/* x, y, width, height; built from the key and copied as doublewords. */
/* 8-aligned: retail copies it with doubleword moves (ld/sd). */
typedef struct {
    f32 x, y, w, h;
} __attribute__((aligned(8))) RectF;

void Credits_EvalRect(u32 time, CreditsKey *key, CreditsVertex *verts, u8 align) {
    Float4 value;
    RectF rect;

    value = Credits_InterpRect(time, key);
    rect = (RectF){ value.v[0], value.v[1], value.v[2], value.v[3] };
    switch (align & 0xF) {
    case CREDITS_ALIGN_CENTER:
    default:
        rect.x -= rect.w * 0.5f;
        break;
    case CREDITS_ALIGN_LEFT:
        break;
    case CREDITS_ALIGN_RIGHT:
        rect.x -= rect.w;
        break;
    }

    switch (align >> 4) {
    case CREDITS_VALIGN_CENTER:
    default:
        rect.y -= rect.h * 0.5f;
        break;
    case CREDITS_VALIGN_TOP:
        break;
    case CREDITS_VALIGN_BOTTOM:
        rect.y -= rect.h;
        break;
    }

    verts[0].z = verts[1].z = verts[2].z = verts[3].z = 0.0f;
    verts[0].w = verts[1].w = verts[2].w = verts[3].w = 1.0f;
    verts[0].pos.x = verts[2].pos.x = rect.x + -0.5f;
    verts[1].pos.x = verts[3].pos.x = rect.x + rect.w + -0.5f;
    verts[0].pos.y = verts[1].pos.y = rect.y + -0.5f;
    verts[2].pos.y = verts[3].pos.y = rect.y + rect.h + -0.5f;
}

Float4 Credits_InterpRect(u32 time, CreditsKey *key) {
    Float4 rect;

    if (credits_ease_funcs[key->ease]) {
        f32 t = credits_ease_funcs[key->ease](key, time);

        rect.v[0] = key[0].value.rect.x + t * (key[1].value.rect.x - key[0].value.rect.x);
        rect.v[1] = key[0].value.rect.y + t * (key[1].value.rect.y - key[0].value.rect.y);
        rect.v[2] = key[0].value.rect.z + t * (key[1].value.rect.z - key[0].value.rect.z);
        rect.v[3] = key[0].value.rect.w + t * (key[1].value.rect.w - key[0].value.rect.w);
    }

    return rect;
}

void Credits_EvalColor(u32 time, CreditsKey *key, CreditsVertex *verts) {
    Color color;
    u32 packed;

    color = Credits_InterpColor(time, key);
    packed = (color.a << 24) | (color.r << 16) | (color.g << 8) | color.b;
    verts[3].color = packed;
    verts[2].color = packed;
    verts[1].color = packed;
    verts[0].color = packed;
}

Color Credits_InterpColor(u32 time, CreditsKey *key) {
    Color color;

    if (credits_ease_funcs[key->ease]) {
        f32 t = credits_ease_funcs[key->ease](key, time);

        color.r = key[0].value.c.color.r +
                  t * ((f32)key[1].value.c.color.r - (f32)key[0].value.c.color.r);
        color.g = key[0].value.c.color.g +
                  t * ((f32)key[1].value.c.color.g - (f32)key[0].value.c.color.g);
        color.b = key[0].value.c.color.b +
                  t * ((f32)key[1].value.c.color.b - (f32)key[0].value.c.color.b);
        color.a = key[0].value.c.color.a +
                  t * ((f32)key[1].value.c.color.a - (f32)key[0].value.c.color.a);
    }

    return color;
}
