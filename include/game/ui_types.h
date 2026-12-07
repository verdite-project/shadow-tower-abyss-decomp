#ifndef GAME_UI_TYPES_H
#define GAME_UI_TYPES_H

#include "common.h"
#include "game/math.h"
#include "game/texture.h"

/* Menu_ShowSwingLists bits: the res.mnu frame pieces that swing onto the screen while a menu asks
   for them. Named from the element positions in res.mnu [guess]. */
#define MENU_SWING_TOP_LEFT 0x1 /* list 2, Menu_DrawSwingTopLeft */
#define MENU_SWING_TOP_RIGHT 0x2 /* list 3, Menu_DrawSwingTopRight */
#define MENU_SWING_BOTTOM_RIGHT 0x4 /* list 0, Menu_DrawSwingBottomRight: with the small details */
#define MENU_SWING_LEFT 0x8 /* list 1, Menu_DrawSwingLeft */
#define MENU_SWING_ALL -1

typedef struct MemPool MemPool;

/* A colour as a word, as bytes and as channels. */
typedef union {
    u8 b;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
        u8 b3 : 1;
        u8 b4 : 1;
        u8 b5 : 1;
        u8 b6 : 2;
    } f;
} Flags8_6x2;

typedef struct {
    union {
        u32 w;
        u8 b[4];
        Color c;
    };
} UiColor;

/* A colour as four floats (0..256 per channel). */
typedef struct {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} UiColorF;

/* A menu: the index into menu_update_handlers, menu_draw_handlers and menu_bg_handlers (44
   entries; the gaps have no handlers). MenuEvent.menu is the menu to show and MenuStack keeps the
   ones to return to. MenuEvent.request is what the HUD opens next (Menu_Request, Hud_Update): a
   menu id, or MENU_REQ_HEAL and MENU_REQ_REPAIR, the shop's heal and repair pages. */
typedef enum MenuId {
    MENU_NONE = 0, /* as a request: nothing to open */
    MENU_DIALOG = 0, /* the message box a menu opens (MenuDialog); runs on top of the menu */
    MENU_CARD_CHECK = 1,
    MENU_LOGO = 3,
    MENU_OPENING = 4,
    MENU_PRESS_START = 5,
    MENU_TITLE = 6,
    MENU_NEW_GAME = 7, /* starts a new game and plays the prologue */
    MENU_LOAD_CARD = 9,
    MENU_SAVE_CARD = 10,
    MENU_LOAD_SLOTS = 11,
    MENU_SAVE_SLOTS = 12,
    MENU_OPTION = 13,
    MENU_MAP_SHEET = 17,
    MENU_HUD = 18, /* in game, no menu open */
    MENU_PAUSE = 19,
    MENU_STATUS = 20, /* the pause menu's main page */
    MENU_ITEMS = 21,
    MENU_EQUIP = 22,
    MENU_DATABOOK = 24,
    MENU_DB_MAP = 25,
    MENU_DB_CHAR = 26,
    MENU_DB_ITEM = 27,
    MENU_MERCHANT = 31,
    MENU_SHOP = 34,
    MENU_DEMO_NOTICE = 36,
    MENU_DEMO_END = 37,
    MENU_LOADING = 39,
    MENU_GAME_OVER = 40,
    MENU_ENDING = 41,
    MENU_COUNT = 44,
    MENU_REQ_HEAL = 0x80, /* request only: the shop on its heal page */
    MENU_REQ_REPAIR = 0x81 /* request only: the shop on its repair page */
} MenuId;

/* menu_layouts (MenuLayout_Get, MenuLayout_GetGroups): a menu's sprites and lists, each loaded from
   "<name>.mnu" with its textures in "<name>.tdc" (file_hash.h). */
typedef enum MenuLayoutId {
    LAYOUT_RES = 0, /* in game: shared by most menus */
    LAYOUT_FRONTEND = 1, /* the HUD */
    LAYOUT_MAIN = 2, /* the item menu, databook and shop lists */
    LAYOUT_TITLE = 3, /* the title, press start and option backgrounds */
    LAYOUT_SAVELOAD = 4,
    LAYOUT_OPTION = 5,
    LAYOUT_SHOP = 6,
    LAYOUT_COUNT = 7
} MenuLayoutId;

/* A slot of ui_anims (24): the animated list a menu draws with UiAnim_Set / SetTarget / Get. The
   shop and the equipment menu index slots by their page and equipment slot. */
typedef enum UiAnimSlot {
    UI_ANIM_LIST = 0, /* the list of the title, pause, merchant and databook pages */
    UI_ANIM_ITEM_MENU = 1,
    UI_ANIM_DATABOOK = 3, /* the databook's tabs */
    UI_ANIM_OPTION_ROWS = 11, /* the rows of an option page (sound, screen, controller) */
    UI_ANIM_OPTION_VALUES = 12, /* moves with the rows of the screen and controller pages [guess] */
    UI_ANIM_OPTION_MAIN = 13 /* the option main menu */
} UiAnimSlot;

/* A message: an id in help.txm, which Msg_GetText looks up (Msg_ShowById, MenuDialog.msg). The
   names translate the retail text. The _HELP ids are the first of a list a menu indexes by its
   cursor. */
typedef enum MessageId {
    MSG_PAUSE_HELP = 0xA, /* + cursor: use items, equipment, databook, load, settings */
    MSG_EQUIP_HELP = 0x14, /* + slot */
    MSG_DATABOOK_HELP = 0x1E, /* + tab: maps, creatures, equipment */
    MSG_OPTION_HELP = 0x28, /* + cursor: sound, screen, controls, quit to the title */
    MSG_QUIT_GAME = 0x2B, /* "quit the game and return to the title" (the quit dialog) */
    MSG_OPTION_SETUP = 0x2C, /* "set up your play environment" */
    MSG_CONFIRM_TITLE = 0x2D, /* "return to the title screen?" */
    MSG_SAVE_CLEAR_DATA = 0x2E,
    MSG_SOUND_HELP = 0x32, /* + row */
    MSG_SCREEN_HELP = 0x3C, /* + row */
    MSG_CONTROLLER_HELP = 0x46, /* + row */
    MSG_GAME_OVER = 0x4B,
    MSG_RETURN_TO_TITLE = 0x4C,
    MSG_LOAD_GAME = 0x4D,
    MSG_SLOT_NAMES = 0x50, /* + slot: WEAPON R, WEAPON L, HEAD, ... */
    MSG_YES = 0x64,
    MSG_NO = 0x65,
    MSG_CANCEL = 0x66,
    MSG_OK = 0x67,
    MSG_RETRY = 0x68,
    MSG_CORRUPT_FILE = 0x69,
    MSG_LOADING = 0x6B,
    MSG_LOAD_CORRUPT = 0x6C,
    MSG_LOAD_DONE = 0x6D,
    MSG_SAVING = 0x6E,
    MSG_SAVE_FAILED = 0x6F,
    MSG_SAVE_DONE = 0x70,
    MSG_CONFIRM_LOAD = 0x71,
    MSG_CONFIRM_OVERWRITE = 0x72,
    MSG_CONFIRM_SAVE = 0x73,
    MSG_FORMAT_DONE = 0x74,
    MSG_FORMATTING = 0x75,
    MSG_CONFIRM_FORMAT = 0x76, /* "this memory card is not formatted; format it?" */
    MSG_NO_SAVE_DATA = 0x78,
    MSG_CARD_REMOVED = 0x79,
    MSG_CHECKING_CARD = 0x7A,
    MSG_CARD_REMOVED_SAVING = 0x7B, /* removed while saving: the save is not guaranteed */
    MSG_COPYRIGHT = 0x80,
    MSG_NO_CARD_IN_SLOT = 0x81, /* + port: "no memory card in slot 1" (0x82 slot 2) */
    MSG_MERCHANT_HELP = 0x8C, /* + cursor: buy, sell, deposit, withdraw */
    MSG_SHOP_HEAL = 0x91, /* "HP/MP recovery" */
    MSG_SHOP_REPAIR = 0x92,
    MSG_SHOP_STOCK = 0x96,
    MSG_SHOP_BUY_COUNT = 0x97,
    MSG_SHOP_HELD_COUNT = 0x98,
    MSG_SHOP_WITHDRAW_COUNT = 0x99,
    MSG_SHOP_DEPOSIT_COUNT = 0x9A,
    MSG_SHOP_CONFIRM = 0x9B,
    MSG_SHOP_CONFIRM_SELL = 0x9C,
    MSG_SHOP_CONFIRM_PAY = 0x9D, /* "<item> as payment?" */
    MSG_SHOP_HP_COST = 0x9E,
    MSG_SHOP_CANT_BUY = 0xA0,
    MSG_SHOP_CANT_DEPOSIT = 0xA1,
    MSG_SHOP_CANT_WITHDRAW = 0xA2,
    MSG_SHOP_NO_CUNES = 0xA3,
    MSG_SHOP_NO_HP = 0xA4,
    MSG_SHOP_TOO_MANY_CUNES = 0xA5,
    MSG_NOTHING_HAPPENED = 0xC8,
    MSG_IT_IS_DEAD = 0xCA,
    MSG_CANT_CARRY = 0xCC,
    MSG_MENU_HELP = 0x12C, /* + menu id + MenuEvent.help: the button line (Menu_DrawHelpText) */
    MSG_DEMO_NOTICE = 0x190,
    MSG_DEMO_END = 0x191
} MessageId;

/* MenuEvent.event, a menu's state; Menu_HandleEvent moves it on once a frame. Opening a menu sets
   MENU_EV_SWITCH; Menu_ReadInput then waits for its images, makes MenuEvent.menu the current menu
   and sets MENU_EV_ENTER. A handler leaves by setting MenuEvent.menu and MENU_EV_LEAVE (with a
   fade) or MENU_EV_SWITCH (at once). */
typedef enum MenuEventKind {
    MENU_EV_READY = 0, /* entered: one frame with no buttons, then MENU_EV_IDLE */
    MENU_EV_IDLE = 0x16, /* every frame while the menu runs */
    MENU_EV_ENTER = 0x19, /* the first frame of the menu, then MENU_EV_ENTERING */
    MENU_EV_LEAVE = 0x1A, /* the menu starts to leave, then MENU_EV_LEAVING */
    MENU_EV_ENTERING = 0x1B, /* five frames, then MENU_EV_READY */
    MENU_EV_LEAVING = 0x1C, /* twelve frames, then MENU_EV_LEFT */
    MENU_EV_1D = 0x1D, /* never set (only in Menu_RunHandlers' case list) */
    MENU_EV_LEFT = 0x1E, /* then MENU_EV_SWITCH */
    MENU_EV_SWITCH = 0x1F, /* switch to MenuEvent.menu */
    MENU_EV_HOLD = 0x20, /* stays until a handler changes it */
    MENU_EV_RESUME = 0x21 /* back to MENU_EV_IDLE, restarting the menu's clock */
} MenuEventKind;

/* ItemMenu.state: the transition after a soul pot is used (1: back to the list, 2: open the
   soul pot's stat page); -1 is the sentinel the state machine clears it with. */
typedef enum ItemMenuScreen {
    ITEM_MENU_NONE = 0,
    ITEM_MENU_USED_SOUL_POT = 1,
    ITEM_MENU_OPEN_SOUL_POT = 2
} ItemMenuScreen;

/* ItemMenu._mode: which page the item menu updates. */
typedef enum ItemMenuMode {
    ITEM_MENU_MODE_LIST = 0,
    ITEM_MENU_MODE_SOUL_POT = 1
} ItemMenuMode;

/* ItemMenu._place_mode: how ItemMenuProc_Place positions the list. */
typedef enum ItemMenuPlaceMode {
    ITEM_MENU_PLACE_PLAIN = 0,
    ITEM_MENU_PLACE_NEAR_CURSOR = 2 /* only the rows within 3 of the cursor; the rest at -5 */
} ItemMenuPlaceMode;

/* MenuEvent.dialog: whether a MenuDialog is open (1) or fading out (2). */
typedef enum MenuDialogState {
    MENU_DIALOG_NONE = 0,
    MENU_DIALOG_OPEN = 1,
    MENU_DIALOG_CLOSING = 2
} MenuDialogState;

/* What a menu handler gets each frame (menu_event, passed to the menu's update and draw
 * functions, the shop's confirm procs and the MenuDialog callbacks). */
typedef struct MenuEvent {
    s32 event; /* MenuEventKind */
    u32 buttons; /* pressed: 0x2000 confirm, 0x4000 cancel */
    u8 menu; /* MenuId */
    u8 menu_arg;
    u8 dialog; /* MenuDialogState */
    u8 modal;
    s8 help; /* the help line Menu_Draw shows */
    u8 unk_D;
    u8 se_volume; /* the volume the handler's Snd_PlaySe calls take */
    u8 request; /* MenuId */
    MemPool *pool; /* the menus' pool (Menu_LoadGameRes) */
    union {
        struct {
            u8 exit_to_title : 1; /* fade out, then Game_RequestExit(0) (quit, game over) */
            u8 exit_demo : 1; /* fade out, then Game_RequestExit(1) (the demo's end) */
            u8 load_game : 1; /* fade out, then start the loaded game */
            u8 skip_overlays : 1; /* a movie frame: no dialog, fade or overlay this frame */
            u8 dim : 1; /* the game over screen's dim */
            u8 early_start : 1; /* Start was pressed before the title fade-in finished */
            u8 b6 : 1;
            u8 b7 : 1;
        } f;
        u32 w;
    } flags;
    u8 pad_18[0x18];
} MenuEvent;

/* A menu's update, draw or background function (the tables indexed by menu id). */
typedef void (*MenuHandler)(MenuEvent *ev);

/* MenuDialog.prompt: MenuDialog_DrawSprite's button line (0 draws no buttons). */
typedef enum MenuPrompt {
    MENU_PROMPT_NONE = 0,
    MENU_PROMPT_YES_NO = 1,
    MENU_PROMPT_OK = 2,
    MENU_PROMPT_OK_CANCEL = 3,
    MENU_PROMPT_OK_RETRY = 4
} MenuPrompt;

/* A message box a menu runs (MenuDialog_Init fills one, MenuDialog_Open makes it the current one):
 * the message, its button prompt and what is called once it has faded in and each frame. */
typedef struct {
    s32 msg; /* Msg_GetText id */
    s32 prompt; /* MenuPrompt */
    void (*on_ready)(MenuEvent *ev); /* MenuDialog_Update, once alpha passes 0x74 */
    void (*on_draw)(MenuEvent *ev); /* MenuDialog_Draw, each frame */
    f32 scale; /* the message's text scale */
    f32 x; /* added to the message's position */
    f32 y;
    s32 alpha; /* 0..0x7F, MenuDialog_Draw fades it in and out */
    s32 unk_20;
} MenuDialog;

/* The options (Option_Get*; Save_BuildOptions sets the defaults). */
typedef struct {
    u8 brightness; /* 0..0x40, 0x20 neutral: ScreenFx_DrawFade brightens or darkens by it */
    u8 output_mode; /* Snd_SetOutputMode */
    u8 screen_ratio; /* 4:3, 16:9, 16:9 letterboxed */
    u8 vibration; /* on/off, Vibe_Update */
    u8 bgm_level; /* 0..0x40 */
    u8 se_level; /* 0..0x40 */
    u8 unk_6;
    u8 control_type; /* ControlType: the key map */
    u8 move_effect; /* on/off */
    u8 unk_9;
    u8 pad_A[6];
} GameOptions;

/* One string for Text_Render (TextParam_Init sets the defaults). */
typedef struct {
    f32 x;
    f32 y;
    u8 align : 3; /* 0 from x, 1 centred on x, 2 ending at x */
    u8 period_break : 1; /* newlines ignored, a line break after each U+3002 */
    u8 fixed_pitch : 1; /* every glyph advances by spacing alone */
    u8 pad09[3];
    s16 spacing; /* added to each glyph's advance */
    u16 wrap_width; /* a new line when the pen passes it; 0 = no wrapping */
    u16 len;
    u16 wide; /* 1: text is wide characters already, 0: Shift-JIS */
    f32 fade_time; /* glyph n's alpha is scaled by fade_rate * (fade_time - n * fade_delay) */
    f32 fade_rate;
    f32 fade_delay;
    f32 scale;
    f32 width_scale;
    const void *text;
    u8 pad2C[4];
} TextParam;

/* TextParam.align: where the pen starts relative to x. */
typedef enum TextAlign {
    TEXT_ALIGN_LEFT = 0,
    TEXT_ALIGN_CENTER = 1,
    TEXT_ALIGN_RIGHT = 2
} TextAlign;

/* TextParam.wide: the input encoding. */
typedef enum TextWide {
    TEXT_NARROW = 0, /* Shift-JIS, widened into text_wide_buf */
    TEXT_WIDE = 1 /* wide characters already */
} TextWide;

/* Text_DrawGlyphs' mode: plain glyphs, a trailing copy behind each (message), or a spread of
   copies around each (shop). */
typedef enum TextGlyphMode {
    TEXT_GLYPHS_PLAIN = 0,
    TEXT_GLYPHS_TRAIL = 1,
    TEXT_GLYPHS_SPREAD = 2
} TextGlyphMode;

/* A glyph Text_Render queued: the font texture, the screen rectangle, the texel rectangle. */
typedef struct {
    Texture *tex;
    f32 rect[4];
    s16 uv[4];
    UiColor color;
} TextGlyph;

/* One sprite of a layout group: the part of a texture drawn into a rectangle. */
typedef struct {
    s32 mode; /* Ui_DrawSprite's mode; Ui_DrawList passes it to the proc */
    Texture *tex; /* Tex_Find(hash) */
    u64 hash;
    f32 rect[4]; /* left, top, right, bottom */
    Float4 uv;
} UiSprite;

/* The sprites a layout element draws. */
typedef struct {
    u32 count;
    UiSprite *sprites;
} UiSpriteGroup;

/* One element of a layout list: a sprite group placed on the screen. */
typedef struct {
    u32 group; /* index into the layout's groups */
    s32 id; /* Ui_DrawList passes it to the proc */
    s32 unk_8;
    f32 ofs_x; /* added to the scaled sprite rectangle */
    f32 ofs_y;
    f32 scale_x;
    f32 scale_y;
    s32 unk_1C;
    s32 unk_20;
    f32 angle;
    s32 unk_28;
    f32 x; /* the rotated rectangle is moved here */
    f32 y;
    f32 zoom_x; /* a second scale, the one the game code sets */
    f32 zoom_y;
    UiColor color;
} UiElem;

/* A list of layout elements (what Ui_DrawList draws). */
typedef struct {
    u32 count;
    UiElem *elems;
} UiList;

/* One sprite of a layout element as Ui_DrawList hands it to the element's draw proc. */
typedef struct {
    Qword rect; /* left, top, right, bottom, relative to x, y */
    Float4 uv;
    f32 unk_20; /* 1.0 */
    f32 unk_24; /* 1.0 */
    Texture *tex;
    UiColor color; /* the element's colour in the GS range */
    f32 x; /* the element's position */
    f32 y;
    f32 left; /* the rectangle's top left corner on the screen */
    f32 top;
} UiSpriteDraw;

/* A layout element's draw proc: Ui_DrawList calls it for each sprite with the element's id,
 * the sprite's mode and the caller's argument. */
typedef void UiDrawProc(UiSpriteDraw *s, s32 id, u32 mode, sptr arg);

/* A menu layout file as Menu_LoadLayout unpacks it. */
typedef struct {
    UiList *lists[16];
    UiSpriteGroup groups[64];
    u8 **file; /* the layout file */
    MemPoolBlock *tex_file; /* its texture archive */
    u32 list_count;
    u32 tex_size;
} MenuLayout;

/* An entry of a list animation as UiAnim_Bind hands it to the draw: the entry's key, the id of
 * the layout element UiAnim_Draw drew it as, and what the list's lookup returned for the key. */
typedef struct {
    s32 key;
    s32 id;
    void *data;
} UiAnimEntry;

/* A key of a list animation: an entry at position t is drawn as layout element id. */
typedef struct {
    f32 t;
    s32 id;
} UiAnimKey;

/* How a list animation draws an entry (UiAnim_Draw): a layout element moved between the
 * elements its keys name. */
typedef struct {
    s32 layout; /* menu layout */
    s32 list; /* the layout's list */
    s32 elem; /* the list's element that is drawn */
    UiAnimKey *keys;
    s32 key_count;
    f32 t; /* the entry's position */
    UiAnimEntry *entry;
    UiDrawProc *proc; /* UiProc_DrawText when 0 */
} UiAnimDraw;

/* The entries of a list animation and its position. */
typedef struct UiAnimList {
    s32 *keys; /* the entries' keys */
    s32 count;
    f32 pos; /* the list's position */
    void *(*lookup)(s32 key); /* an entry whose lookup returns 0 is not drawn */
    s32 (*elem_of)(s32 key); /* the element an entry is drawn with */
    void (*step)(s32 i); /* moves the position, instead of UiAnim_Step */
    void (*place)(s32 i, UiAnimDraw *d, struct UiAnimList *l); /* sets entry i's t */
    s32 unk_1C;
} UiAnimList;

/* UiAnimFlags.state: UiAnim_Step's four cases. READY and RESET both accept a target; READY
   moves straight to it, RESET first lets the list show again. */
typedef enum UiAnimState {
    UI_ANIM_STATE_READY = 0,
    UI_ANIM_STATE_WRAPPING = 1,
    UI_ANIM_STATE_WRAPPING_BACK = 2,
    UI_ANIM_STATE_RESET = 3
} UiAnimState;

typedef struct {
    u8 visible : 1; /* UiAnim_UpdateAll moves and draws only these */
    u8 direct : 1; /* move to the target without wrapping round */
    u8 state : 4; /* UiAnimState */
    u8 unk_6 : 2;
} UiAnimFlags;

/* A list animation: a list of entries drawn as layout elements that scroll to a target
 * position (ui_anims). */
typedef struct {
    UiAnimDraw draw;
    UiAnimList list;
    f32 target; /* the position list.pos moves to */
    f32 delta; /* how far it moves in a frame */
    UiAnimFlags flags;
    u8 pad_49[3];
} UiAnim;

/* One splat of the screen splatter (hud_splats, two of them): Hud_StartSplatter starts it,
 * Hud_UpdateSplatter counts it down, Hud_DrawSplatter draws it. */
typedef struct {
    s32 life; /* counts down from 60; the splat fades out below 56 */
    s32 delay; /* counts down first; nothing is drawn until it is 0 */
    s32 drift_start; /* below this life the splat sinks by life / drift_start a frame */
    f32 x; /* screen position of its centre */
    f32 y;
    f32 scale_x; /* times the texture's width and height */
    f32 scale_y;
    s32 flip_x; /* 1 or -1, mirrors the quad */
    s32 flip_y;
    s32 tex; /* which of the player's two splatter textures (ActorCtl.tex) */
    u8 rgba[4];
} HudSplat;

/* OptionMenu.page: the page shown; Option_UpdateMainMenu opens them from the main list. */
typedef enum OptionPage {
    OPTION_PAGE_MAIN = 0, /* the main list; MSG_OPTION_HELP + cursor */
    OPTION_PAGE_SOUND = 1, /* the sound rows; MSG_SOUND_HELP + row */
    OPTION_PAGE_SCREEN = 2, /* the screen rows; MSG_SCREEN_HELP + row */
    OPTION_PAGE_CONTROLLER = 3, /* the controller rows; MSG_CONTROLLER_HELP + row */
    OPTION_PAGE_QUIT = 4, /* the quit dialog (Option_UpdateQuitDialog) */
    OPTION_PAGE_CLOSING = 5 /* fades out: exits to the title or pops (Option_Update) */
} OptionPage;

/* GameOptions.control_type: the key map (Player_MapControls); option_control_type_names gives
   the retail names. Types 1 and 2 fire with R3, the others with R1 (Player_HandleGunInput). */
typedef enum ControlType {
    CONTROL_TYPE_1 = 0, /* タイプ1 */
    CONTROL_TYPE_2 = 1, /* タイプ2 */
    CONTROL_TYPE_3 = 2, /* タイプ3 */
    CONTROL_TYPE_3_REVERSE = 3, /* タイプ3・リバース */
    CONTROL_TYPE_4 = 4, /* タイプ4 */
    CONTROL_TYPE_4_REVERSE = 5, /* タイプ4・リバース */
    CONTROL_TYPE_COUNT = 6
} ControlType;

/* The option screen's state (Option_HandleEvent / Option_UpdateMainMenu): the main menu's cursor,
   the page shown (OptionPage), the frames since the page changed, and flags. */
typedef struct {
    s32 cursor;
    s32 page; /* OptionPage */
    f32 time;
    Flags8 flags;
} OptionMenu;

/* The row cursor of each option page. */
typedef struct {
    s32 sound_row;
    s32 screen_row;
    s32 controller_row;
} OptionRows;

/* The swing of a pair of arrows (the option pages', the item icons'): angle steps 5 degrees a
   frame (mod 180), dx is 10 * sin(angle) and dx_neg its negative, added to the two arrow
   sprites' position. */
typedef struct {
    s32 angle;
    f32 dx;
    f32 dx_neg;
} ArrowSwing;

/* The slot list of the load and save menus: the selected slot (0..6, the card file
   SaveSys_StartWriteFile / SaveSys_StartReadFile use), the step of the load or save in progress, the
   list's scroll state and its timer (10 frames a step), the list's fade alpha (+8 a frame)
   and flags. */
typedef struct {
    s32 slot;
    s32 unk_4;
    s32 step;
    s32 scroll;
    s32 unk_10;
    u8 pad_14[4];
    f32 alpha;
    f32 scroll_time;
    Flags8 flags;
} SlotMenuState;

/* One memory card port as the load and save menus see it (LoadMenu_UpdatePortFlags,
   SaveMenu_UpdatePortFlags). */
typedef struct {
    Flags8 flags;
    u8 pad_1[3];
} SaveMenuCard;

/* The device select state of the load and save menus: the selected port (SaveSys_SetPort),
   the step of the card operation in progress, the fade alpha of the slots, the phase of the
   cursor's pulse (0.1 a frame), flags and each port's card flags. */
typedef struct {
    s32 port;
    s32 unk_4;
    s32 step;
    f32 alpha;
    f32 phase;
    Flags8 flags;
    u8 pad_15[3];
    SaveMenuCard card[2];
} CardMenuState;

/* The pause menu: each entry's position along the list (PauseMenu_HandleInput copies them from
   the list animation), the selected entry (0..4) and a countdown PauseMenu_Update runs. */
typedef struct {
    f32 pos[6];
    s32 cursor;
    f32 delay;
    u8 pad_20[0x10];
} PauseMenuState;

/* The item info panes of the shop (ShopProc_DrawItemInfo), per pane: the item shown and its
   fade-in alpha (0 when the item changes, +0x10 a frame up to 0x80). */
typedef struct {
    s32 item[6];
    s32 alpha[6];
} ShopInfoFade;

/* menu.c's frame clock: Menu_Update sets fps to 60 and advances the HUD clock by
   60 / fps. */
typedef struct {
    s16 unk_0;
    u8 pad_2[0x1A];
    u32 fps;
} MenuClock;

/* The message box (Msg_Show / Msg_Draw): the text, its state (0 closed, 2, 3 and 5 the
   stages Msg_Show runs), the frames left in the stage, and flags (b0: Text_Render has
   drawn the whole text). */
typedef struct {
    char text[1024];
    u8 pad_400[4];
    s32 state;
    f32 time;
    Flags8 flags;
} MsgBox;

/* TitleMenu.state: what TitleMenu_Select is doing. */
typedef enum TitleMenuState {
    TITLE_MENU_CHECK_CARD = 0,
    TITLE_MENU_CHOOSING = 1,
    TITLE_MENU_LEAVING = 2
} TitleMenuState;

/* TitleMenu.cursor: the entry. */
typedef enum TitleMenuItem {
    TITLE_ITEM_NEW_GAME = 0,
    TITLE_ITEM_LOAD_GAME = 1
} TitleMenuItem;

/* The title menu: the selected entry, the state and the frames since the state changed. */
typedef struct {
    s32 cursor; /* TitleMenuItem */
    s32 state; /* TitleMenuState */
    f32 time;
    u8 pad_C[4];
} TitleMenu;

/* What the title menu leaves to: next_menu is the menu it hands on (7 new game, 9 load);
   flags b0: a save file was found, b1: new game chosen, b2: check the card first. */
typedef struct {
    s16 unk_0;
    u8 next_menu; /* MenuId: MENU_NEW_GAME or MENU_LOAD_CARD */
    u8 pad_3[9];
    Flags8 flags;
} TitleExit;

/* DbItemPage.state: 1 switches to the list next_list (from ItemSort_GetEntry) once delay has
   run out; 0 is the page at rest. */
typedef enum DbItemPageState {
    DB_ITEM_PAGE_IDLE = 0,
    DB_ITEM_PAGE_SWITCH_LIST = 1
} DbItemPageState;

/* The databook's item pages (DbItem_Update / DbItem_UpdateList): the selected entry, the state,
   the page's fade-in alpha (+8 a frame up to 128) and flags. */
typedef struct {
    s32 cursor;
    s32 state;
    s32 next_list;
    f32 delay;
    f32 alpha;
    Flags8 flags;
} DbItemPage;

/* The databook's map page: the selected area; unk_8 is set to 10 when it changes. */
typedef struct {
    s32 cursor;
    u8 pad_4[4];
    f32 unk_8;
} DbMapPage;

/* The item menu: the selected item, the state of the action in progress (-1, 1, 2), a
   15-frame delay before it runs, and flags (b0: the delay has run out). */
typedef struct {
    s32 cursor;
    s32 state;
    f32 delay;
    Flags8 flags;
} ItemMenuState;

/* ShopScreen.page, ShopMenu.page, ShopDeal.mode and pending: the shop's screen, named from the
   title it draws, and the deal it runs. The page is copied to mode once a deal is chosen; mode
   picks the Shop_Update handler. */
typedef enum ShopPage {
    SHOP_PAGE_NONE = 0, /* the empty screen; as a mode, the list (Shop_UpdateList) */
    SHOP_PAGE_BUY = 1, /* BUY: Shop_BuyQuantity */
    SHOP_PAGE_SELL = 2, /* SELL: Shop_ConfirmSell */
    SHOP_PAGE_PUT = 3, /* PUT: Shop_DepositQuantity */
    SHOP_PAGE_DRAW = 4, /* DRAW: Shop_WithdrawQuantity */
    SHOP_PAGE_HEALING = 5, /* HEALING: Shop_ConfirmHeal */
    SHOP_PAGE_REPAIR = 6 /* REPAIR: Shop_ConfirmRepair */
} ShopPage;

/* The deal the shop is making: the item (Shop_Update's id), the count chosen (1..99), the
   shop's mode (Shop_Update's) and pending, the mode copied there once the deal is confirmed
   for Shop_ApplyTransaction to carry out. */
typedef struct {
    u16 item;
    s16 count;
    u8 pad_4[4];
    s32 pending; /* ShopPage; SHOP_PAGE_NONE when none */
    s32 mode; /* ShopPage */
} ShopDeal;

/* The shop screen: the page shown (Shop_UpdateList's mode; the HUD and the storage screen set
   it), the notice background's alpha, a countdown (10 frames after a deal) and flags. */
typedef struct {
    s32 page; /* ShopPage */
    s32 alpha;
    f32 delay;
    Flags8 flags;
} ShopScreen;

/* The shop's item list: the selected row, a state (1 after the list is rebuilt), a
   countdown (10 or 15 frames) and flags (b2 the list is shown; b6 is a 2-bit field
   Shop_ClearNewMarksIfShown tests and clears). */
typedef struct {
    s32 cursor;
    s32 state;
    u8 pad_8[4];
    f32 delay;
    Flags8_6x2 flags;
} ShopList;

/* A HUD gauge's number (Hud_UpdateGauges): it fades in (+8 a frame to 128) when the value
   changes, out after 120 frames; flags.b0 hides it after 160 frames until the value changes
   again. */
typedef struct {
    f32 alpha;
    f32 time;
    u8 pad_8[4];
    Bits8 flags;
} HudGauge;

/* The fade of one HUD list element (Hud_DrawStatus steps alpha by 16 between 0 and 128). */
typedef struct {
    u8 pad_0[8];
    f32 alpha;
    u8 pad_C[4];
} HudFade;

/* One of the HUD's seven equipment slots (Hud_DrawEquipSlot): the two sprite ids it covers
   and how they are drawn (mode 0 plain, 1 pulsing, 2 dimmed; Hud_UpdateEquipWear sets
   it from the equipped item). */
typedef struct {
    s32 id[2];
    u8 mode;
    u8 pad_9[7];
} HudEquipSlot;
#endif
