#include "common.h"
#include "obj3d.h"

/* bss_004AC970: the game's .bss from 0x004AC970, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: item_object, item_object_spawn, map */

s32 item_object_bss_004B4B88[0x2];
s32 *item_object_bss_004B4B84[0x1];
u8 item_object_bss_004B4B80[0x4];
s32 item_object_bss_004B4B70[0x4];
Obj3D item_object_bss_004AE370[2][64];
Obj3D item_object_bss_004AC970[2][16];
