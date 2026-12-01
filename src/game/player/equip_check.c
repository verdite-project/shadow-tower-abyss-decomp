#include "game/item.h"

ItemDefinition *Item_GetTable(void);

s32 Equip_CheckAmmo(s32 arg0) {
    ItemDefinition *base;
    u16 m;
    s32 r;
    s16 i;

    base = Item_GetTable();
    m = 0;
    i = arg0;
    r = 0;
    if (i < 0 && i >= 0x400) {
        return 1;
    }
    if (base[i].xA != 2) {
        return 0;
    }
    if (base[i].x30[0] > 0) {
        m = base[i].x30[0];
        r = 0;
    }
    if (m < base[i].x30[1]) {
        m = base[i].x30[1];
        r = 1;
    }
    if (m < base[i].x30[2]) {
        m = base[i].x30[2];
        r = 2;
    }
    if (m < base[i].x30[3]) {
        m = base[i].x30[3];
        r = 3;
    }
    if (m < base[i].x30[4]) {
        m = base[i].x30[4];
        r = 4;
    }
    if (base[i].x30[5] > m) {
        r = 5;
    }
    return r;
}
