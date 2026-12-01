#include "game/item.h"

u16 Item_GetType(s16 i) {
    ItemDefinition *e = Item_GetTable();

    if (i == -1) {
        return 0;
    }
    return e[i].type;
}
