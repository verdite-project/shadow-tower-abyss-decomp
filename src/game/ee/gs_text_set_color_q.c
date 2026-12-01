#include "game/ee.h"

void GsText_SetAttr(GsTextAttr *attr) {
    gs_text_style_00201E60->attr.color = attr->color;
    gs_text_style_00201E60->attr.bold = attr->bold;
    gs_text_style_00201E60->attr.italic = attr->italic;
    gs_text_style_00201E60->attr.ruby = attr->ruby;
}
