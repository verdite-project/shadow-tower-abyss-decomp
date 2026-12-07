#include "game/sound.h"
#include "game/ui.h"

s32 demo_end_step;
f32 demo_end_time;
f32 demo_end_alpha;
f32 demo_end_fade_alpha;
s32 demo_notice_step;
f32 demo_notice_time;
f32 demo_notice_alpha;

void DemoNotice_Draw(MenuEvent *ev) {
    UiColor col;
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    col.w = 0x80808080;
    col.b[3] = (s32)demo_notice_alpha;
    list = MenuLayout_Get(LAYOUT_RES)->lists[14];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    for (i = 0; i < list->count; i++) {
        list->elems[i].color.b[3] = 1.95f * (f32)(s32)demo_notice_alpha;
        Ui_DrawElemWrap(&list->elems[i], &groups[list->elems[i].group]);
    }

    Text_Draw(320.0f, 120.0f, Msg_GetText(MSG_DEMO_NOTICE), TEXT_ALIGN_CENTER, col, 1.0f);
    Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
    Ui_FlushSprites();
}

void DemoNotice_Update(MenuEvent *ev) {
    if (ev->event == MENU_EV_ENTER) {
        demo_notice_alpha = 0.0f;
        demo_notice_time = 0.0f;
        demo_notice_step = 0;
    }

    if (ev->event == MENU_EV_IDLE) {
        switch (demo_notice_step) {
        case 0:
            demo_notice_alpha += 4.0f;
            if (!(demo_notice_alpha <= 128.0f)) {
                demo_notice_alpha = 128.0f;
                demo_notice_step = 3;
            }

            break;
        case 1:
            break;
        case 3:
            demo_notice_time += 1.0f;
            if (!(demo_notice_time <= 450.0f)) {
                demo_notice_step = 4;
            }

            break;
        case 4:
            demo_notice_alpha -= 4.0f;
            if (demo_notice_alpha < 0.0f) {
                demo_notice_alpha = 0.0f;
                demo_notice_step = 5;
            }

            break;
        case 5:
            ev->menu = MENU_OPENING;
            ev->buttons = 0;
            ev->event = MENU_EV_LEAVE;
            break;
        }
    }
}

void DemoEnd_Draw(MenuEvent *ev) {
    UiColor fade_col;
    UiColor text_col;
    u32 i;
    UiList *list;
    UiSpriteGroup *groups;

    fade_col.w = 0;
    fade_col.b[3] = demo_end_fade_alpha;
    Ui_DrawSpriteRotated(0, menu_screen_rect, menu_screen_uv, &fade_col, 0.0f, 0);
    Ui_FlushSprites();
    list = MenuLayout_Get(LAYOUT_RES)->lists[15];
    groups = MenuLayout_GetGroups(LAYOUT_RES);
    for (i = 0; i < list->count; i++) {
        list->elems[i].color.b[3] = 1.95f * demo_end_alpha;
        Ui_DrawElemWrap(&list->elems[i], &groups[list->elems[i].group]);
    }

    text_col.w = 0x80808080;
    text_col.b[3] = demo_end_alpha;
    Text_Draw(320.0f, 200.0f, Msg_GetText(MSG_DEMO_END), TEXT_ALIGN_CENTER, text_col, 1.1f);
}

void DemoEnd_Update(MenuEvent *ev) {
    if (ev->event == MENU_EV_ENTER) {
        demo_end_fade_alpha = 0.0f;
        demo_end_alpha = 0.0f;
        demo_end_time = 0.0f;
        demo_end_step = 0;
        Snd_StopAll();
        Strm_PlayFile(demo_end_stream_file.path, 0, 0);
    }

    if (ev->event == MENU_EV_IDLE) {
        switch (demo_end_step) {
        case 0:
            demo_end_fade_alpha += 4.0f;
            if (demo_end_fade_alpha > 128.0f) {
                demo_end_fade_alpha = 128.0f;
                demo_end_step = 1;
            }

            break;
        case 1:
            demo_end_alpha += 4.0f;
            if (demo_end_alpha > 128.0f) {
                demo_end_alpha = 128.0f;
                demo_end_step = 3;
            }

            break;
        case 3:
            demo_end_time += 1.0f;
            if (demo_end_time > 450.0f) {
                demo_end_step = 4;
            }

            break;
        case 4:
            demo_end_alpha -= 4.0f;
            if (demo_end_alpha < 0.0f) {
                demo_end_alpha = 0.0f;
                demo_end_step = 5;
            }

            break;
        case 5:
            Strm_Stop();
            ev->flags.f.exit_demo = 1;
            break;
        }
    }
}

const DemoStreamFile demo_end_stream_file = { "\\TARGET\\STA_GO.ADX", text_start };
