#include "game/gfx.h"
#include "game/sound.h"
#include "game/player.h"
#include "sdk/math.h"
#include "game/input_port.h"
#include "game/ui.h"
#include "game/file_hash.h"

void Menu_DrawWrap(void) {
    Menu_Draw();
}

f32 menu_screen_rect[] = { 0.0f, 0.0f, 640.0f, 448.0f };
f32 menu_screen_uv[] = { 0.0f, 0.0f, 256.0f, 256.0f };

MenuHandler menu_update_handlers[] = { MenuDialog_Update, Title_UpdateCardCheck, 0,
    Title_UpdateLogo, Title_UpdateOpening, PressStart_Update, TitleMenu_Update, Title_StartNewGame,
    0, LoadMenu_UpdateCardSelect, SaveMenu_UpdateCardSelect, LoadMenu_UpdateSlotList,
    SaveMenu_UpdateSlotList, Option_Update, 0, 0, 0, MapSheet_Update, Hud_Update, Pause_HandleEvent,
    PauseMenu_Update, ItemMenu_Update, Equip_Open, 0, Databook_UpdateWrap, DbMap_UpdateWrap,
    DbChar_UpdateWrap, DbItem_Update, 0, 0, 0, Merchant_Update, 0, 0, Shop_Update, 0,
    DemoNotice_Update, DemoEnd_Update, 0, Loading_Nop, GameOver_Update, Ending_OpenSaveMenu, 0, 0 };

MenuHandler menu_draw_handlers[] = { MenuDialog_Draw, Title_DrawCardCheck, 0, Title_DrawLogo,
    Title_PlayOpening, PressStart_Draw, TitleMenu_Draw, Title_PlayPrologue, 0,
    LoadMenu_DrawCardSelect, SaveMenu_DrawCardSelect, LoadMenu_DrawSlotList, SaveMenu_DrawSlotList,
    Option_Draw, 0, 0, 0, MapSheet_Draw, Hud_DrawMain, Pause_DrawText, Status_Draw, ItemMenu_Draw,
    Equip_Draw, 0, Databook_Draw, DbMap_Draw, DbChar_Draw, DbItem_Draw, 0, 0, 0, Merchant_Draw, 0,
    0, Shop_Draw, 0, DemoNotice_Draw, DemoEnd_Draw, 0, Loading_DrawFrame, GameOver_DrawFrame,
    Ending_PlayMovie, 0, 0 };

static s32 MenuLayout_BindTextures(UiList *list, UiSpriteGroup *groups, MemPoolBlock *file);
static void Menu_RunHandlers(void);
static void Menu_SetPool(MemPool *pool);
static void Menu_HandleEvent(MenuEvent *ev);
static void Menu_DrawDim(s32 on, f32 *alpha, f32 min, f32 max, f32 step);
static void Menu_UpdateExitFade(MenuEvent *ev);
static void Menu_UpdateSwingLists(void);
static void Menu_ReadInput(MenuEvent *ev);

MenuEvent menu_event;
UiColorF menu_overlay_color;
MenuClock menu_clock;
s32 menu_draw_state[4];
/* the option image of each memory card port */
SaveOptions card_options[2];
u8 menu_unused[48]; /* unreferenced */
MenuLayout menu_layouts[LAYOUT_COUNT];
s32 menu_state_buf[7944];
s32 menu_state_buf_small[64];
s32 menu_stack[8];
f32 menu_flag_dim_alpha;
f32 menu_dialog_dim_alpha;
f32 menu_dim_alpha;
f32 menu_event_timer;
f32 menu_exit_fade;
s32 menu_stick_repeat;
s64 menu_stick_dirs;
s32 menu_swing_mask;
s8 card_slot_info[8];
s32 menu_stack_depth;
MemPool *menu_res_pool;
f32 menu_enter_time;
f32 ui_clock;

void Menu_Update(void) {
    menu_clock.fps = 60;
    ui_clock += 60.0f / menu_clock.fps;
    Menu_RunHandlers();
}

s8 *Save_GetSlotInfo(s32 unused) {
    return card_slot_info;
}

void *Menu_GetStateBuf(s32 small) {
    if (small != 0) {
        return menu_state_buf_small;
    }

    return menu_state_buf;
}

UiSpriteGroup *MenuLayout_GetGroups(s32 i) {
    return menu_layouts[i].groups;
}

MenuLayout *MenuLayout_Get(s32 i) {
    return &menu_layouts[i];
}

void Menu_FreeSystemRes(void) {
    UiList **lists;
    UiSpriteGroup *groups;
    u32 i;
    UiList *list;
    u32 j;
    u32 k;
    UiSpriteGroup *group;

    i = 0;
    if (i < menu_layouts[LAYOUT_TITLE].list_count) {
        lists = menu_layouts->lists;
        groups = menu_layouts[LAYOUT_TITLE].groups;
        do {
            list = ((MenuLayout *)lists)[LAYOUT_TITLE].lists[0];
            if (list != NULL) {
                for (j = 0; j < list->count; j++) {
                    group = &groups[list->elems[j].group];
                    for (k = 0; k < group->count; k++) {
                        if (group->sprites[k].tex != 0) {
                            Tex_Release(group->sprites[k].tex);
                        }
                    }
                }
            }

            i++;
            lists++;
        } while (i < menu_layouts[LAYOUT_TITLE].list_count);
    }

    Pool_Free(menu_res_pool, menu_layouts[LAYOUT_TITLE].tex_file);
}

void Menu_LoadSystemRes(void) {
    u32 i;
    UiList **lists;
    UiSpriteGroup *groups;
    MemPoolBlock *tex_file;
    u32 tex_size;

    tex_file = 0;
    tex_size = 0;
    Arc_LoadFile(FILE_TITLE_TDC, menu_res_pool, &tex_file, &tex_size);
    i = 0;
    if (i < menu_layouts[LAYOUT_TITLE].list_count) {
        lists = menu_layouts->lists;
        groups = menu_layouts[LAYOUT_TITLE].groups;
        do {
            MenuLayout_BindTextures(((MenuLayout *)lists)[LAYOUT_TITLE].lists[0], groups, tex_file);
            i++;
            lists++;
        } while (i < menu_layouts[LAYOUT_TITLE].list_count);
    }

    menu_layouts[LAYOUT_TITLE].tex_file = tex_file;
    menu_layouts[LAYOUT_TITLE].tex_size = tex_size;
}

void Menu_FreeTitleRes(void) {
    {
        UiList **lists;
        UiSpriteGroup *groups;
        u32 i;
        UiList *list;
        u32 j;
        u32 k;
        UiSpriteGroup *group;

        i = 0;
        if (i < menu_layouts[LAYOUT_MAIN].list_count) {
            lists = menu_layouts->lists;
            groups = menu_layouts[LAYOUT_MAIN].groups;
            do {
                list = ((MenuLayout *)lists)[LAYOUT_MAIN].lists[0];
                if (list != NULL) {
                    for (j = 0; j < list->count; j++) {
                        group = &groups[list->elems[j].group];
                        for (k = 0; k < group->count; k++) {
                            if (group->sprites[k].tex != 0) {
                                Tex_Release(group->sprites[k].tex);
                            }
                        }
                    }
                }

                i++;
                lists++;
            } while (i < menu_layouts[LAYOUT_MAIN].list_count);
        }

        Pool_Free(menu_res_pool, menu_layouts[LAYOUT_MAIN].tex_file);
    }
    {
        UiList **lists;
        UiSpriteGroup *groups;
        u32 i;
        UiList *list;
        u32 j;
        u32 k;
        UiSpriteGroup *group;

        i = 0;
        if (i < menu_layouts[LAYOUT_FRONTEND].list_count) {
            lists = menu_layouts->lists;
            groups = menu_layouts[LAYOUT_FRONTEND].groups;
            do {
                list = ((MenuLayout *)lists)[LAYOUT_FRONTEND].lists[0];
                if (list != NULL) {
                    for (j = 0; j < list->count; j++) {
                        group = &groups[list->elems[j].group];
                        for (k = 0; k < group->count; k++) {
                            if (group->sprites[k].tex != 0) {
                                Tex_Release(group->sprites[k].tex);
                            }
                        }
                    }
                }

                i++;
                lists++;
            } while (i < menu_layouts[LAYOUT_FRONTEND].list_count);
        }

        Pool_Free(menu_res_pool, menu_layouts[LAYOUT_FRONTEND].tex_file);
    }
    {
        UiList **lists;
        UiSpriteGroup *groups;
        u32 i;
        UiList *list;
        u32 j;
        u32 k;
        UiSpriteGroup *group;

        i = 0;
        if (i < menu_layouts[LAYOUT_SHOP].list_count) {
            lists = menu_layouts->lists;
            groups = menu_layouts[LAYOUT_SHOP].groups;
            do {
                list = ((MenuLayout *)lists)[LAYOUT_SHOP].lists[0];
                if (list != NULL) {
                    for (j = 0; j < list->count; j++) {
                        group = &groups[list->elems[j].group];
                        for (k = 0; k < group->count; k++) {
                            if (group->sprites[k].tex != 0) {
                                Tex_Release(group->sprites[k].tex);
                            }
                        }
                    }
                }

                i++;
                lists++;
            } while (i < menu_layouts[LAYOUT_SHOP].list_count);
        }

        Pool_Free(menu_res_pool, menu_layouts[LAYOUT_SHOP].tex_file);
    }
}

void Menu_LoadTitleRes(void) {
    MemPoolBlock *tex_file_2;
    u32 tex_size_2;
    MemPoolBlock *tex_file_1;
    u32 tex_size_1;
    MemPoolBlock *tex_file_6;
    u32 tex_size_6;
    u32 i;
    UiList **lists;
    UiSpriteGroup *groups;

    tex_file_2 = 0;
    tex_size_2 = 0;
    Arc_LoadFile(FILE_MAIN_TDC, menu_res_pool, &tex_file_2, &tex_size_2);
    i = 0;
    if (i < menu_layouts[LAYOUT_MAIN].list_count) {
        lists = menu_layouts->lists;
        groups = menu_layouts[LAYOUT_MAIN].groups;
        do {
            MenuLayout_BindTextures(
                    ((MenuLayout *)lists)[LAYOUT_MAIN].lists[0], groups, tex_file_2);
            i++;
            lists++;
        } while (i < menu_layouts[LAYOUT_MAIN].list_count);
    }

    menu_layouts[LAYOUT_MAIN].tex_file = tex_file_2;
    menu_layouts[LAYOUT_MAIN].tex_size = tex_size_2;
    tex_file_1 = 0;
    tex_size_1 = 0;
    Arc_LoadFile(FILE_FRONTEND_TDC, menu_res_pool, &tex_file_1, &tex_size_1);
    i = 0;
    if (i < menu_layouts[LAYOUT_FRONTEND].list_count) {
        lists = menu_layouts->lists;
        groups = menu_layouts[LAYOUT_FRONTEND].groups;
        do {
            MenuLayout_BindTextures(
                    ((MenuLayout *)lists)[LAYOUT_FRONTEND].lists[0], groups, tex_file_1);
            i++;
            lists++;
        } while (i < menu_layouts[LAYOUT_FRONTEND].list_count);
    }

    menu_layouts[LAYOUT_FRONTEND].tex_file = tex_file_1;
    menu_layouts[LAYOUT_FRONTEND].tex_size = tex_size_1;
    tex_file_6 = 0;
    tex_size_6 = 0;
    Arc_LoadFile(FILE_SHOP_TDC, menu_res_pool, &tex_file_6, &tex_size_6);
    i = 0;
    if (i < menu_layouts[LAYOUT_SHOP].list_count) {
        lists = menu_layouts->lists;
        groups = menu_layouts[LAYOUT_SHOP].groups;
        do {
            MenuLayout_BindTextures(
                    ((MenuLayout *)lists)[LAYOUT_SHOP].lists[0], groups, tex_file_6);
            i++;
            lists++;
        } while (i < menu_layouts[LAYOUT_SHOP].list_count);
    }

    menu_layouts[LAYOUT_SHOP].tex_file = tex_file_6;
    menu_layouts[LAYOUT_SHOP].tex_size = tex_size_6;
}

static inline u8 *MenuLayout_LinkList(MenuLayout *layout, u32 j, u8 *p) {
    u8 *elems;

    layout->lists[j] = (UiList *)p;
    elems = p + 0x10;
    layout->lists[j]->elems = (UiElem *)elems;

    return elems + layout->lists[j]->count * sizeof(UiElem);
}

static void Menu_LoadLayout(MenuLayout *layout, u64 key) {
    u32 size;
    u8 **file;
    u32 i;
    u32 group_count;
    u8 *p;
    u32 j;
    u32 list_count;

    size = 0;
    file = 0;
    Arc_LoadFile(key, menu_res_pool, &file, &size);
    p = *file;
    group_count = *(u32 *)p;
    p += 0x10;
    for (i = 0; i < group_count; i++) {
        layout->groups[i].count = *(u32 *)p;
        /* PORTING: the sprites are used in place in the layout file, whose records hold a 4-byte
           tex field. A 64-bit host's UiSprite is wider: copy each record into a host UiSprite and
           step p by the file's record size. */
        layout->groups[i].sprites = (UiSprite *)(p + 0x10);
        p += layout->groups[i].count * sizeof(UiSprite) + 0x10;
    }

    list_count = *(u32 *)p;
    p += 0x10;
    for (j = 0; j < list_count; j++) {
        p = MenuLayout_LinkList(layout, j, p);
    }

    layout->list_count = list_count;
    layout->file = file;
}

void Menu_LoadGameRes(MemPool *pool) {
    MemPoolBlock *tex_file_0;
    u32 tex_size_0;
    MemPoolBlock *tex_file_5;
    u32 tex_size_5;
    MemPoolBlock *tex_file_4;
    u32 tex_size_4;
    u32 i;
    UiList **lists;
    UiList **lists2;
    UiSpriteGroup *groups;
    u32 j;

    menu_res_pool = pool;
    Menu_LoadLayout(&menu_layouts[LAYOUT_RES], FILE_RES_MNU);
    tex_file_0 = 0;
    tex_size_0 = 0;
    Arc_LoadFile(FILE_RES_TDC, menu_res_pool, &tex_file_0, &tex_size_0);
    i = 0;
    if (i < menu_layouts[LAYOUT_RES].list_count) {
        lists = menu_layouts->lists;
        do {
            MenuLayout_BindTextures(((MenuLayout *)lists)[LAYOUT_RES].lists[0],
                    menu_layouts[LAYOUT_RES].groups, tex_file_0);
            i++;
            lists++;
        } while (i < menu_layouts[LAYOUT_RES].list_count);
    }

    menu_layouts[LAYOUT_RES].tex_file = tex_file_0;
    menu_layouts[LAYOUT_RES].tex_size = tex_size_0;
    Menu_LoadLayout(&menu_layouts[LAYOUT_OPTION], FILE_OPTION_MNU);
    tex_file_5 = 0;
    tex_size_5 = 0;
    Arc_LoadFile(FILE_OPTION_TDC, menu_res_pool, &tex_file_5, &tex_size_5);
    j = 0;
    if (j < menu_layouts[LAYOUT_OPTION].list_count) {
        lists2 = menu_layouts->lists;
        groups = menu_layouts[LAYOUT_OPTION].groups;
        do {
            MenuLayout_BindTextures(
                    ((MenuLayout *)lists2)[LAYOUT_OPTION].lists[0], groups, tex_file_5);
            j++;
            lists2++;
        } while (j < menu_layouts[LAYOUT_OPTION].list_count);
    }

    menu_layouts[LAYOUT_OPTION].tex_file = tex_file_5;
    menu_layouts[LAYOUT_OPTION].tex_size = tex_size_5;
    Menu_LoadLayout(&menu_layouts[LAYOUT_SAVELOAD], FILE_SAVELOAD_MNU);
    tex_file_4 = 0;
    tex_size_4 = 0;
    Arc_LoadFile(FILE_SAVELOAD_TDC, menu_res_pool, &tex_file_4, &tex_size_4);
    j = 0;
    if (j < menu_layouts[LAYOUT_SAVELOAD].list_count) {
        lists2 = menu_layouts->lists;
        groups = menu_layouts[LAYOUT_SAVELOAD].groups;
        do {
            MenuLayout_BindTextures(
                    ((MenuLayout *)lists2)[LAYOUT_SAVELOAD].lists[0], groups, tex_file_4);
            j++;
            lists2++;
        } while (j < menu_layouts[LAYOUT_SAVELOAD].list_count);
    }

    menu_layouts[LAYOUT_SAVELOAD].tex_file = tex_file_4;
    menu_layouts[LAYOUT_SAVELOAD].tex_size = tex_size_4;
    Menu_LoadLayout(&menu_layouts[LAYOUT_MAIN], FILE_MAIN_MNU);
    Menu_LoadLayout(&menu_layouts[LAYOUT_FRONTEND], FILE_FRONTEND_MNU);
    Menu_LoadLayout(&menu_layouts[LAYOUT_SHOP], FILE_SHOP_MNU);
    Menu_LoadLayout(&menu_layouts[LAYOUT_TITLE], FILE_TITLE_MNU);
    Ui_SetPool(menu_res_pool);
    Menu_SetPool(menu_res_pool);
    Msg_SetPool(menu_res_pool);
    Ui_Nop();
    ImageLoader_SetPool(menu_res_pool);
}

static s32 MenuLayout_BindTextures(UiList *list, UiSpriteGroup *groups, MemPoolBlock *file) {
    u32 i, j;

    if (list == 0) {
        return 1;
    }

    for (i = 0; i < list->count; i++) {
        UiSpriteGroup *group = &groups[list->elems[i].group];

        for (j = 0; j < group->count; j++) {
            UiSprite *sprite = &group->sprites[j];

            sprite->tex = 0;
            if (sprite->hash != -1 && sprite->hash != 0) {
                if (file) {
                    sprite->tex = Tex_Find(sprite->hash, file);
                } else {
                    sprite->tex = Tex_FindByHash(sprite->hash);
                }
            }
        }
    }

    return 0;
}

static void MenuStack_Clear(void) {
    menu_stack_depth = 0;
}

s32 MenuStack_Pop(void) {
    menu_stack_depth--;

    return menu_stack[menu_stack_depth];
}

void MenuStack_Push(s32 menu) {
    menu_stack[menu_stack_depth] = menu;
    menu_stack_depth++;
}

void Menu_SetOverlayColor(UiColorF *color) {
    menu_overlay_color.r = color->r;
    menu_overlay_color.g = color->g;
    menu_overlay_color.b = color->b;
    menu_overlay_color.a = color->a;
}

void Menu_Draw(void) {
    UiColor col;

    GsPkt_SetLayer(5, 0);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_Flush();
    Menu_DrawDim(menu_current != MENU_HUD && menu_current != MENU_GAME_OVER, &menu_dim_alpha, 0.0f,
            64.0f, 4.0f);
    Menu_DrawDim(menu_event.flags.f.dim, &menu_flag_dim_alpha, 0.0f, 128.0f, 2.0f);
    if (menu_bg_handlers[menu_current] != NULL) {
        menu_draw_state[2] = 0;
        menu_draw_state[3] = 0;
        menu_bg_handlers[menu_current](&menu_event);
        Ui_FlushSprites();
    }

    Menu_UpdateSwingLists();
    Menu_DrawHelpText(menu_current, menu_event.help);
    Ui_FlushSprites();
    if (menu_draw_handlers[menu_current] != NULL) {
        menu_draw_state[2] = 0;
        menu_draw_state[3] = 0;
        menu_draw_handlers[menu_current](&menu_event);
        Ui_FlushSprites();
    }

    if (!menu_event.flags.f.skip_overlays) {
        Menu_DrawDim(menu_event.dialog, &menu_dialog_dim_alpha, 0.0f, 64.0f, 4.0f);
        if (menu_event.dialog) {
            menu_draw_handlers[0](&menu_event);
            Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
            Ui_FlushSprites();
        }

        Menu_UpdateExitFade(&menu_event);
        Text_DrawGlyphs(TEXT_GLYPHS_PLAIN);
        Ui_FlushSprites();
        ScreenFx_DrawFade((Option_GetBrightness() - 0x20) * 2 + 0x80);
        if (!(menu_overlay_color.a <= 0.0f)) {
            col.b[0] = (s32)(menu_overlay_color.r / 2.0f);
            col.b[1] = (s32)(menu_overlay_color.g / 2.0f);
            col.b[2] = (s32)(menu_overlay_color.b / 2.0f);
            col.b[3] = (s32)(menu_overlay_color.a / 2.0f);
            Ui_DrawSpriteRotated(0, menu_screen_rect, menu_screen_uv, &col, 0.0f, 0);
            Ui_FlushSprites();
        }
    } else {
        menu_event.flags.f.skip_overlays = 0;
    }

    GsPkt_EndLayer();
}

static void Menu_RunHandlers(void) {
    Menu_SaveOptions();
    Menu_ReadInput(&menu_event);
    switch (menu_event.event) {
    case MENU_EV_READY:
        menu_event.buttons = 0;
        break;
    case MENU_EV_SWITCH:
    case MENU_EV_ENTER:
    case MENU_EV_LEAVE:
    case MENU_EV_ENTERING:
    case MENU_EV_LEAVING:
    case MENU_EV_1D:
    case MENU_EV_LEFT:
        break;
    }

    if (menu_event.modal == 0) {
        menu_update_handlers[menu_current](&menu_event);
    }

    if (menu_event.dialog != MENU_DIALOG_NONE) {
        menu_update_handlers[0](&menu_event);
    }

    menu_event.buttons = 0;
    Menu_HandleEvent(&menu_event);
    Strm_Update();
    Menu_RestoreOptions();
}

void Menu_ShowSwingLists(s32 mask) {
    menu_swing_mask |= mask;
}

s32 Menu_GetId(void) {
    return menu_event.menu;
}

void Menu_Request(s32 menu) {
    if (menu_current == MENU_HUD) {
        menu_event.request = menu;
    }
}

void Menu_Open(u8 menu) {
    menu_event.menu = menu;
    menu_event.menu_arg = 0;
    menu_event.event = MENU_EV_SWITCH;
    menu_event.se_volume = SE_VOLUME_MAX;
    menu_event.request = MENU_NONE;
    menu_event.help = 0;
    menu_event.flags.w = 0;
    Ui_SetAlphaClamped(0x80);
    Hud_Reset(&menu_event);
    GameOver_Reset(&menu_event);
    PauseMenu_Reset(&menu_event);
    Equip_Reset(&menu_event);
    Msg_Close();
    menu_overlay_color.r = 0;
    menu_overlay_color.g = 0;
    menu_overlay_color.b = 0;
    menu_overlay_color.a = 0;
}

static void Menu_SetPool(MemPool *pool) {
    menu_event.pool = pool;
}

static void Menu_HandleEvent(MenuEvent *ev) {
    switch (ev->event) {
    case MENU_EV_READY:
        ev->event = MENU_EV_IDLE;
        break;
    case MENU_EV_ENTER:
        if (menu_last_event != ev->event) {
            menu_draw_state[0] = 0;
            menu_clock.unk_0 = 3;
            menu_enter_time = ui_clock;
        }

        ev->event = MENU_EV_ENTERING;
        break;
    case MENU_EV_LEAVE:
        ev->event = MENU_EV_LEAVING;
        break;
    case MENU_EV_ENTERING:
        if (!(menu_event_timer <= 5.0f)) {
            menu_event_timer = 0.0f;
            ev->event = MENU_EV_READY;
        } else {
            menu_event_timer += 1.0f;
        }

        break;
    case MENU_EV_LEAVING:
        if (!(menu_event_timer <= 12.0f)) {
            menu_event_timer = 0.0f;
            ev->event = MENU_EV_LEFT;
        } else {
            menu_event_timer += 1.0f;
        }

        break;
    case MENU_EV_LEFT:
        ev->event = MENU_EV_SWITCH;
        break;
    case MENU_EV_RESUME:
        menu_enter_time = ui_clock;
        ev->event = MENU_EV_IDLE;
        break;
    case MENU_EV_HOLD:
        break;
    }

    menu_last_event = ev->event;
}

static void Menu_DrawDim(s32 on, f32 *alpha, f32 min, f32 max, f32 step) {
    f32 value = *alpha;
    UiColor col = { 0 };

    if (on != 0) {
        value += step;
        if (value > max) {
            value = max;
        }
    } else {
        value -= step;
        if (value < min) {
            value = min;
        }
    }

    col.b[3] = (s32)value;
    *alpha = value;
    if (col.b[3] > 0) {
        Ui_DrawSpriteRotated(0, menu_screen_rect, menu_screen_uv, &col, 0.0f, 0);
        Ui_FlushSprites();
    }
}

static void Menu_UpdateExitFade(MenuEvent *ev) {
    UiColor col = { 0 };

    if (ev->flags.f.load_game) {
        menu_exit_fade += 4.0f;
        if (menu_exit_fade > 128.0f) {
            MenuStack_Clear();
            Save_ParseOptions(Menu_GetStateBuf(1));
            Save_ParseGameImage(Menu_GetStateBuf(0));
            Game_RequestLoadedGame();
            Strm_Stop();
            menu_swing_angles[3] = -2.89f;
            menu_swing_angles[2] = -2.89f;
            menu_swing_angles[1] = -2.89f;
            menu_swing_angles[0] = -2.89f;
            menu_event.flags.f.load_game = 0;
        }
    } else if (menu_event.flags.f.exit_to_title) {
        menu_exit_fade += 4.0f;
        if (menu_exit_fade > 128.0f) {
            MenuStack_Clear();
            Game_RequestExit(0);
            Save_InitOptions();
            Strm_Stop();
            menu_swing_angles[3] = -2.89f;
            menu_swing_angles[2] = -2.89f;
            menu_swing_angles[1] = -2.89f;
            menu_swing_angles[0] = -2.89f;
            menu_event.flags.f.exit_to_title = 0;
        }
    } else if (menu_event.flags.f.exit_demo) {
        menu_exit_fade += 4.0f;
        if (menu_exit_fade > 128.0f) {
            MenuStack_Clear();
            Game_RequestExit(1);
            menu_swing_angles[3] = -2.89f;
            menu_swing_angles[2] = -2.89f;
            menu_swing_angles[1] = -2.89f;
            menu_swing_angles[0] = -2.89f;
            menu_event.flags.f.exit_to_title = 0;
        }
    } else {
        menu_exit_fade -= 4.0f;
        if (menu_exit_fade < 0.0f) {
            menu_exit_fade = 0.0f;
        }
    }

    col.b[3] = (s32)menu_exit_fade;
    if (col.b[3] > 0) {
        Ui_DrawSpriteRotated(0, menu_screen_rect, menu_screen_uv, &col, 0.0f, 0);
        Ui_FlushSprites();
    }
}

static void Menu_UpdateSwingLists(void) {
    s32 bit;
    f32 *angle;

    bit = 1;
    angle = menu_swing_angles;
    do {
        if (menu_swing_mask & bit) {
            *angle = Approachf(*angle, -0.01f, 3.5f);
        } else {
            *angle = Approachf(*angle, -2.89f, 3.5f);
        }

        bit += bit;
        angle++;
    } while (bit < 0x10);

    if (!(fabsf(menu_swing_angles[0] - -2.89f) <= 0.005f)) {
        Menu_DrawSwingTopLeft(0.7f + menu_swing_angles[0]);
    }

    if (!(fabsf(menu_swing_angles[1] - -2.89f) <= 0.005f)) {
        Menu_DrawSwingTopRight(-menu_swing_angles[1]);
    }

    if (!(fabsf(menu_swing_angles[2] - -2.89f) <= 0.005f)) {
        Menu_DrawSwingBottomRight(menu_swing_angles[2]);
    }

    if (!(fabsf(menu_swing_angles[3] - -2.89f) <= 0.005f)) {
        Menu_DrawSwingLeft(-menu_swing_angles[3]);
    }

    menu_swing_mask = 0;
}

static void Menu_ReadInput(MenuEvent *ev) {
    s64 dirs;

    if (ev->event == MENU_EV_SWITCH) {
        if (Ui_IsImageLoading() != 0) {
            return;
        }

        ev->event = MENU_EV_ENTER;
        menu_current = ev->menu;
    }

    ev->buttons = input_ports[0].repeated | input_ports[0].pressed;
    dirs = 0;
    if (input_ports[0].left_x < -0.9f && !(input_ports[0].buttons & PAD_LEFT)) {
        dirs |= PAD_LEFT;
    }

    if (!(input_ports[0].left_x <= 0.9f) && !(input_ports[0].buttons & PAD_RIGHT)) {
        dirs |= PAD_RIGHT;
    }

    if (input_ports[0].left_y < -0.9f && !(input_ports[0].buttons & PAD_UP)) {
        dirs |= PAD_UP;
    }

    if (!(input_ports[0].left_y <= 0.9f) && !(input_ports[0].buttons & PAD_DOWN)) {
        dirs |= PAD_DOWN;
    }

    if (dirs != 0) {
        if (menu_stick_dirs == dirs) {
            menu_stick_repeat++;
        } else {
            menu_stick_dirs = dirs;
            menu_stick_repeat = 0;
        }

        if (menu_stick_repeat != 0) {
            if (menu_stick_repeat > 0xC) {
                goto f;
            }
        } else {
f:
            if (menu_stick_repeat % 4 == 0) {
                ev->buttons |= dirs;
            }
        }
    } else {
        menu_stick_dirs = dirs;
    }
}

MenuHandler menu_bg_handlers[] = { 0, 0, 0, 0, 0, PressStart_DrawBg, PressStart_DrawBg, 0, 0,
    Option_DrawSetupBackground, 0, Option_DrawSetupBackground, 0, Option_DrawSetupBackground, 0, 0,
    0, Hud_DrawMain, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

f32 menu_swing_angles[] = { -2.89f, -2.89f, -2.89f, -2.89f };
s32 menu_current = -1;
s32 menu_last_event = -1;
