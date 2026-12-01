#include "game/item.h"
#include "game/player.h"

void Inventory_Recount(void) {
    ItemDefinition *it;
    PlayerData *s;
    s32 i;
    s32 t;

    it = Item_GetTable();
    s = PlayerData_Get();
    for (i = 0; i < 10; i++) {
        t = s->equip[i];
        if ((u32)(t + 1) > 1) {
            if (i == 9 && it[t].category == 0 && it[t].use.use_type == 5) {
                if (s->inventory[t].count <= 0 && s->inventory[t].rounds <= 0) {
                    s->equip[i] = -1;
                }
            } else if (s->inventory[t].count <= 0) {
                s->equip[i] = -1;
            }
        }
    }
}
