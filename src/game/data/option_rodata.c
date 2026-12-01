#include "common.h"

/* rodata_001FCE08: the game's data at 0x001FCE08..., one object per label. */
/* used by: option */

const char str_sound_setting_001FCE08[0xe] = "SOUND SETTING\000";
const char option_rodata_001FCE18[0x18] __attribute__((aligned(8))) =
        "SCREEN SETTING\000\000\000\000\000\000\000\000\000\000";
const char option_rodata_001FCE30[0x1d] __attribute__((aligned(8))) =
        "CONTROLLER\012          SETTING\000";
const char option_rodata_001FCE50[0x10] __attribute__((aligned(8))) =
        "QUIT GAME\000\000\000\000\000\000\000";
const char str_mono_001FCE60[0x5] = "MONO\000";
const char str_stereo_001FCE68[0x7] = "STEREO\000";
const char option_rodata_001FCE70[0x18] __attribute__((aligned(8))) =
        "Dolby ProLogic II\000\000\000\000\000\000\000";
const char str_sound_001FCE88[0x6] = "SOUND\000";
const char option_rodata_001FCE90[0x10] __attribute__((aligned(8))) =
        "BGM VOLUME\000\000\000\000\000\000";
const char option_rodata_001FCEA0[0x10] __attribute__((aligned(8))) =
        "SE VOLUME\000\000\000\000\000\000\000";
const char option_rodata_001FCEB0[0x10] __attribute__((aligned(8))) =
        "MOVE EFFECT\000\000\000\000\000";
const char str_screen_ratio_001FCEC0[0xd] = "SCREEN RATIO\000";
const char option_rodata_001FCED0[0x10] __attribute__((aligned(8))) =
        "BRIGHTNESS\000\000\000\000\000\000";
const s32 option_rodata_001FCEE0[0x2] = { 0x333a34, 0 };
const char str169_001FCEE8[0x5] = "16:9\000";
const char option_rodata_001FCEF0[0x30] __attribute__((aligned(8))) =
        "16:9(LB)\000\000\000\000\000\000\000\000VIBRATION\000\000\000\000\000\000\000KEY ASSIGN\000\000\000\000\000\000";

const s32 option_rodata_001FCF20[0x4]
        __attribute__((aligned(8))) = { 0x43835e83, 0x50827683, 0, 0 };

const s32 option_rodata_001FCF30[0x4]
        __attribute__((aligned(8))) = { 0x43835e83, 0x51827683, 0, 0 };

const s32 option_rodata_001FCF40[0x4]
        __attribute__((aligned(8))) = { 0x43835e83, 0x52827683, 0, 0 };

const s32 option_rodata_001FCF50[0x6] __attribute__((aligned(8))) = { 0x43835e83, 0x52827683,
    -0x757cba7f, 0x5b816f83, 0x5883, 0 };

const s32 option_rodata_001FCF68[0x6]
        __attribute__((aligned(8))) = { 0x43835e83, 0x53827683, 0, 0, 0, 0 };

const s32 option_rodata_001FCF80[0x6] __attribute__((aligned(8))) = { 0x43835e83, 0x53827683,
    -0x757cba7f, 0x5b816f83, 0x5883, 0 };

const s32 option_rodata_001FCF98[0x2] = { -0x516c2578, 0 };

const s32 option_rodata_001FCFA0[0x4]
        __attribute__((aligned(8))) = { -0x516c2578, -0x66fba7f, 0xf189, 0 };

const s32 option_rodata_001FCFB0[0x4]
        __attribute__((aligned(8))) = { -0x516c2578, -0x7471ba7f, 0x5f93, 0 };

const s32 option_rodata_001FCFC0[0x2] = { -0xe760670, 0 };

const s32 option_rodata_001FCFC8[0x4]
        __attribute__((aligned(8))) = { -0x426a4973, -0x25778c73, 0xae93, 0 };

const s32 option_rodata_001FCFD8[0x4]
        __attribute__((aligned(8))) = { -0x426aba77, -0x25778c73, 0xae93, 0 };

const s32 option_rodata_001FCFE8[0x2] = { 0x5f938b8e, 0xe38f };
const s32 option_rodata_001FCFF0[0x2] = { 0x5f938b8e, 0xba89 };
const f32 option_rodata_001FCFF8[0x2] = { 4.7034407f, 0.0f };

const s32 option_rodata_001FD000[0x4]
        __attribute__((aligned(8))) = { -0x12756f6b, 0x588dcf95, 0, 0 };

const s32 option_rodata_001FD010[0x4]
        __attribute__((aligned(8))) = { 0x78834383, 0x67839383, 0, 0 };

const s32 option_rodata_001FD020[0x4]
        __attribute__((aligned(8))) = { 0x6a838183, 0x5b818583, 0, 0 };

const s32 option_rodata_001FD030[0x4]
        __attribute__((aligned(8))) = { -0x787ca97d, 0x67835b81, 0x62834a83, 0x6783 };

const s32 option_rodata_001FD040[0x2] = { 0x5b817c83, 0x5983 };
const s32 option_rodata_001FD048[0x2] = { 0, 0 };
const s32 option_rodata_001FD050[0x2] = { -0x7d73aa73, 0 };

const s32 option_rodata_001FD058[0x4]
        __attribute__((aligned(8))) = { -0x7d73aa73, -0x70f5ba7f, -0x700f769b, 0x9c };

const s32 option_rodata_001FD068[0x4]
        __attribute__((aligned(8))) = { -0x7d73aa73, -0x526bba7f, 0xcb8e, 0 };

const s32 option_rodata_001FD078[0x4]
        __attribute__((aligned(8))) = { -0xe760670, -0x7471ba7f, 0x5f93, 0 };

const s32 option_rodata_001FD088[0x2] = { -0x66f4973, 0xf189 };

const s32 option_rodata_001FD090[0x1c] __attribute__((aligned(8))) = { -0x66fba77, 0xf189, 0x4e4f,
    0, 0x46464f, 0, 0, 0, 0x7050604, 0xb0a0908, 0xc0d0101, 0x1506140f, 0xa090807, 0xd00000b,
    0x12100f0c, 0x9081211, 0x1010b0a, 0x10020c0d, 0x8121112, 0x10b0a09, 0x20c0d01, 0x12111210,
    0xb0a0908, 0xc0d0000, 0x11121013, 0xa090812, 0xd00000b, 0x130c };
