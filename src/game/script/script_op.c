#include "m2c.h"
#include "game/script.h"
#include "sdk/string.h"
/* a view of ScrVar, not merged */
/* a view of ScriptCmd, not merged */
typedef struct {
    s32 op;
    Rec8c args[16];
    u8 m[16];
    u8 pad[0x1C];
} Cmd;

/* a view of ScriptFrame, not merged */
typedef struct {
    s32 a;
    s32 b;
    u16 c;
    u16 d;
} Ent;

/* a view of ScriptSlot, not merged */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u16 fC;
    u16 fE;
    s32 f10;
    s32 f14;
    Ent ent[16];
} Slot;

/* a view of ScriptMgr, not merged */
typedef struct {
    s32 h0;
    u32 count;
    s32 *base;
} Mgr;

typedef void (*Fn)(ScriptCmd *);

extern Fn script_op_data_001F2400[];
extern Fn script_op_data_001F1CD0[];
extern Fn script_op_bss_0033F540[];
extern Fn matrix_from_data_001F21B0[];

void Script_OpCompare(void *o, ScriptSlot *s) {
    u8 res[32];
    ScrVar a;
    ScrVar b;
    u16 i;
    u32 w;
    s32 skip;
    s32 n;
    u8 mode;
    u8 op;
    u8 r;
    f32 fa;
    f32 fb;

    w = *s->pcp;
    s->pcp++;
    mode = w & 0xFF;
    skip = *s->pcp;
    s->pcp++;
    n = (u8)((w & 0xFF00) >> 8);
    for (i = 0; i < n; i++) {
        Script_FetchOperand(o, s, s->pcp, &a);
        s->pcp += 2;
        op = *(u8 *)s->pcp;
        s->pcp++;
        Script_FetchOperand(o, s, s->pcp, &b);
        s->pcp += 2;
        if (a.type == 6 || b.type == 6) {
            fa = a.v.f;
            fb = b.v.f;
            switch (op) {
            case 0:
                res[i] = fa == fb;
                break;
            case 1:
                res[i] = fa != fb;
                break;
            case 2:
                res[i] = fa > fb;
                break;
            case 3:
                res[i] = fa < fb;
                break;
            case 4:
                res[i] = fa >= fb;
                break;
            case 5:
                res[i] = fa <= fb;
                break;
            }
        } else {
            switch (op) {
            case 0:
                res[i] = a.v.i == b.v.i;
                break;
            case 1:
                res[i] = a.v.i != b.v.i;
                break;
            case 2:
                res[i] = a.v.i > b.v.i;
                break;
            case 3:
                res[i] = a.v.i < b.v.i;
                break;
            case 4:
                res[i] = a.v.i >= b.v.i;
                break;
            case 5:
                res[i] = a.v.i <= b.v.i;
                break;
            }
        }
    }
    if (n == 1) {
        r = res[0];
    } else {
        r = res[0];
        if (mode == 0) {
            for (i = 1; i < n; i++) {
                r = r || res[i];
            }
        } else {
            for (i = 1; i < n; i++) {
                r = r && res[i];
            }
        }
    }
    if (!r) {
        s->pcp += skip;
    }
}

static inline s8 pop(Mgr *o, Slot *s) {
    if (s->f14 == 0) {
        return -1;
    }
    s->f14--;
    s->f8 = *o->base + s->ent[s->f14].b;
    s->f4 = s->ent[s->f14].a;
    s->fC = s->ent[s->f14].c;
    s->fE = s->ent[s->f14].d;
    return s->f14;
}

static inline void push(Mgr *o, Slot *s) {
    if (s->f14 != 16) {
        s->ent[s->f14].b = s->f8 - *o->base;
        s->ent[s->f14].a = s->f4;
        s->ent[s->f14].c = s->fC;
        s->ent[s->f14].d = s->fE;
        s->f14++;
        s->f8 = 0;
    }
}

static inline void jmp(Slot *s, u16 n) {
    s->f8 += 4;
    s->f8 += (s16)n * 4;
}

static inline void getArgs(Mgr *o, Slot *s, Cmd *c, u16 op, u16 n) {
    u16 i;

    c->op = op;
    s->f8 += 4;
    for (i = 0; i < n; i++) {
        Script_FetchOperand(o, s, (void *)s->f8, &c->args[i]);
        s->f8 += 8;
    }
    memset(c->m, 0, 0x10);
}

s8 Script_Exec(void *o_in, void *s_in) {
    Mgr *o = (Mgr *)o_in;
    Slot *s = (Slot *)s_in;
    s8 ret;
    u16 run;
    u32 w;
    u32 op;
    u32 arg;
    s32 p;
    s32 i;

    run = 1;
    ret = 0;
    if (pop(o, s) == -1) {
        ret = 0;
        run = 0;
    }
    while (run) {
        p = s->f8;
        w = *(u32 *)p;
        op = (w & 0xFFFF0000) >> 16;
        arg = w & 0xFFFF;
        switch (op) {
        case 0x190:
            s->f8 += 4;
            break;
        case 0x191:
            if (pop(o, s) == -1) {
                ret = 0;
                run = 0;
            }
            break;
        case 0x194:
            s->f8 += 4;
            break;
        case 0x195:
            s->f8 += 4;
            ret = 1;
            s->f10 = 0;
            run = 0;
            push(o, s);
            break;
        case 0x192:
            Script_OpCompare(o, s);
            break;
        case 0x197:
            jmp(s, arg);
            break;
        case 0x196:
            Script_OpArith(o, s);
            break;
        case 0x19D:
            p += 8;
            for (i = 0; i < (s32)arg; i++) {
                p += 4;
            }
            s->f8 = p;
            break;
        case 1: {
            Cmd c;

            getArgs(o, s, &c, op, arg);
            s->f10 = c.args[0].v.i;
            ret = 1;
            run = 0;
            push(o, s);
            break;
        }
        case 2: {
            Cmd c;

            getArgs(o, s, &c, op, arg);
            push(o, s);
            s->f4 = Script_FindLabel(o, *(u16 *)&c.args[0].v);
            if (s->f4 == -1) {
                return 0;
            }
            s->f8 = *o->base + s->f4;
            s->fC += s->fE;
            s->fE = 0;
            break;
        }
        case 7:
            ret = 0;
            run = 0;
            break;
        default: {
            Cmd c;

            getArgs(o, s, &c, op, arg);
            if (c.op != 0 && !(c.op & 0x8000)) {
                if (c.op >= 300) {
                    script_op_data_001F2400[c.op - 300](&c);
                } else if (c.op >= 200) {
                    script_op_data_001F1CD0[c.op - 200](&c);
                } else if (c.op >= 100) {
                    script_op_bss_0033F540[c.op - 100](&c);
                } else {
                    matrix_from_data_001F21B0[c.op](&c);
                }
            }
            break;
        }
        }
    }
    return ret;
}

/* .bss */
Fn script_op_bss_0033F540[0x190 / sizeof(Fn)];

/* .data */
void MapCmd_SetLight(void);

Fn script_op_data_001F2400[0x64] = { (Fn)MapCmd_GetObjectName, (Fn)MapCmd_GetItemName,
    (Fn)MapCmd_GetSfxParamB, (Fn)MapCmd_SetSfxParamB, (Fn)MapCmd_SetSfxParamA,
    (Fn)MapCmd_SetSfxTransform, (Fn)MapCmd_GetSfxState, (Fn)MapCmd_SetSfx, (Fn)MapCmd_GetSfxParamA,
    (Fn)MapCmd_QueryEnemies, (Fn)MapCmd_PlayBgm, (Fn)MapCmd_GetObjectAnim,
    (Fn)MapCmd_SetObjectAnimC, (Fn)MapCmd_SetObjectAnimB, (Fn)MapCmd_PlayObjectAnim,
    (Fn)MapCmd_GetObjectFlag, (Fn)MapCmd_SetObjectFlag, (Fn)MapCmd_GetObjectVarB,
    (Fn)MapCmd_GetObjectVar, (Fn)MapCmd_SetLightPos, (Fn)MapCmd_Vibrate, (Fn)MapCmd_SetCameraTarget,
    (Fn)MapCmd_GetNodePos, (Fn)MapCmd_TranslateNodeRel, (Fn)MapCmd_GetGlobal,
    (Fn)MapCmd_TranslateNode, (Fn)MapCmd_RotateNodeRel, (Fn)MapCmd_RotateNode,
    (Fn)MapCmd_SetObjectsAlpha, (Fn)MapCmd_SetObjectAlpha, (Fn)MapCmd_GetPlayerPosB,
    (Fn)MapCmd_GetPlayerVarB, (Fn)MapCmd_GetPlayerRot, (Fn)MapCmd_CopyVar,
    (Fn)MapCmd_GetEffectState, (Fn)MapCmd_GetEquip, (Fn)MapCmd_GetPlayerFlag,
    (Fn)MapCmd_GetDistToObject, (Fn)MapCmd_SetPlayerPosVec, (Fn)MapCmd_SetPlayerPos,
    (Fn)MapCmd_NopC, (Fn)MapCmd_GetPlayerPos, (Fn)MapCmd_AddItem, (Fn)MapCmd_RemoveItem,
    (Fn)MapCmd_WarpPlayer, (Fn)MapCmd_SetPlayerFlags, (Fn)MapCmd_GetPlayerStat2,
    (Fn)MapCmd_SetPlayerVar3, (Fn)MapCmd_SetPlayerVar4, (Fn)MapCmd_GetPlayerVar,
    (Fn)MapCmd_SetItemFlag, (Fn)MapCmd_GetWeather, (Fn)MapCmd_Random, (Fn)MapCmd_SetEffectPos,
    (Fn)MapCmd_SetTexScroll, (Fn)MapCmd_SetFloat, (Fn)MapCmd_IsBusy, (Fn)MapCmd_ResetObjects,
    (Fn)MapCmd_RequestEvent, (Fn)MapCmd_FadeLight, (Fn)MapCmd_SetObjParam,
    (Fn)MapCmd_GetEnemyPosition, (Fn)MapCmd_GetEnemyRotation, (Fn)MapCmd_GetCameraState,
    (Fn)MapCmd_SetCameraPath, (Fn)MapCmd_WaitEvent, (Fn)MapCmd_GetTimer, (Fn)MapCmd_SetObjectAnim,
    (Fn)MapCmd_SpawnSfxOnObjectB, (Fn)MapCmd_SpawnSfxOnObject, (Fn)MapCmd_PlaySeOnObjectB,
    (Fn)MapCmd_PlaySeAtXYZ, (Fn)MapCmd_PlaySeOnObject, (Fn)MapCmd_PlaySeAt, (Fn)MapCmd_StopSe,
    (Fn)MapCmd_StartStream, (Fn)MapCmd_SetObjectNode, (Fn)MapCmd_HideObject, (Fn)MapCmd_ShowObject,
    (Fn)MapCmd_GetValue, (Fn)MapCmd_SetDoor, (Fn)MapCmd_GetDoorState, (Fn)MapCmd_RotateObject,
    (Fn)MapCmd_MoveObject, (Fn)MapCmd_SetGlow, (Fn)MapCmd_GetGlow, (Fn)MapCmd_SetLight,
    (Fn)MapCmd_GetLight, (Fn)MapCmd_NopB, (Fn)MapCmd_NopA, (Fn)MapCmd_GetObjectState,
    (Fn)MapCmd_StopObject, (Fn)MapCmd_GetPlayerStat, (Fn)MapCmd_SpawnItem, (Fn)MapCmd_SetFlagBits,
    (Fn)MapCmd_GetFlagWord, (Fn)MapCmd_SetMapVar, (Fn)MapCmd_NotifyEnemies, (Fn)MapCmd_FadeTo,
    (Fn)MapCmd_SetFlag2034 };
