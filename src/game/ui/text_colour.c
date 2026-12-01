#include "game/gfx_types.h"
/* One 0x60-byte text colour entry.
 * cf. KFIV's Message_GetColor (kfiv-decomp src/game/ui/message.c). */

extern TextColourSlot text_colour_bss_0030D9A0[];

TextColourSlot *TextColour_Get(int colour) {
    return &text_colour_bss_0030D9A0[colour];
}
