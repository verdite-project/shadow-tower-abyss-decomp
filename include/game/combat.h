/* What a hit does: the records the combat code, the actors, the player and the effects share. */
#ifndef GAME_COMBAT_H
#define GAME_COMBAT_H

#include "common.h"

/* The damage part of an attack (GAME.md, Damage): copied in two rows (head, tail). */
typedef struct AttackDamage {
    union {
        struct {
            u16 damage[6]; /* Slash, Break, Pierce, Element, Solvent, Spirit */
            f32 scale; /* Combat_RandomizeDamage multiplies physical damage by it */
        };
        Float4 head;
    };
    union {
        u32 inflict[8]; /* status effect chances, percent (Player_RollStatusEffect) */
        Float8a tail;
    };
} AttackDamage;

/* What a hit does: ActorDef.attacks[8], FxInstance.attack, the player's (Player_CalcAttack),
 * and the EnemyType records' damage part. */
typedef struct Attack {
    AttackDamage hit;
    union { /* 0x030 */
        u32 flags;
        struct {
            u8 part : 4; /* the body part the armour wear goes to, 4 = any (Equip_WearArmor) */
            u8 kind : 3; /* the main damage type (Equip_GetMainDamageType for the player's weapon) */
            u8 unk_30_7 : 1;
            u8 unk_31_0 : 1;
            u8 magic : 1; /* Player_TakeMagicHit, not Player_TakePhysicalHit */
            u8 hp_percent : 1; /* takes the player's HP down to 1% of the maximum */
            u8 no_damage : 1;
            u8 unk_31_4 : 4;
        };
    };
    u16 unk_34; /* EnemyCmd_ChooseAttack: the script's argument must be in [unk_34, unk_36) */
    u16 unk_36;
    u8 angle; /* degrees: the cone the script's cosine is tested against */
    u8 priority; /* the lowest of the attacks that pass is chosen */
    u8 chance; /* percent */
    u8 cooldown; /* tenths, before the attack can be chosen again */
    u8 pad_3C[4];
} Attack;
#endif
