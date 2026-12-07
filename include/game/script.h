#ifndef GAME_SCRIPT_H
#define GAME_SCRIPT_H

#include "common.h"

#define OBJ_TRIG_EVENT_STEP 100 /* event id = entry + mask * OBJ_TRIG_EVENT_STEP */

/* How many scripts a context can run at once: retail gives a map area 63 and an enemy 8. */
#define SCRIPT_SLOTS_MAP 0x3F
#define SCRIPT_SLOTS_ENEMY 8

/* Room for count slots; ScriptMgr already carries slots[1]. */
#define SCRIPT_MGR_SIZE(count) (sizeof(ScriptMgr) + ((count) - 1) * sizeof(ScriptSlot))

typedef struct Actor Actor;

struct Actor;

typedef struct MemPoolBlock MemPoolBlock;

/* Message the map, player and script code pass each other. */
/* A script word is op << 16 | arg (Script_Exec). The ops below are the interpreter's own; any other
   op is a command: 0-99 scr_cmd_table, 100-199 script_cmd_table_100, 200-299 enemy_cmd_table,
   300-399 map_cmd_table, each called with the op minus its table's base. arg counts the words that
   follow (Script_SkipCommand). */
typedef enum ScriptOp {
    SCR_OP_WAIT = 1, /* wait args[0] frames */
    SCR_OP_CALL = 2, /* call the label args[0] */
    SCR_OP_END = 7,
    SCR_CMD_BASE_100 = 100,
    SCR_CMD_BASE_ENEMY = 200,
    SCR_CMD_BASE_MAP = 300,
    SCR_OP_LABEL = 0x190, /* a label (Script_FindLabel) */
    SCR_OP_RETURN = 0x191,
    SCR_OP_IF = 0x192, /* Script_OpCompare: (arg >> 8) comparisons of five words */
    SCR_OP_194 = 0x194, /* steps over its word */
    SCR_OP_YIELD = 0x195, /* stop until the next frame */
    SCR_OP_ARITH = 0x196, /* Script_OpArith, over arg words */
    SCR_OP_JUMP = 0x197, /* pc += arg */
    SCR_OP_DATA = 0x19D /* arg + 1 words of data, skipped */
} ScriptOp;

/* A script event: the label Script_SendEvent sends the manager to (event & 0xFFFF). The
   enemy ones are the labels of the EnemyScr handlers; INIT is sent to every
   script when it starts, MAP_ENTER and MAP_LEAVE by MapObj_SendEvent. */
typedef enum ScriptEvent {
    SCRIPT_EVENT_ENEMY_CAN_HIT = 0x2001, /* Combat_CanHit: may the attacker hit this target */
    SCRIPT_EVENT_ENEMY_MOTION_END = 0x2002, /* Enemy_UpdateMotion: a motion ended */
    SCRIPT_EVENT_ENEMY_REACT = 0x2003, /* Enemy_TryStartReactMotion */
    SCRIPT_EVENT_ENEMY_ATTACK = 0x2004, /* Enemy_TryStartAttackMotion */
    SCRIPT_EVENT_ENEMY_TURN = 0x2005, /* Enemy_TryStartTurnMotion */
    SCRIPT_EVENT_ENEMY_MOVE = 0x2009, /* Enemy_TryStartMoveMotion */
    SCRIPT_EVENT_ENEMY_HIT_LANDED = 0x200B, /* the attacker's hit landed */
    SCRIPT_EVENT_ENEMY_HIT_TAKEN = 0x200C, /* the target was hit */
    SCRIPT_EVENT_ENEMY_STAT_SCALE =
            0x200D, /* Enemy_ScaleStats: the physical and magic scale factors */
    SCRIPT_EVENT_ENEMY_PART_BROKEN = 0x200E, /* Enemy_BreakPart: the part that broke */
    SCRIPT_EVENT_ENEMY_AI_UPDATE = 0x200F, /* Enemy_UpdateAI: target, distance, angle, dt */
    SCRIPT_EVENT_ENEMY_MOTION_SET_CHANGED = 0x2010, /* a broken part switched the motion set */
    SCRIPT_EVENT_ENEMY_SIGHT_WEIGHTS = 0x2011, /* Enemy target sensing: the sight weights */
    SCRIPT_EVENT_ENEMY_UPDATE = 0x2012, /* the actor's per-frame update, before the motion */
    SCRIPT_EVENT_ENEMY_MOVE_CMD = 0x2013, /* Enemy_ExecMoveCmdInt: the move command */
    SCRIPT_EVENT_ENEMY_TALK = 0x2014, /* the examine trigger: may the actor be talked to */
    SCRIPT_EVENT_ENEMY_NOTIFY = 0x2015, /* MapCmd_NotifyEnemies and the proximity trigger */
    SCRIPT_EVENT_ENEMY_MOTION_END_ALT = 0x2016, /* Enemy_UpdateMotion while alt_events is set */
    SCRIPT_EVENT_ENEMY_DEATH = 0x2017, /* Enemy_Kill: the cause of death */
    SCRIPT_EVENT_ENEMY_CAMERA_FOCUS = 0x2018, /* the actor became the camera's focus */
    SCRIPT_EVENT_ENEMY_MESSAGE = 0x2019, /* EnemyScr_SendMessage and EnemyScr_BroadcastMessage */
    SCRIPT_EVENT_ENEMY_HIDDEN = 0x2020, /* nonzero keeps the actor hidden */
    SCRIPT_EVENT_ENEMY_ALWAYS_ACTIVE = 0x2021, /* nonzero skips Enemy_CheckOutOfRange */
    SCRIPT_EVENT_ENEMY_DEATH_END = 0x2022, /* the death fade ended, the actor is removed */
    SCRIPT_EVENT_ENEMY_GROUND_HEIGHT = 0x2023, /* the height mode, max step and dy of a move */
    SCRIPT_EVENT_ENEMY_MOVE_CMD_ALT = 0x2024, /* Enemy_ExecMoveCmd, the alt_events variant */
    SCRIPT_EVENT_ENEMY_ACTION_BIAS = 0x2025, /* Combat_ChooseAction: the per-action bias */
    SCRIPT_EVENT_ENEMY_TARGETING = 0x2026, /* Enemy_UpdateAI: the hit-angle targeting */
    SCRIPT_EVENT_MAP_LEAVE = 0x7FFD,
    SCRIPT_EVENT_MAP_ENTER = 0x7FFE,
    SCRIPT_EVENT_INIT = 0x7FFF
} ScriptEvent;

/* A script word's low byte when it names a value: where the value lives (Script_FetchOperand,
   Script_ResolveOperand). The _PTR kinds resolve to an address instead of a value. */
typedef enum ScrOperandKind {
    SCR_OPERAND_IMMEDIATE = 0, /* the next word is the value */
    SCR_OPERAND_TABLE = 1, /* an entry of a script table */
    SCR_OPERAND_STACK = 2, /* the slot's stack */
    SCR_OPERAND_GLOBAL = 3, /* the manager's globals */
    SCR_OPERAND_TABLE_PTR = 0x11, /* Script_ResolveOperand: an address */
    SCR_OPERAND_STACK_PTR = 0x12,
    SCR_OPERAND_GLOBAL_PTR = 0x13
} ScrOperandKind;

/* ScrVar.type and an operand's type: which ScrVal member holds the value. */
typedef enum ScrVarType {
    SCR_VAR_S8 = 0, /* c */
    SCR_VAR_U8 = 1, /* uc */
    SCR_VAR_S16 = 2, /* s */
    SCR_VAR_U16 = 3, /* us */
    SCR_VAR_S32 = 4, /* i */
    SCR_VAR_U32 = 5, /* u */
    SCR_VAR_F32 = 6 /* f */
} ScrVarType;

/* MapCmd_RequestEvent's args[0]: the menu a map script opens. */
typedef enum ScrRequest {
    SCR_REQ_SAVE = 1,
    SCR_REQ_MERCHANT = 2,
    SCR_REQ_HEAL = 3,
    SCR_REQ_REPAIR = 4,
    SCR_REQ_DEMO_END = 0xF
} ScrRequest;

/* MapCmd_GetButtonPressed's args[0]: which pad button; each case masks input_ports[0].pressed
   with the PAD_ constant of its name. */
typedef enum ScrButton {
    SCR_BUTTON_UP = 0,
    SCR_BUTTON_DOWN = 1,
    SCR_BUTTON_LEFT = 2,
    SCR_BUTTON_RIGHT = 3,
    SCR_BUTTON_TRIANGLE = 4,
    SCR_BUTTON_CROSS = 5,
    SCR_BUTTON_SQUARE = 6,
    SCR_BUTTON_CIRCLE = 7,
    SCR_BUTTON_L1 = 8,
    SCR_BUTTON_R1 = 9,
    SCR_BUTTON_L2 = 10,
    SCR_BUTTON_R2 = 11
} ScrButton;

/* MapCmd_AdjustBusy's args[0]: move map_busy_count down or up within the limits args[1] picks. */
typedef enum ScrBusyMode {
    SCR_BUSY_DOWN = 0,
    SCR_BUSY_UP = 1
} ScrBusyMode;

/* MapCmd_SetSfxPos's args[2]: where the sfx matrix's translation comes from. */
typedef enum ScrSfxPosMode {
    SCR_SFX_POS_FROM_ARGS = 1, /* the translation at args 3-5 */
    SCR_SFX_POS_FROM_NODE = 2 /* the node's matrix (MapObj_GetBoneMatrix) */
} ScrSfxPosMode;

/* MapObjMsg.type: what happened to a map object, which Event_CheckTrigger turns into an event for
   its script. Named after the code that sends each one. */
typedef enum MapTrigger {
    TRIGGER_NEAR = 0, /* the player is within the object's reach */
    TRIGGER_STEP = 1, /* the player stands on it (MapObj_CheckActivate) */
    TRIGGER_2 = 2, /* nothing in the code sends it */
    TRIGGER_ITEM = 3, /* an item is used on it (keys, ids 31-49) */
    TRIGGER_EXAMINE = 4, /* circle pressed: the actors facing it */
    TRIGGER_PICKUP = 5, /* a map item is picked up: an area event */
    TRIGGER_6 = 6, /* ignored */
    TRIGGER_OPEN = 7, /* a container gives up its item */
    TRIGGER_HIT = 8 /* an attack hits it */
} MapTrigger;

/* MapObjEntry.id / 100 is a mask of the triggers an object reacts to. Event_CheckTrigger sends the
   area script event entry + mask * 100, so each trigger has its own block of 100 event ids. */
typedef enum ObjTriggerMask {
    OBJ_TRIG_STEP = 0x1, /* TRIGGER_STEP: events 100+ */
    OBJ_TRIG_NEAR = 0x2, /* TRIGGER_NEAR: events 200+ */
    OBJ_TRIG_OPEN = 0x4, /* TRIGGER_OPEN: events 400+ */
    OBJ_TRIG_HIT = 0x8, /* TRIGGER_HIT: events 800+ */
    OBJ_TRIG_2 = 0x10, /* TRIGGER_2: events 1600+ */
    OBJ_TRIG_ITEM = 0x20 /* TRIGGER_ITEM: events 3200+ */
} ObjTriggerMask;

typedef struct {
    s32 type;
    s32 a;
    s32 b;
    s32 c;
    f32 x, y, z, w;
    f32 h;
    f32 p;
    f32 r;
    s32 f;
} MapObjMsg;

/* A script value, read as whichever type the command wants. */
typedef union {
    s8 c;
    u8 uc;
    s16 s;
    u16 us;
    s32 i;
    u32 u;
    f32 f;
} ScrVal;

/* Operand or variable: ScrVal's member by type (0 c, 1 uc, 2 s, 3 us, 4 i, 5 u, 6 f). */
typedef struct {
    s32 type;
    ScrVal v;
} ScrVar;

/* What Script_Exec passes to every command: ScrCmd_*, EnemyCmd_*, MapCmd_*. */
typedef struct {
    s32 op;
    ScrVar args[16];
    u8 x84[16];
    u8 x94[28];
} ScriptCmd;

/* A call frame: where to return and the caller's stack window. */
typedef struct {
    s32 label;
    s32 pc; /* offset from the script file */
    u16 stack_base;
    u16 stack_top;
} ScriptFrame;

/* A running event. */
typedef struct {
    s32 event; /* 0 is a free slot */
    s32 label;
    union {
        sptr pc;
        u32 *pcp;
    };
    u16 stack_base; /* into stack */
    u16 stack_top;
    s32 wait; /* frames */
    union {
        s32 depth;
        u32 depthu;
    }; /* frames used */
    ScriptFrame frames[16];
    ScrVar vars[15]; /* arguments and results */
    s32 unk_150;
    union {
        void *owner;
        Actor *actor;
        s32 owneri;
    }; /* the actor, for enemy scripts */
    u8 stack[256];
} ScriptSlot;

/* A label Script_FindLabel found, cached by its key. */
typedef struct {
    u16 key;
    u16 off;
} ScriptLabel;

/* A script's context; an actor and a map area have the handle of one (Actor.script,
   MapObjArea.script). */
typedef struct ScriptMgr {
    s32 id;
    u32 count; /* of slots */
    MemPoolBlock *file; /* the loaded script file; labels and pcs are offsets from its address */
    s32 start; /* offset of this script in the file */
    s32 unk_10;
    u8 globals[512];
    ScriptLabel label_cache[32];
    ScriptSlot slots[1];
} ScriptMgr;

/* A script command handler; the dispatchers index tables of them by opcode. */
typedef void (*ScriptOpFn)(ScriptCmd *cmd);

extern s32 map_busy_count;
extern ScriptOpFn map_cmd_table[100];
extern u8 map_cmd_unused_byte;
extern ScriptOpFn scr_cmd_table[100];
extern ScriptMgr *script_cur_mgr;
extern ScriptSlot *script_cur_slot;
extern s8 *script_enemy_ptrs[16];
extern s8 *script_map_ptrs[32];
extern u8 trigger_item[4];

s32 Event_CheckTalk(void);
s32 Event_CheckTrigger(MapObjMsg *msg);
void MapCmd_AccessWaterWarpColor(ScriptCmd *cmd);
void MapCmd_AddItem(ScriptCmd *cmd);
void MapCmd_AddPlayerStatus(ScriptCmd *cmd);
void MapCmd_AdjustBusy(ScriptCmd *cmd);
void MapCmd_ConvertIntFloat(ScriptCmd *cmd);
void MapCmd_DamagePlayer(ScriptCmd *cmd);
void MapCmd_DropItem(ScriptCmd *cmd);
void MapCmd_FadeTo(ScriptCmd *cmd);
void MapCmd_GetBgColor(ScriptCmd *cmd);
void MapCmd_GetBonePos(ScriptCmd *cmd);
void MapCmd_GetButtonPressed(ScriptCmd *cmd);
void MapCmd_GetDistToObject(ScriptCmd *cmd);
void MapCmd_GetEnemyPosition(ScriptCmd *cmd);
void MapCmd_GetEnemyRotation(ScriptCmd *cmd);
void MapCmd_GetEquip(ScriptCmd *cmd);
void MapCmd_GetFlagByte(ScriptCmd *cmd);
void MapCmd_GetFloorEntry(ScriptCmd *cmd);
void MapCmd_GetFloorPart(ScriptCmd *cmd);
void MapCmd_GetFog(ScriptCmd *cmd);
void MapCmd_GetGlow(s32 *cmd);
void MapCmd_GetHp(ScriptCmd *cmd);
void MapCmd_GetItemCount(ScriptCmd *cmd);
void MapCmd_GetLight(ScriptCmd *cmd);
void MapCmd_GetLightDef(ScriptCmd *cmd);
void MapCmd_GetMaxHp(ScriptCmd *cmd);
void MapCmd_GetNewGamePlus(ScriptCmd *cmd);
void MapCmd_GetObjectAnimLength(ScriptCmd *cmd);
void MapCmd_GetObjectLight(ScriptCmd *cmd);
void MapCmd_GetObjectPos(ScriptCmd *cmd);
void MapCmd_GetPlayerAreaId(ScriptCmd *cmd);
void MapCmd_GetPlayerPos(ScriptCmd *cmd);
void MapCmd_GetPlayerRotation(ScriptCmd *cmd);
void MapCmd_GetPlayerYaw(ScriptCmd *cmd);
void MapCmd_GetSfxAlpha(ScriptCmd *cmd);
void MapCmd_GetSfxScale(ScriptCmd *cmd);
void MapCmd_GetStatusLevel(ScriptCmd *cmd);
void MapCmd_GetTimer(ScriptCmd *cmd);
void MapCmd_IsBusy(ScriptCmd *cmd);
void MapCmd_IsPlayerRunning(ScriptCmd *cmd);
void MapCmd_LerpFog(ScriptCmd *cmd);
void MapCmd_LerpLight(ScriptCmd *cmd);
void MapCmd_LerpLightDef(ScriptCmd *cmd);
void MapCmd_MoveObject(ScriptCmd *cmd);
void MapCmd_NopA(ScriptCmd *cmd);
void MapCmd_NopB(ScriptCmd *cmd);
void MapCmd_NopC(ScriptCmd *cmd);
void MapCmd_NotifyEnemies(ScriptCmd *cmd);
void MapCmd_PlaySeAt(ScriptCmd *cmd);
void MapCmd_PlaySeAtXYZ(ScriptCmd *cmd);
void MapCmd_PlaySeOnObject(ScriptCmd *cmd);
void MapCmd_PlaySeOnObjectB(ScriptCmd *cmd);
void MapCmd_PushPlayer(ScriptCmd *cmd);
void MapCmd_QueryEnemies(ScriptCmd *cmd);
void MapCmd_Random(ScriptCmd *cmd);
void MapCmd_RemoveItem(ScriptCmd *cmd);
void MapCmd_RequestEvent(ScriptCmd *cmd);
void MapCmd_RequestMapBgmBank(void);
void MapCmd_ResetObject(ScriptCmd *cmd);
void MapCmd_RollStatusEffect(ScriptCmd *cmd);
void MapCmd_RotateObject(ScriptCmd *cmd);
void MapCmd_RotateObjectRel(ScriptCmd *cmd);
void MapCmd_RunAction(ScriptCmd *cmd);
void MapCmd_SetBgColor(ScriptCmd *cmd);
void MapCmd_SetFlagByte(ScriptCmd *cmd);
void MapCmd_SetFog(ScriptCmd *cmd);
void MapCmd_SetGlow(ScriptCmd *cmd);
void MapCmd_SetGroupOverride(ScriptCmd *cmd);
void MapCmd_SetLightDef(ScriptCmd *cmd);
void MapCmd_SetLightDefB(ScriptCmd *cmd);
void MapCmd_SetObjectAlpha(ScriptCmd *cmd);
void MapCmd_SetObjectAnimFrame(ScriptCmd *cmd);
void MapCmd_SetObjectAnimLoop(ScriptCmd *cmd);
void MapCmd_SetObjectFlag(ScriptCmd *cmd);
void MapCmd_SetObjectIdleAnim(ScriptCmd *cmd);
void MapCmd_SetObjectLight(ScriptCmd *cmd);
void MapCmd_SetObjectPos(ScriptCmd *cmd);
void MapCmd_SetObjectsAlpha(ScriptCmd *cmd);
void MapCmd_SetPartFlag(ScriptCmd *cmd);
void MapCmd_SetPartLight(ScriptCmd *cmd);
void MapCmd_SetPlayerPos(ScriptCmd *cmd);
void MapCmd_SetPlayerRotation(ScriptCmd *cmd);
void MapCmd_SetRespawn(ScriptCmd *cmd);
void MapCmd_SetSfxAlpha(ScriptCmd *cmd);
void MapCmd_SetSfxPos(ScriptCmd *cmd);
void MapCmd_SetSfxScale(ScriptCmd *cmd);
void MapCmd_SetSfxTransform(ScriptCmd *cmd);
void MapCmd_SetSfxVisible(ScriptCmd *cmd);
void MapCmd_SetTexScroll(ScriptCmd *cmd);
void MapCmd_SetUnusedByte(ScriptCmd *cmd);
void MapCmd_ShakeCamera(ScriptCmd *cmd);
void MapCmd_ShowMapMessage(ScriptCmd *cmd);
void MapCmd_ShowMessage(ScriptCmd *cmd);
void MapCmd_SpawnItem(ScriptCmd *cmd);
void MapCmd_SpawnSfx(ScriptCmd *cmd);
void MapCmd_Sqrt(ScriptCmd *cmd);
void MapCmd_StopSe(ScriptCmd *cmd);
void MapCmd_TestOrMoveItem(ScriptCmd *cmd);
void MapCmd_TriggerObject(ScriptCmd *cmd);
void MapCmd_Vibrate(ScriptCmd *cmd);
void ScrCmd_GetArg0(ScriptCmd *cmd);
void ScrCmd_GetVar(ScriptCmd *cmd);
void ScrCmd_Nop(ScriptCmd *cmd);
void ScrCmd_NopB(ScriptCmd *cmd);
void ScrCmd_NopC(ScriptCmd *cmd);
void ScrCmd_NopD(ScriptCmd *cmd);
void ScrCmd_NopE(ScriptCmd *cmd);
void ScrCmd_ResetAllSlots(ScriptCmd *cmd);
void ScrCmd_SendEvent(ScriptCmd *cmd);
s8 Script_Exec(ScriptMgr *mgr, ScriptSlot *slot);
void Script_FetchOperand(ScriptMgr *mgr, ScriptSlot *slot, u32 *operand, ScrVar *out);
s32 Script_FindLabel(ScriptMgr *mgr, u16 key);
void *Script_GetArgPtr(ScriptCmd *cmd, s32 i);
f32 Script_GetResultF32(ScriptMgr *mgr, u8 slot, s32 idx_in);
s8 Script_GetResultS8(ScriptMgr *mgr, u8 slot, s32 idx_in);
s32 Script_GetResultU8(ScriptMgr *mgr, u8 slot, u8 idx);
void Script_InitContext(ScriptMgr **mgr_ref, MemPoolBlock *file, s32 start, u32 count);
void Script_OpArith(ScriptMgr *mgr, ScriptSlot *slot);
void Script_ResetSlot(ScriptSlot *slot);
s32 Script_RunAll(ScriptMgr *mgr);
s32 Script_RunEvent(ScriptMgr *mgr, s32 idx);
u32 Script_SendEvent(ScriptMgr *mgr, s32 event, void *owner);
u32 Script_SendEventImpl(ScriptMgr *mgr, s32 event, void *owner);
void Script_SetArgF32(ScriptMgr *mgr, u8 slot, s32 idx_in, f32 value);
void Script_SetArgS16(ScriptMgr *mgr, u8 slot, s32 idx_in, s32 value_in);
void Script_SetArgS8(ScriptMgr *mgr, u8 slot, s32 idx_in, s32 value_in);
void Script_SetArgU16(ScriptMgr *mgr, u8 slot, s32 idx_in, u16 value);
void Script_SetArgU8(ScriptMgr *mgr, u8 slot, s32 idx_in, u32 value_in);
void Script_StoreGlobal(ScriptMgr *mgr, ScrVar *src, s32 key, s32 off);
void Script_StoreStack(ScriptMgr *mgr, ScrVar *src, ScriptSlot *slot, s32 key, s32 off);
void Script_StoreTable(ScrVar *src, s32 key, s32 off);
#endif
