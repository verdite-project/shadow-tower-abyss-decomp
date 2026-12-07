#include "game/gfx.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/sound.h"
#include "game/input.h"
#include "sdk/math.h"
#include "sdk/eekernel.h"

static void UiAnim_Bind(UiAnimDraw *draw, UiAnimList *list);
static void UiAnim_Draw(UiAnimDraw *draw);
static void UiProc_DrawIcon(UiSpriteDraw *s, s32 unused, u32 mode, s32 show_arrows);
static void Ui_DrawScrollBar(f32 *track, s32 first, s32 last, s32 row);
static void UiAnim_Step(s32 i);
static void UiProc_DrawText(UiSpriteDraw *s, s32 id, u32 mode, UiAnimEntry *entry);

UiAnim ui_anims[24];
ArrowSwing ui_arrow_swing;
f32 ui_scroll_frame_ex_slide;
f32 ui_scroll_frame_slide;
f32 ui_arrow_alpha;
f32 ui_scroll_bar_pos;
s32 ui_red_count;
sptr ui_red_table;
s32 ui_badge_count;
sptr ui_badge_table;
s32 title_card_scan_step;

void Ui_DrawScrollFrameEx(s32 shown, s32 show_arrows, s32 first, s32 last, s32 row) {
    UiElem elem;
    Qword track;
    UiSpriteGroup *groups;
    u32 i;
    UiList *list;
    f32 target;
    f32 step;

    list = MenuLayout_Get(LAYOUT_OPTION)->lists[4];
    groups = MenuLayout_GetGroups(LAYOUT_OPTION);
    if (shown) {
        target = 1.0f;
    } else {
        ui_arrow_swing.angle = 0;
        target = 0.0f;
        ui_arrow_swing.dx_neg = 0.0f;
        ui_arrow_swing.dx = 0.0f;
    }

    step = 0.25f * (target - ui_scroll_frame_ex_slide);
    ui_arrow_swing.angle += 5;
    ui_arrow_swing.angle %= 180;
    ui_arrow_swing.dx = 10.0f * sinf(PI * ui_arrow_swing.angle / 180.0f);
    ui_arrow_swing.dx_neg = -10.0f * sinf(PI * ui_arrow_swing.angle / 180.0f);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        elem.x -= 80.0f * (1.0f - ui_scroll_frame_ex_slide);
        elem.y = 166.0f;
        Ui_DrawList(&elem, &groups[list->elems[i].group], UiProc_DrawIcon, show_arrows);
    }

    track = ui_scroll_track_ex[0];
    track.f[0] -= 80.0f * (1.0f - ui_scroll_frame_ex_slide);
    track.f[2] -= 80.0f * (1.0f - ui_scroll_frame_ex_slide);
    Ui_DrawScrollBar((f32 *)&track, first, last, row);
    ui_scroll_frame_ex_slide += step;
    if (ui_scroll_frame_ex_slide > 1.0f) {
        ui_scroll_frame_ex_slide = 1.0f;
    }

    if (ui_scroll_frame_ex_slide < 0.0f) {
        ui_scroll_frame_ex_slide = 0.0f;
    }
}

void Ui_DrawScrollFrame(s32 shown, s32 first, s32 last, s32 row) {
    UiElem elem;
    Qword track;
    UiSpriteGroup *groups;
    u32 i;
    UiList *list;
    f32 target;
    f32 step;

    list = MenuLayout_Get(LAYOUT_OPTION)->lists[4];
    groups = MenuLayout_GetGroups(LAYOUT_OPTION);
    if (shown) {
        target = 1.0f;
    } else {
        ui_arrow_swing.angle = 0;
        target = 0.0f;
        ui_arrow_swing.dx_neg = 0.0f;
        ui_arrow_swing.dx = 0.0f;
    }

    step = 0.25f * (target - ui_scroll_frame_slide);
    ui_arrow_swing.angle += 5;
    ui_arrow_swing.angle %= 180;
    ui_arrow_swing.dx = 10.0f * sinf(PI * ui_arrow_swing.angle / 180.0f);
    ui_arrow_swing.dx_neg = -10.0f * sinf(PI * ui_arrow_swing.angle / 180.0f);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    for (i = 0; i < list->count; i++) {
        elem = list->elems[i];
        elem.x -= 80.0f * (1.0f - ui_scroll_frame_slide);
        Ui_DrawList(&elem, &groups[list->elems[i].group], UiProc_DrawIcon, (s32)(1));
    }

    track = ui_scroll_track[0];
    track.f[0] -= 80.0f * (1.0f - ui_scroll_frame_slide);
    track.f[2] -= 80.0f * (1.0f - ui_scroll_frame_slide);
    Ui_DrawScrollBar((f32 *)&track, first, last, row);
    ui_scroll_frame_slide += step;
    if (ui_scroll_frame_slide > 1.0f) {
        ui_scroll_frame_slide = 1.0f;
    }

    if (ui_scroll_frame_slide < 0.0f) {
        ui_scroll_frame_slide = 0.0f;
    }
}

s32 UiAnim_IsDone(s32 i) {
    s32 done = fabsf(ui_anims[i].target - ui_anims[i].list.pos) < 0.01f;

    if (done) {
        UiAnim *anim = &ui_anims[i];

        done = anim->flags.visible != 0;
    }

    return done;
}

s32 UiAnim_SetTarget(s32 anim, s32 direct, f32 target) {
    s32 i = anim % 24;
    UiAnimFlags *flags = &ui_anims[i].flags;

    if (flags->state == UI_ANIM_STATE_READY) {
        ui_anims[i].target = target;
        ui_anims[i].delta = 0.25f * (target - ui_anims[i].list.pos);
        flags->direct |= direct & 1;

        return 1;
    } else if (flags->state == UI_ANIM_STATE_RESET) {
        ui_anims[i].target = target;
        ui_anims[i].delta = 0.25f * (target - ui_anims[i].list.pos);
        flags->direct |= direct & 1;

        return 0;
    }

    return 0;
}

void UiAnim_UpdateAll(void) {
    void (*step)(s32);
    s32 i;
    UiAnim *anim;

    i = 0;
    anim = ui_anims;
    do {
        if (anim->flags.visible) {
            step = anim->list.step;
            if (step != NULL) {
                step(i);
            } else {
                UiAnim_Step(i);
            }

            UiAnim_Bind(&anim->draw, &anim->list);
        }

        i += 1;
        anim++;
    } while (i < 24);
}

static void UiAnim_Bind(UiAnimDraw *draw, UiAnimList *list) {
    UiAnimEntry *prev;
    s32 i;
    s32 key;
    s32 off;
    UiAnimEntry entry;
    UiAnimEntry *entry_p;
    UiAnimEntry **data_p;

    if (draw == NULL || list == NULL) {
        return;
    }

    prev = draw->entry;
    i = 0;
    if (i < list->count) {
        off = 0;
        data_p = (UiAnimEntry **)&entry.data;
        entry_p = &entry;
        do {
            if (list->lookup != NULL) {
                if (list->keys == NULL) {
                    goto next;
                }

                key = *(s32 *)((s8 *)list->keys + off);
                *data_p = list->lookup(key);
                entry.key = key;
                if (*data_p == NULL) {
                    goto next;
                }

                draw->entry = entry_p;
            } else {
                *data_p = prev;
                draw->entry = entry_p;
            }

            if (list->elem_of != NULL) {
                if (list->keys == NULL) {
                    goto next;
                }

                draw->elem = list->elem_of(*(s32 *)((s8 *)list->keys + off));
            }

            if (list->place != NULL) {
                list->place(i, draw, list);
            } else {
                draw->t = list->pos - (f32)i;
            }

            UiAnim_Draw(draw);
next:
            i++;
            off += 4;
        } while (i < list->count);
    }
}

void UiAnim_SetVisible(s32 i, s32 on, s32 reset) {
    UiAnimFlags *flags;

    i %= 24;
    flags = &ui_anims[i].flags;
    flags->visible = on & 1;
    if (reset) {
        flags->state = UI_ANIM_STATE_RESET;
    }
}

void UiAnim_Get(s32 i, UiAnim **out) {
    i %= 24;
    if (out) {
        *out = &ui_anims[i];
    }
}

void UiAnim_Set(s32 i, UiAnimDraw *draw, UiAnimList *list) {
    i %= 24;
    if (draw != NULL) {
        ui_anims[i].draw = *draw;
    }

    if (list != NULL) {
        ui_anims[i].list = *list;
        ui_anims[i].target = list->pos;
    }
}

static void UiAnim_Draw(UiAnimDraw *draw) {
    UiElem elem;
    UiColor col;
    UiList *list;
    UiSpriteGroup *groups;
    f32 t;
    s32 n;
    UiAnimKey *keys;
    s32 i;
    s32 hi;
    s32 lo;
    f32 frac;
    UiElem *to;
    UiElem *from;
    UiAnimEntry *entry;

    if (draw == 0) {
        return;
    }

    list = MenuLayout_Get(draw->layout)->lists[draw->list];
    groups = MenuLayout_GetGroups(draw->layout);
    keys = draw->keys;
    t = draw->t;
    n = draw->key_count;
    if (list == 0 || groups == 0 || keys == 0 || n == 0) {
        return;
    }

    if (t < keys[0].t) {
        return;
    }

    if (keys[n - 1].t < t) {
        return;
    }

    for (i = 0; i < n - 1; i++) {
        if (keys[i].t <= t && t <= keys[i + 1].t) {
            lo = i;
            hi = i + 1;
            break;
        }
    }

    frac = (t - keys[lo].t) / (keys[hi].t - keys[lo].t);
    lo = keys[lo].id;
    hi = keys[hi].id;
    from = 0;
    to = 0;
    for (i = 0; i < list->count; i++) {
        if (hi == list->elems[i].id) {
            to = &list->elems[i];
        }

        if (lo == list->elems[i].id) {
            from = &list->elems[i];
        }
    }

    if (to == 0 || from == 0) {
        return;
    }

    entry = draw->entry;
    entry->id = frac < 0.5f ? lo : (lo = hi);
    elem = list->elems[draw->elem];
    elem.x = to->x * frac + from->x * (1.0f - frac);
    elem.y = to->y * frac + from->y * (1.0f - frac);
    col.b[0] = u2fScale(to->color.b[0], frac) + u2fScale(from->color.b[0], (1.0f - frac));
    col.b[1] = u2fScale(to->color.b[1], frac) + u2fScale(from->color.b[1], (1.0f - frac));
    col.b[2] = u2fScale(to->color.b[2], frac) + u2fScale(from->color.b[2], (1.0f - frac));
    col.b[3] = u2fScale(to->color.b[3], frac) + u2fScale(from->color.b[3], (1.0f - frac));
    if (col.b[0] == 0x7F) {
        col.b[0] = 0x80;
    }

    if (col.b[1] == 0x7F) {
        col.b[1] = 0x80;
    }

    if (col.b[2] == 0x7F) {
        col.b[2] = 0x80;
    }

    if (col.b[3] == 0x7F) {
        col.b[3] = 0x80;
    }

    elem.color = col;
    if (draw->proc == 0) {
        Ui_DrawList(&elem, &groups[elem.group], (UiDrawProc *)UiProc_DrawText, (sptr)draw->entry);
    } else {
        Ui_DrawList(&elem, &groups[elem.group], draw->proc, (sptr)draw->entry);
    }
}

void Movie_Play(const char *path) {
    u8 **blk;
    s32 vol;

    GsPkt_EndLayer();
    GsPkt_ResetLayer();
    Tex_UploadQueuedWrap();
    Gfx_FlipBuffers();
    Gfx_SendPacket();
    Gfx_BeginFramePacket();
    GsPkt_DrawClearRect();
    GsPkt_ResetLayer();
    Gfx_FlipBuffers();
    Gfx_SendPacket();
    vol = (Option_GetBgmLevel() & 0xFF) * 2;
    if (vol > 0x7F) {
        vol = 0x7F;
    }

    SndDrv_SaveState();
    DisableIntc(9);
    blk = Pool_Alloc(&game_pool, 0xA00000);
    Movie_SetParams(0, 0, 0, 0x1E);
    Movie_Start(path, *blk, 0xA00000, Pad_AnyButtonPressed, vol * 129, 2, 0, 0);
    EnableIntc(9);
    Pool_Free(&game_pool, blk);
    SndDrv_RestoreState();
    Gfx_Nop();
    Gfx_BeginFramePacket();
    Tex_BeginFrame();
    GsPkt_SetLayer(5, -2);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x027F0000 | ((s64)0x01BF0000 << 32));
    GsPkt_SetReg(0x41, 0x027F0000 | ((s64)0x01BF0000 << 32));
    GsPkt_SetReg(0x49, 0);
    GsPkt_Flush();
}

s32 Title_GetCardKinds(void) {
    s32 kinds = 0;

    SaveSys_SetPort(0);
    switch (SaveSys_GetCurCardKind()) {
    case SAVE_CARD_ABSENT:
        kinds &= ~0xF;
        break;
    case SAVE_CARD_FORMATTED:
        kinds |= 3;
        break;
    case SAVE_CARD_UNFORMATTED:
        kinds |= 1;
        break;
    }

    SaveSys_SetPort(1);
    switch (SaveSys_GetCurCardKind()) {
    case SAVE_CARD_ABSENT:
        kinds &= ~0xF0;
        break;
    case SAVE_CARD_FORMATTED:
        kinds |= 0x30;
        break;
    case SAVE_CARD_UNFORMATTED:
        kinds |= 0x10;
        break;
    }

    return kinds;
}

/* Title_ScanCard's steps: select the port, start the scan, poll it. */
typedef enum TitleScanStep {
    TITLE_SCAN_SET_PORT = 0,
    TITLE_SCAN_START = 1,
    TITLE_SCAN_POLL = 2
} TitleScanStep;

s32 Title_ScanCard(s32 port) {
    s32 request;
    CardFiles files = { 0 };
    s32 result;

    result = -1;
    switch (title_card_scan_step) {
    case TITLE_SCAN_SET_PORT:
        if (SaveSys_SetPort(port) != 0) {
            title_card_scan_step++;
        } else {
            result = 0;
            break;
        }

    case TITLE_SCAN_START:
        if (SaveSys_StartScan(0, 0) == 0) {
            result = 0;
            title_card_scan_step++;
        } else {
            title_card_scan_step = TITLE_SCAN_SET_PORT;
        }

        break;
    case TITLE_SCAN_POLL:
        if (port != SaveSys_GetPort()) {
            title_card_scan_step = TITLE_SCAN_SET_PORT;
            break;
        }

        SaveSys_GetRequest(&request);
        if (request == SAVE_REQUEST_SCAN) {
            result = 0;
        } else if (request == SAVE_REQUEST_NONE) {
            SaveSys_GetFileStates(&files);
            if (files.slots[0] != SAVE_FILE_NONE || files.slots[1] != SAVE_FILE_NONE ||
                    files.slots[2] != SAVE_FILE_NONE || files.slots[3] != SAVE_FILE_NONE ||
                    files.slots[4] != SAVE_FILE_NONE || files.slots[5] != SAVE_FILE_NONE ||
                    files.slots[6] != SAVE_FILE_NONE) {
                result = 2;
            } else {
                result = 1;
            }

            if (files.sys[3] == SAVE_FILE_PRESENT) {
                result |= 4;
            }

            title_card_scan_step = TITLE_SCAN_SET_PORT;
        } else {
            title_card_scan_step = TITLE_SCAN_SET_PORT;
            result = 0x40000000;
        }

        break;
    default:
        title_card_scan_step = TITLE_SCAN_SET_PORT;
        break;
    }

    return result;
}

void UiProc_SetRedTable(sptr table, s32 count) {
    ui_red_table = table;
    ui_red_count = count;
}

void UiProc_SetBadgeTable(s32 *table, s32 count) {
    sptr table_addr = (sptr)table;

    ui_badge_table = table_addr;
    ui_badge_count = count;
}

void UiProc_SetMarkedKeys(s32 key_a, s32 key_b) {
    ui_marked_key_a = key_a;
    ui_marked_key_b = key_b;
}

static void UiProc_DrawIcon(UiSpriteDraw *s, s32 unused, u32 mode, s32 show_arrows) {
    Mtx2 m;
    UiColor col;
    UiSprite *sprite;

    m = ui_proc_draw_icon_identity;
    col.c.b = 0x80;
    col.c.g = 0x80;
    col.c.r = 0x80;
    col.c.a = 0x40;
    if (mode < 200) {
        m.x = s->x;
        m.y = s->y;
        Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &s->color, &m, mode);

        return;
    }

    if (show_arrows) {
        ui_arrow_alpha += 4.0f;
        if (!(ui_arrow_alpha <= 64.0f)) {
            ui_arrow_alpha = 64.0f;
        }
    } else {
        ui_arrow_alpha -= 4.0f;
        if (ui_arrow_alpha < 0.0f) {
            ui_arrow_alpha = 0.0f;
        }
    }

    col.c.a = ui_arrow_alpha;
    switch (mode) {
    case 200:
        sprite = &MenuLayout_GetGroups(LAYOUT_RES)[17].sprites[1];
        m.x = s->left;
        m.y = s->top + ui_arrow_swing.dx_neg;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &col, &m, 1);
        break;
    case 201:
        sprite = MenuLayout_GetGroups(LAYOUT_RES)[17].sprites;
        m.x = s->left;
        m.y = s->top + ui_arrow_swing.dx;
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &col, &m, 1);
        break;
    }
}

static void Ui_DrawScrollBar(f32 *track, s32 first, s32 last, s32 row) {
    UiColor col;
    f32 body[4];
    f32 top[4];
    f32 bottom[4];
    f32 per_row, thumb_h, row_step, track_h;
    UiSpriteGroup *groups;
    Texture *tex;

    groups = MenuLayout_GetGroups(LAYOUT_RES);
    col.w = 0x80404040;
    per_row = 1.0f / (f32)(last - (first - 1));
    track_h = track[3] - track[1];
    thumb_h = per_row * track_h;
    if (first == last) {
        ui_scroll_bar_pos = 0.0f;
    } else {
        row_step = thumb_h;
        if (thumb_h < 10.0f) {
            row_step = per_row * (track_h - 10.0f);
            thumb_h = 10.0f;
        }

        if (last < row + first) {
            ui_scroll_bar_pos = row_step * (f32)(last - first);
        } else {
            if (row < 0) {
                row = 0;
            }

            ui_scroll_bar_pos = (f32)row * row_step;
        }
    }

    top[0] = track[0];
    top[1] = (f32)(s32)ui_scroll_bar_pos + track[1];
    top[2] = track[2];
    top[3] = 4.0f + ((f32)(s32)ui_scroll_bar_pos + track[1]);
    body[0] = track[0];
    body[1] = 4.0f + ((f32)(s32)ui_scroll_bar_pos + track[1]);
    body[2] = track[2];
    body[3] = (f32)(s32)thumb_h + ((f32)(s32)ui_scroll_bar_pos + track[1]);
    bottom[0] = track[0];
    bottom[1] = (f32)(s32)thumb_h + ((f32)(s32)ui_scroll_bar_pos + track[1]);
    bottom[2] = track[2];
    bottom[3] = (f32)(s32)thumb_h + (4.0f + ((f32)(s32)ui_scroll_bar_pos + track[1]));
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    tex = groups[13].sprites[0].tex;
    Ui_DrawSpriteRotated(tex, top, groups[13].sprites[0].uv.v, &col, 0.0f, 0);
    Ui_DrawSpriteRotated(tex, body, groups[13].sprites[1].uv.v, &col, 0.0f, 0);
    Ui_DrawSpriteRotated(tex, bottom, groups[13].sprites[2].uv.v, &col, 0.0f, 0);
}

static void UiAnim_Step(s32 i) {
    f32 dist;
    f32 step;
    UiAnimFlags *flags;

    dist = fabsf(ui_anims[i].target - ui_anims[i].list.pos);
    ui_anims[i].delta = 0.25f * (ui_anims[i].target - ui_anims[i].list.pos);
    flags = &ui_anims[i].flags;
    switch (flags->state) {
    case UI_ANIM_STATE_READY:
        if (!(dist <= ui_anims[i].draw.key_count / 2.0f) && !flags->direct) {
            if (ui_anims[i].delta < 0.0f) {
                ui_anims[i].target = (f32)ui_anims[i].list.count +
                                     ui_anims[i].draw.keys[ui_anims[i].draw.key_count - 1].t - 1.0f;
            } else {
                ui_anims[i].target = ui_anims[i].target = ui_anims[i].draw.keys[0].t;
            }

            flags->state = UI_ANIM_STATE_WRAPPING;
        } else if (!(dist <= 0.01f)) {
            step = ui_anims[i].delta;
            if (dist <= step) {
                ui_anims[i].list.pos = ui_anims[i].target;
            } else if (!(dist <= 0.0f)) {
                ui_anims[i].list.pos += step;
            }
        } else {
            flags->direct = 0;
        }

        break;
    case UI_ANIM_STATE_WRAPPING:
        if (!(dist <= 0.01f)) {
            step = ui_anims[i].delta;
            if (dist <= step) {
                ui_anims[i].list.pos = ui_anims[i].target;
            } else if (!(dist <= 0.0f)) {
                ui_anims[i].list.pos += step;
            }
        } else {
            if (!(ui_anims[i].list.pos <= 0.0f)) {
                ui_anims[i].list.pos = ui_anims[i].draw.keys[0].t;
                ui_anims[i].target = 0.0f;
            } else {
                ui_anims[i].list.pos = (f32)ui_anims[i].list.count +
                                       ui_anims[i].draw.keys[ui_anims[i].draw.key_count - 1].t -
                                       1.0f;
                ui_anims[i].target = (f32)ui_anims[i].list.count - 1.0f;
            }

            flags->state = UI_ANIM_STATE_WRAPPING_BACK;
        }

        break;
    case UI_ANIM_STATE_WRAPPING_BACK:
        if (!(dist <= 1.0f)) {
            step = ui_anims[i].delta;
            if (dist <= step) {
                ui_anims[i].list.pos = ui_anims[i].target;
            } else {
                ui_anims[i].list.pos += step;
            }
        } else {
            flags->state = UI_ANIM_STATE_READY;
            flags->direct = 0;
        }

        break;
    case UI_ANIM_STATE_RESET:
        if (!(dist <= 1.0f)) {
            step = ui_anims[i].delta;
            if (dist <= step) {
                ui_anims[i].list.pos = ui_anims[i].target;
            } else if (!(dist <= 0.0f)) {
                ui_anims[i].list.pos += step;
            }
        } else {
            flags->state = UI_ANIM_STATE_READY;
            flags->direct = 0;
        }

        break;
    }
}

Mtx2 ui_proc_draw_text_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };

static inline s32 UiProc_LookupKey(s32 *table, s32 key) {
    if (table != 0 && key > 0) {
        return table[key];
    }

    return 0;
}

static void UiProc_DrawText(UiSpriteDraw *s, s32 id, u32 mode, UiAnimEntry *entry) {
    Mtx2 m;
    UiColor col;
    const char *str;
    UiSprite *sprite;

    str = entry->data;
    m = ui_proc_draw_text_identity;
    if (str == 0) {
        return;
    }

    if (mode < 200) {
        m.x = s->x;
        m.y = s->y;
        Ui_DrawSprite(s->tex, s->rect.f, s->uv.v, &s->color, &m, mode);
        if (UiProc_LookupKey(((s32 *)ui_badge_table), entry->key) == 0) {
            return;
        }

        sprite = MenuLayout_GetGroups(LAYOUT_RES)[24].sprites;
        m.x = s->left;
        m.y = s->top - 4.0f;
        s->color.b[0] = 0x50;
        s->color.b[1] = 0x80;
        s->color.b[2] = 0x40;
        Color_PulseB(ui_clock, s->color.b);
        Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &s->color, &m, mode);

        return;
    }

    switch (mode) {
    case 200:
        if (entry->key == ui_marked_key_a || entry->key == ui_marked_key_b) {
            sprite = MenuLayout_GetGroups(LAYOUT_RES)[19].sprites;
            m.x = s->left;
            m.y = s->top;
            Ui_DrawSprite(sprite->tex, sprite->rect, sprite->uv.v, &s->color, &m, mode);
        }

        break;
    case 201:
        if (UiProc_LookupKey(((s32 *)ui_red_table), entry->key) != 0) {
            *(u32 *)&col = 0x80404080;
        } else {
            *(u32 *)&col = 0x80808080;
        }

        col.c.a = s->color.b[3] * 2;
        s->left += 96.0f;
        Text_Draw(s->left, s->top, str, TEXT_ALIGN_CENTER, col, 1.0f);
        break;
    }
}

Mtx2 ui_proc_draw_icon_identity = { { 1.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f };
Qword ui_scroll_track[] = { { .f = { 40.0f, 83.0f, 52.0f, 157.0f } } };
Qword ui_scroll_track_ex[] = { { .f = { 40.0f, 180.0f, 52.0f, 254.0f } } };
s32 ui_marked_key_a = -2;
s32 ui_marked_key_b = -2;
