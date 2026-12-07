#include "game/ui.h"
#include "game/ee.h"
#include "game/file_hash.h"

/* A glyph of the font file: GsGlyph's layout, its sizes read unsigned here. */
typedef struct {
    f32 u0, v0, u1, v1;
    u16 bearing, width, advance, page;
} FontGlyph;

static FontGlyph *Font_FindGlyph(GsFont *font, u16 ch);

u8 menu_list_pos_buf[4096];
u8 menu_list_items_buf[4096];
TextGlyph text_glyphs[1024];
u16 text_wide_buf[1024];
Texture *font_textures[4];
MemPoolBlock *font_tex_file;
GsFont **font_file;
GsFont *ui_font;
MemPool *font_pool;
s32 text_glyph_count;

s32 Text_Render(TextParam *t, UiColor col) {
    f32 x;
    f32 y;
    s32 ret;
    s32 glyph_no;
    u16 ch;
    const u16 *s;
    u32 code;
    u8 base_alpha;
    FontGlyph *glyph;
    f32 fade;
    Texture *tex;
    TextGlyph *out;

    y = x = 0.0f;
    ret = 0;
    glyph_no = 0;
    s = 0;
    if (t->len == 0) {
        return 0;
    }

    if (t->text == 0) {
        return 0;
    }

    switch (t->wide) {
    case TEXT_NARROW:
        Sjis_ToWide((u16 *)(text_wide_buf), (s32)(0x800), t->text, t->len);
        s = text_wide_buf;
        break;
    case TEXT_WIDE:
        s = t->text;
        break;
    }

    ch = 0xFFFF;
    switch (t->align) {
    case TEXT_ALIGN_LEFT:
        x = 4.0f;
        break;
    case TEXT_ALIGN_CENTER:
        x = 4.0f - 0.5f * Text_MeasureWidth(s, t->spacing, t->scale, t->width_scale);
        break;
    case TEXT_ALIGN_RIGHT:
        x = 4.0f - Text_MeasureWidth(s, t->spacing, t->scale, t->width_scale);
        break;
    }

    while (ch) {
        base_alpha = col.c.a;
        s = Text_ParseEscape(s, col.b);
        ch = *s;
        fade = t->fade_rate * (t->fade_time - (f32)glyph_no * t->fade_delay);
        if (!(fade <= 1.0f)) {
            fade = 1.0f;
        }

        if (fade < 0.0f) {
            fade = 0.0f;
        }

        col.c.a = u2fScale(col.c.a, fade);
        if (col.c.a >= 0x80) {
            ret = 1;
        } else {
            ret = 0;
        }

        if (t->period_break == 0) {
            code = (u16)ch;
            if (code == 10) {
                switch (t->align) {
                case TEXT_ALIGN_LEFT:
                    x = 4.0f;
                    break;
                case TEXT_ALIGN_CENTER:
                    x = 4.0f -
                        0.5f * Text_MeasureWidth(s + 1, t->spacing, t->scale, t->width_scale);
                    break;
                case TEXT_ALIGN_RIGHT:
                    x = 4.0f - Text_MeasureWidth(s + 1, t->spacing, t->scale, t->width_scale);
                    break;
                }

                y += 24.0f * t->scale;
                goto next;
            }
        } else {
            code = (u16)ch;
            if (code == 10) {
                goto next;
            }
        }

        if (t->wrap_width != 0 && !(x <= u2f(t->wrap_width))) {
            switch (t->align) {
            case TEXT_ALIGN_LEFT:
                x = 4.0f;
                break;
            case TEXT_ALIGN_CENTER:
                x = 4.0f - 0.5f * Text_MeasureWidth(s, t->spacing, t->scale, t->width_scale);
                break;
            case TEXT_ALIGN_RIGHT:
                x = 4.0f - Text_MeasureWidth(s, t->spacing, t->scale, t->width_scale);
                break;
            }

            y += 24.0f * t->scale;
        }

        if (code != 0) {
            glyph_no++;
            glyph = Font_FindGlyph(ui_font, ch);
            if (glyph == 0) {
                glyph = Font_FindGlyph(ui_font, 0xFF1F);
            }

            if (glyph != 0) {
                Vec rect = { 0 };
                f32 u0, v0, th, tw, du, dv;

                rect.x = t->x + x;
                rect.y = t->y + y;
                rect.z = t->x + x +
                         (text_glyph_height / 22.0f) *
                                 (t->width_scale * u2fScale(glyph->width, t->scale));
                rect.w = t->y + y + text_glyph_height * t->scale;
                tex = font_textures[glyph->page];
                u0 = glyph->u0;
                v0 = glyph->v0;
                th = 1 << tex->tex0.TH;
                out = &text_glyphs[text_glyph_count];
                tw = 1 << tex->tex0.TW;
                /* du and dv are computed before the glyph is written: the retail order. */
                du = tw * (glyph->u1 - u0) - 0.5f;
                dv = th * (glyph->v1 - v0) - 0.5f;
                out->tex = tex;
                out->rect[0] = rect.x;
                out->rect[1] = rect.y;
                out->rect[2] = rect.z;
                out->rect[3] = rect.w;
                out->uv[0] = u0 * tw;
                out->uv[1] = v0 * th;
                out->uv[2] = du;
                out->uv[3] = dv;
                out->color.w = col.w;
                text_glyph_count++;
                if (t->fixed_pitch) {
                    x += (f32)t->spacing;
                } else {
                    x += (f32)(t->spacing + 2) +
                         (text_glyph_height / 22.0f) *
                                 (t->width_scale * u2fScale(glyph->advance, t->scale));
                }
            }

            col.c.a = base_alpha;
            if (t->period_break && code == 0x3002) {
                switch (t->align) {
                case TEXT_ALIGN_LEFT:
                    x = 4.0f;
                    break;
                case TEXT_ALIGN_CENTER:
                    x = 4.0f - 0.5f * Text_MeasureWidth(s, t->spacing, t->scale, t->width_scale);
                    break;
                case TEXT_ALIGN_RIGHT:
                    x = 4.0f - Text_MeasureWidth(s, t->spacing, t->scale, t->width_scale);
                    break;
                }

                y += 24.0f * t->scale;
            }
        }

next:
        s++;
    }

    return ret;
}

void Font_Load(MemPool *pool) {
    u32 size;

    font_pool = pool;
    Arc_LoadFile(FILE_FONT_TDC, pool, &font_tex_file, &size);
    Arc_LoadFile(FILE_FONT_GLYPHS, pool, &font_file, &size);
    font_textures[0] = Tex_Find(Tex_HashName("sta_font_00"), font_tex_file);
    font_textures[1] = Tex_Find(Tex_HashName("sta_font_01"), font_tex_file);
    font_textures[2] = Tex_Find(Tex_HashName("sta_font_02"), font_tex_file);
    ui_font = *font_file;
    /* Elsewhere a pointer need not fit the file's 4-byte field: the offsets stay offsets
       (FONT_TABLE). */
    if (PLATFORM_PS2) {
        ui_font->ranges = (uptr)((u8 *)ui_font + ui_font->ranges);
        ui_font->glyphs = (uptr)((u8 *)ui_font + ui_font->glyphs);
    }
}

/* A table of the UI font: the pointer Font_Load relocated it to, or its offset in the file. */
#define FONT_TABLE(font, field) \
    (PLATFORM_PS2 ? (u8 *)(uptr)(font)->field : (u8 *)(font) + (font)->field)

static FontGlyph *Font_FindGlyph(GsFont *font, u16 ch) {
    GsFontRange *range;
    s32 lo;
    s32 hi;
    s32 mid;

    if (font == NULL) {
        return NULL;
    }

    lo = 0;
    hi = font->range_count - 1;
    for (;;) {
        mid = (lo + hi) / 2;
        range = &((GsFontRange *)FONT_TABLE(font, ranges))[mid];
        if (ch < range->lo) {
            if (!(lo < hi)) {
                break;
            }

            hi = mid - 1;
        } else if (range->hi < ch) {
            if (!(lo < hi)) {
                break;
            }

            lo = mid + 1;
        } else {
            return &((FontGlyph *)FONT_TABLE(font, glyphs))[range->base + ch - range->lo];
        }
    }

    return NULL;
}

f32 Text_MeasureWidth(const u16 *s, s32 spacing, f32 scale, f32 width_scale) {
    f32 width;
    FontGlyph *glyph;
    s32 color;

    width = 0.0f;
    while (*s != 10 && *s != 0) {
        s = Text_ParseEscape(s, (u8 *)&color);
        glyph = Font_FindGlyph(ui_font, (u32)*s);
        if (glyph == NULL) {
            glyph = Font_FindGlyph(ui_font, 0xFF1F);
        }

        if (glyph != NULL) {
            width += (f32)(spacing + 2) +
                     (text_glyph_height / 22.0f) * (width_scale * u2fScale(glyph->advance, scale));
        }

        s++;
    }

    return width;
}

f32 text_glyph_height = 22.0f;
