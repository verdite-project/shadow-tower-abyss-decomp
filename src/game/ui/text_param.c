#include "game/ui.h"

void TextParam_Init(TextParam *t, void *text, u64 len) {
    *(u64 *)&t->x = 0;
    t->fade_time = 0;
    t->width_scale = 1.0f;
    t->scale = 1.0f;
    t->fade_rate = 0.1f;
    t->fade_delay = 1.6f;
    t->spacing = 0;
    t->wrap_width = 0;
    t->fixed_pitch = 0;
    t->text = text;
    t->len = len;
    t->wide = 0;
    t->align = 0;
    t->period_break = 0;
}
