#include "m2c.h"

#include "game/sound.h"

void Player_PlayLevelUpSe(s32 arg0) {
    if (arg0 != 0) {
        Snd_PlaySe(0x140, 0x7F);
        return;
    }
    Snd_PlaySe(0x13C, 0x7F);
}
