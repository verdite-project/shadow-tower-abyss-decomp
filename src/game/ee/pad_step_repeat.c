#include "game/input_port.h"

void Pad_StepRepeat(PadPort *s) {
    s32 i;
    u16 m;
    PadRepeat *t;

    s->rec.repeated = 0;
    for (i = 0; i < 16; i++) {
        m = 1 << i;
        if (s->repeat_mask & m) {
            t = &s->repeat[i];
            if (!(s->rec.buttons & m)) {
                t->state = 0;
            } else if (s->rec.pressed & m) {
                s->rec.repeated |= m;
                t->state = 1;
                t->count = t->delay;
            } else if (--t->count == 0) {
                s->rec.repeated |= m;
                t->state = 2;
                t->count = t->interval;
            }
        }
    }
}
