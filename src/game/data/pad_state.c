#include "common.h"

/* The state of the pad module (src/game/ee/pad_*.c, ee-gcc): eight slots of
   0x1C0 bytes (the scePad DMA buffer, then the read record at +0x100). Its
   code reaches the slots through this name and the records through
   sound_driver_call_bss_004B6A00 (+0x100, config/data_aliases.txt). It moves
   into the module when the pad files become one (see the unit map). */
u8 pad_state_004B6900[0xE40];
