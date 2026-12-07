#include "game/ee.h"
#include "sdk/eekernel.h"
#include "sdk/eeregs.h"
#include "sdk/string.h"
#include "sdk/stdlib.h"
#include "common.h"
#include "sdk/stdio.h"

void *GsText_Alloc(s32 size, s32 align) {
    sptr p;

    p = gs_text_heap;
    if ((align << 0x18) != 0) {
        p = AlignUp(p, 0x10U);
    }

    gs_text_heap = p + size;

    return (void *)p;
}

sptr AlignUp(sptr value, u32 align) {
    return ((u32)((value + align) - 1) / align) * align;
}

void GsText_SetFont(GsFont *font) {
    gs_text->font = font;
}

void GsText_SetQword(s32 idx, s64 tex0, s64 tex1) {
    gs_text->tex[idx].tex0 = tex0;
    gs_text->tex[idx].tex1 = tex1;
}

void GsText_SetFlag(s32 on) {
    gs_text->u.f.half_y = on;
}

s32 GsText_GetPacketSize(s32 mode, s32 glyphs) {
    s32 qwords;

    mode &= 0xFF;
    if (glyphs == 0) {
        return 0;
    }

    qwords = mode == -6;
    if (mode != -1) {
        qwords += glyphs * 12;
    } else {
        qwords += glyphs;
    }

    return qwords * 16;
}

void GsText_SetPacketBuf(sptr buf, u32 bytes) {
    gs_text->packet_base = AlignUp(buf, 0x10);
    gs_text->packet_bytes = bytes;
    gs_text->packet_bytes -= gs_text->packet_base - buf;
    gs_text->capacity = gs_text->packet_bytes >> 4;
    gs_text->capacity -= 6;
    gs_text->capacity /= 13;
}

s32 GsText_GetWorkSize(s32 wide_len) {
    return (wide_len & 0xFFFF) * 2 + sizeof(GsTextState) + sizeof(GsTextStyle);
}

s32 GsText_GlyphSize(u16 glyph) {
    return glyph * 144;
}

void GsText_SetQueue(s32 base, s32 bytes) {
    gs_text->queue_base = base;
    gs_text->queue_bytes = bytes;
}

s32 GsText_GetCount(void) {
    return gs_text->queued;
}

void GsText_Init(sptr heap, u8 auto_flush, u16 wide_len) {
    gs_text_heap = heap;
    gs_text = GsText_Alloc(sizeof(GsTextState), 0);
    gs_text_style = GsText_Alloc(sizeof(GsTextStyle), 0);
    memset(gs_text, 0, sizeof(GsTextState));
    memset(gs_text_style, 0, sizeof(GsTextStyle));
    if (wide_len != 0) {
        gs_text->wide_len = wide_len;
        gs_text->wide_buf = GsText_Alloc(wide_len * 2, 0);
    }

    gs_text->u.f.auto_flush = auto_flush;
    gs_text->u.f.context2 = 0;
    gs_text_style->line_x = 0;
    gs_text_style->clip_left = 0;
    gs_text_style->clip_top = 0;
    gs_text_style->clip_right = 640.0f;
    gs_text_style->clip_bottom = 448.0f;
    GsText_SetEscapeChar('#');
    GsText_SetFlag(1);
}

void GsText_ResetState(void) {
    gs_text_style->align = GS_TEXT_ALIGN_LEFT;
    gs_text_style->default_color = -1;
    gs_text_style->attr.color = -1;
    gs_text_style->pos.x = 0;
    gs_text_style->pos.y = 0;
    gs_text_style->scale_x = 1.0f;
    gs_text_style->scale_y = 1.0f;
    gs_text_style->ruby_scale_x = gs_text_ruby_scale_default;
    gs_text_style->ruby_scale_y = gs_text_ruby_scale_default;
    gs_text_style->attr.ruby = gs_text_style->attr.italic = gs_text_style->attr.bold = 0;
    gs_text_style->italic_slant = 3.0f;
    gs_text_style->line_x = 0;
    gs_text->queue_cursor = (GsTextPacket *)gs_text->queue_base;
    gs_text->queued = 0;
}

void GsText_FlushPacket(void) {
    s32 qwc = 5;

    if (gs_text->packet_base != 0) {
        if (!(gs_text->u.flags & GS_TEXT_FLAG_AUTO_FLUSH)) {
            qwc = 6;
        }

        gs_text->cursor.q->q = 0;
        gs_text->cursor.q->w[0] = qwc | 0x20000000;
        gs_text->cursor.q->w[1] = (uptr)(gs_text->cursor.q + qwc + 1);
        gs_text->cursor.q++;
        if (!(gs_text->u.flags & GS_TEXT_FLAG_AUTO_FLUSH)) {
            gs_text->cursor.q->q = 0;
            gs_text->cursor.q->w[3] = 0x51000005;
            gs_text->cursor.q++;
        }

        gs_text->cursor.q->d[0] = 0x1000000000008004ULL;
        gs_text->cursor.q->d[1] = 0xE;
        gs_text->cursor.q++;
        gs_text->cursor.q->d[0] = 0;
        gs_text->cursor.q->d[1] = 0x3F;
        gs_text->cursor.q++;
        gs_text->cursor.q->d[0] = 0;
        gs_text->cursor.q->d[1] = (gs_text->u.flags & GS_TEXT_FLAG_CONTEXT2) ? 9 : 8;
        gs_text->cursor.q++;
        gs_text->cursor.q->d[0] = 0x31001;
        gs_text->cursor.q->d[1] = (gs_text->u.flags & GS_TEXT_FLAG_CONTEXT2) ? 0x48 : 0x47;
        gs_text->cursor.q++;
        gs_text->cursor.q->d[0] = 0x48;
        gs_text->cursor.q->d[1] = (gs_text->u.flags & GS_TEXT_FLAG_CONTEXT2) ? 0x43 : 0x42;
        gs_text->cursor.q++;
    }
}

s32 GsText_Begin(void) {
    GsTextState *state = gs_text;

    if (state->font == 0) {
        return -1;
    }

    if (++state->u.h.depth != 1) {
        return 0;
    }

    GsText_ResetState();
    gs_text->tag = 0;
    gs_text->u.h.count = 0;
    gs_text->cursor.w = (s32 *)gs_text->packet_base;
    GsText_FlushPacket();

    return 0;
}

s32 GsText_End(void) {
    s32 *depth = &gs_text->u.h.depth;

    if (*depth == 0) {
        return 0;
    }

    if (--*depth != 0) {
        return 0;
    }

    GsText_Kick();
    if ((gs_text->u.flags & GS_TEXT_FLAG_AUTO_FLUSH) && gs_text->u.h.count != 0) {
        GsText_WaitDma();
    }

    return gs_text->u.h.count;
}

void GsText_Kick(void) {
    s32 unused;

    if (gs_text->packet_base != 0) {
        if (gs_text->u.h.count != 0) {
            gs_text->cursor.w -= 0x34;
            if (!(gs_text->u.flags & GS_TEXT_FLAG_AUTO_FLUSH)) {
                gs_text->cursor.w -= 4;
            }

            *gs_text->cursor.w = 0xC;
            if (!(gs_text->u.flags & GS_TEXT_FLAG_AUTO_FLUSH)) {
                (*gs_text->cursor.w)++;
            }
        } else {
            *gs_text->cursor.w = 0;
        }

        if (!(gs_text->u.flags & GS_TEXT_FLAG_AUTO_FLUSH)) {
            *gs_text->cursor.w |= 0x60000000;
        } else {
            *gs_text->cursor.w |= 0x70000000;
        }

        gs_text->cursor.w[1] = 0;
    }
}

/* passes the a1..a7 register save area (va_list contents); gcc va_start keeps an extra struct */
void GsText_Printf(const char *fmt, ...) {
    char buf[512];
#ifdef __R5900
    vsnprintf(buf, 0x1FF, fmt, (char *)__builtin_next_arg(fmt) - 0x38);
#else
    {
        ee_va_list ap;

        __builtin_va_start(ap, fmt);
        vsnprintf(buf, 0x1FF, fmt, ap);
        __builtin_va_end(ap);
    }
#endif
    buf[511] = 0;
    Sjis_ToWide(gs_text->wide_buf, 0x100, (u8 *)buf, -1);
    GsText_DrawString(&gs_text_style->pos.x, gs_text->wide_buf);
}

void GsText_Print(u8 *sjis) {
    Sjis_ToWide(gs_text->wide_buf, 0x100, sjis, -1);
    GsText_DrawString(&gs_text_style->pos.x, gs_text->wide_buf);
}

void GsText_PrintfAt(f32 *pos, const char *fmt, ...) {
    char buf[512];
#ifdef __R5900
    vsnprintf(buf, 0x1FF, fmt, (char *)__builtin_next_arg(fmt) - 0x30);
#else
    {
        ee_va_list ap;

        __builtin_va_start(ap, fmt);
        vsnprintf(buf, 0x1FF, fmt, ap);
        __builtin_va_end(ap);
    }
#endif
    buf[511] = 0;
    Sjis_ToWide(gs_text->wide_buf, 0x100, (u8 *)buf, -1);
    gs_text_style->line_x = pos[0];
    GsText_DrawString(pos, gs_text->wide_buf);
}

void GsText_PrintAt(f32 *pos, u8 *sjis) {
    Sjis_ToWide(gs_text->wide_buf, 0x100, sjis, -1);
    gs_text_style->line_x = pos[0];
    GsText_DrawString(pos, gs_text->wide_buf);
}

s32 GsText_DrawString(f32 *pos, u16 *text) {
    GsTextAttr attr;
    f32 width, height, line_height;
    u16 code;
    GsGlyph *glyph;
    s32 result = 0;

    if (!(gs_text->u.flags & GS_TEXT_FLAG_AUTO_FLUSH) && gs_text->u.h.count >= gs_text->capacity) {
        return 0;
    }

    if (GsText_Begin() == -1) {
        return 0;
    }

    GsText_SetPos(pos);
    if (gs_text_style->align & GS_TEXT_ALIGN_MIDDLE) {
        GsText_Measure(text, &width, &height, 0);
        gs_text_style->pos.y = (s32)(pos[1] - height * 0.5f);
    }

    if (gs_text_style->align & GS_TEXT_ALIGN_HORIZONTAL) {
        GsText_Measure(text, &width, &height, 1);
        if (gs_text_style->align & GS_TEXT_ALIGN_RIGHT) {
            gs_text_style->pos.x = (s32)(pos[0] - width);
        } else if (gs_text_style->align & GS_TEXT_ALIGN_CENTER) {
            gs_text_style->pos.x = (s32)(pos[0] - width * 0.5f);
        }
    }

    attr = GsText_GetAttr();
    line_height = (gs_text->font->height + gs_text_style->line_spacing) * gs_text_style->scale_y;
    while ((code = *(text = GsText_ParseEscape(text, &attr))) != 0) {
        GsText_SetAttr(&attr);
        if (code == '\n') {
            gs_text_style->pos.x = gs_text_style->line_x;
            gs_text_style->pos.y += line_height;
            if (gs_text_style->align & GS_TEXT_ALIGN_HORIZONTAL) {
                GsText_Measure(text + 1, &width, &height, 1);
                if (gs_text_style->align & GS_TEXT_ALIGN_RIGHT) {
                    gs_text_style->pos.x = (s32)(pos[0] - width);
                } else if (gs_text_style->align & GS_TEXT_ALIGN_CENTER) {
                    gs_text_style->pos.x = (s32)(pos[0] - width * 0.5f);
                }
            }
        } else {
            glyph = GsText_FindGlyph(code);
            if (glyph) {
                result = GsText_EmitGlyph(glyph);
                if (result == 1) {
                    if (gs_text->u.flags & GS_TEXT_FLAG_AUTO_FLUSH) {
                        /* Keeping the successful result here reproduces the branch delay slots. */
                        result = 1;
                    } else if (gs_text->u.h.count >= gs_text->capacity) {
                        break;
                    }
                }
            }
        }

        text++;
    }

    GsText_End();

    return result;
}

void GsText_SetEscapeChar(s16 c) {
    gs_text_style->escape_char = c;
}

void GsText_SetLineSpacing(f32 spacing) {
    gs_text_style->line_spacing = spacing;
}

void GsText_SetScale(Vec2 *scale) {
    gs_text_style->scale_x = scale->x;
    gs_text_style->scale_y = scale->y;
}

void GsText_SetRubyScale(Vec2 *scale) {
    gs_text_style->ruby_scale_x = scale->x;
    gs_text_style->ruby_scale_y = scale->y;
}

void GsText_SetScaleUniform(f32 size) {
    Vec2 scale;

    size /= gs_text->font->height;
    scale.x = size;
    scale.y = size;
    GsText_SetScale(&scale);
}

void GsText_SetColor(u32 color) {
    gs_text_style->attr.color = color;
    gs_text_style->default_color = color;
}

void GsText_SetItalicSlant(f32 slant) {
    gs_text_style->italic_slant = slant;
}

void GsText_SetAlign(s32 align) {
    gs_text_style->align = align;
}

void GsText_SetBold(s32 on) {
    gs_text_style->attr.bold = on != 0;
}

void GsText_SetItalic(s32 on) {
    gs_text_style->attr.italic = on != 0;
}

void GsText_SetRuby(s32 on) {
    gs_text_style->attr.ruby = on != 0;
}

void GsText_SetPos(f32 *pos) {
    if (pos != NULL) {
        gs_text_style->pos.x = pos[0];
        gs_text_style->pos.y = pos[1];
    }
}

void GsText_GetPos(f32 *pos) {
    pos[0] = gs_text_style->pos.x;
    pos[1] = gs_text_style->pos.y;
}

void GsText_SetClip(f32 left, f32 right, f32 top, f32 bottom) {
    gs_text_style->clip_left = left;
    gs_text_style->clip_top = top;
    gs_text_style->clip_right = right;
    gs_text_style->clip_bottom = bottom;
}

s32 GsText_Measure(u16 *text, f32 *width, f32 *height, s32 single_line) {
    f32 x;
    f32 y;
    GsTextAttr attr;
    u16 code;
    GsGlyph *glyph;

    y = 0.0f;
    x = y;
    *width = x;
    *height = x;
    y = (gs_text->font->height + gs_text_style->line_spacing) * gs_text_style->scale_y;
    attr = GsText_GetAttr();
    while ((code = *(text = GsText_ParseEscape(text, &attr))) != 0) {
        if (code == 10) {
            if (single_line) {
                return 1;
            }

            x = 0.0f;
            y += (gs_text->font->height + gs_text_style->line_spacing) * gs_text_style->scale_y;
        } else if (attr.ruby == 0) {
            glyph = GsText_FindGlyph(code);
            if (glyph) {
                x += (glyph->bearing + attr.bold) * gs_text_style->scale_x;
                x += glyph->advance * gs_text_style->scale_x;
                if (*width < x) {
                    *width = x;
                }

                if (*height < y) {
                    *height = y;
                }
            }
        }

        text++;
    }

    return 1;
}

GsTextAttr GsText_GetAttr(void) {
    return gs_text_style->attr;
}

void GsText_SetAttr(GsTextAttr *attr) {
    gs_text_style->attr.color = attr->color;
    gs_text_style->attr.bold = attr->bold;
    gs_text_style->attr.italic = attr->italic;
    gs_text_style->attr.ruby = attr->ruby;
}

u16 *GsText_ParseEscape(u16 *p, GsTextAttr *attr) {
    u16 esc;

loop:
    esc = *p;
    if (esc != gs_text_style->escape_char || esc == 0) {
        return p;
    }

    p++;
    if (*p == esc) {
        return p;
    }

    switch (*p) {
    case 'C':
        p = GsText_ParseHex(p + 1, &attr->color);
        goto loop;
    case 'c':
        attr->color = gs_text_style->default_color;
        p++;
        goto loop;
    case 'B':
        attr->bold = 1;
        p++;
        goto loop;
    case 'b':
        attr->bold = 0;
        p++;
        goto loop;
    case 'I':
        attr->italic = 1;
        p++;
        goto loop;
    case 'i':
        attr->italic = 0;
        p++;
        goto loop;
    case 'R':
        attr->ruby = 1;
        p++;
        goto loop;
    case 'r':
        attr->ruby = 0;
        p++;
        goto loop;
    default:
        return p;
    }
}

u16 *GsText_ParseHex(u16 *p, u32 *out) {
    u8 digits[8];
    s32 i, digit;
    u8 byte0, byte1, byte2, byte3;

    if ((u16)(*p - 0x100) < 0x100) {
        byte0 = *p++;
        if ((u16)(*p - 0x100) >= 0x100) {
            return p;
        }

        byte1 = *p++;
        if ((u16)(*p - 0x100) >= 0x100) {
            return p;
        }

        byte2 = *p++;
        if ((u16)(*p - 0x100) >= 0x100) {
            return p;
        }

        byte3 = *p++;
        *out = (byte0 << 24) | (byte1 << 16) | (byte2 << 8) | byte3;

        return p;
    }

    digit = HexDigit(*p);
    if (digit >= 0) {
        digits[0] = digit;
        p++;
        for (i = 1; i < 8; i++) {
            digit = HexDigit(*p);
            if (digit < 0) {
                goto end;
            }

            digits[i] = digit;
            p++;
        }

        *out = (digits[0] << 28) | (digits[1] << 24) | (digits[2] << 20) | (digits[3] << 16) |
               (digits[4] << 12) | (digits[5] << 8) | (digits[6] << 4) | digits[7];
    }

end:

    return p;
}

s32 HexDigit(u16 c) {
    if ((u16)(c - '0') < 10) {
        return c - '0';
    }

    if ((u16)(c - 'a') < 6) {
        return c - 'a' + 10;
    }

    if ((u16)(c - 'A') < 6) {
        return c - 'A' + 10;
    }

    return -1;
}

GsGlyph *GsText_FindGlyph(u16 code) {
    s32 lo, hi, mid;
    GsFontRange *range;

    lo = 0;
    if (gs_text->font == 0) {
        exit(1);
    }

    hi = gs_text->font->range_count - 1;
    while (1) {
        mid = (lo + hi) / 2;
        range = (GsFontRange *)((u8 *)gs_text->font + gs_text->font->ranges) + mid;
        if (code < range->lo) {
            if (lo >= hi) {
                break;
            }

            hi = mid - 1;
            continue;
        }

        if (code > range->hi) {
            if (lo >= hi) {
                break;
            }

            lo = mid + 1;
            continue;
        }

        return (GsGlyph *)((u8 *)gs_text->font + gs_text->font->glyphs) +
               (range->base + code - range->lo);
    }

    return 0;
}

/* 8-aligned: retail copies it with doubleword moves (ld/sd). */
typedef struct {
    f32 x, y;
} GlyphPoint __attribute__((aligned(8)));

s32 GsText_EmitGlyph(GsGlyph *glyph) {
    Vec saved_pos;
    Vec uv0;
    Vec uv1;
    Vec top_left;
    Vec bottom_right;
    GsTextPacket packet;
    f32 offset;
    s32 bearing;

    memset(&top_left, 0, sizeof(Vec));
    top_left.w = 1.0f;
    memset(&bottom_right, 0, sizeof(Vec));
    bottom_right.w = 1.0f;
    offset = 0.0f;
    if (gs_text->font->format == 0x200 && glyph->tag != gs_text->tag) {
        gs_text->tag = glyph->tag;
    }

    if (gs_text_style->attr.bold != 0) {
        Vu0_CopyQword(&saved_pos, &gs_text_style->pos);
        gs_text_style->attr.bold = 0;
        GsText_EmitGlyph(glyph);
        gs_text_style->attr.bold = 1;
        Vu0_CopyQword(&gs_text_style->pos, &saved_pos);
        if (gs_text_style->attr.ruby != 0) {
            gs_text_style->ruby_pos.x += gs_text_style->scale_x * gs_text_style->ruby_scale_x;
        } else {
            gs_text_style->pos.x += gs_text_style->scale_x;
        }
    }

    uv0.x = glyph->u0;
    uv0.y = glyph->v0;
    uv1.x = glyph->u1;
    uv1.y = glyph->v1;
    /* GsText_Init starts with the unscaled path. The hint lets ee-gcc put
     * its coordinate-bias load in the branch-likely delay slot. */
    if (__builtin_expect(gs_text_style->attr.ruby, 0)) {
        bearing = glyph->bearing < 0 ? 0 : glyph->bearing;
        gs_text_style->ruby_pos.x +=
                (f32)bearing * gs_text_style->scale_x * gs_text_style->ruby_scale_x;
        top_left.x = gs_text_style->ruby_pos.x - gs_text_subpixel_bias;
        bottom_right.x = (gs_text_style->ruby_pos.x - gs_text_subpixel_bias) +
                         (f32)glyph->width * gs_text_style->scale_x * gs_text_style->ruby_scale_x;
        top_left.y = gs_text_style->ruby_pos.y - gs_text_subpixel_bias;
        bottom_right.y =
                (gs_text_style->ruby_pos.y - gs_text_subpixel_bias) +
                (f32)gs_text->font->height * gs_text_style->scale_y * gs_text_style->ruby_scale_y;
        gs_text_style->ruby_pos.x +=
                (f32)glyph->advance * gs_text_style->scale_x * gs_text_style->ruby_scale_x;
    } else {
        gs_text_style->ruby_pos.x = gs_text_style->pos.x;
        gs_text_style->ruby_pos.y = gs_text_style->pos.y - (f32)gs_text->font->height *
                                                                   gs_text_style->scale_y *
                                                                   gs_text_style->ruby_scale_y;
        bearing = glyph->bearing < 0 ? 0 : glyph->bearing;
        gs_text_style->pos.x += (f32)bearing * gs_text_style->scale_x;
        top_left.x = gs_text_style->pos.x - gs_text_subpixel_bias;
        bottom_right.x = (gs_text_style->pos.x - gs_text_subpixel_bias) +
                         (f32)glyph->width * gs_text_style->scale_x;
        top_left.y = gs_text_style->pos.y - gs_text_subpixel_bias;
        bottom_right.y = (gs_text_style->pos.y - gs_text_subpixel_bias) +
                         (f32)gs_text->font->height * gs_text_style->scale_y;
        gs_text_style->pos.x += (f32)glyph->advance * gs_text_style->scale_x;
    }

    {
        GsTextStyle *style = gs_text_style;
        GlyphPoint corners[] = { { top_left.x + offset, top_left.y },
            { bottom_right.x + offset, bottom_right.y } };

        if (style->clip_right < corners[0].x || corners[1].x < style->clip_left ||
                style->clip_bottom < corners[0].y || corners[1].y < style->clip_top) {
            packet.clip = 1;
        } else {
            packet.clip = 0;
        }
    }
    if (packet.clip == 1) {
        return 0;
    }

    offset = (f32)gs_text_style->attr.italic * gs_text_style->italic_slant * gs_text_style->scale_x;
    GsText_SetVertex(&packet, 0, top_left.x + offset, top_left.y, uv0.x, uv0.y);
    GsText_SetVertex(&packet, 1, bottom_right.x + offset, top_left.y, uv1.x, uv0.y);
    GsText_SetVertex(&packet, 2, top_left.x, bottom_right.y, uv0.x, uv1.y);
    GsText_SetVertex(&packet, 3, bottom_right.x, bottom_right.y, uv1.x, uv1.y);
    packet.tag = gs_text->tag;
    if (gs_text->packet_base != 0) {
        GsText_EmitQuad(&packet);
    }

    if (gs_text->queue_cursor != 0) {
        *gs_text->queue_cursor++ = packet;
        gs_text->queued++;
        if ((uptr)gs_text->queue_cursor >= gs_text->queue_base + gs_text->queue_bytes) {
            gs_text->queue_cursor = 0;
        }
    }

    return 1;
}

/* PORTING: waits on D2_CHCR/GIF_STAT, then sends the chain at gs_text->packet_base on the GIF DMA
   channel (source-chain mode, CHCR 0x145) and waits again. A host must not spin on these registers
   and hands the chain to its GS emulation. */
void GsText_WaitDma(void) {
    FlushCache(0);
    do {
        while (*D2_CHCR & 0x100)
            ;
    } while (*GIF_STAT & 0xC00);

    *D2_QWC = 0;
    *D2_MADR = 0;
    *D2_TADR = gs_text->packet_base;
    FlushCache(0);
    *D2_CHCR = 0x145;
    do {
        while (*D2_CHCR & 0x100)
            ;
    } while (*GIF_STAT & 0xC00);
}

void GsText_SetVertex(GsTextPacket *packet, s32 index, f32 x, f32 y, f32 u, f32 v) {
    packet->vertices[index].pos[0] = x;
    packet->vertices[index].pos[1] = y;
    packet->vertices[index].uv.f[0] = u;
    packet->vertices[index].uv.f[1] = v;
    packet->vertices[index].color.w = gs_text_style->attr.color;
}

s32 GsText_EmitQuad(GsTextPacket *packet) {
    s32 qwc;

    qwc = 0xC;
    if (!(gs_text->u.flags & GS_TEXT_FLAG_AUTO_FLUSH)) {
        qwc = 0xD;
    }

    gs_text->cursor.q->q = 0;
    gs_text->cursor.q->w[0] = qwc | 0x20000000;
    gs_text->cursor.q->w[1] = (uptr)(gs_text->cursor.q + qwc + 1);
    gs_text->cursor.q++;
    if (!(gs_text->u.flags & GS_TEXT_FLAG_AUTO_FLUSH)) {
        gs_text->cursor.q->q = 0;
        gs_text->cursor.q->w[3] = 0x5100000C;
        gs_text->cursor.q++;
    }

    gs_text->cursor.q->d[0] = ((((u64)(((u8)(gs_text->u.flags >> 50)) & 1) << 9) | 0x54) << 47) |
                              0xB000400000008001ULL;
    gs_text->cursor.q->d[1] = 0x0525252521EEULL;
    gs_text->cursor.q++;
    gs_text->cursor.q->d[0] = gs_text->tex[packet->tag].tex0;
    gs_text->cursor.q->d[1] = 6;
    gs_text->cursor.q++;
    gs_text->cursor.q->d[0] = gs_text->tex[packet->tag].tex1;
    gs_text->cursor.q->d[1] = 0x14;
    gs_text->cursor.q++;
    gs_text->cursor.q->w[0] = packet->vertices[0].color.b[2];
    gs_text->cursor.q->w[1] = packet->vertices[0].color.b[1];
    gs_text->cursor.q->w[2] = packet->vertices[0].color.b[0];
    gs_text->cursor.q->w[3] = packet->vertices[0].color.b[3];
    gs_text->cursor.q++;
    GsText_EmitTag(packet->vertices);
    if (++gs_text->u.h.count >= gs_text->capacity) {
        if (gs_text->u.flags & GS_TEXT_FLAG_AUTO_FLUSH) {
            GsText_Kick();
            GsText_WaitDma();
            gs_text->cursor.w = (s32 *)gs_text->packet_base;
            gs_text->u.h.count = 0;
        }

        return -1;
    }

    return 0;
}

typedef union {
    s128 q;
    s32 w[4];
} Q;

void GsText_EmitTag(GsTextVertex *vert) {
    s32 i;
    Q xyz;
    f32 y;
    s32 **xyz_slot;
    s32 *xyz_dst;
    GsTextState *state;

    for (i = 0; i < 4; i++, vert++) {
        gs_text->cursor.w[0] = vert->uv.w[0];
        gs_text->cursor.w[1] = vert->uv.w[1];
        gs_text->cursor.w[2] = 0x3F800000;
        {
            s32 **uv_slot = &gs_text->cursor.w;
            s32 *uv_dst = *uv_slot;

            uv_dst[3] = 0;
            uv_dst += 4;
            *uv_slot = uv_dst;
        }
        xyz.w[0] = (vert->pos[0] + 1728.0f) * 16.0f;
        y = 224.0f - vert->pos[1];
        state = gs_text;
        if (state->u.flags & (GS_TEXT_FLAG_HALF_Y)) {
            y *= 0.5f;
        }

        xyz.w[1] = (2048.0f - y) * 16.0f;
        xyz.w[2] = 0x1000000;
        xyz.w[3] = 0;
        xyz_slot = &state->cursor.w;
        xyz_dst = *xyz_slot;
        *(s128 *)xyz_dst = xyz.q;
        xyz_dst += 4;
        *xyz_slot = xyz_dst;
    }
}
