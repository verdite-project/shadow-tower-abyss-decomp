#include "game/ee.h"

u16 *GsText_ParseEscape(u16 *p, GsTextAttr *attr) {
    u16 c;

loop:
    c = *p;
    if (c != gs_text_style_00201E60->escape_char || c == 0) {
        return p;
    }
    p++;
    if (*p == c) {
        return p;
    }
    switch (*p) {
    case 'C':
        p = GsText_ParseHex(p + 1, &attr->color);
        goto loop;
    case 'c':
        attr->color = gs_text_style_00201E60->default_color;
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
