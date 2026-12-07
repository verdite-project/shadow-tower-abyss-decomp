/* What a hit does: the records the combat code, the actors, the player and the effects share. */
#ifndef GAME_COMBAT_H
#define GAME_COMBAT_H

#include "common.h"

/* Attack.kind: the index of the weapon's six damage types. */
typedef enum AttackDamageType {
    ATTACK_DAMAGE_SLASH = 0, /* the default, and non-weapons */
    ATTACK_DAMAGE_BREAK = 1,
    ATTACK_DAMAGE_PIERCE = 2,
    ATTACK_DAMAGE_ELEMENT = 3,
    ATTACK_DAMAGE_SOLVENT = 4,
    ATTACK_DAMAGE_SPIRIT = 5
} AttackDamageType;

/* The damage part of an attack: copied in two rows (head, tail). */
typedef struct {
    f32 v[8];
} Float8a;

typedef struct AttackDamage {
    union {
        struct {
            u16 damage[6]; /* Slash, Break, Pierce, Element, Solvent, Spirit */
            f32 scale; /* Combat_CalcDamage multiplies physical damage by it */
        };
        Float4 head;
    };
    union {
        u32 inflict[8]; /* status effect chances, percent (Player_RollStatusEffect) */
        Float8a tail;
    };
} AttackDamage;

/* Attack.part: which armour slot Equip_WearArmor wears; ANY picks one at random. */
typedef enum AttackPart {
    ATTACK_PART_BODY = 0,
    ATTACK_PART_LEGS = 1,
    ATTACK_PART_ARMS = 2,
    ATTACK_PART_HEAD = 3,
    ATTACK_PART_ANY = 4
} AttackPart;

/* What a hit does: ActorDef.attacks[8], FxInstance.attack, the player's (Player_CalcAttack),
 * and the EnemyType records' damage part. */
typedef struct Attack {
    AttackDamage hit;
    union {
        u32 flags;
        struct {
            u8 part : 4; /* AttackPart: the armour Equip_WearArmor wears */
            u8 kind : 3; /* AttackDamageType (Equip_GetMainDamageType for the player's weapon) */
            u8 unk_30_7 : 1;
            u8 unk_31_0 : 1;
            u8 magic : 1; /* Player_TakeMagicHit, not Player_TakePhysicalHit */
            u8 hp_percent : 1; /* takes the player's HP down to 1% of the maximum */
            u8 no_damage : 1;
            u8 unk_31_4 : 4;
        };
    };
    u16 min_range; /* EnemyCmd_ChooseAttack: the distance must be in [min_range, max_range) */
    u16 max_range;
    u8 angle; /* degrees: the cone the script's cosine is tested against */
    u8 priority; /* the lowest of the attacks that pass is chosen */
    u8 chance; /* percent */
    u8 cooldown; /* tenths, before the attack can be chosen again */
    u8 pad_3C[4];
} Attack;
#endif
