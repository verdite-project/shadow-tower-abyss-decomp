#include "game/input_port.h"
#include "sdk/libpad.h"

s32 Pad_Read(PadPort *s, s32 port, s32 slot) {
    PadRecord r;
    s32 id;

    id = s->type;
    if (scePadRead(port, slot, (u8 *)&r) == 0) {
        return 0;
    }
    if (r.status == 0) {
        s->type = r.id >> 4;
        if (id != 0 && s->type != id) {
            return -1;
        }
        s->rec = r;
        s->rec.buttons = ~s->rec.buttons;
    }
    return 1;
}
