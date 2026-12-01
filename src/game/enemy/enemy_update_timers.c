#include "game/enemy.h"

void Enemy_UpdateTimers(Actor *actor, f32 dt) {
    f32 time;
    u32 ticks;
    s32 damage;
    s32 *hpSlot;
    s32 hp;
    s32 remainingDamage;
    s32 maxHp;

    if (actor->f0) {
        time = actor->unk_5B8[3];
        time += dt / 1.5f;
        if (time >= 2.0f) {
            do {
                time -= 2.0f;
            } while (time >= 2.0f);
        }
        actor->unk_5B8[3] = time;
        if (actor->f0 & 1) {
            time = actor->unk_5B8[6] + dt;
            ticks = 0;
            if (time >= 3.0f) {
                do {
                    time -= 3.0f;
                    ticks = (u8)(ticks + 3);
                } while (time >= 3.0f);
            }
            actor->unk_5B8[6] = time;
            damage = (u8)ticks;
            if (damage > 0) {
                hpSlot = &actor->body->unk_16C;
                hp = *(u16 *)hpSlot;
                if (hp > 1) {
                    if (damage + 1 < hp) {
                        s32 applied = damage;

                        /* The guarded copy keeps CodeWarrior's retail register allocation. */
                        if (damage > 0) {
                            applied = damage;
                        }
                        hp -= applied;
                        maxHp = actor->def->unk_0;
                        if (hp < 0) {
                            hp = 0;
                        }
                        if (maxHp < hp) {
                            hp = maxHp;
                        }
                        *hpSlot = (u16)hp;
                        actor->unk_6BA = -damage;
                    } else {
                        remainingDamage = hp - 1;
                        hp -= remainingDamage;
                        maxHp = actor->def->unk_0;
                        if (hp < 0) {
                            hp = 0;
                        }
                        if (maxHp < hp) {
                            hp = maxHp;
                        }
                        *hpSlot = (u16)hp;
                        actor->unk_6BA = -remainingDamage;
                    }
                    Enemy_StartIdleMotion(actor);
                }
            }
        }
    }
}
