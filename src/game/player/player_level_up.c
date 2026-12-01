#include "m2c.h"

s32 Snd_PlaySe(s32, s32); /* extern */

void Player_PlayLevelUpSe(s32 arg0) {
    if (arg0 != 0) {
        Snd_PlaySe(0x140, 0x7F);
        return;
    }
    Snd_PlaySe(0x13C, 0x7F);
}
