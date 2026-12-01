#include "game/script.h"

u8 *Script_GetArgPtr(ScriptCmd *o, s32 b);
u8 *MapObj_FindById(s32, s32);
s32 Msg_ShowWrap(void *p, s32 b);

void MapCmd_GetObjectName(ScriptCmd *o) {
    u8 *p = Script_GetArgPtr(o, 1);
    s32 v = o->args[0].v.i;
    void *x = MapObj_FindById(v / 1000, v % 1000);
    s32 r = 5;

    if (x) {
        r = Msg_ShowWrap(x, 0);
    }
    *p = r;
}

void MapCmd_NopC(void) {}
