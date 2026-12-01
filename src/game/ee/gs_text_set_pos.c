#include "game/ee.h"

void GsText_SetPos(f32 *pos) {
    if (pos != NULL) {
        gs_text_style_00201E60->pos.x = pos[0];
        gs_text_style_00201E60->pos.y = pos[1];
    }
}
