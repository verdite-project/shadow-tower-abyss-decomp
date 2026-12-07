#ifndef GAME_SAVE_H
#define GAME_SAVE_H

#include "common.h"
#include "game/item_id.h"
#include "game/ui_types.h"
#include "sdk/libcdvd.h"
#include "sdk/libmc.h"

/* PlayerData.equip, by slot (help.txm's slot names, MSG_SLOT_NAMES + slot). */
/* An area id (player_area_id, PlayerSummary.location). Area id / 10 is its region, 1 to 15: the
   dbmap.txm entry that names it (DbMap_GetLocationName) and the se/mNNNs.mse sound bank. */
#define AREA_START \
    10 /* where a new game starts: the first area of region 1, the forest-floor shrine */
#define LOCATION_NONE 0xFF /* the location of a save built from nothing (Save_BuildGame) */

/* What SaveSys_GetFileStates reports for each file on the card (0 none, 1 present,
   2 damaged): four files ahead of the eight save slots (sys[3] is checked with them). */
typedef struct {
    s32 sys[4];
    s32 slots[8];
} CardFiles;

/* One inventory entry (PlayerData.inventory[item id]). */
typedef struct InventoryEntry {
    u8 durability;
    u8 wear; /* the wear remainder */
    u8 count;
    u8 rounds; /* rounds loaded */
} InventoryEntry;

/* The head of PlayerData, and what the save and load menus list for a save: SaveOptions keeps
 * one per slot, Save_StoreGame sets the time from the play clock before it saves. */
typedef struct PlayerSummary {
    s16 hp_max;
    s16 mp_max;
    s16 hp;
    s16 mp;
    u16 time_h; /* TIME h:m:s on the slot */
    u8 time_m;
    u8 time_s;
    s16 cunes; /* a copy of inventory[1].count, the Cunes held */
    u8 new_game_plus;
    u8 location; /* the area id: the slot shows DbMap_GetLocationName(location / 10) */
} PlayerSummary;

typedef enum EquipSlot {
    EQUIP_WEAPON_R = 0,
    EQUIP_WEAPON_L = 1,
    EQUIP_HEAD = 2,
    EQUIP_BODY = 3,
    EQUIP_ARMS = 4,
    EQUIP_LEGS = 5,
    EQUIP_RING = 6,
    EQUIP_BRACELET = 7,
    EQUIP_AMULET = 8,
    EQUIP_SHORTCUT = 9, /* the item the shortcut button uses */
    EQUIP_SLOT_COUNT = 10
} EquipSlot;

/* PlayerData.stats and ActorCtl.stats, by stat: the retail names (docs/GAME.md, whose formulas fix
   the order). */
typedef enum StatId {
    STAT_STAMINA = 0, /* HP x4 */
    STAT_VITALITY = 1, /* HP x2; the attack gauge's count */
    STAT_STRENGTH = 2, /* HP x2; Break */
    STAT_DEXTERITY = 3, /* HP x2; Pierce; the attack gauge's speed */
    STAT_MAGIC = 4, /* MP x4 */
    STAT_CONCENTRATION = 5, /* MP x2; Spirit; the magic gauge's speed, the ring's wear */
    STAT_MENTALITY = 6, /* MP x2; Solvent */
    STAT_MIND = 7 /* MP x2; the magic gauge's count */
} StatId;

/* PlayerData.status and immunity, by status effect (docs/GAME.md). Item data (resist and inflict
   bytes, cure bits) lists the first six in another order: poison, paralyze, dark, curse, gravity,
   seal. */
typedef enum StatusId {
    STATUS_POISON = 0,
    STATUS_PARALYZE = 1,
    STATUS_DARK = 2,
    STATUS_GRAVITY = 3,
    STATUS_CURSE = 4,
    STATUS_SEAL = 5,
    STATUS_HOBBLED = 6, /* 60 frames after fall damage: half move and turn speed [guess name] */
    STATUS_OVERWEIGHT = 7 /* shown and sounded like a status (Player_PlayStatusSe) */
} StatusId;

/* PlayerData.flags. */
typedef union {
    u8 b;
    struct {
        u8 left_hand : 1; /* the active hand: 1 EQUIP_WEAPON_L, 0 EQUIP_WEAPON_R */
        u8 unk_1 : 7;
    } f;
} PlayerDataFlags;

/* The player's runtime data (PlayerData_Get, 0x10A0 bytes): what the save keeps of the
 * player. */
typedef struct PlayerData {
    PlayerSummary summary;
    s16 pos[3]; /* the position Player_StorePosition keeps, from the area origin */
    s16 rot[2]; /* 4096 * the body's rot.x and rot.y */
    u8 pad_1A[0x6];
    u16 stats[8]; /* the base stats */
    u32 status[8]; /* level << 24 | frames: Poison, Paralyze, Dark, Gravity, Curse, Seal */
    s32 immunity[8]; /* frames of immunity after a cure or expiry */
    u16 buffs[8]; /* counted down by PlayerData_TickBuffs */
    s16 equip[EQUIP_SLOT_COUNT]; /* weapon R, weapon L, head, body, arms, legs, ring, ... */
    PlayerDataFlags flags;
    u8 pad_95[0x3];
    sceCdCLOCK play_time; /* PlayTime_Load / PlayTime_CopyClock */
    InventoryEntry inventory[ITEM_MAX]; /* indexed by item id */
} PlayerData;

/* The header of one chunk of a save image: Save_BuildGame and Save_StoreGame write them,
 * Save_ParseOptions walks them until the "END_" chunk. */
typedef struct SaveChunk {
    u32 tag; /* four characters: "PCSa", "MAPa", "ENEa", "ITMa", "SCHa", "OPTa", "SYSa", "END_" */
    u32 size; /* this header and the data; the parser steps to the next chunk by it */
    u32 unk_8 : 8;
    u32 unk_8_8 : 24;
    u16 unk_C;
    u16 unk_E;
    u32 copy_size; /* what the parser copies into the image: the data and 0x10 more */
    u32 data_size;
    u32 unk_18;
    u32 data_pad; /* the data starts this far (rounded up to 16) after the header */
} SaveChunk;

/* StockEntry.state: whether the shop lists the item and whether the list has shown it. */
typedef enum StockState {
    STOCK_STATE_UNLISTED = 0, /* not in the shop's list */
    STOCK_STATE_LISTED = 1, /* the list has shown it */
    STOCK_STATE_2 = 2, /* no writer: Shop_ConfirmSell and Shop_BuyQuantity charge 5 cunes for it */
    STOCK_STATE_NEW = 3 /* just stocked; the list shows it next */
} StockState;

/* The merchant's record of one item id. */
typedef struct StockEntry {
    u8 durability; /* the item's max_durability when it is stocked */
    u8 wear;
    u8 stock; /* what the shop sells, at most 99 (Inventory_AddItem) */
    u8 rounds; /* a ranged weapon's magazine_size when it is stocked */
    u8 deposit; /* what the player stored: the most Shop_WithdrawQuantity offers */
    u8 state; /* StockState */
    u8 pad_6[2];
} StockEntry;

/* MapState.visited. */
typedef union MapStateFlags {
    u8 b;
    struct {
        u8 visited : 1; /* the player has entered the map (MapState_SetVisited) */
        u8 unk_1 : 7;
    } f;
} MapStateFlags;

/* One of the 42 map files' saved state (MapState_*; the slot comes from the map id). */
typedef struct MapState {
    u32 flags[8]; /* the game flags (GameFlag_*, through MapState_GetWord / MapState_SetWord) */
    u32 kills[8]; /* 4-bit kill counters, one per spawn (MapState_IncCounter when an enemy dies) */
    u32 bits[2]; /* MapState_SetBit / MapState_TestBit */
    u8 pad_48[0x8];
    MapStateFlags visited;
    u8 pad_51[0xF];
    struct {
        s16 ids[16]; /* items lying in the map, -1 for none (MapState_CountItem counts them) */
        Vec pos[16]; /* where they lie; w is the y rotation (MapState_SetObjectPos) */
    } items;
    u32 fields[16]; /* 2-bit fields (MapState_GetField / MapState_SetField) */
} MapState;

/* The data of the save image's "MAPa" chunk. */
typedef struct SaveMapData {
    MapState states[42];
    u16 area_kills[16]; /* enemies killed per area (map id / 10 - 1) */
    u16 area_best_kills[16]; /* the most area_kills reached (MapState_AddKill) */
} SaveMapData;

/* One creature id's databook flags (Bestiary_*). */
typedef struct BestiaryEntry {
    u8 fought : 1;
    u8 killed : 1;
    u8 unk_0_2 : 6;
} BestiaryEntry;

/* The game save image (0x7C20 bytes, what the memory card holds): a chain of chunks, each a
 * SaveChunk header and its data. */
typedef struct SaveData {
    SaveChunk player_chunk; /* "PCSa" */
    PlayerData player; /* a copy of the player data (Save_StoreGame, Save_ApplyLoaded) */
    SaveChunk map_chunk; /* "MAPa" */
    SaveMapData map;
    SaveChunk enemy_chunk; /* "ENEa" */
    BestiaryEntry bestiary[128]; /* indexed by creature id */
    SaveChunk item_chunk; /* "ITMa" */
    u32 item_bits[32]; /* one bit per item id (Save_SetItemBit) */
    SaveChunk stock_chunk; /* "SCHa" */
    StockEntry stock[ITEM_MAX]; /* indexed by item id */
    SaveChunk end_chunk; /* "END_" */
} SaveData;

/* SaveSys_GetCardKind and SaveSys_GetCurCardKind. */
typedef enum SaveCardKind {
    SAVE_CARD_FORMATTED = 0,
    SAVE_CARD_ABSENT = 1,
    SAVE_CARD_UNFORMATTED = 2
} SaveCardKind;

/* SaveCard.request and save_request: what SaveSys_Update is to run, set by the SaveSys_Start*
   functions (1 is set by SaveSys_Update itself when the previous request ends). */
typedef enum SaveRequest {
    SAVE_REQUEST_NONE = 0,
    SAVE_REQUEST_POLL_CARDS = 1, /* SaveSys_StepPollCards */
    SAVE_REQUEST_SCAN = 2, /* SaveSys_StepScan */
    SAVE_REQUEST_FORMAT = 3, /* SaveSys_StepFormat */
    SAVE_REQUEST_UNFORMAT = 4, /* SaveSys_StepUnformat */
    SAVE_REQUEST_WRITE = 5, /* SaveSys_StepSave */
    SAVE_REQUEST_READ = 6 /* SaveSys_StepLoad */
} SaveRequest;

/* SaveCard.status: where the request is; the menus poll it through SaveSys_GetRequest. */
typedef enum SaveStatus {
    SAVE_STATUS_DONE = 0,
    SAVE_STATUS_FAILED = 1, /* FAIL, and every error path in the step functions */
    SAVE_STATUS_BUSY = 2 /* until the step function ends the request */
} SaveStatus;

/* SaveSys_GetFileStates' value for each file on the card. */
typedef enum SaveFileState {
    SAVE_FILE_NONE = 0,
    SAVE_FILE_PRESENT = 1,
    SAVE_FILE_DAMAGED = 2 /* the directory entry has no data (SaveSys_ClassifyEntry) */
} SaveFileState;

/* SaveCard.files and empty_files: one bit per directory entry SaveSys_ClassifyEntry finds, with
   data or empty. The GAMEDATA files use bit 4 + the digit, the eight save slots behind SYSTEMDATA
   (SaveOptions.slots). */
#define SAVE_ENTRY_DIR 0x1
#define SAVE_ENTRY_ICON_SYS 0x2
#define SAVE_ENTRY_ICON 0x4
#define SAVE_ENTRY_SYSTEM 0x8
#define SAVE_ENTRY_GAMEDATA(n) (1 << ((n) + 4))

/* SaveSys_StartReadFile and SaveSys_StartWriteFile take a save slot 0-7 or this, the SYSTEMDATA
   options image that holds the slots' summaries. */
#define SAVE_FILE_SYSTEM (-1)
#define SAVE_SLOT_COUNT 8
#define SAVE_SLOT_LAST (SAVE_SLOT_COUNT - 1)

/* The memory card state of one port (save_cards[port]): what the last check, scan or request
   found. dir is the game directory's listing. */
typedef struct {
    s32 info_valid;
    s32 present; /* 0: no card (SaveSys_GetCardKind 1) */
    s32 formatted; /* cleared by SaveSys_StepUnformat */
    s32 dir_exists; /* the game directory was found */
    s32 dir_valid;
    s32 free_clusters; /* Mc_GetFreeClusters */
    s32 request; /* SaveRequest */
    s32 status; /* SaveStatus */
    s32 dir_count; /* entries read into dir */
    u8 pad_24[0x1C];
    sceMcTblGetDir dir[14];
    s32 files; /* SAVE_ENTRY_* of the entries that have data */
    s32 empty_files; /* SAVE_ENTRY_* of the entries that have none */
    u8 pad_3C8[0x38];
} SaveCard;

/* The option image (0xF0 bytes, Save_BuildOptions; the memory card holds one): a chain of
 * chunks like SaveData's. */
typedef struct SaveOptions {
    SaveChunk options_chunk; /* "OPTa" */
    GameOptions options;
    SaveChunk system_chunk; /* "SYSa" */
    PlayerSummary slots[8]; /* one per save slot of the card */
    SaveChunk end_chunk; /* "END_" */
} SaveOptions;

extern SaveOptions card_options[2];
extern GameOptions *game_options;
extern s32 load_files_found;
extern SaveOptions *option_data;
extern SaveOptions option_image;
extern BestiaryEntry *save_bestiary;
extern SaveCard save_cards[2];
extern SaveData *save_data;
extern u8 save_dir_probe[896];

/* save_step's sentinel: no step running; SaveSys_Update starts the next request at step 0. */
#define SAVE_STEP_DONE (-1)

extern s32 save_file_no;
extern s32 save_files_found;
extern s8 *save_icon_file;
extern s32 save_icon_size;
extern u8 save_icon_sys[976];
extern SaveData save_image;
extern void *save_io_buf;
extern s32 save_io_size;
extern SaveMapData *save_map;
extern s32 save_mc_slot;
extern s32 save_poll_port;
extern s32 save_port;
extern s32 save_request;
extern s32 save_retries;
extern s32 save_step;
extern s32 save_sys_ready;
extern const s8 save_tag_end[];
extern const s8 save_tag_enemy[];
extern const s8 save_tag_item[];
extern const s8 save_tag_map[];
extern const s8 save_tag_options[];
extern const s8 save_tag_player[];
extern const s8 save_tag_stock[];
extern const s8 save_tag_system[];

void Bestiary_MarkFought(s16 creature_id);
void Bestiary_MarkKilled(s16 creature_id);
s32 Bestiary_WasFought(s16 creature_id);
s32 Bestiary_WasKilled(s16 creature_id);
void Inventory_AddItem(s16 item_id, u8 count);
s32 Inventory_GetDeposit(s16 item_id);
s32 Inventory_GetStock(s16 item_id);
void MapState_AddKill(s32 map_id);
void MapState_ClearItems(s32 map_id);
s32 MapState_CountItem(s16 item_id);
u16 MapState_GetBestKills(s32 map_id);
u32 MapState_GetCounter(s32 map_id, s16 spawn_id);
s32 MapState_GetField(u32 map_id, u16 field);
u16 MapState_GetKills(s32 map_id);
s16 MapState_GetObjectPos(s32 map_id, u32 item_idx, Vec *pos, Vec *rot);
s32 MapState_GetWord(s32 map_id, s16 word);
void MapState_IncCounter(s32 map_id, s16 spawn_id);
s32 MapState_IsVisited(s32 map_id);
void MapState_SetBit(s32 map_id, s16 bit);
void MapState_SetField(s32 map_id, u16 field, u8 value);
void MapState_SetObjectPos(s32 map_id, s32 item_idx, s16 item_id, Vec *pos, Vec *rot);
void MapState_SetVisited(s32 map_id);
void MapState_SetWord(s32 map_id, s16 word, u32 value);
s32 MapState_TestBit(s32 map_id, s16 bit);
s32 SaveSys_GetCardKind(s32 port);
s32 SaveSys_GetCurCardKind(void);
s32 SaveSys_GetCurFreeClusters(void);
s32 SaveSys_GetFileStates(CardFiles *files);
s32 SaveSys_GetFreeClusters(s32 port);
s32 SaveSys_GetPort(void);
s32 SaveSys_GetRequest(s32 *out_status);
s32 SaveSys_Init(s32 port, s32 slot, sceMcIconSys *icon_sys, s8 *icon_file, s32 icon_size);
s32 SaveSys_SetPort(s32 port);
s32 SaveSys_StartFormat(s32 unused0);
s32 SaveSys_StartReadFile(s32 file_no, void *buf, s32 size);
s32 SaveSys_StartScan(sceMcTblGetDir **out_dir, s32 *out_count);
s32 SaveSys_StartWriteFile(s32 file_no, void *buf, s32 size);
void SaveSys_StepFormat(s32 result);
void SaveSys_StepLoad(s32 result);
void SaveSys_StepPollCards(s32 result);
void SaveSys_StepSave(s32 result);
void SaveSys_StepScan(s32 result);
void SaveSys_StepUnformat(s32 result);
s32 SaveSys_Update(void);
void Save_ApplyLoaded(void);
void Save_BuildGame(SaveData *save);
void Save_BuildOptions(SaveOptions *opts);
SaveData *Save_GetData(void);
u8 Save_GetLocation(void);
s32 Save_GetNewGamePlus(void);
void Save_InitNewGamePlus(void);
void Save_InitOptions(void);
void Save_ParseGameImage(SaveChunk *chunk);
void Save_ParseOptions(SaveChunk *chunk);
void Save_SetItemBit(s32 item_id_in);
void Save_StartNewGame(s32 unused0);
void Save_StoreGame(void);
s32 Save_TestItemBit(s16 item_id);
void Save_WriteOptions(void);

static inline void SaveChunk_Init(
        SaveChunk *chunk, const s8 *tag, u32 size, u32 copy_size, u32 data_size) {
    chunk->tag = CHUNK_TAG(tag);
    chunk->size = size;
    chunk->unk_8 = 0x43;
    chunk->unk_8_8 = 0;
    chunk->unk_C = 1;
    chunk->unk_E = 0;
    chunk->copy_size = copy_size;
    chunk->data_size = data_size;
    chunk->unk_18 = 0;
    chunk->data_pad = 0;
}

static inline StockEntry *Inventory_GetSlotInline(s16 item_id) {
    if (0 > item_id || item_id >= ITEM_MAX) {
        return NULL;
    }

    return &save_data->stock[item_id];
}
#endif
