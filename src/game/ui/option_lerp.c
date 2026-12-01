#include "game/data.h"
#include "sdk/math.h"
#include "game/ui.h"

typedef struct {
    s32 x0;
    s32 x4;
    u8 p8[2];
    u8 xA;
    u8 pB[3];
    u8 xE;
} O;

extern Flags8 option_bss_004A10DC[];

void Snd_PlaySe(s32, s32);

s32 option_lerp_sbss_00202138;
s32 option_lerp_sbss_00202134;

void Option_LerpLayout(s32 i, UiAnimDraw *a, UiAnimList *b) {
    UiAnim *info;
    f32 d;
    f32 h;
    f32 v;

    UiAnim_Get(0xD, &info);
    if (option_sbss_00202128 == 1) {
        if (i < option_bss_004A10D0[0]) {
            d = a->keys[a->key_count - 1].t - option_lerp_bss_004A10B0[i];
            h = 0.5f * d;
            if (!(fabsf(d) <= 0.01f)) {
                option_lerp_bss_004A10B0[i] = a->t = h + option_lerp_bss_004A10B0[i];
            } else {
                a->t = option_lerp_bss_004A10B0[i];
            }
        } else if (i > option_bss_004A10D0[0]) {
            d = a->keys[0].t - option_lerp_bss_004A10B0[i];
            h = 0.5f * d;
            if (!(fabsf(d) <= 0.01f)) {
                option_lerp_bss_004A10B0[i] = a->t = h + option_lerp_bss_004A10B0[i];
            } else {
                a->t = option_lerp_bss_004A10B0[i];
            }
        } else {
            info->delta = 0.5f * (info->target - b->pos);
            if (!(fabsf(info->target - b->pos) <= 0.01f)) {
                b->pos = b->pos + info->delta;
            }
            option_lerp_bss_004A10B0[i] = a->t = b->pos - (f32)i;
        }
    } else if (option_sbss_00202128 == 2) {
        if (i == 0) {
            option_lerp_sbss_00202134 = 1;
        }
        if (i != option_bss_004A10D0[0]) {
            if (option_bss_004A10D0[0] - i + 2 >= 0) {
                d = (b->pos - (f32)i) - option_lerp_bss_004A10B0[i];
                h = 0.5f * d;
                if (!(fabsf(d) <= 0.01f)) {
                    option_lerp_bss_004A10B0[i] = a->t = h + option_lerp_bss_004A10B0[i];
                    option_lerp_sbss_00202134 = 0;
                } else {
                    a->t = option_lerp_bss_004A10B0[i];
                }
            }
        } else {
            a->t = option_lerp_bss_004A10B0[i];
        }
        if (i == b->count - 1 && option_lerp_sbss_00202134) {
            option_sbss_00202128 = 0;
        }
    } else if (option_sbss_00202128 == 3) {
        v = a->keys[0].t;
        if (i == 0) {
            option_lerp_sbss_00202138 = 1;
        }
        if (option_lerp_bss_004A10B0[i] < 1.99f && !(option_lerp_bss_004A10B0[i] <= v + 0.01f)) {
            d = v - option_lerp_bss_004A10B0[i];
            h = 0.5f * d;
            if (!(fabsf(d) <= 0.01f)) {
                option_lerp_bss_004A10B0[i] = a->t = h + option_lerp_bss_004A10B0[i];
                option_lerp_sbss_00202138 = 0;
            } else {
                a->t = option_lerp_bss_004A10B0[i];
            }
        } else {
            a->t = option_lerp_bss_004A10B0[i];
        }
        if (i == b->count - 1 && option_lerp_sbss_00202138) {
            option_sbss_00202128 = 0;
            b->pos = v;
            info->target = v;
        }
    } else {
        a->t = b->pos - (f32)i;
    }
}

void OptionProc_Back(O *o) {
    if (o->x4 & 0x2000) {
        option_bss_004A10DC[0].f.b3 = 0;
        o->xA = 2;
        o->x0 = 0x16;
        o->x4 = 0;
        Snd_PlaySe(0x67, o->xE);
    }
}

/* .bss */
extern f32 option_lerp_bss_004A10B0[0x4];
