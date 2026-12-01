#include "common.h"
#include "m2c.h"
#include "game/script.h"

typedef ScrVal Val;

/* a view of ScrVar, not merged */
/* a view of ScriptSlot, not merged */
typedef struct {
    char pad[0xD8];
    Rec8c e[1];
} B;

/* a view of ScriptCmd, not merged */
typedef struct {
    char p0[8];
    u8 idx;
    char p9[7];
    s32 type;
    char p14[4];
    union {
        s8 c;
        u8 uc;
        s16 h;
        u16 uh;
        s32 i;
        u32 u;
        f32 f;
    } v;
} A;

/* a view of ScriptSlot, not merged */
typedef struct {
    s32 v;
    char rest[0x254];
} E;

/* a view of ScriptMgr, not merged */
typedef struct {
    char p0[4];
    s32 n;
    char p8[0x28C];
    E e[1];
} S;

extern B *enemy_script_sbss_00201FA8;
extern S *script_event_sbss_00201FA4;

void *Script_GetArgPtr(void *, u8);

void ScrCmd_GetArg0(ScriptCmd *arg0) {
    Script_GetArgPtr((void *)arg0, 0);
}

void ScrCmd_Nop(void) {}

void ScrCmd_GetVar(ScriptCmd *a0) {
    ScrVar *e = (ScrVar *)(((s8 *)enemy_script_sbss_00201FA8) + a0->args[0].v.i * 8 + 0xD8);
    s32 t = e->type;
    Val *d = Script_GetArgPtr(a0, 2);

    switch (t) {
    case 0:
        d->c = e->v.c;
        break;
    case 1:
        d->uc = e->v.uc;
        break;
    case 2:
        d->s = e->v.s;
        break;
    case 3:
        d->us = e->v.us;
        break;
    case 4:
        d->i = e->v.i;
        break;
    case 5:
        d->u = e->v.u;
        break;
    case 6:
        d->f = e->v.f;
        break;
    }
}

void ScrCmd_SetVar(A *a) {
    Rec8c *e = &enemy_script_sbss_00201FA8->e[a->idx];

    e->type = a->type;
    switch (e->type) {
    case 0:
        e->v.i = a->v.c;
        break;
    case 1:
        e->v.i = a->v.uc;
        break;
    case 2:
        e->v.i = a->v.h;
        break;
    case 3:
        e->v.i = a->v.uh;
        break;
    case 4:
        e->v.i = a->v.i;
        break;
    case 5:
        e->v.i = a->v.u;
        break;
    case 6:
        e->v.f = a->v.f;
        break;
    }
}

void ScrCmd_ResetAllSlots(void) {
    s32 i;

    for (i = 0; i < script_event_sbss_00201FA4->n; i++) {
        script_event_sbss_00201FA4->e[i].v = 0;
    }
}

void ScrCmd_NopB(void) {}

void ScrCmd_NopC(void) {}

void ScrCmd_SendEvent(ScriptCmd *arg0) {
    Script_SendEventImpl(script_event_sbss_00201FA4, arg0->args[0].v.i, 0);
}

void ScrCmd_NopD(void) {}

void ScrCmd_NopE(void) {}

s32 matrix_from_data_001F21B0[0x54] = { (s32)ScrCmd_NopE, (s32)ScrCmd_NopD, (s32)ScrCmd_NopD,
    (s32)ScrCmd_NopC, (s32)ScrCmd_NopB, (s32)ScrCmd_ResetAllSlots, (s32)ScrCmd_SendEvent,
    (s32)ScrCmd_NopD, (s32)ScrCmd_SetVar, (s32)ScrCmd_GetVar, (s32)ScrCmd_Nop, (s32)ScrCmd_GetArg0,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE, (s32)ScrCmd_NopE,
    (s32)ScrCmd_NopE, (s32)ScrCmd_NopE };
