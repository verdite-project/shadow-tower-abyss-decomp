# Function names

The name and certainty of every game function, and the evidence where it is
recorded. This file is the only place certainty is kept: function names in the
code carry no suffix. A change of name or certainty is logged under
[Change log](#change-log) with its evidence.

## Certainty

How sure the name is accurate and representative:

| certainty | meaning | functions |
| ---: | --- | ---: |
| 3 | clear evidence in the function itself (file-path strings, SDK calls, an unambiguous body) | 118 |
| 2 | well supported by its callees and callers, or by the game data its body reads | 219 |
| 1 | subsystem clear, exact role guessed; or a purely mechanical name (`Enemy_Get5B4b5`) | 710 |
| 0 | best guess from shape and callees | 1176 |

Evidence is what this repository's code and the retail disc show. A name
shared with another game's decompilation (King's Field IV) is not evidence on
its own. Every name can change.

## Renaming a function

1. Replace the name as a whole identifier across `src/`, `include/` and
   `config/` (names are unique, so this is safe), then rebuild from a fresh
   split: `rm -rf asm build && ./build.sh`.
2. Update the function's row under [Functions](#functions).
3. Add a row to the change log: date, address, old and new name and
   certainty, and the evidence in one sentence.

A certainty change without a rename is logged the same way.

## Change log

| date | address | change | evidence |
| --- | --- | --- | --- |
| 2026-12-01 | `0014D8A0` | `FxTable_GetEntry` 0 -> `FxTable_GetFlags` 2 | returns entry i of fx_proc_flags_001F1E60, the FxProcFlags that tell Fx_UpdateEmitter which of its own steps proc i does instead |
| 2026-12-01 | `0014D8E0` | `FxTable_CallA` 0 -> `FxTable_CallEnd` 2 | calls fx_proc_table_001F1EA0[i].end, the third slot (FxProc_NopA, FxProc_ReleaseChild, FxProc_StopLight, Proj_ReleaseEffect); Sfx_UpdateInstance calls it when it lets a particle go |
| 2026-12-01 | `0014D940` | `FxTable_CallB` 0 -> `FxTable_CallUpdate` 2 | calls the second slot with the particle and the frame time; Fx_UpdateEmitter calls it every frame |
| 2026-12-01 | `0014D9A0` | `FxTable_CallC` 0 -> `FxTable_CallInit` 2 | calls the first slot; Fx_SpawnParticle calls it on the new particle |
| 2026-12-01 | `0017F890` | `UiAnim_SetColor` 0 -> `UiAnim_Set` 2 | copies a draw record and a list record into list animation i (UiAnim.draw, UiAnim.list) and sets its target to the list's position; no colour involved |
| 2026-12-01 | `00167260` | `Sfx_GetParam180` 1 -> `Sfx_GetScale` 2 | returns FxInstance.scale (0x180), which Fx_UpdateEmitter multiplies the sprites' size by and Sfx_DrawMesh the models' scale |
| 2026-12-01 | `00167270` | `Sfx_SetParam180` 1 -> `Sfx_SetScale` 2 | sets that FxInstance.scale |
| 2026-12-01 | `00167280` | `Sfx_GetParam17C` 1 -> `Sfx_GetAlpha` 2 | returns FxInstance.alpha (0x17C), which Fx_UpdateEmitter and Sfx_DrawBillboard multiply the particles' alpha by |
| 2026-12-01 | `00167290` | `Sfx_SetParam17C` 1 -> `Sfx_SetAlpha` 2 | sets that FxInstance.alpha |
| 2026-12-01 | `001672A0` | `Sfx_GetDataPtr` 0 -> `Sfx_GetAttack` 1 | returns &FxInstance.attack (0xE80), the record FxProc_AreaDamage hands Combat_ProcessHitWrap as the hit's source while bit b17 is set |
| 2026-12-01 | `001672B0` | `Sfx_GetState` 0 -> `Sfx_SetAttack` 1 | copies the caller's 0x40-byte record into FxInstance.attack and sets b17; it gets nothing |
| 2026-12-01 | `00167670` | `Sfx_SetColor` 0 -> `Sfx_SetLine` 1 | copies two points into FxInstance.line (0x150) and sets b15, which makes Fx_SpawnParticle start the particles from that line instead of the instance's shape; no colour involved |
| 2026-12-01 | `00163C40` | `Fx_GetParentIdx` 0 -> `Fx_GetParent` 3 | returns NULL when the particle's parent index is 0xFFFF, else that particle of the pool sfx_system_sbss_00201FC0; Fx_GetWorldMatrix and Fx_GetWorldPos use the result as a particle |
| 2026-12-01 | `00178870` | `Display_BuildProjection`, 4 -> 3 | builds a perspective matrix: unit matrix, x/y scale = screen_scale / 1024, z = (f+n)/(f-n), w = -2fn/(f-n); game_main calls it with (640, 1, 65536) |
| 2026-12-01 | `001D3DA8` | `Mc_SetErrorStatus`, 4 -> 2 | maps an sceMcSync result to an error code in McState (0x4B6450 is McState + 0x98, the field the step functions set); called by the read and write steps after a failed sync |
| 2026-12-01 | `001D3E30` | `Mc_StepCheck`, 4 -> 3 | state machine over sceMcGetInfo + sceMcSync that fills McState's type, free and format slots of the port/slot; command 3 of Mc_Update |
| 2026-12-01 | `001D3FE8` | `Mc_StepGetDir`, 4 -> 3 | state machine over sceMcGetDir + sceMcSync; command 4 of Mc_Update |
| 2026-12-01 | `001D5280` | `Mc_StepWrite`, 4 -> 3 | sceMcOpen (create/write), sceMcWrite of the caller's buffer in 0x400-byte pieces, sceMcClose; command 7 of Mc_Update, started by Mc_StartWrite |
| 2026-12-01 | `001D58C0` | `Mc_StepCopyFile`, 4 -> 3 | sceRead of an sceOpen'ed file in 0x400-byte pieces, each written to the card with sceMcWrite, then sceClose/sceMcClose; command 8 of Mc_Update |
| 2026-12-01 | `001D5F88` | `Mc_StepRead`, 4 -> 3 | sceMcOpen, sceMcRead, sceMcClose; command 12 of Mc_Update |
| 2026-12-01 | `001D6428` | `Mc_StepFormat`, 4 -> 3 | sceMcFormat + sceMcSync; command 9 of Mc_Update |
| 2026-12-01 | `001D6550` | `Mc_StepChdir`, 5 -> 3 | sceMcChdir + sceMcSync; command 10 of Mc_Update |
| 2026-12-01 | `001D6688` | `Mc_StepMkdir`, 5 -> 3 | sceMcMkdir + sceMcSync; command 11 of Mc_Update |
| 2026-12-01 | `001D67A8` | `Mc_StepFindFile`, 5 -> 3 | sceMcGetDir of the name with at most one entry; a result above 0 sets status 0x2E (found), 0 sets 0x2D; command 13 of Mc_Update |
| 2026-12-01 | `001D6D00` | `Mc_Update`, 4 -> 3 | dispatches McState's command to its step function and clears the command when the step ends |
| 2026-12-01 | `001D6E48` | `Mc_GetCardStatus`, 4 -> 2 | turns the card type and sceMcGetInfo result Mc_StepCheck stored for a port/slot into an error code; SaveSys_StepSave and SaveSys_StepLoad call it before their card operations |
| 2026-12-01 | `001D70B8` | `Mc_CheckRoom`, 4 -> 2 | compares the free clusters from sceMcGetInfo (less 2) with the size asked for; error 30 when full, 31 when too small |
| 2026-12-01 | `001D7110` | `Pad_Read`, 4 -> 3 | scePadRead into a local buffer; on a good read checks the terminal id and stores the data with the button word inverted |
| 2026-12-01 | `001DC398` | `Vu0_ProjectToScreen`, 5 -> 3 | VU0: vector times the matrix in vf1-vf4, divide by w, vftoi4 (GS 12.4 fixed point), store |
| 2026-12-01 | `001DC400` | `Vu0_ProjectToScreenFog`, 5 -> 2 | as Vu0_ProjectToScreen, with w = vf12.w + vf13.w / w; that this is the fog value is inferred, nothing in the repo reads it as fog |
| 2026-12-01 | `001DC468` | `Vu0_ProjectToScreen3`, 5 -> 3 | Vu0_ProjectToScreen for three vectors, interleaved |
| 2026-12-01 | `001DC510` | `Vu0_ProjectToScreenFog3`, 5 -> 2 | Vu0_ProjectToScreenFog for three vectors, interleaved; the fog reading is inferred as for Vu0_ProjectToScreenFog |
| 2026-12-01 | `001DC5C0` | `Vu0_LightColor`, 5 -> 3 | VU0: normal times the light directions in vf5-vf7, clamped at 0, times the light colours and ambient in vf8-vf11, times the vertex colour, vftoi0 |
| 2026-12-01 | `001DC6F8` | `Matrix_Multiply`, 5 -> 3 | VU0: 4x4 matrix product |
| 2026-12-01 | `001DC770` | `Vector_WeightedSum4`, 5 -> 3 | VU0: the four rows of a matrix weighted by x, y, z, w of a vector and summed |
| 2026-12-01 | `001DC858` | `Vector_Scale3`, 4 -> 3 | VU0: xyz times a float |
| 2026-12-01 | `001DC870` | `Vector_Scale4`, 5 -> 3 | VU0: xyzw times a float |
| 2026-12-01 | `001DC888` | `Vector_Cross`, 5 -> 3 | VU0: vopmula/vopmsub, the cross product |
| 2026-12-01 | `001CEAA0` | `Player_AddExp` -> `Player_AddHp`, 0 -> 3 | adds to PlayerData + 4 (HP), clamped to 0 and to + 0 (max HP); at 0 starts the death sequence; the game has no experience |
| 2026-12-01 | `001CDF80` | `Player_UpdateMp` -> `Player_UpdateStatusDamage`, 1 -> 2 | every 30 frames: Poison (status 0) costs 3 or 6 HP by level, Curse level 2 (status 4) 1 HP and 1 MP, overweight stage 2 at least 5 HP |
| 2026-12-01 | `001CD6C0` | `Player_UpdateRegen` -> `Player_UpdateEquipEffects`, 1 -> 2 | per frame, applies the equipped special effects 8, 9, 11, 12 (HP/MP regen and loss every N frames) and 1-6 (inflict a status on the wearer) |
| 2026-12-01 | `001CD450` | `Player_GetStat` -> `Player_GetEquipEffect`, 2 | scans the equipped items' special effect ids (ItemDefinition + 0x22/0x23) for an id and returns the largest or smallest value (+ 0x24/0x25) |
| 2026-12-01 | `001CD980` | `Player_GetLevelInfo` -> `Player_GetWorstStatus`, 0 -> 2 | returns the status index and level to show, level 2 effects first, then level 1; 7 is the overweight stage |
| 2026-12-01 | `001CDEC0` | `Player_GetWeight` -> `Player_GetOverweightStage`, 1 -> 3 | compares the weight carried (ctl + 0x418) with the limit (+ 0x41A): 0 under, 1 over, 2 at least 10% over |
| 2026-12-01 | `001CEBA0` | `PlayerData_ResetCounters` -> `PlayerData_TickBuffs`, 0 -> 2 | counts down the six u16 timers at PlayerData + 0x70, which Player_CalcAttack and Player_RecalcStats read as +50% attack and defense per damage type |
| 2026-12-01 | `001CBA30` | `PlayerData_GetGold` -> `PlayerData_GetCunes`, 0 -> 3 | returns the count of inventory entry 1 (PlayerData + 0xA6), item 1 being the Cune; the shop compares it with prices |
| 2026-12-01 | `001CE200` | `PlayerData_GetStatusTimer` -> `PlayerData_GetStatusLevel`, 0 -> 3 | returns the level (the top byte of the status word) of a status, 0 while the status's immunity timer runs |
| 2026-12-01 | `001D10B0` | `Stats_CalcMaxHp` -> `Stats_CalcMaxMp`, 0 -> 3 | swapped with 001D1110: 500 + 4*s4 + 2*(s5+s6+s7) capped at 9999, the max MP formula Player_RecalcStats stores at PlayerData + 2 |
| 2026-12-01 | `001D1110` | `Stats_CalcMaxMp` -> `Stats_CalcMaxHp`, 0 -> 3 | swapped with 001D10B0: 500 + 4*s0 + 2*(s1+s2+s3) capped at 9999, the max HP formula Player_RecalcStats stores at PlayerData + 0 |
| 2026-12-01 | `001CB980` | `Player_OnEnemyKilled` -> `Player_AddBaseStats`, 1 -> 3 | adds eight u16 to the base stats at PlayerData + 0x20 (clamped 0-999) and recalculates; called on an enemy's death and by the Soul Pot in the item menu |
| 2026-12-01 | `001D1CB0` | `ItemType_GetCategory` -> `ItemType_IsTwoHanded`, 0 -> 2 | true for weapon types 2, 4, 6, 9, 11-13, 15-19: the two-handed swords, hammers and axes, bows, crossbows and long guns |
| 2026-12-01 | `001D1D50` | `ItemType_IsWeapon` -> `ItemType_GetRangedKind`, 0 -> 2 | 1 for the gun types 7, 8, 10-18, 2 for the bow and crossbow (9, 19), 0 for melee weapons |
| 2026-12-01 | `001D1DA0` | `ItemType_IsShield` -> `ItemType_IsBow`, 0 -> 2 | true for weapon types 9 (bow) and 19 (crossbow); the game has no shields |
| 2026-12-01 | `001D1DD0` | `ItemType_IsGun` -> `ItemType_IsFullAuto`, 0 -> 2 | true for weapon types 15 (submachine gun) and 16 (machine gun) |
| 2026-12-01 | `001D1E00` | `ItemType_IsMagic` -> `ItemType_IsSniperRifle`, 0 -> 2 | true for weapon type 12, the sniper rifle |
| 2026-12-01 | `001CD2D0` | `Equip_FindSlot` -> `Equip_IsStatusImmune`, 0 -> 2 | true when an equipped armour piece (slots 2-8) has a resist byte of 100 or more for the status (item order, hence the 3/4 swap); Player_AddStatus checks it before applying a status |
| 2026-12-01 | `001CCC10` | `Equip_GetDurability` -> `Equip_AddWear`, 1 -> 3 | adds wear to an item, takes one durability point per ItemDefinition + 0x3E of it, keeps the remainder, returns whether the item broke |
| 2026-12-01 | `001CC450` | `Equip_DamageWeapon` -> `Equip_WearRing`, 0 -> 2 | wears the item in slot 6 (the ring) by + 0x3F * (1 - 0.0007 * Concentration) and unequips broken items |
| 2026-12-01 | `001CC5E0` | `Equip_DamageAmmo` -> `Equip_WearActiveWeapon`, 0 -> 2 | wears the weapon in the active hand (slot by bit 0 of PlayerData + 0x94) by 1 and unequips broken items |
| 2026-12-01 | `001A03C0` | `Shop_SelectItem` -> `Shop_ConfirmRepair`, 0 -> 2 | prices the repair from the durability lost (doubled for a broken item) and checks it against the player's HP; message 164 (not enough HP) |
| 2026-12-01 | `001A0850` | `Shop_BuyQuantity` -> `Shop_WithdrawQuantity`, 0 -> 2 | quantity up to the stored count; refuses with message 162 (cannot receive more) past 99 held |
| 2026-12-01 | `001A0B00` | `Shop_SellQuantity` -> `Shop_DepositQuantity`, 0 -> 2 | quantity up to the held count; refuses with message 161 (cannot deposit more) past 99 stored |
| 2026-12-01 | `001A0DB0` | `Shop_Repair` -> `Shop_ConfirmSell`, 0 -> 2 | prices the sale (ItemDefinition + 7 per unit, 5 or 1 in special cases) and refuses with message 165 (too many Cunes) past 99 |
| 2026-12-01 | `001A1000` | `Shop_Heal` -> `Shop_BuyQuantity`, 0 -> 2 | quantity up to the stock and 99; refuses with message 160 (cannot buy more) past 99 held and 163 (not enough Cunes) |
| 2026-12-01 | `001C7DC0` | `Player_TakeHit` -> `Player_TakeMagicHit`, 1 -> 2 | the hit Combat_ProcessHit sends when the attack's flag is set: no attacker, reduced by special effect 18 (magic damage taken) |
| 2026-12-01 | `001C8070` | `Player_TakeHitB` -> `Player_TakePhysicalHit`, 1 -> 2 | the other hit of Combat_ProcessHit: takes the attacker, reduced by special effect 17 (physical damage taken), armour wear scaled by the attacker |
| 2026-12-01 | `0014DCD0` | `Node_FindById` 2 -> `Stam_FindChunk` 2 | walks a STAM file's chunk tree (StamChunk: child_offset, child_count, size to the next sibling) depth-first for a chunk tag; callers pass tags such as `STSI`, `TDIC`, `CAPS`, `TANI` |
| 2026-12-01 | `00131180` | `SndCh_GetPosition` 1 -> `SndCh_SetRadius` 2 | copies its two floats into SndCh.inner_radius and SndCh.falloff and gets nothing |
| 2026-12-01 | `001311E0` | `SndCh_SetPosition` 2 -> `SndCh_SetDir` 2 | copies the vector into SndCh.dir, not the position |
| 2026-12-01 | `00131250` | `SndCh_SetRange` 0 -> `SndCh_SetDirPower` 2 | stores the float, clamped at 0, in SndCh.dir_power, the exponent of the direction term |
| 2026-12-01 | `001DA7D0` | `Se_RegisterBank` 0 -> `Se_FreeSfx` 2 | marks SeState.sfx[i] free (id = -1) for i in 0..4, -1 if it was free already; Snd_LoadBank calls it on the previous slot before Se_RegisterSfx |
| 2026-12-01 | `0013DE50` | `Enemy_GetParamPtr290` -> `Enemy_GetMoveParams`, 1 -> 2 | returns &def->move (ActorDef + 0x290): the turn rate Enemy_GetTurnRateRad reads, the fade time Enemy_UpdateFade reads, the attachment height offset actor_attachments.c adds |
| 2026-12-01 | `0013DE60` | `Enemy_GetParamPtr270` -> `Enemy_GetSenses`, 1 -> 2 | returns &def->senses (ActorDef + 0x270): the sight range, angle and height and the near and active ranges the player-detection check in combat.c compares against |
| 2026-12-01 | `0013E060` | `Enemy_GetParamPtr210` -> `Enemy_GetStats`, 1 -> 2 | returns &def->stats (ActorDef + 0x210): the eight defender stats Enemy_ScaleStats scales into the resistance Combat_SumResist takes, and the status resist bytes Combat_RollStatusEffects reads |
| 2026-12-01 | `0013E070` | `Enemy_GetParamPtr10` -> `Enemy_GetAttacks`, 1 -> 3 | returns def->attacks (ActorDef + 0x10), the eight Attack records Enemy_InitState and the attack-choosing script command read |
| 2026-12-01 | `0019FD00` | `Inventory_Sort` -> `Shop_ApplyTransaction`, 0 -> 2 | applies the shop action pending in shop_bss_004A3318 and clears it: 1 buy (pays Cunes, moves stock to held), 2 sell, 3 deposit, 4 withdraw, 5 the heal point (takes the item, refills HP and MP), 6 repair (pays HP, restores durability) |
| 2026-12-01 | `001452E0` | `EnemyCmd_SetMapObjFlag` -> `EnemyCmd_RestoreHpMp`, 0 -> 3 | bit 0 of its argument sets the player's HP to the maximum, bit 1 the MP, then plays the level-up sound and spawns effects 0x1EA + bit |
| 2026-12-01 | `0017D170` | `MapCmd_GetEffectState` -> `MapCmd_GetItemCount`, 0 -> 3 | writes Inventory_GetEntry(argument 0)->count, the held count of that item, to the result argument (0 for a bad id) |
| 2026-12-01 | `001444F0` | `EnemyCmd_FindSpawnPoint` -> `EnemyCmd_ChooseAttack`, 0 -> 2 | picks one of the actor's attacks (Enemy_GetAttacks) whose [unk_34, unk_36) holds the argument, inside the attack's angle cone, off cooldown and passing its chance, lowest priority first, a random one of ties, and returns 0xFF when the map blocks the line to the player |
| 2026-12-01 | `001CC250` | `Equip_CheckAmmo` -> `Equip_GetMainDamageType`, 0 -> 3 | returns the index (Slash, Break, Pierce, Element, Solvent, Spirit) of the largest of the weapon's six attack values, 0 for an item that is not a weapon |
| 2026-12-01 | `001A06B0` | `Shop_Confirm` -> `Shop_ConfirmHeal`, 0 -> 2 | the heal point's confirm: refuses with sound 0x6B while HP and MP are both full, otherwise queues the pending shop action (Shop_ApplyTransaction case 5 refills them) |
| 2026-12-01 | `001CC6F0` | `Equip_DamageOnHit` -> `Equip_WearWeaponOnHit`, 0 -> 2 | adds the hit's wear (times 1, 2 or 4 by its second argument) to the weapon in the active hand with Equip_AddWear and unequips broken items; Player_OnHitEnemy and Player_OnHitObject call it |
| 2026-12-01 | `001CC830` | `Equip_DamageArmor` -> `Equip_WearArmor`, 0 -> 2 | adds wear to the head, body, arms and legs pieces with Equip_AddWear, three times as much to the part the attack hit (Attack.part, 4 = random), and unequips broken items |
| 2026-12-01 | `001E1E70` | `GsText_SetBuffer` -> `GsText_SetFont`, 0 -> 3 | stores its argument as the text state's font, the record GsText_FindGlyph searches and GsText_DrawString takes the line height from |
| 2026-12-01 | `00189020` | `MenuLayout_GetSub` -> `MenuLayout_GetGroups`, 1 -> 3 | returns menu_layouts[i].groups, the sprite groups array of layout i |
| 2026-12-01 | `001D7AF0` | `Pad_GetButtons` -> `Pad_GetState`, 1 -> 3 | returns the slot's scePadGetState result (Pad_UpdateAll stores it; Input_Update compares it with 6, scePadStateStable) |
| 2026-12-01 | `001D7B40` | `Pad_GetTrigger` -> `Pad_GetReqState`, 0 -> 3 | returns the slot's scePadGetReqState result, stored by Pad_UpdateAll |
| 2026-12-01 | `001D7B90` | `Pad_GetStickLX` -> `Pad_GetHeld`, 0 -> 2 | returns the button word of the slot's read record (inverted to active high by Pad_Read) |
| 2026-12-01 | `001D7BB8` | `Pad_GetStickLY` -> `Pad_GetPressed`, 0 -> 2 | returns the buttons that went down this frame (Pad_UpdateAll: buttons & ~previous) |
| 2026-12-01 | `001D7BE0` | `Pad_GetStickR` -> `Pad_GetRepeated`, 0 -> 2 | returns the auto-repeat edges Pad_StepRepeat computes |
| 2026-12-01 | `001D7E38` | `Pad_IsAnalog` -> `Pad_RequestPressure`, 1 -> 2 | asks Pad_UpdateAll for mode 2 (pressure) like Pad_RequestAnalog asks for 1, refusing when the pad is analog without pressure mode |
| 2026-12-01 | `001E2B60` | `GsText_SetColor` -> `GsText_SetClip`, 0 -> 3 | stores its four arguments in the clip rectangle GsText_EmitGlyph tests every glyph against (GsText_Init sets it to 0, 0, 640, 448) |
| 2026-12-01 | `001E2AB0` | `GsText_SetColorIdx` -> `GsText_SetColor`, 0 -> 3 | sets the current and the default text colour, the 0xAARRGGBB word GsText_SetVertex copies into each vertex (credits passes its RGBA bytes) |
| 2026-12-01 | `001E2D08` | `GsText_GetColor` -> `GsText_GetAttr`, 1 -> 3 | returns the four escape attributes (colour, bold, italic, ruby) that GsText_ParseEscape updates |
| 2026-12-01 | `001E2D38` | `GsText_SetColorQ` -> `GsText_SetAttr`, 0 -> 3 | copies the four escape attributes back into the style after GsText_ParseEscape (GsText_DrawString) |
| 2026-12-01 | `001E2AE8` | `GsText_SetFlagA` -> `GsText_SetBold`, 0 -> 3 | sets the attribute the B/b escapes set; GsText_EmitGlyph draws each glyph twice while it is set |
| 2026-12-01 | `001E2AF8` | `GsText_SetFlagB` -> `GsText_SetItalic`, 0 -> 3 | sets the attribute the I/i escapes set; GsText_EmitGlyph shifts the top vertices by it times the slant |
| 2026-12-01 | `001E2B08` | `GsText_SetFlagC` -> `GsText_SetRuby`, 0 -> 3 | sets the attribute the R/r escapes set; GsText_EmitGlyph then draws above the last glyph at the ruby scale without advancing the pen, and GsText_Measure skips the glyph |
| 2026-12-01 | `001E2A48` | `GsText_SetScaleVec` -> `GsText_SetRubyScale`, 0 -> 3 | sets the two factors GsText_EmitGlyph multiplies into the scale only for ruby glyphs (GsText_ResetState: 1/3) |
| 2026-12-01 | `001E2A08` | `GsText_SetPriority` -> `GsText_SetEscapeChar`, 0 -> 3 | sets the character GsText_ParseEscape takes as the start of an escape (GsText_Init passes '#') |
| 2026-12-01 | `001E2AC8` | `GsText_SetLineHeight` -> `GsText_SetItalicSlant`, 0 -> 3 | sets the value GsText_EmitGlyph multiplies by the italic flag and the x scale to shift the top of each glyph |
| 2026-12-01 | `001E2A18` | `GsText_SetSpacing` -> `GsText_SetLineSpacing`, 0 -> 3 | sets the gap GsText_DrawString and GsText_Measure add to the font height for each new line |
| 2026-12-01 | `001E2610` | `GsText_PrintId` -> `GsText_Print`, 0 -> 3 | converts its argument as a Shift-JIS string (Sjis_ToWide) and draws it at the pen |
| 2026-12-01 | `001E26F8` | `GsText_PrintIdAt` -> `GsText_PrintAt`, 0 -> 3 | converts its second argument as a Shift-JIS string (Sjis_ToWide) and draws it at the position given first |
| 2026-12-01 | `00131520` | `Snd_PlaySeVolPan` -> `Snd_PlaySeAtHandle`, 1 -> 2 | plays a sound whose position Snd_StartRequest and the channel update read as *handle + offset, a point inside a pool block that can move (map_command passes a map area's handle and a model frame's offset in it); it sets no pan |
| 2026-12-01 | `0015A2F0` | `File_GetSize` -> `File_GetEntry`, 1 -> 2 | stores the handle's directory entry (FileHandle.entry) in *out; ResTask keeps it as its entry |
| 2026-12-01 | `0015A350` | `File_GetOffset` -> `File_GetSize`, 0 -> 2 | returns the file's unpacked size, ArcEntry.size, or FileHandle.size when flags bit 0 is set; ResTask stores it as its size |
| 2026-12-01 | `0015A300` | `File_GetSectorOrSize` -> `File_GetBufSize`, 0 -> 2 | returns the buffer the file needs, ArcEntry.buf_size (Arc_LoadFileTo unpacks in place inside it), or FileHandle.size when flags bit 0 is set; Iop_LoadModulesFromArc memaligns that much before Arc_LoadFileTo |
| 2026-12-01 | `001E1760` | `ImageLoader_SetFlag` -> `ImageLoader_SetPool`, 0 -> 2 | stores the MemPool the image loader allocates its files from (Pool_Alloc in its task, Pool_Free in ImageLoader_Request); menu.c passes the menu pool |
| 2026-12-01 | `001E1250` | `MapSe_StreamUpdate` -> `ImageLoader_Update`, 0 -> 2 | the task ImageLoader_Init registers: reads the file each ImageLoader_Request slot names into the loader's pool, 0x80000 bytes at a time; nothing in it is a sound |
| 2026-12-01 | `001D9EA0` | `Se_SetMode` -> `Se_SetSpuBase`, 0 -> 2 | stores its argument as both the start and the next free address of the sound RAM allocation (SeSpuHeap); Snd_Init passes 0xD010 after Se_Init has set 0x5010 |
| 2026-12-01 | `001AA130` | `MapState_IncVisits` -> `MapState_AddKill`, 0 -> 2 | increments the area's area_kills and raises area_best_kills to it (Enemy_UpdateParamFlags calls it for the actor's area when its second argument is set) |
| 2026-12-01 | `001A9FF0` | `MapState_GetKillCount` -> `MapState_GetBestKills`, 0 -> 2 | returns the area's area_best_kills entry (0 for an area with no slot) |
| 2026-12-01 | `001AA090` | `MapState_GetBestKillRate` -> `MapState_GetKills`, 0 -> 2 | returns the area's area_kills entry, the current count MapState_AddKill increments (0 for an area with no slot) |
| 2026-12-01 | `001B77A0` | `MapObj_GetNode` -> `MapObj_FindEntry`, 0 -> 2 | returns the MapObjEntry of area a whose id % 100 is k (NULL when there is none); it searches MapObjArea.entries, not the nodes |

## Functions

| address | name | certainty | evidence |
| --- | --- | ---: | --- |
| `00128210` | Pool_Compact | 2 |  |
| `00128460` | Pool_PlanCompact | 1 |  |
| `00128580` | Pool_Free | 2 |  |
| `001285C0` | Pool_Realloc | 2 |  |
| `00128830` | Pool_GetBlockUsable | 1 |  |
| `001288C0` | Pool_Alloc | 3 |  |
| `00128A60` | Pool_Init | 2 |  |
| `00128D10` | Game_InitSaveIcon | 1 |  |
| `00128E80` | Mem_LayoutRegions | 1 |  |
| `00128F10` | Mem_Init | 2 |  |
| `00129030` | Snd_InitWrap | 2 |  |
| `00129040` | Gfx_InitDisplay | 2 |  |
| `00129400` | Sys_InitHardware | 3 |  |
| `001294A0` | Mtx_BuildProjection | 2 |  |
| `001296C0` | Camera_UpdateView | 1 |  |
| `00129EE0` | RenderState_Init | 0 |  |
| `0012A070` | Frame_RenderGame | 1 |  |
| `0012A520` | Frame_UpdateGame | 1 |  |
| `0012AA30` | Game_Shutdown | 0 |  |
| `0012AB40` | Frame_FlushN | 1 |  |
| `0012AC00` | Loading_Loop | 0 |  |
| `0012B120` | Game_StartSession | 0 |  |
| `0012B350` | Game_MainLoop | 2 |  |
| `0012B550` | Frame_Flush | 0 |  |
| `0012B600` | Frame_RenderLoading | 0 |  |
| `0012B8E0` | Game_RunSubLoop | 0 |  |
| `0012BC80` | Game_Boot | 2 |  |
| `0012BF40` | main | 3 |  |
| `0012C020` | Game_GetBusy | 0 |  |
| `0012C030` | Game_SetBusy | 1 |  |
| `0012C040` | Game_RequestTitle | 0 |  |
| `0012C070` | Game_RequestExit | 0 |  |
| `0012C0A0` | Game_RequestMode12A | 0 |  |
| `0012C0C0` | Game_RequestMode12B | 0 |  |
| `0012C0E0` | Game_IsNotFlag19A790 | 0 |  |
| `0012C110` | Game_TryRequestEvent | 0 |  |
| `0012C1A0` | Snd_LoadBankWrap | 1 |  |
| `0012C1B0` | Snd_CountActiveVoices | 1 |  |
| `0012C210` | SndCh_StopAllUnlooped | 1 |  |
| `0012C260` | SndCh_ResumePaused | 1 |  |
| `0012C2C0` | SndCh_PauseAll | 1 |  |
| `0012C320` | Snd_StopAll | 1 |  |
| `0012C380` | Snd_Shutdown | 1 |  |
| `0012C400` | Snd_GetStreamFlag | 0 |  |
| `0012C430` | Snd_SetMuteFlag | 0 |  |
| `0012C440` | SndCh_OffsetPositions | 1 |  |
| `0012C4D0` | Snd_UpdateStreams | 0 |  |
| `0012C6B0` | Snd_SetFlagEC15 | 0 |  |
| `0012C6C0` | Snd_SetAllPortVolume | 0 |  |
| `0012C720` | Snd_SetSeVolume | 1 |  |
| `0012C730` | Snd_SetBgmVolume | 1 |  |
| `0012C790` | Snd_SetStreamId | 0 |  |
| `0012C7A0` | Snd_SetStreamParamF064 | 0 |  |
| `0012C7B0` | Snd_SetStreamParamF054 | 0 |  |
| `0012C7C0` | Snd_UpdateBgm | 0 |  |
| `0012D650` | Snd_Update | 1 |  |
| `0012DA60` | Snd_SetOutputMode | 1 |  |
| `0012DA80` | Snd_StopStream3 | 0 |  |
| `0012DA90` | Snd_BindMapSe | 0 |  |
| `0012DD10` | Snd_StartStream1 | 0 |  |
| `0012DE00` | Snd_StartStream2 | 0 |  |
| `0012DEE0` | Snd_LoadSystemBank | 1 |  |
| `0012DF90` | Snd_Init | 2 |  |
| `0012E3C0` | Snd_LoadBank | 1 |  |
| `0012E640` | SndBank_RegisterSet | 0 |  |
| `0012E6B0` | SndBank_LoadStam | 1 |  |
| `0012E730` | SndCh_StopGroup | 1 |  |
| `0012E810` | SndBank_UploadIndexed | 0 |  |
| `0012E8F0` | SndBank_ParseHeader | 1 |  |
| `0012EA00` | SndBank_TransferStep | 0 |  |
| `0012ED60` | SndBank_LoadStep | 1 |  |
| `0012EF40` | SndBank_IopTransferA | 0 |  |
| `0012F0F0` | SndBank_IopTransferB | 0 |  |
| `0012F3A0` | SndBank_IopTransferC | 0 |  |
| `0012F550` | Snd_StopStream | 1 |  |
| `0012F640` | SndEmit_StopAllA | 1 |  |
| `0012F6E0` | SndEmit_SetEnabled | 0 |  |
| `0012F6F0` | SndEmit_Update | 1 |  |
| `0012F7E0` | SndEmit_OffsetPositions | 1 |  |
| `0012F880` | SndEmit_StopAllB | 1 |  |
| `0012F920` | SndEmit_KillAll | 1 |  |
| `0012F9D0` | SndEmit_SpawnFromMap | 0 |  |
| `0012FB80` | SndEmit_Init | 1 |  |
| `0012FC20` | SndEmit_Update3D | 1 |  |
| `00130090` | SndEmit_UpdateAmbientRandom | 1 |  |
| `001302A0` | SndEmit_UpdateLooping | 1 |  |
| `001303C0` | Strm_GetParam | 0 |  |
| `001303D0` | Strm_SetVolume | 2 |  |
| `00130440` | Strm_Stop | 2 |  |
| `001304B0` | Strm_SetFadeStep | 1 |  |
| `001304C0` | Strm_Update | 1 |  |
| `00130590` | Strm_PlayFile | 2 |  |
| `00130810` | SndCh_Update3D | 2 |  |
| `00131060` | SndCh_IsPlaying | 1 |  |
| `001310B0` | SndCh_SetVolume | 2 |  |
| `00131130` | SndCh_SetPitch | 1 |  |
| `00131180` | SndCh_SetRadius | 2 |  |
| `001311E0` | SndCh_SetDir | 2 |  |
| `00131250` | SndCh_SetDirPower | 2 |  |
| `001312C0` | SndCh_SetFalloff | 0 |  |
| `00131330` | SndCh_SetPositionStatic | 1 |  |
| `001313A0` | Snd_RequestStopAll | 1 |  |
| `001313C0` | Snd_SetMasterVolume | 1 |  |
| `00131440` | SndCh_Stop | 2 |  |
| `001314A0` | SndCh_StopNow | 1 |  |
| `00131520` | Snd_PlaySeAtHandle | 2 | plays a sound whose position Snd_StartRequest and the channel update read as *handle + offset, a point inside a pool block that can move (map_command passes a map area's handle and a model frame's offset in it); it sets no pan |
| `00131560` | Snd_PlaySeAttached | 1 |  |
| `001315A0` | Snd_PlaySeAt | 2 |  |
| `00131600` | Snd_PlaySe | 3 |  |
| `00131640` | Snd_StartRequest | 2 |  |
| `00131970` | ScreenFx_DrawBlurPasses | 0 |  |
| `00132190` | ScreenFx_DrawCopy | 0 |  |
| `001323C0` | ScreenFx_DrawSprite | 0 |  |
| `001325F0` | ScreenFx_DrawLetterbox | 0 |  |
| `001327B0` | ScreenFx_DrawRestore | 0 |  |
| `00132930` | ScreenFx_Draw | 0 |  |
| `001329D0` | ScreenFx_Begin | 0 |  |
| `00132A70` | ScreenFx_DrawModelOverlay | 0 |  |
| `00132BA0` | Combat_ApplyHitEffect | 0 |  |
| `00132DB0` | Combat_CalcDamage | 1 |  |
| `00133D00` | Combat_CalcHitAngle | 0 |  |
| `00133FD0` | Combat_RollStatusEffects | 2 |  |
| `00134180` | Enemy_TurnTowardTarget | 1 |  |
| `00134620` | Enemy_CalcAimOffset | 1 |  |
| `00134960` | Enemy_UpdateMovement | 1 |  |
| `00134D70` | Enemy_ExecMoveCmd | 1 |  |
| `00135240` | Enemy_ExecMoveCmdInt | 1 |  |
| `00135490` | Enemy_SelectAttack | 1 |  |
| `00135990` | Enemy_EvalAttackRange | 1 |  |
| `00135E30` | Combat_ResolveHit | 1 |  |
| `00135E90` | Combat_ApplyDamage | 1 |  |
| `00136400` | Enemy_UpdateAI | 1 |  |
| `00136700` | Enemy_InitState | 1 |  |
| `00136DB0` | Actor_BuildLookMatrix | 0 |  |
| `001370A0` | Actor_UpdateBones | 0 |  |
| `001374E0` | Actor_SpawnEffect | 0 |  |
| `00137730` | Actor_OffsetColliders | 1 |  |
| `00137870` | Actor_CollideCapsules | 0 |  |
| `00137E60` | Actor_CollideCapsulesB | 0 |  |
| `00138460` | Actor_PushApart | 0 |  |
| `00138920` | Actor_CollideSegment | 0 |  |
| `00138CA0` | Combat_TraceWeaponHit | 0 |  |
| `00138FB0` | Combat_ProcessHit | 0 |  |
| `001391B0` | Combat_CheckAttackHits | 0 |  |
| `00139330` | Combat_UpdateAttack | 0 |  |
| `001395A0` | Combat_UpdateProjectile | 0 |  |
| `00139D30` | Combat_DispatchAttack | 0 |  |
| `00139E20` | Actor_UpdateAttachedColliders | 0 |  |
| `00139F30` | Actor_ProcessHitEvents | 0 |  |
| `0013A190` | Actor_ResolveActorCollisionB | 1 |  |
| `0013A2C0` | Actor_ResolveActorCollision | 0 |  |
| `0013A450` | Actor_ResolveWallCollision | 0 |  |
| `0013A720` | Actor_ResolveGround | 0 |  |
| `0013AB00` | Actor_UpdateAttachments | 0 |  |
| `0013ACE0` | Actor_UpdatePhysics | 0 |  |
| `0013B220` | Actor_UpdateCollision | 0 |  |
| `0013B4F0` | Actor_UpdateTransform | 0 |  |
| `0013B950` | Combat_UpdateAttackWrap | 0 |  |
| `0013B960` | Actor_Translate | 1 |  |
| `0013BA60` | Combat_ProcessHitWrap | 0 |  |
| `0013BA70` | Actor_IsFlag1Clear | 1 |  |
| `0013BA90` | Actor_CanTarget | 0 |  |
| `0013BB70` | Actor_UpdateAllVisibility | 0 |  |
| `0013BBC0` | Actors_UpdateAll | 1 |  |
| `0013C0D0` | Enemy_AttachEffect | 1 |  |
| `0013C360` | Enemy_SetMotion | 2 |  |
| `0013C420` | Enemy_SelectMotion | 0 |  |
| `0013C740` | Enemy_StartIdleMotion | 1 |  |
| `0013C7B0` | Enemy_TryStartMoveMotion | 1 |  |
| `0013C850` | Enemy_TryStartTurnMotion | 1 |  |
| `0013C950` | Enemy_TryStartAttackMotion | 1 |  |
| `0013CA40` | Enemy_TryStartReactMotion | 1 |  |
| `0013CBC0` | Enemy_UpdateMotion | 1 |  |
| `0013D1C0` | Enemy_Clear5B7b7 | 1 |  |
| `0013D1E0` | Enemy_Get5B7b7 | 1 |  |
| `0013D1F0` | Enemy_ResetVectors | 0 |  |
| `0013D250` | Enemy_RaycastMapA | 0 |  |
| `0013D320` | Enemy_RaycastMapB | 0 |  |
| `0013D430` | Enemy_RaycastMapC | 0 |  |
| `0013D500` | Rand_Range | 3 |  |
| `0013D540` | GameFlag_GetWordWrap | 0 |  |
| `0013D560` | GameFlag_GetHalf | 0 |  |
| `0013D5C0` | GameFlag_SetBit | 2 |  |
| `0013D630` | GameFlag_TestBit | 2 |  |
| `0013D680` | Enemy_SetGlobalFlagF1C | 0 |  |
| `0013D690` | Enemy_GetGlobalFlagF1C | 0 |  |
| `0013D6A0` | Enemy_SetAiDisabled | 0 |  |
| `0013D6B0` | Enemy_IsAiDisabled | 0 |  |
| `0013D6C0` | Enemy_CalcSpeedScale | 0 |  |
| `0013D760` | Enemy_UpdateFade | 0 |  |
| `0013D8A0` | Enemy_UpdateTimers | 0 |  |
| `0013DA20` | Enemy_UpdateBlend5CC | 0 |  |
| `0013DA90` | Enemy_UpdateLerp | 0 |  |
| `0013DB10` | Enemy_UpdateTimer5C0 | 0 |  |
| `0013DB80` | Enemy_UpdateDeath | 0 |  |
| `0013DC70` | Enemy_GetPart | 1 |  |
| `0013DCA0` | Enemy_GetPartValue | 1 |  |
| `0013DCC0` | Enemy_GetPartFlag | 0 |  |
| `0013DCE0` | Enemy_GetModelData | 1 |  |
| `0013DD10` | Enemy_GetModelParam174 | 1 |  |
| `0013DD40` | Enemy_GetParam298 | 1 |  |
| `0013DD50` | Enemy_GetParamAngles | 0 |  |
| `0013DE20` | Enemy_GetTurnRateRad | 1 |  |
| `0013DE50` | Enemy_GetMoveParams | 2 | returns &def->move (ActorDef + 0x290): the turn rate Enemy_GetTurnRateRad reads, the fade time Enemy_UpdateFade reads, the attachment height offset actor_attachments.c adds |
| `0013DE60` | Enemy_GetSenses | 2 | returns &def->senses (ActorDef + 0x270): the sight range, angle and height and the near and active ranges the player-detection check in combat.c compares against |
| `0013DE70` | Enemy_ScaleStats | 0 |  |
| `0013E060` | Enemy_GetStats | 2 | returns &def->stats (ActorDef + 0x210): the eight defender stats Enemy_ScaleStats scales into the resistance Combat_SumResist takes, and the status resist bytes Combat_RollStatusEffects reads |
| `0013E070` | Enemy_GetAttacks | 3 | returns def->attacks (ActorDef + 0x10), the eight Attack records Enemy_InitState and the attack-choosing script command read |
| `0013E080` | Enemy_GetParamByte6 | 1 |  |
| `0013E090` | Enemy_PlayModelAnim | 0 |  |
| `0013E0B0` | Enemy_GetModelField8 | 0 |  |
| `0013E0C0` | Enemy_GetPartAngle | 1 |  |
| `0013E110` | Enemy_GetCurrentParamIdx | 0 |  |
| `0013E220` | Ent_GetTypeByte | 1 |  |
| `0013E240` | Enemy_Get60B | 1 |  |
| `0013E250` | Enemy_Set60B | 1 |  |
| `0013E260` | Enemy_Get609 | 1 |  |
| `0013E270` | Enemy_Get60A | 1 |  |
| `0013E280` | Enemy_Set60A | 1 |  |
| `0013E290` | Enemy_Get608 | 1 |  |
| `0013E2A0` | Enemy_Set608 | 1 |  |
| `0013E2B0` | Enemy_CanAct | 0 |  |
| `0013E370` | Enemy_SyncPosition | 0 |  |
| `0013E3C0` | Enemy_GetHeightAboveFloor | 0 |  |
| `0013E3F0` | Enemy_SetPartValue | 1 |  |
| `0013E410` | Enemy_GetSelPartValue | 1 |  |
| `0013E430` | Enemy_Set5D8 | 1 |  |
| `0013E440` | Enemy_Get5CC | 1 |  |
| `0013E450` | Enemy_Set5C8 | 1 |  |
| `0013E460` | Enemy_Get5C4 | 1 |  |
| `0013E470` | Enemy_Set5C0 | 1 |  |
| `0013E480` | Enemy_Set5B8 | 1 |  |
| `0013E490` | Enemy_Set5B4b6 | 1 |  |
| `0013E4B0` | Enemy_Set5B4b5 | 1 |  |
| `0013E4D0` | Enemy_Get5B4b5 | 1 |  |
| `0013E4E0` | Enemy_Get5B5b4w2 | 1 |  |
| `0013E4F0` | Enemy_AddStatusFlags | 1 |  |
| `0013E5E0` | Enemy_Get5B5mF | 1 |  |
| `0013E5F0` | Enemy_Set5B4b4 | 1 |  |
| `0013E610` | Enemy_Get5B4b4 | 1 |  |
| `0013E620` | Enemy_Set5B4b3 | 1 |  |
| `0013E640` | Enemy_Set5B4b2 | 1 |  |
| `0013E660` | Enemy_Get5B4b2 | 1 |  |
| `0013E670` | Enemy_Set5B4b1 | 1 |  |
| `0013E690` | Enemy_Get5B4b1 | 1 |  |
| `0013E6A0` | Enemy_Set5B4b0 | 1 |  |
| `0013E6C0` | Enemy_Get5B4m1 | 1 |  |
| `0013E6D0` | Enemy_Set5B3b7 | 1 |  |
| `0013E6F0` | Enemy_Set5B6b1 | 1 |  |
| `0013E710` | Enemy_Set5B3b6 | 1 |  |
| `0013E730` | Enemy_Set5B2b6w2 | 1 |  |
| `0013E750` | Enemy_Get5B2b6w2 | 1 |  |
| `0013E760` | Enemy_Set5B2b5 | 1 |  |
| `0013E780` | Enemy_Get5B2b5 | 1 |  |
| `0013E790` | Enemy_Set5B2b4 | 1 |  |
| `0013E7B0` | Enemy_Get5B2b4 | 1 |  |
| `0013E7C0` | Enemy_Set5B3b3 | 1 |  |
| `0013E7E0` | Enemy_SetStateResetTimer | 1 |  |
| `0013E820` | Enemy_Get5B3b2 | 1 |  |
| `0013E830` | Enemy_Get5B2b3 | 1 |  |
| `0013E840` | Enemy_Set5B2b2 | 1 |  |
| `0013E860` | Enemy_Set5B2b1 | 1 |  |
| `0013E880` | Enemy_Get5B2b1 | 1 |  |
| `0013E890` | Enemy_Set5B2b0 | 1 |  |
| `0013E8B0` | Enemy_Get5B2m1 | 1 |  |
| `0013E8C0` | Enemy_Set5B1b7 | 1 |  |
| `0013E8E0` | Enemy_Get5B1b7 | 1 |  |
| `0013E8F0` | Enemy_Set5B1b6 | 1 |  |
| `0013E910` | Enemy_Get5B1b6 | 1 |  |
| `0013E920` | Enemy_Set5B1b5 | 1 |  |
| `0013E940` | Enemy_Get5B1b5 | 1 |  |
| `0013E950` | Enemy_Set5B5b7 | 1 |  |
| `0013E970` | Enemy_Get5B5b7 | 1 |  |
| `0013E980` | Enemy_Set5B1b4IfUnlocked | 0 |  |
| `0013E9C0` | Enemy_Get5B1b4 | 1 |  |
| `0013E9D0` | Enemy_Set5B1b3IfUnlocked | 1 |  |
| `0013EA10` | Enemy_Get5B1b3 | 1 |  |
| `0013EA20` | Enemy_Set5B1b2 | 1 |  |
| `0013EA40` | Enemy_Get5B1b2 | 1 |  |
| `0013EA50` | Enemy_Set5B1b1 | 1 |  |
| `0013EA70` | Enemy_Get5B1b1 | 1 |  |
| `0013EA80` | Enemy_Set5B6b4 | 1 |  |
| `0013EAA0` | Enemy_Get5B6b4 | 1 |  |
| `0013EAB0` | Enemy_Set5B6b3 | 1 |  |
| `0013EAD0` | Enemy_Get5B6b3 | 1 |  |
| `0013EAE0` | Enemy_Set5B6b2 | 1 |  |
| `0013EB00` | Enemy_Get5B6b2 | 1 |  |
| `0013EB10` | Enemy_Set5B1b0 | 1 |  |
| `0013EB30` | Enemy_Get5B1m1 | 1 |  |
| `0013EB40` | Enemy_Set5B0b7 | 1 |  |
| `0013EB60` | Enemy_Get5B0b7 | 1 |  |
| `0013EB70` | Enemy_Set5B0b6 | 1 |  |
| `0013EB90` | Enemy_Get5B0b6 | 1 |  |
| `0013EBA0` | Enemy_SetMode | 0 |  |
| `0013EBF0` | Enemy_Set5B0b2 | 1 |  |
| `0013EC10` | Enemy_Set5B0b1 | 1 |  |
| `0013EC30` | Enemy_Set5B0b0 | 1 |  |
| `0013EC50` | Enemy_Get5B0m1 | 1 |  |
| `0013EC60` | Enemy_GetPartFlagU | 0 |  |
| `0013EC80` | Enemy_GetPartFlagS | 0 |  |
| `0013ECA0` | Enemy_GetMotionFrame | 0 |  |
| `0013ED20` | Enemy_GetMotionId | 0 |  |
| `0013EDE0` | Enemy_GetTargetHandle | 0 |  |
| `0013EE30` | Ent_IsNull0 | 1 |  |
| `0013EE40` | Enemy_IsBusy | 0 |  |
| `0013EE90` | Enemy_Set5A1b5 | 1 |  |
| `0013EEB0` | Enemy_SetDeadFlag | 0 |  |
| `0013EEE0` | Enemy_IsDead | 1 |  |
| `0013EF00` | Enemy_Get6B9 | 1 |  |
| `0013EF10` | Enemy_IncCounter6B9 | 1 |  |
| `0013EF40` | Enemy_Get6B8 | 1 |  |
| `0013EF50` | Enemy_IncCounter6B8 | 1 |  |
| `0013EF80` | Enemy_Kill | 1 |  |
| `0013F030` | Enemy_GetBoneMatrix | 0 |  |
| `0013F0B0` | Enemy_LoadPartWrap | 0 |  |
| `0013F0C0` | Enemy_UpdatePartStat | 0 |  |
| `0013F1B0` | Enemy_InitPart | 1 |  |
| `0013F210` | Enemy_BreakPart | 0 |  |
| `0013F5A0` | Model_GetMotionFrames | 2 |  |
| `0013F5C0` | Enemy_AddPartValue | 0 |  |
| `0013F620` | Enemy_GetHpPercent | 2 |  |
| `0013F700` | Enemy_GetMaxHp | 2 |  |
| `0013F710` | Enemy_AddHp | 2 |  |
| `0013F750` | Enemy_GetHp | 2 |  |
| `0013F760` | Enemy_UpdateParamFlags | 0 |  |
| `0013F8B0` | Enemy_Get5B6b5 | 1 |  |
| `0013F8C0` | Enemy_Set5B6b5 | 1 |  |
| `0013F8E0` | Enemy_CheckReachable | 0 |  |
| `0013FB90` | Enemy_GetCollider | 0 |  |
| `0013FC00` | Enemy_Get81 | 1 |  |
| `0013FC10` | Vec_YawAngle | 2 |  |
| `0013FCB0` | Enemy_Get6BC | 1 |  |
| `0013FCC0` | Enemy_IsOnScreen | 0 |  |
| `0013FEB0` | Enemy_GetScreenSize | 0 |  |
| `0013FF90` | Enemy_Ptr700 | 1 |  |
| `0013FFA0` | Enemy_Ptr6F0 | 1 |  |
| `0013FFB0` | Enemy_Ptr6E0 | 1 |  |
| `0013FFC0` | Enemy_GetAngleToPlayer | 1 |  |
| `00140160` | Enemy_GetYawToPlayer | 1 |  |
| `001402A0` | Enemy_GetDistSqToPlayer | 1 |  |
| `00140300` | Enemy_CopyVec690 | 1 |  |
| `00140310` | Enemy_CopyVec680 | 1 |  |
| `00140320` | Enemy_PtrVec670 | 1 |  |
| `00140330` | Enemy_CopyVec670 | 1 |  |
| `00140340` | Enemy_PtrVec660 | 1 |  |
| `00140350` | Enemy_CopyVec660 | 1 |  |
| `00140360` | Enemy_GetRightVector | 1 |  |
| `001403D0` | Enemy_GetForwardVector | 2 |  |
| `00140430` | Enemy_GetRotationPtr | 1 |  |
| `00140440` | Enemy_CopyRotation | 2 |  |
| `00140460` | Enemy_GetPositionPtr | 2 |  |
| `00140470` | Enemy_CopyPosition | 2 |  |
| `00140480` | EnemyScr_Event2026 | 1 |  |
| `00140770` | EnemyScr_Event2025 | 1 |  |
| `001409A0` | EnemyScr_Event2024GetMove | 1 |  |
| `00140CB0` | EnemyScr_Event2023 | 1 |  |
| `00140DE0` | EnemyScr_Event2022 | 1 |  |
| `00140E50` | EnemyScr_Event2021 | 1 |  |
| `00140EF0` | EnemyScr_Event2020 | 1 |  |
| `00140F90` | EnemyScr_BroadcastMotionEvent | 0 |  |
| `001410C0` | EnemyScr_BroadcastFrameEvent | 0 |  |
| `001411F0` | EnemyScr_Event2018 | 1 |  |
| `00141260` | EnemyScr_Event2017OnDeath | 1 |  |
| `001412E0` | EnemyScr_Event2016 | 1 |  |
| `00141380` | EnemyScr_BroadcastQuery | 0 |  |
| `00141510` | EnemyScr_Event2015 | 1 |  |
| `00141610` | EnemyScr_Event2014 | 1 |  |
| `001416B0` | EnemyScr_Event2013GetMove | 1 |  |
| `001419C0` | EnemyScr_Event2012 | 1 |  |
| `00141A50` | EnemyScr_Event2011GetWeights | 1 |  |
| `00141DA0` | EnemyScr_Event2010 | 1 |  |
| `00141E10` | EnemyScr_Event200F | 1 |  |
| `00142010` | EnemyScr_Event200E | 1 |  |
| `00142090` | EnemyScr_Event200DGetStats | 1 |  |
| `00142320` | EnemyScr_Event200COnHit | 1 |  |
| `001423E0` | EnemyScr_Event200B | 1 |  |
| `00142470` | EnemyScr_Event2009Move | 1 |  |
| `00142530` | EnemyScr_Event2005Turn | 1 |  |
| `001425F0` | EnemyScr_Event2004Attack | 1 |  |
| `001426C0` | EnemyScr_Event2003React | 1 |  |
| `00142780` | EnemyScr_Event2002 | 1 |  |
| `00142820` | EnemyScr_Event2001 | 1 |  |
| `001428C0` | EnemyScr_EventInit | 1 |  |
| `00142930` | EnemyScr_GetScriptPath | 3 |  |
| `00143150` | Enemy_PickWaypointToward | 1 |  |
| `001431A0` | Enemy_PickRandomWaypoint | 1 |  |
| `00143290` | Enemy_PickWaypointDir | 1 |  |
| `001432F0` | Enemy_FindWaypointDir | 0 |  |
| `001434F0` | Enemy_IsWaypointReachable | 0 |  |
| `001435D0` | Enemy_PickNearestWaypointToward | 1 |  |
| `00143610` | Enemy_FindNearestWaypoint | 1 |  |
| `00143810` | Waypoint_GetLink | 0 |  |
| `00143840` | Waypoint_Get | 0 |  |
| `00143890` | EnemyCmd_Nop | 1 |  |
| `001438A0` | EnemyCmd_Set5B5b7 | 1 |  |
| `001438B0` | EnemyCmd_GetFlag | 0 |  |
| `001438F0` | EnemyCmd_GetGlobal | 0 |  |
| `00143920` | EnemyCmd_Set5B4b6 | 1 |  |
| `00143930` | EnemyCmd_Set5B4b5 | 1 |  |
| `00143940` | EnemyCmd_Set5B8 | 1 |  |
| `00143950` | EnemyCmd_Set60B | 1 |  |
| `00143960` | EnemyCmd_GetRelativePos | 0 |  |
| `00143B20` | EnemyCmd_Get608 | 1 |  |
| `00143B60` | EnemyCmd_GetPlayerValue | 0 |  |
| `00143B90` | EnemyCmd_SelectMotion | 1 |  |
| `00143BB0` | EnemyCmd_Set5A1b5 | 1 |  |
| `00143BC0` | EnemyCmd_Set5B4b4 | 1 |  |
| `00143BD0` | EnemyCmd_StartTimer | 0 |  |
| `00143C30` | EnemyCmd_GetMotionFrame | 1 |  |
| `00143C70` | EnemyCmd_ResolveHit | 0 |  |
| `00143D10` | EnemyCmd_SetPartValue | 1 |  |
| `00143D60` | EnemyCmd_GetVec660 | 0 |  |
| `00143DF0` | EnemyCmd_UpdatePartStat | 1 |  |
| `00143E00` | EnemyCmd_LoadPart | 1 |  |
| `00143E10` | EnemyCmd_InitPart | 1 |  |
| `00143E20` | EnemyCmd_FindTargetInCone | 0 |  |
| `001441B0` | EnemyCmd_GetTargetPos | 0 |  |
| `001442F0` | EnemyCmd_BroadcastMotion | 1 |  |
| `00144360` | EnemyCmd_Kill | 1 |  |
| `00144370` | EnemyCmd_SetHiddenFlags | 0 |  |
| `001443D0` | EnemyCmd_ReturnToTitle | 1 |  |
| `001443E0` | EnemyCmd_Set5B2b6w2 | 1 |  |
| `001443F0` | EnemyCmd_Set5B2b2 | 1 |  |
| `00144400` | EnemyCmd_Set5B2b1 | 1 |  |
| `00144410` | EnemyCmd_Set5B0b2 | 1 |  |
| `00144420` | EnemyCmd_ClampHpFromFlag | 1 |  |
| `00144490` | EnemyCmd_StoreHpToFlag | 1 |  |
| `001444E0` | EnemyCmd_Set5B1b4 | 1 |  |
| `001444F0` | EnemyCmd_ChooseAttack | 2 | picks one of the actor's attacks (Enemy_GetAttacks) whose [unk_34, unk_36) holds the argument, inside the attack's angle cone, off cooldown and passing its chance, lowest priority first, a random one of ties, and returns 0xFF when the map blocks the line to the player |
| `00144960` | EnemyCmd_Set5B2b4 | 1 |  |
| `00144970` | EnemyCmd_GetPosition | 2 |  |
| `00144A00` | EnemyCmd_SpawnEffect | 0 |  |
| `00144B80` | EnemyCmd_StopEffect | 0 |  |
| `00144BE0` | EnemyCmd_SpawnEffectB | 0 |  |
| `00144D50` | EnemyCmd_ResetState | 1 |  |
| `00144D60` | EnemyCmd_Set5B3b3 | 1 |  |
| `00144D70` | EnemyCmd_Set5B2b0 | 1 |  |
| `00144D80` | EnemyCmd_BroadcastFrame | 1 |  |
| `00144DF0` | EnemyCmd_Set5B1b7 | 1 |  |
| `00144E00` | EnemyCmd_Set5B1b6 | 1 |  |
| `00144E10` | EnemyCmd_BreakPart | 1 |  |
| `00144E30` | EnemyCmd_Set5B0b0 | 1 |  |
| `00144E40` | EnemyCmd_HealPercent | 1 |  |
| `00144EE0` | EnemyCmd_Set5B1b5 | 1 |  |
| `00144EF0` | EnemyCmd_Set5B1b3 | 1 |  |
| `00144F00` | EnemyCmd_Set5B1b2Notify | 0 |  |
| `00144F60` | EnemyCmd_GetParamIdx | 1 |  |
| `00144FA0` | EnemyCmd_Set5B1b1 | 1 |  |
| `00144FB0` | EnemyCmd_UpdateParamFlags | 1 |  |
| `00144FC0` | EnemyCmd_RegisterKill | 0 |  |
| `00145010` | EnemyCmd_RegisterSeen | 0 |  |
| `00145060` | EnemyCmd_Set5B1b0 | 1 |  |
| `00145070` | EnemyCmd_SetGameFlag | 2 |  |
| `00145080` | EnemyCmd_TestGameFlag | 2 |  |
| `001450D0` | EnemyCmd_SetDead | 1 |  |
| `001450E0` | EnemyCmd_Set5B0b7 | 1 |  |
| `001450F0` | EnemyCmd_KillNow | 1 |  |
| `00145100` | EnemyCmd_Random | 2 |  |
| `00145140` | EnemyCmd_GetType | 1 |  |
| `00145180` | EnemyCmd_Set5B0b1 | 1 |  |
| `00145190` | EnemyCmd_AddHp | 2 |  |
| `001451A0` | EnemyCmd_Get5B0b0 | 1 |  |
| `001451E0` | EnemyCmd_AddPartValue | 0 |  |
| `00145250` | EnemyCmd_GetHpPercent | 2 |  |
| `00145290` | EnemyCmd_SetMode | 1 |  |
| `001452A0` | EnemyCmd_SelectMotionB | 1 |  |
| `001452C0` | EnemyCmd_Set609 | 1 |  |
| `001452E0` | EnemyCmd_RestoreHpMp | 3 | bit 0 of its argument sets the player's HP to the maximum, bit 1 the MP, then plays the level-up sound and spawns effects 0x1EA + bit |
| `001453A0` | EnemyCmd_PlaySe | 1 |  |
| `00145410` | EnemyCmd_GetModelPos | 0 |  |
| `001454E0` | EnemyCmd_SpawnItem | 0 |  |
| `001455B0` | EnemyCmd_ShakeCamera | 0 |  |
| `00145610` | EnemyCmd_ResetVectors | 1 |  |
| `00145620` | Player_GetFlag521b5 | 1 |  |
| `00145640` | Player_GetRightVector | 1 |  |
| `001456B0` | Player_GetForwardVector | 2 |  |
| `00145710` | Player_GetRotationPtr | 1 |  |
| `00145720` | Player_CopyRotation | 1 |  |
| `00145730` | Player_GetPosition | 1 |  |
| `00145760` | Player_CopyPosition | 1 |  |
| `00145770` | Player_GetBody | 1 |  |
| `00145780` | Player_CopyVec | 0 |  |
| `00145790` | Gfx_ResetBlendState | 0 |  |
| `00145840` | Map_RaycastNearest | 0 |  |
| `00145A80` | Map_RaycastSegment | 0 |  |
| `00145D10` | Map_RaycastCapsule | 0 |  |
| `00145ED0` | Vec_Reflect | 2 |  |
| `00145F40` | Actor_GetYawPitch | 1 |  |
| `00145FB0` | Mtx_FromTransform | 0 |  |
| `00146020` | Mtx_LookDir | 1 |  |
| `00146140` | Mtx_RotateToward | 0 |  |
| `001462D0` | Angle_Wrap2Pi | 3 |  |
| `00146310` | Vec_GetYawPitchBetween | 1 |  |
| `001464A0` | Actor_GetBoneWorldMatrix | 0 |  |
| `00146570` | Actor_GetDirNormalized | 0 |  |
| `001465C0` | Actor_GetDir | 1 |  |
| `00146600` | Actor_BuildRotMatrix | 0 |  |
| `001468F0` | Actor_GetBone | 0 |  |
| `00146940` | Vec_Distance | 3 |  |
| `00146980` | Proj_SpawnFromSource | 0 |  |
| `00146A70` | Proj_SpawnAttack | 0 |  |
| `00146B90` | Angle_Wrap2PiB | 2 |  |
| `00146C00` | CosTable_Init | 3 |  |
| `00146C70` | Proj_FindTarget | 0 |  |
| `00146EF0` | Proj_FindEnemyInCone | 0 |  |
| `001470F0` | Map_LineTest | 1 |  |
| `001472A0` | Proj_FindBestTarget | 0 |  |
| `00147450` | Proj_FindNearestEnemy | 0 |  |
| `00147510` | Proj_AttachToBone | 0 |  |
| `001475F0` | Proj_AttachToBoneB | 0 |  |
| `001476D0` | Proj_ReleaseEffect | 0 |  |
| `00147710` | Proj_UpdateHoming | 0 |  |
| `00147E90` | Proj_Update | 0 |  |
| `00148120` | FxProc_OrientToVelocity | 0 |  |
| `001484D0` | FxProc_RandomSpin | 0 |  |
| `001489B0` | FxProc_FollowEnemy | 0 |  |
| `00148B30` | FxProc_SpawnRandomChild | 0 |  |
| `00148D00` | FxProc_ChaseEnemy | 0 |  |
| `001493E0` | FxProc_InitChase | 0 |  |
| `001494A0` | FxProc_FireAtTarget | 0 |  |
| `00149810` | FxProc_AreaDamage | 0 |  |
| `00149CB0` | FxProc_AreaDamageWrap | 0 |  |
| `00149CC0` | FxProc_InitAreaDamage | 0 |  |
| `00149D20` | FxProc_DropToGround | 0 |  |
| `00149EB0` | FxProc_RandomBounce | 0 |  |
| `0014A210` | FxProc_ScatterAround | 0 |  |
| `0014A5F0` | FxProc_SplashDamage | 0 |  |
| `0014A860` | FxProc_StopLight | 0 |  |
| `0014A8A0` | FxProc_UpdateLight | 0 |  |
| `0014A9C0` | FxProc_InitLight | 0 |  |
| `0014AAF0` | FxProc_FollowPlayer | 0 |  |
| `0014AB80` | FxProc_SeekNearestEnemy | 0 |  |
| `0014AD90` | FxProc_RandomRingPos | 0 |  |
| `0014AF10` | FxProc_AimAlongGround | 0 |  |
| `0014B170` | FxProc_ReleaseChild | 0 |  |
| `0014B1B0` | FxProc_HomingProjectile | 0 |  |
| `0014B9E0` | FxProc_InitHoming | 0 |  |
| `0014BA10` | FxProc_PullTowardEnemy | 0 |  |
| `0014BC90` | FxProc_TrackEnemyBone | 0 |  |
| `0014BE70` | FxProc_SpawnTimed | 0 |  |
| `0014BF60` | FxProc_SnapToGround | 0 |  |
| `0014C060` | FxProc_AttachRotated | 0 |  |
| `0014C0E0` | FxProc_AttachRotatedB | 0 |  |
| `0014C160` | FxProc_RandomWander | 0 |  |
| `0014C6F0` | FxProc_ScaleByDistance | 0 |  |
| `0014C870` | FxProc_SetDone | 0 |  |
| `0014C890` | FxProc_RandomJitter | 0 |  |
| `0014CAC0` | FxProc_AimAtEnemyCone | 0 |  |
| `0014CDC0` | FxProc_StopAtWall | 0 |  |
| `0014CEC0` | FxProc_SlideOnSurface | 0 |  |
| `0014D020` | FxProc_AimAtBestTarget | 0 |  |
| `0014D310` | FxProc_MoveToward | 0 |  |
| `0014D410` | FxProc_InitTowardEnemy | 0 |  |
| `0014D4A0` | FxProc_SeekEnemyInCone | 0 |  |
| `0014D700` | FxProc_InitSeekCone | 0 |  |
| `0014D8A0` | FxTable_GetFlags | 2 |  |
| `0014D8E0` | FxTable_CallEnd | 2 |  |
| `0014D940` | FxTable_CallUpdate | 2 |  |
| `0014D9A0` | FxTable_CallInit | 2 |  |
| `0014DA00` | FxProc_NopA | 2 |  |
| `0014DA10` | FxProc_NopB | 2 |  |
| `0014DA20` | FxProc_NopC | 2 |  |
| `0014DA30` | FxProc_InitAtOrigin | 0 |  |
| `0014DA70` | Obj_FreeTimer | 0 |  |
| `0014DA80` | Obj_SetTimer | 0 |  |
| `0014DA90` | Obj_SetTimerEx | 0 |  |
| `0014DAA0` | Task_InitWrap | 0 |  |
| `0014DAB0` | Task_RunWrap | 0 |  |
| `0014DAC0` | Task_FlushWrap | 0 |  |
| `0014DAD0` | Task_AddWrap | 0 |  |
| `0014DAE0` | Task_RemoveWrap | 0 |  |
| `0014DAF0` | Task_KillWrap | 0 |  |
| `0014DB00` | Task_SetPriorityWrap | 0 |  |
| `0014DB10` | Task_Register | 0 |  |
| `0014DB60` | Task_InitAll | 1 |  |
| `0014DC00` | Res_ReleaseHandle | 0 |  |
| `0014DC10` | Res_Free | 0 |  |
| `0014DC50` | Res_Read | 1 |  |
| `0014DC70` | Res_Open | 0 |  |
| `0014DCD0` | Stam_FindChunk | 2 |  |
| `0014DDE0` | Coll_RayVsMesh | 1 |  |
| `0014E230` | Coll_CapsuleVsMesh | 1 |  |
| `0014E680` | Coll_SphereVsMesh | 1 |  |
| `0014EC00` | Coll_CylinderVsSegment | 0 |  |
| `0014EE10` | Coll_SphereVsSphere | 0 |  |
| `0014EF40` | Coll_SegmentVsSphere | 1 |  |
| `0014F0C0` | Coll_RayVsAabb | 1 |  |
| `0014F210` | Coll_SphereVsTriangle | 1 |  |
| `0014F520` | Coll_SweptVsTriangle | 1 |  |
| `0014F8C0` | Coll_BoxOverlap | 0 |  |
| `0014FA30` | Coll_RayVsModel | 1 |  |
| `00150020` | Coll_ClosestPointA | 0 |  |
| `00150160` | Coll_ClosestPointB | 0 |  |
| `001502A0` | Seg_Init | 1 |  |
| `00150350` | Coll_SweepSegments | 1 |  |
| `00150730` | Coll_SweepRecursive | 0 |  |
| `00150C00` | Coll_SphereVsPlane | 1 |  |
| `001511C0` | Coll_CapsuleVsRay | 1 |  |
| `00151900` | Coll_SweepCapsules | 0 |  |
| `00151B20` | Seg_ClosestPoints | 3 |  |
| `00151E50` | Coll_SweepSegmentsInit | 1 |  |
| `001520E0` | Coll_QueryMapCells | 0 |  |
| `00152700` | Coll_TestCellTriangles | 1 |  |
| `00152D90` | Coll_TestTriangle | 1 |  |
| `001531A0` | Pool_FreeChunk | 0 |  |
| `00153360` | Pool_GrowArray | 1 |  |
| `001535B0` | Pool_ArrayAppend | 0 |  |
| `001536F0` | Pool_MarkDead | 0 |  |
| `00153740` | GsPkt_BeginFrame | 1 |  |
| `00153770` | GsPkt_ResetFrame | 1 |  |
| `00153B50` | GsPkt_DrawFadeRect | 0 |  |
| `00153D80` | GsPkt_DrawClearRect | 0 |  |
| `00153FA0` | Gfx_SphereInFrustum | 1 |  |
| `001541E0` | Gfx_SetFogScale | 0 |  |
| `001541F0` | GsPkt_AddRegData | 1 |  |
| `00154230` | GsPkt_EndADDirect | 1 |  |
| `001542D0` | GsPkt_BeginADDirect | 1 |  |
| `00154310` | GsPkt_PushTag | 1 |  |
| `00154390` | GsPkt_Nop | 2 |  |
| `001543A0` | GsPkt_AllocDirect | 1 |  |
| `001543E0` | GsPkt_SetReg | 3 |  |
| `00154420` | GsPkt_EndAD | 3 |  |
| `001544C0` | GsPkt_Flush | 1 |  |
| `001545D0` | GsPkt_BeginAD | 3 |  |
| `00154610` | GsPkt_SetLayerB | 0 |  |
| `00154700` | GsPkt_SetLayer | 1 |  |
| `001547F0` | GsPkt_SetLayerRange | 0 |  |
| `001548F0` | GsPkt_SetLayerTop | 0 |  |
| `001549D0` | GsPkt_CloseChain | 1 |  |
| `00154A70` | GsPkt_Commit | 1 |  |
| `00154A80` | GsPkt_Alloc | 3 |  |
| `00154AC0` | GsPkt_GetUsedQw | 1 |  |
| `00154AF0` | GsPkt_ResetLayer | 0 |  |
| `00154B00` | GsPkt_SetBaseTex | 0 |  |
| `00154B70` | Gfx_KickFrame | 1 |  |
| `00155090` | Gfx_BuildViewMatrices | 0 |  |
| `001552A0` | Gfx_WaitDraw | 1 |  |
| `00155370` | Gfx_FlipBuffers | 2 |  |
| `00155460` | Gfx_UploadVu1Program | 0 |  |
| `001558F0` | Gfx_Nop | 2 |  |
| `00155900` | GsPkt_EndLayer | 1 |  |
| `001559C0` | GsPkt_EndLayerEx | 0 |  |
| `00155A90` | GsPkt_GetLayerCount | 0 |  |
| `00155AC0` | Draw_Rect | 1 |  |
| `00155BD0` | Draw_Sprite | 1 |  |
| `00155DB0` | Draw_Prim | 1 |  |
| `00156450` | Draw_SelectionRing | 0 |  |
| `00156920` | Draw_ShadowDisc | 0 |  |
| `00156AF0` | ScreenFx_DrawFlash | 0 |  |
| `00156CE0` | ScreenFx_DrawDistort | 0 |  |
| `00156F60` | ScreenFx_DrawFade | 0 |  |
| `00157110` | ScreenFx_DrawBars | 0 |  |
| `00157320` | ScreenFx_DrawTint | 0 |  |
| `00157620` | Weather_GetState | 0 |  |
| `00157630` | Weather_Draw | 0 |  |
| `00157D50` | Weather_Update | 0 |  |
| `00157FE0` | Weather_RespawnParticle | 0 |  |
| `001580E0` | ScreenFx_DrawRadialBlur | 0 |  |
| `00158900` | ScreenFx_DrawMotionBlur | 0 |  |
| `00158BF0` | ScreenFx_DrawShift | 0 |  |
| `00158EE0` | ScreenFx_DrawColorFilter | 0 |  |
| `00159160` | ScreenFx_ProjectPoint | 0 |  |
| `00159310` | ScreenFx_SetEnabled | 0 |  |
| `00159340` | ScreenFx_SetFlashParams | 0 |  |
| `00159400` | ScreenFx_SetFadeTarget | 0 |  |
| `00159460` | ScreenFx_SetFadeColor | 0 |  |
| `00159480` | ScreenFx_InitEntry | 0 |  |
| `00159500` | ScreenFx_EnableWeather | 0 |  |
| `00159590` | ScreenFx_GetParamsA | 0 |  |
| `001595C0` | ScreenFx_GetParamsB | 0 |  |
| `001595F0` | ScreenFx_SetEnabledB | 0 |  |
| `00159620` | ScreenFx_GetParamsC | 0 |  |
| `00159650` | ScreenFx_GetParamsD | 0 |  |
| `00159680` | ScreenFx_DrawAll | 2 |  |
| `00159970` | ScreenFx_Update | 1 |  |
| `00159A60` | ScreenFx_Init | 1 |  |
| `00159D10` | File_HashName | 3 |  |
| `00159DD0` | Arc_LoadFile | 2 |  |
| `0015A080` | Arc_LoadFileTo | 1 |  |
| `0015A2F0` | File_GetEntry | 2 | stores the handle's directory entry (FileHandle.entry) in *out; ResTask keeps it as its entry |
| `0015A300` | File_GetBufSize | 2 | returns the buffer the file needs, ArcEntry.buf_size (Arc_LoadFileTo unpacks in place inside it), or FileHandle.size when flags bit 0 is set; Iop_LoadModulesFromArc memaligns that much before Arc_LoadFileTo |
| `0015A350` | File_GetSize | 2 | returns the file's unpacked size, ArcEntry.size, or FileHandle.size when flags bit 0 is set; ResTask stores it as its size |
| `0015A3A0` | File_WaitRead | 1 |  |
| `0015A470` | File_Read | 2 |  |
| `0015AB80` | File_Close | 2 |  |
| `0015ABD0` | Arc_FindByHash | 2 |  |
| `0015AD00` | Arc_Mount | 2 |  |
| `0015B040` | Cd_Init | 2 |  |
| `0015B110` | Light_OffsetAll | 0 |  |
| `0015B1C0` | Fog_SetReg | 0 |  |
| `0015B270` | Fog_ApplyDefault | 0 |  |
| `0015B360` | Light_UpdateModel | 0 |  |
| `0015B6B0` | Light_CopyColor | 0 |  |
| `0015B720` | Light_CalcIntensity | 0 |  |
| `0015B890` | LightGroup_Clear | 0 |  |
| `0015B900` | LightGroup_Get | 0 |  |
| `0015B980` | Light_Add | 0 |  |
| `0015BB40` | Light_SetAmbient | 0 |  |
| `0015BCA0` | Light_Init | 1 |  |
| `0015BDE0` | PointLight_CalcIntensity | 0 |  |
| `0015C0C0` | PointLight_Update | 0 |  |
| `0015C620` | PointLight_OffsetAll | 0 |  |
| `0015C6D0` | PointLightGroup_Clear | 0 |  |
| `0015C730` | PointLight_Add | 0 |  |
| `0015C8D0` | PointLight_Init | 0 |  |
| `0015C9E0` | Frame_IncCounter | 1 |  |
| `0015C9F0` | Iop_LoadModulesFromArc | 2 |  |
| `0015CB50` | Iop_Reboot | 3 |  |
| `0015CC40` | Mtx_ScaleRotation | 0 |  |
| `0015CC80` | Mtx_LerpRows | 0 |  |
| `0015CD30` | Fog_BuildPlanes | 0 |  |
| `0015D300` | Fog_UpdatePlanes | 0 |  |
| `0015D580` | TextColour_Get | 1 |  |
| `0015D5A0` | Glow_OffsetAll | 0 |  |
| `0015D650` | Glow_Reset | 0 |  |
| `0015D760` | Glow_GetParams | 0 |  |
| `0015D800` | Glow_SetParams | 0 |  |
| `0015D900` | Glow_DrawList | 0 |  |
| `0015DA00` | Glow_FindNear | 0 |  |
| `0015DB60` | Glow_Enable | 0 |  |
| `0015DBF0` | Glow_Add | 0 |  |
| `0015DD90` | Glow_Init | 0 |  |
| `0015DEB0` | Vec_DistSqXZ | 2 |  |
| `0015DEE0` | Vec_DistXZ | 2 |  |
| `0015DF20` | Vec_DistSq | 3 |  |
| `0015DF50` | Vec_DistB | 3 |  |
| `0015DF90` | Lerpf | 3 |  |
| `0015DFA0` | Quat_Slerp | 2 |  |
| `0015E180` | Quat_ToMatrix | 2 |  |
| `0015E290` | Mtx_ToQuat | 2 |  |
| `0015E500` | Quat_FromAxisAngle | 2 |  |
| `0015E580` | Quat_ToMatrixB | 2 |  |
| `0015E690` | Mtx_LerpNormalize | 1 |  |
| `0015E730` | Mtx_LerpScaled | 1 |  |
| `0015E8C0` | Mtx_LerpNormalizeB | 1 |  |
| `0015E970` | Mtx_LerpScaledB | 1 |  |
| `0015EB20` | Mtx_Lerp | 2 |  |
| `0015EBB0` | Mtx_AxisAngle | 2 |  |
| `0015ED20` | Rand_Next | 3 |  |
| `0015ED70` | Noise_InitWrap | 2 |  |
| `0015ED80` | Noise_Eval | 1 |  |
| `0015F040` | Noise_Fbm | 1 |  |
| `0015F250` | Noise_Init | 2 |  |
| `0015F540` | Input_Update | 2 |  |
| `0015FC10` | Input_Poll | 2 |  |
| `0015FC60` | Input_Init | 2 |  |
| `0015FD90` | Vibe_StartA | 0 |  |
| `0015FE20` | Vibe_StartB | 0 |  |
| `0015FEB0` | Vibe_Update | 1 |  |
| `001601C0` | Vibe_Enable | 1 |  |
| `00160300` | Vibe_StopAll | 1 |  |
| `00160350` | Vibe_Clear | 1 |  |
| `00160370` | Fx_UpdateEmitter | 0 |  |
| `00161030` | DegToRad | 3 |  |
| `00161060` | Fx_SpawnParticle | 1 |  |
| `00162490` | Fx_EvalTrack | 1 |  |
| `00162700` | Fx_UpdateChildren | 1 |  |
| `001629E0` | Fx_UpdateChildrenEx | 1 |  |
| `00162CE0` | Fx_EvalTrackB | 1 |  |
| `00162F30` | Fx_SpawnBurst | 1 |  |
| `001631E0` | Fx_EvalCurveVec | 1 |  |
| `00163700` | Fx_EvalCurve | 1 |  |
| `00163A10` | Fx_RandomInSphere | 0 |  |
| `00163C40` | Fx_GetParent | 3 |  |
| `00163C80` | Fx_GetWorldMatrix | 1 |  |
| `00163D90` | Fx_GetWorldPos | 1 |  |
| `00163FF0` | Fx_DrawSprites | 0 |  |
| `00164320` | Fx_ResetSpriteCount | 0 |  |
| `00164330` | Fx_FreeSpriteBuffer | 0 |  |
| `00164350` | Fx_BeginFrame | 0 |  |
| `001643B0` | Lightning_InitAll | 1 |  |
| `00164440` | Lightning_BuildStrip | 0 |  |
| `00164940` | Lightning_ResetPoints | 0 |  |
| `00164A60` | Fx_HashKey | 1 |  |
| `00164BB0` | Lightning_Init | 0 |  |
| `00164CC0` | ScrCmd_GetArg0 | 2 |  |
| `00164CD0` | ScrCmd_Nop | 2 |  |
| `00164CE0` | ScrCmd_GetVar | 1 |  |
| `00164DC0` | ScrCmd_SetVar | 1 |  |
| `00164E80` | ScrCmd_ResetAllSlots | 0 |  |
| `00164EC0` | ScrCmd_NopB | 2 |  |
| `00164ED0` | ScrCmd_NopC | 2 |  |
| `00164EE0` | ScrCmd_SendEvent | 1 |  |
| `00164EF0` | ScrCmd_NopD | 2 |  |
| `00164F00` | ScrCmd_NopE | 2 |  |
| `00164F10` | Script_ResetSlot | 1 |  |
| `00164F60` | Script_GetResultF32 | 1 |  |
| `00164F90` | Script_GetResultS8 | 1 |  |
| `00164FC0` | Script_GetResultU8 | 1 |  |
| `00164FF0` | Script_SetArgF32 | 1 |  |
| `00165030` | Script_SetArgS8 | 1 |  |
| `00165070` | Script_SetArgU8 | 1 |  |
| `001650B0` | Script_SetArgS16 | 1 |  |
| `001650F0` | Script_SetArgU16 | 1 |  |
| `00165130` | Script_GetArgPtr | 2 |  |
| `00165150` | Script_ResolveOperand | 1 |  |
| `00165260` | Script_StoreLocal | 0 |  |
| `00165340` | Script_StoreGlobal | 0 |  |
| `00165400` | Script_LoadLocal | 1 |  |
| `001655C0` | Script_LoadStack | 0 |  |
| `001656B0` | Script_LoadGlobal | 0 |  |
| `00165770` | Script_LoadLocalB | 1 |  |
| `00165940` | Script_FetchOperand | 2 |  |
| `00165A30` | Script_OpArith | 1 |  |
| `00165DF0` | Script_OpCompare | 1 |  |
| `00166170` | Script_Exec | 2 |  |
| `00166970` | Script_FindLabel | 1 |  |
| `00166C10` | Script_RunEvent | 2 |  |
| `00166CC0` | Script_RunAll | 1 |  |
| `00166DA0` | Script_SendEventImpl | 1 |  |
| `00166F80` | Script_SendEvent | 2 |  |
| `00166F90` | Script_InitContext | 1 |  |
| `00167030` | Sfx_Release | 1 |  |
| `001670E0` | Sfx_Free | 1 |  |
| `00167240` | Sfx_RequestStop | 1 |  |
| `00167260` | Sfx_GetScale | 2 |  |
| `00167270` | Sfx_SetScale | 2 |  |
| `00167280` | Sfx_GetAlpha | 2 |  |
| `00167290` | Sfx_SetAlpha | 2 |  |
| `001672A0` | Sfx_GetAttack | 1 |  |
| `001672B0` | Sfx_SetAttack | 1 |  |
| `00167310` | Sfx_AimMatrix | 0 |  |
| `00167580` | Sfx_ReleaseOwned | 0 |  |
| `001675D0` | Sfx_GetOwner | 1 |  |
| `00167600` | Sfx_SetOwner | 1 |  |
| `00167640` | Sfx_SetFlag | 0 |  |
| `00167670` | Sfx_SetLine | 1 |  |
| `001676E0` | Sfx_GetMatrix | 1 |  |
| `00167710` | Sfx_SetPosition | 1 |  |
| `00167740` | Sfx_SetMatrixOrAim | 0 |  |
| `001677C0` | Sfx_SetTransform | 1 |  |
| `00167850` | Sfx_OffsetAll | 1 |  |
| `001679E0` | Sfx_SortByDepth | 0 |  |
| `00167C90` | Sfx_DrawMesh | 0 |  |
| `00168480` | Sfx_DrawBillboard | 0 |  |
| `00168A40` | Sfx_DrawAll | 1 |  |
| `00168D70` | Sfx_UpdateInstance | 0 |  |
| `00169030` | Sfx_UpdateTransforms | 1 |  |
| `00169400` | Sfx_UpdateAll | 1 |  |
| `00169630` | Sfx_CullFinished | 0 |  |
| `00169780` | Sfx_CompactPool | 3 |  |
| `00169790` | Sfx_PlanCompactPool | 3 |  |
| `001697A0` | Sfx_UpdateNode | 1 |  |
| `001698E0` | Sfx_ResetTree | 0 |  |
| `00169B50` | Sfx_Spawn | 2 |  |
| `00169BB0` | Sfx_IsLoaded | 2 |  |
| `00169BD0` | Sfx_SpawnFromStam | 2 |  |
| `00169D00` | Sfx_RegisterList | 0 |  |
| `00169D70` | Sfx_LoadStam | 1 |  |
| `00169F40` | Sfx_Create | 2 |  |
| `0016A9D0` | Sfx_BuildNodeTree | 0 |  |
| `0016AB50` | Sfx_ClearAll | 1 |  |
| `0016AD10` | Sfx_InitSystem | 1 |  |
| `0016AE30` | Sfx_LoadSystemStam | 1 |  |
| `0016AF40` | Sfx_ListInsert | 0 |  |
| `0016B0F0` | Sfx_ListAlloc | 0 |  |
| `0016B200` | Sfx_SetOwnerFlag | 0 |  |
| `0016B230` | Sfx_GetFreeSlots | 1 |  |
| `0016B280` | Mdl_FlushLayer | 0 |  |
| `0016B2D0` | Mdl_SetLayerTex | 0 |  |
| `0016B360` | Mdl_SetLayerForMesh | 0 |  |
| `0016B480` | Mdl_SetLayerSimple | 0 |  |
| `0016B500` | Mdl_SetLayerForBounds | 0 |  |
| `0016B600` | Mdl_DecodeVerts | 0 |  |
| `0016B730` | Mdl_DecodeVertsScaled | 0 |  |
| `0016B960` | Mdl_DrawLitWrap | 0 |  |
| `0016B970` | Mdl_DrawLit | 0 |  |
| `0016BD00` | Mdl_ClipFrustum | 0 |  |
| `0016C350` | Mdl_DrawWithOverlay | 0 |  |
| `0016C7E0` | Mdl_DrawMeshes | 1 |  |
| `0016CD80` | Mdl_DrawMeshesB | 1 |  |
| `0016D380` | Mdl_DrawMeshesC | 1 |  |
| `0016D830` | Mdl_DrawMeshesD | 1 |  |
| `0016DC70` | Mdl_EmitStripD | 0 |  |
| `0016DED0` | Mdl_EmitStrip | 1 |  |
| `0016E760` | Mdl_EmitMeshVu1 | 1 |  |
| `0016EB70` | Mdl_EmitMeshVu1B | 1 |  |
| `0016EF70` | Mdl_EmitPolys | 1 |  |
| `0016F280` | Mdl_SetBlendMode | 1 |  |
| `0016F410` | Mdl_SetDrawFlag | 0 |  |
| `0016F440` | Mdl_BindTexture | 0 |  |
| `0016F950` | Tex_LoadArchive | 0 |  |
| `0016FB80` | Tex_LoadAnimated | 0 |  |
| `0016FF80` | Tex_FindAnim | 0 |  |
| `00170000` | Mdl_LoadChunk | 0 |  |
| `00170250` | Mdl_Free | 0 |  |
| `00170380` | Mdl_Relocate | 1 |  |
| `00170E90` | Mdl_ReleaseTexAnims | 0 |  |
| `00170F40` | Mdl_RegisterTexAnims | 0 |  |
| `00171050` | Mdl_GetSectionPtrs | 1 |  |
| `001710D0` | Mdl_SetBoneRotation | 0 |  |
| `00171260` | Mdl_Nop | 2 |  |
| `00171270` | Mdl_UpdateBoneMatrices | 0 |  |
| `00171540` | Mdl_UpdateBoneMatricesCur | 0 |  |
| `00171550` | Mtx_MaxAxisScale | 2 |  |
| `001715B0` | Mdl_GetFrameData | 0 |  |
| `00171610` | Mdl_ResetBones | 0 |  |
| `001717A0` | Mdl_RunMotionEvents | 0 |  |
| `00171980` | Mdl_BlendMotion | 0 |  |
| `00171AF0` | Mdl_AnimateCur | 0 |  |
| `00171B30` | Mdl_AnimateSel | 0 |  |
| `00171B70` | Mdl_AnimateWrap | 0 |  |
| `00171BB0` | Mdl_Animate | 2 |  |
| `00173F70` | Mdl_GetMotionLength | 0 |  |
| `00173FD0` | Mtx_Compose | 2 |  |
| `001741D0` | Gfx_EndScene | 0 |  |
| `00174230` | Mdl_CreateInstance | 0 |  |
| `001745D0` | Mdl_DestroyInstance | 0 |  |
| `00174620` | Mdl_InitPool | 0 |  |
| `001746A0` | TexAnim_InitTables | 0 |  |
| `00174980` | TexAnim_DrawFrame | 0 |  |
| `00175150` | TexAnim_Draw | 0 |  |
| `001752A0` | TexAnim_Update | 0 |  |
| `001754C0` | TexAnim_Build | 0 |  |
| `001757C0` | TexAnim_SetScroll | 0 |  |
| `00175850` | TexAnim_GetFrame | 0 |  |
| `001758B0` | TexAnim_Release | 0 |  |
| `001759D0` | TexAnim_Register | 0 |  |
| `00175B10` | TexAnim_Tick | 0 |  |
| `00175B40` | TexAnim_FreeAll | 0 |  |
| `00175BB0` | TexAnim_DrawAll | 0 |  |
| `00175C80` | TexAnim_Init | 0 |  |
| `00175CD0` | Tex_Upload | 0 |  |
| `00176350` | Tex_UploadQueued | 1 |  |
| `00176440` | Tex_FlushLayer | 0 |  |
| `00176550` | Tex_SetTex0 | 1 |  |
| `00176710` | Tex_CalcVramSize | 0 |  |
| `001769C0` | Vram_Reset | 0 |  |
| `00176A40` | Tex_UploadQueuedWrap | 0 |  |
| `00176A60` | Tex_BeginFrame | 0 |  |
| `00176AE0` | Tex_FlushAll | 1 |  |
| `00176B10` | Tex_Bind | 1 |  |
| `00176BC0` | Tex_BindFlush | 1 |  |
| `00176BF0` | Vram_AllocForTex | 0 |  |
| `00176FB0` | Vram_AllocBlock | 1 |  |
| `00177380` | Vram_FreeBlock | 0 |  |
| `00177570` | Tex_Release | 1 |  |
| `001777C0` | Tex_Resident | 0 |  |
| `00177AF0` | Tex_Find | 1 |  |
| `00177B20` | Tex_FindByHash | 1 |  |
| `00177BB0` | Tex_Lookup | 1 |  |
| `00177F80` | Tex_HashName | 2 |  |
| `00178030` | Tex_ReleaseList | 0 |  |
| `00178080` | Tex_RegisterTtix | 0 |  |
| `001781A0` | Vram_Init | 0 |  |
| `00178760` | Timer_Update | 3 |  |
| `001787A0` | Timer_GetTicks | 3 |  |
| `001787C0` | Timer_IntrHandler | 2 |  |
| `001787F0` | Timer_Init | 3 |  |
| `00178870` | Display_BuildProjection | 3 | builds a perspective matrix: unit matrix, x/y scale = screen_scale / 1024, z = (f+n)/(f-n), w = -2fn/(f-n); game_main calls it with (640, 1, 65536) |
| `00178910` | Vram_Clear | 1 |  |
| `001789E0` | Dma_SprCopy | 1 |  |
| `00178C00` | Dma_SprClear | 1 |  |
| `00178D20` | Dma_SprInit | 1 |  |
| `00178DB0` | Dma_ClearBuffer | 1 |  |
| `00178DD0` | Lz_StreamStep | 1 |  |
| `00178F50` | Lz_StreamInit | 0 |  |
| `00178FD0` | Lz_StreamDone | 0 |  |
| `00179040` | Lz_Decompress | 2 |  |
| `00179720` | Bits_Read | 2 |  |
| `001797E0` | Lz_DecompressB | 1 |  |
| `00179DB0` | MapObj_FindById | 0 |  |
| `00179E50` | Event_FindEnemyByMotion | 0 |  |
| `00179F10` | Event_CheckTalk | 0 |  |
| `00179F80` | Event_CheckTrigger | 0 |  |
| `0017A480` | Event_IsPlayerFacing | 0 |  |
| `0017A640` | MapCmd_SetFlag2034 | 0 |  |
| `0017A650` | MapCmd_FadeTo | 1 |  |
| `0017A790` | MapCmd_NotifyEnemies | 0 |  |
| `0017A850` | MapCmd_SetMapVar | 0 |  |
| `0017A890` | MapCmd_GetFlagWord | 0 |  |
| `0017A920` | MapCmd_SetFlagBits | 0 |  |
| `0017AA40` | MapCmd_GetPlayerStat | 0 |  |
| `0017ABB0` | MapCmd_NopA | 2 |  |
| `0017ABC0` | MapCmd_NopB | 2 |  |
| `0017ABD0` | MapCmd_GetLight | 0 |  |
| `0017ADE0` | MapCmd_SetLight | 0 |  |
| `0017AF20` | MapCmd_GetGlow | 0 |  |
| `0017B060` | MapCmd_SetGlow | 0 |  |
| `0017B0F0` | MapCmd_MoveObject | 0 |  |
| `0017B410` | MapCmd_RotateObject | 0 |  |
| `0017B4D0` | MapCmd_StopObject | 0 |  |
| `0017B5A0` | MapCmd_GetObjectState | 0 |  |
| `0017B730` | MapCmd_GetDoorState | 0 |  |
| `0017B780` | MapCmd_SetDoor | 0 |  |
| `0017B7A0` | MapCmd_GetValue | 0 |  |
| `0017B800` | MapCmd_ShowObject | 0 |  |
| `0017B8A0` | MapCmd_HideObject | 0 |  |
| `0017B930` | MapCmd_FindObjectNode | 0 |  |
| `0017B9E0` | MapCmd_SetObjectNode | 0 |  |
| `0017BA30` | MapCmd_StartStream | 0 |  |
| `0017BA40` | MapCmd_StopSe | 1 |  |
| `0017BA50` | MapCmd_PlaySeAt | 1 |  |
| `0017BAC0` | MapCmd_PlaySeOnObject | 0 |  |
| `0017BC00` | MapCmd_PlaySeAtXYZ | 1 |  |
| `0017BC50` | MapCmd_PlaySeOnObjectB | 0 |  |
| `0017BD70` | MapCmd_SpawnSfxOnObject | 0 |  |
| `0017BF50` | MapCmd_SpawnSfxOnObjectB | 0 |  |
| `0017C150` | MapCmd_SetObjectAnim | 0 |  |
| `0017C270` | MapCmd_GetTimer | 0 |  |
| `0017C2A0` | MapCmd_WaitEvent | 0 |  |
| `0017C490` | MapCmd_SetCameraPath | 0 |  |
| `0017C4B0` | MapCmd_GetCameraState | 0 |  |
| `0017C540` | MapCmd_GetEnemyRotation | 1 |  |
| `0017C620` | MapCmd_GetEnemyPosition | 1 |  |
| `0017C6D0` | MapCmd_SetObjParam | 0 |  |
| `0017C6F0` | MapCmd_FadeLight | 0 |  |
| `0017C890` | MapCmd_RequestEvent | 0 |  |
| `0017C930` | MapCmd_ResetObjects | 0 |  |
| `0017CA10` | MapCmd_IsBusy | 0 |  |
| `0017CA60` | MapCmd_SetFloat | 0 |  |
| `0017CAA0` | MapCmd_SetTexScroll | 1 |  |
| `0017CAC0` | MapCmd_SetEffectPos | 0 |  |
| `0017CB50` | MapCmd_Random | 2 |  |
| `0017CBA0` | MapCmd_GetWeather | 0 |  |
| `0017CC80` | MapCmd_SetItemFlag | 0 |  |
| `0017CC90` | MapCmd_GetPlayerVar | 0 |  |
| `0017CCE0` | MapCmd_SetPlayerVar4 | 0 |  |
| `0017CD00` | MapCmd_SetPlayerVar3 | 0 |  |
| `0017CD10` | MapCmd_GetPlayerStat2 | 0 |  |
| `0017CD50` | MapCmd_SetPlayerFlags | 0 |  |
| `0017CE20` | MapCmd_WarpPlayer | 0 |  |
| `0017CE60` | MapCmd_RemoveItem | 0 |  |
| `0017CE70` | MapCmd_AddItem | 0 |  |
| `0017CE80` | MapCmd_GetPlayerPos | 1 |  |
| `0017CF40` | MapCmd_SetPlayerPos | 1 |  |
| `0017CFB0` | MapCmd_SetPlayerPosVec | 0 |  |
| `0017D000` | MapCmd_GetDistToObject | 0 |  |
| `0017D0E0` | MapCmd_GetPlayerFlag | 0 |  |
| `0017D130` | MapCmd_GetEquip | 0 |  |
| `0017D170` | MapCmd_GetItemCount | 3 | writes Inventory_GetEntry(argument 0)->count, the held count of that item, to the result argument (0 for a bad id) |
| `0017D1C0` | MapCmd_CopyVar | 0 |  |
| `0017D240` | MapCmd_GetPlayerRot | 1 |  |
| `0017D300` | MapCmd_GetPlayerVarB | 0 |  |
| `0017D350` | MapCmd_GetPlayerPosB | 0 |  |
| `0017D3D0` | MapCmd_SetObjectAlpha | 0 |  |
| `0017D480` | MapCmd_SetObjectsAlpha | 0 |  |
| `0017D5B0` | MapCmd_RotateNode | 0 |  |
| `0017D6E0` | MapCmd_RotateNodeRel | 0 |  |
| `0017D810` | MapCmd_TranslateNode | 0 |  |
| `0017D930` | MapCmd_GetGlobal | 0 |  |
| `0017D960` | MapCmd_TranslateNodeRel | 0 |  |
| `0017DA60` | MapCmd_GetNodePos | 0 |  |
| `0017DB40` | MapCmd_SetCameraTarget | 0 |  |
| `0017DB60` | MapCmd_Vibrate | 1 |  |
| `0017DC00` | MapCmd_SetLightPos | 0 |  |
| `0017DC70` | MapCmd_GetObjectVar | 0 |  |
| `0017DCD0` | MapCmd_GetObjectVarB | 0 |  |
| `0017DD10` | MapCmd_SetObjectFlag | 0 |  |
| `0017DD90` | MapCmd_GetObjectFlag | 0 |  |
| `0017DE40` | MapCmd_PlayObjectAnim | 0 |  |
| `0017DEA0` | MapCmd_SetObjectAnimB | 0 |  |
| `0017DEB0` | MapCmd_SetObjectAnimC | 0 |  |
| `0017DEC0` | MapCmd_GetObjectAnim | 0 |  |
| `0017DF20` | MapCmd_SpawnItem | 0 |  |
| `0017E050` | MapCmd_PlayBgm | 0 |  |
| `0017E150` | MapCmd_SetObjectTexture | 0 |  |
| `0017E220` | MapCmd_QueryEnemies | 0 |  |
| `0017E260` | MapCmd_GetSfxState | 0 |  |
| `0017E370` | MapCmd_SetSfx | 0 |  |
| `0017E390` | MapCmd_SetSfxTransform | 0 |  |
| `0017E5B0` | MapCmd_SetSfxParamA | 0 |  |
| `0017E760` | MapCmd_GetSfxParamA | 0 |  |
| `0017E940` | MapCmd_SetSfxParamB | 0 |  |
| `0017EAF0` | MapCmd_GetSfxParamB | 0 |  |
| `0017ECD0` | MapCmd_GetItemName | 0 |  |
| `0017ED20` | MapCmd_GetObjectName | 0 |  |
| `0017EDB0` | MapCmd_NopC | 2 |  |
| `0017EDC0` | Ui_DrawItemIconEx | 0 |  |
| `0017F0D0` | Ui_DrawItemIcon | 0 |  |
| `0017F3D0` | UiAnim_IsDone | 1 |  |
| `0017F470` | UiAnim_SetTarget | 1 |  |
| `0017F5C0` | UiAnim_UpdateAll | 1 |  |
| `0017F650` | UiAnim_Bind | 1 |  |
| `0017F7C0` | UiAnim_SetVisible | 1 |  |
| `0017F840` | UiAnim_Get | 1 |  |
| `0017F890` | UiAnim_Set | 2 |  |
| `0017F990` | UiAnim_Draw | 0 |  |
| `0017FF70` | Movie_Play | 2 |  |
| `00180110` | Movie_Stop | 0 |  |
| `001801F0` | Movie_Update | 0 |  |
| `001803B0` | Ui_SetOffsetA | 0 |  |
| `001803C0` | Ui_SetOffsetB | 0 |  |
| `001803D0` | Ui_SetOffset | 0 |  |
| `001803E0` | UiProc_DrawIcon | 0 |  |
| `001805D0` | Ui_DrawCursor | 1 |  |
| `00180810` | UiAnim_Step | 0 |  |
| `00180CA0` | UiProc_DrawText | 0 |  |
| `00180F10` | Pad_AnyButtonPressed | 1 |  |
| `00180F40` | Ui_Nop | 2 |  |
| `00180F50` | Ui_SetScrollSpeed | 0 |  |
| `00180F80` | Font_DrawDebugText | 0 |  |
| `00181240` | Font_UploadTexture | 0 |  |
| `00181310` | Font_EmitGlyph | 0 |  |
| `00181420` | Ui_BeginSprites | 1 |  |
| `00181680` | Ui_DrawSprite | 2 |  |
| `00182050` | Ui_SetAlphaClamped | 0 |  |
| `00182080` | Ui_DrawSpriteRotated | 1 |  |
| `00182860` | Mtx2_Rotate | 1 |  |
| `001828F0` | Mtx2_Mul | 1 |  |
| `00182990` | Ui_SetGlobalFlag | 0 |  |
| `001829A0` | Ui_DrawElemWrap | 1 |  |
| `001829B0` | Ui_DrawList | 1 |  |
| `00182C10` | Ui_DrawElem | 1 |  |
| `00182EF0` | Ui_DrawGauge | 0 |  |
| `00183090` | Ui_DrawCursorB | 0 |  |
| `001832D0` | Ui_DrawElemAt | 0 |  |
| `001833E0` | Ui_LoadItemImageSmall | 3 |  |
| `00183650` | Ui_DrawWindow | 0 |  |
| `00183750` | Ui_LoadMapSheet | 3 |  |
| `00183970` | Ui_LoadAreaImage | 3 |  |
| `00183B90` | Ui_LoadCharImage | 3 |  |
| `00183DC0` | Ui_LoadItemImage | 3 |  |
| `00183FF0` | Ui_IsImageLoading | 0 |  |
| `00184040` | Menu_DrawRingA | 0 |  |
| `00184280` | MenuProc_DrawItemStats | 0 |  |
| `001848A0` | Item_GetDurability | 0 |  |
| `00184960` | Menu_DrawRingB | 0 |  |
| `00184CF0` | MenuProc_DrawScrolled | 0 |  |
| `00184DF0` | Menu_DrawRingC | 0 |  |
| `00185030` | MenuProc_DrawGauge | 0 |  |
| `00185390` | Menu_DrawFrame | 0 |  |
| `00185510` | Menu_DrawRingD | 0 |  |
| `00185740` | MenuProc_DrawHpMp | 1 |  |
| `00185B30` | Menu_SetOffset | 0 |  |
| `00185B40` | Menu_DrawRingE | 0 |  |
| `00185D70` | MenuProc_DrawWeight | 0 |  |
| `00186440` | Menu_DrawStatRing | 0 |  |
| `001866B0` | Menu_CalcStatBar | 0 |  |
| `00186990` | MenuProc_DrawStatValue | 0 |  |
| `00186E70` | Menu_FadeListA | 0 |  |
| `00186F20` | Menu_FadeListB | 0 |  |
| `00186FD0` | Menu_FadeListC | 0 |  |
| `00187080` | Menu_FadeListD | 0 |  |
| `00187130` | Item_GetStatValue | 0 |  |
| `00187460` | Vec2_Angle | 1 |  |
| `001874F0` | Text_DrawScaledH | 1 |  |
| `001875C0` | Text_Draw | 2 |  |
| `00187680` | Text_DrawCentered | 1 |  |
| `00187770` | Approachf | 3 |  |
| `001878A0` | Color_Double | 0 |  |
| `00187960` | Color_Pulse | 1 |  |
| `00187A20` | Color_PulseB | 1 |  |
| `00187A90` | TextParam_Init | 1 |  |
| `00187B20` | Menu_DrawBackground | 0 |  |
| `00188010` | Text_Render | 2 |  |
| `00188830` | Font_Load | 3 |  |
| `00188910` | Font_FindGlyph | 2 |  |
| `001889E0` | Text_MeasureWidth | 2 |  |
| `00188AF0` | Text_ParseEscape | 1 |  |
| `00188D30` | Text_ParseColorCode | 0 |  |
| `00188F70` | Menu_DrawWrap | 1 |  |
| `00188F80` | Menu_ResetTimers | 0 |  |
| `00188FF0` | Save_GetSlotInfo | 0 |  |
| `00189000` | Menu_GetStateBuf | 0 |  |
| `00189020` | MenuLayout_GetGroups | 3 | returns menu_layouts[i].groups, the sprite groups array of layout i |
| `00189050` | MenuLayout_Get | 1 |  |
| `00189080` | Menu_FreeSystemRes | 0 |  |
| `001891C0` | Menu_LoadSystemRes | 0 |  |
| `00189270` | Menu_FreeRes | 0 |  |
| `00189580` | Menu_LoadTitleRes | 0 |  |
| `00189740` | Menu_LoadLayout | 0 |  |
| `00189AD0` | Menu_LoadGameRes | 0 |  |
| `00189D50` | MenuLayout_BindTextures | 0 |  |
| `00189E90` | MenuStack_Clear | 1 |  |
| `00189EA0` | MenuStack_Pop | 1 |  |
| `00189ED0` | MenuStack_Push | 1 |  |
| `00189F00` | Camera_SetShake | 0 |  |
| `00189F40` | Menu_Draw | 1 |  |
| `0018A200` | Menu_Update | 1 |  |
| `0018A310` | Menu_SetFlags | 0 |  |
| `0018A320` | Menu_GetMode | 1 |  |
| `0018A330` | Menu_SetSubMode | 0 |  |
| `0018A350` | Menu_Open | 1 |  |
| `0018A410` | Menu_SetParam | 0 |  |
| `0018A420` | Menu_HandleEvent | 0 |  |
| `0018A580` | Menu_DrawSlider | 0 |  |
| `0018A650` | Pause_Update | 0 |  |
| `0018A910` | Menu_UpdateFades | 1 |  |
| `0018AAD0` | Menu_WaitLoad | 0 |  |
| `0018AC90` | Msg_ShowWrap | 1 |  |
| `0018ACA0` | Msg_Draw | 0 |  |
| `0018AEA0` | Msg_SetParam | 0 |  |
| `0018AEB0` | Msg_Show | 1 |  |
| `0018B0C0` | Msg_Close | 1 |  |
| `0018B0E0` | Msg_ShowById | 1 |  |
| `0018B110` | Msg_GetAlpha | 0 |  |
| `0018B150` | MenuProc_Set | 1 |  |
| `0018B180` | MenuProc_DrawList | 0 |  |
| `0018B2E0` | MenuProc_CheckReady | 0 |  |
| `0018B320` | MenuProc_Run | 1 |  |
| `0018B380` | MenuProc_DrawConfirm | 0 |  |
| `0018B820` | Menu_GetCursor | 1 |  |
| `0018B840` | Menu_SetCursor | 1 |  |
| `0018B860` | MenuProc_DrawItemList | 0 |  |
| `0018BCC0` | SaveMenu_DrawSlotInfo | 2 |  |
| `0018C140` | Menu_LerpLayout | 0 |  |
| `0018C4C0` | SaveMenu_HandleEvent | 0 |  |
| `0018C590` | SaveMenu_SelectSlot | 0 |  |
| `0018C8B0` | SaveMenu_ConfirmOverwrite | 0 |  |
| `0018CA20` | SaveMenu_Save | 0 |  |
| `0018D000` | MenuProc_BackOnCancel | 0 |  |
| `0018D060` | SaveMenu_ConfirmLoad | 0 |  |
| `0018D140` | SaveMenu_Exit | 0 |  |
| `0018D1F0` | SaveMenu_DrawFrame | 0 |  |
| `0018D360` | SaveMenu_Open | 1 |  |
| `0018D420` | SaveMenu_DrawSlot | 1 |  |
| `0018D7B0` | SaveMenu_SelectDevice | 0 |  |
| `0018DA20` | SaveMenu_Load | 0 |  |
| `0018DFB0` | SaveMenu_CheckCard | 0 |  |
| `0018E0B0` | SaveMenu_Retry | 0 |  |
| `0018E120` | SaveMenu_UpdateCardFlags | 1 |  |
| `0018E270` | Loading_DrawFrame | 0 |  |
| `0018E320` | Loading_DrawText | 2 |  |
| `0018E440` | Loading_Nop | 0 |  |
| `0018E450` | Menu_RestoreOptions | 1 |  |
| `0018E460` | Menu_SaveOptions | 1 |  |
| `0018E470` | Loading_SetVisible | 0 |  |
| `0018E480` | Hud_Draw | 0 |  |
| `0018E980` | Option_DrawFrame | 0 |  |
| `0018EAE0` | Option_Update | 2 |  |
| `0018EC40` | Option_QuitGame | 0 |  |
| `0018EDA0` | Option_ScreenSetting | 1 |  |
| `0018F0D0` | Option_ControllerSetting | 1 |  |
| `0018F490` | Option_SoundSetting | 1 |  |
| `0018F940` | Option_MainMenu | 0 |  |
| `0018FFE0` | Option_Open | 0 |  |
| `00190340` | Option_ResetLayoutA | 0 |  |
| `00190490` | Option_ResetLayoutB | 0 |  |
| `001905E0` | Option_MapKeyTypeA | 0 |  |
| `00190630` | Option_MapKeyTypeB | 0 |  |
| `00190680` | Option_MapKeyTypeC | 0 |  |
| `001906D0` | Option_MapKeyTypeD | 0 |  |
| `00190720` | Option_MapKeyTypeE | 0 |  |
| `00190770` | Option_MapKeyTypeF | 0 |  |
| `001907D0` | OptionProc_DrawKeyAssign | 1 |  |
| `00190A50` | OptionProc_DrawSound | 0 |  |
| `00190DC0` | OptionProc_DrawScreen | 0 |  |
| `00191110` | OptionProc_DrawController | 0 |  |
| `00191420` | OptionProc_DrawMain | 0 |  |
| `00191580` | Option_DrawSliderValue | 1 |  |
| `00191820` | Option_LerpLayout | 0 |  |
| `00191C40` | OptionProc_Back | 0 |  |
| `00191CB0` | LoadMenu_DrawList | 0 |  |
| `00192110` | LoadMenu_DrawSlotInfo | 2 |  |
| `00192580` | LoadMenu_LerpLayout | 0 |  |
| `00192900` | LoadMenu_HandleEvent | 0 |  |
| `001929C0` | LoadMenu_SelectSlot | 0 |  |
| `00192E90` | LoadMenu_CheckCard | 1 |  |
| `00192F70` | LoadMenu_ConfirmLoad | 0 |  |
| `00193070` | LoadMenu_Load | 0 |  |
| `00193780` | LoadMenu_Back | 0 |  |
| `001937E0` | LoadMenu_Retry | 0 |  |
| `00193850` | LoadMenu_SetFromTitle | 0 |  |
| `00193880` | LoadMenu_DrawFrame | 0 |  |
| `001939B0` | LoadMenu_Open | 0 |  |
| `00193AF0` | LoadMenu_DrawSlot | 1 |  |
| `00193E80` | LoadMenu_SelectDevice | 0 |  |
| `00194150` | LoadMenu_SelectSlotB | 0 |  |
| `001942E0` | LoadMenu_Format | 0 |  |
| `00194440` | LoadMenu_WaitCard | 0 |  |
| `001945B0` | LoadMenu_LoadB | 0 |  |
| `00194B90` | LoadMenu_BackB | 0 |  |
| `00194C20` | LoadMenu_CheckCardB | 0 |  |
| `00194D20` | LoadMenu_RetryB | 0 |  |
| `00194D90` | LoadMenu_UpdateCardFlags | 1 |  |
| `00194EE0` | Ending_PlayMovie | 2 |  |
| `00194F60` | Ending_OpenLoadMenu | 0 |  |
| `00194FC0` | Ending_StaffRoll | 2 |  |
| `001952B0` | Databook_Draw | 0 |  |
| `00195410` | Databook_UpdateWrap | 0 |  |
| `00195420` | Databook_GetTab | 0 |  |
| `00195460` | Databook_Update | 0 |  |
| `00195770` | DbChar_Find | 0 |  |
| `001957E0` | DbTable_FindA | 0 |  |
| `00195840` | DbTable_FindB | 0 |  |
| `001958A0` | DbItem_GetCount | 1 |  |
| `001958C0` | DbChar_GetCount | 0 |  |
| `001958E0` | DbMap_GetCount | 1 |  |
| `00195900` | DbChar_FindEntry | 0 |  |
| `00195970` | DbChar_GetName | 0 |  |
| `001959E0` | DbMap_GetKillRate | 0 |  |
| `00195A30` | DbMap_GetName | 0 |  |
| `00195AA0` | DbMap_GetLocationName | 1 |  |
| `00195B10` | Msg_GetText | 2 |  |
| `00195B80` | ItemSort_GetEntry | 0 |  |
| `00195BE0` | ItemSort_GetCount | 0 |  |
| `00195C00` | Databook_LoadRes | 3 |  |
| `00195D80` | DbCharProc_Layout | 0 |  |
| `00195E30` | DbChar_Draw | 0 |  |
| `00195F70` | DbChar_DrawStats | 1 |  |
| `00196070` | DbChar_DrawRing | 0 |  |
| `00196330` | DbCharProc_DrawInfo | 0 |  |
| `00196930` | DbChar_UpdateWrap | 0 |  |
| `00196940` | DbChar_Update | 0 |  |
| `00196C50` | DbChar_GetListName | 1 |  |
| `00196CB0` | DbCharProc_Pos | 0 |  |
| `00196D10` | DbChar_CalcStatBars | 0 |  |
| `00196E20` | DbItem_Draw | 0 |  |
| `00196F90` | DbItem_DrawStats | 0 |  |
| `00197130` | DbItem_DrawRing | 0 |  |
| `001973F0` | DbItemProc_DrawInfo | 0 |  |
| `001979C0` | DbItem_Open | 0 |  |
| `00197B80` | DbItem_Update | 0 |  |
| `00197DD0` | DbItem_ResetLayout | 0 |  |
| `00197F30` | DbItem_GetListName | 1 |  |
| `00197F90` | DbItem_LoadEntry | 0 |  |
| `00198100` | DbItemProc_Pos | 0 |  |
| `00198160` | DbMap_Draw | 0 |  |
| `001982A0` | DbMap_DrawRing | 0 |  |
| `00198570` | DbMapProc_DrawInfo | 1 |  |
| `00198BD0` | DbMap_UpdateWrap | 0 |  |
| `00198BE0` | DbMap_Update | 0 |  |
| `00198D80` | DbMap_ResetLayout | 0 |  |
| `00198F30` | DbMap_GetListName | 1 |  |
| `00199000` | DbMap_BuildList | 1 |  |
| `00199110` | DbMapProc_Pos | 0 |  |
| `00199170` | Equip_Reset | 0 |  |
| `00199190` | Equip_Draw | 0 |  |
| `00199260` | Equip_DrawStatus | 0 |  |
| `001997A0` | Equip_Open | 0 |  |
| `00199AD0` | Equip_Update | 0 |  |
| `0019A0D0` | Equip_SelectBest | 0 |  |
| `0019A1D0` | Equip_BuildList | 0 |  |
| `0019A370` | Equip_CalcStatBars | 0 |  |
| `0019A500` | Player_CalcStats | 0 |  |
| `0019A6A0` | EquipProc_Pos | 0 |  |
| `0019A790` | Hud_IsHidden | 0 |  |
| `0019A7E0` | Hud_Reset | 0 |  |
| `0019A840` | Hud_ClearTimers | 0 |  |
| `0019A8B0` | Hud_DrawMain | 0 |  |
| `0019A920` | Hud_DrawStatus | 1 |  |
| `0019B560` | Hud_Update | 1 |  |
| `0019B590` | Hud_HandleInput | 0 |  |
| `0019B8D0` | Hud_UpdateGauges | 0 |  |
| `0019BBE0` | Hud_DrawShortcuts | 0 |  |
| `0019BFF0` | Hud_UpdateShortcuts | 0 |  |
| `0019C560` | Hud_UpdateWeaponSlots | 0 |  |
| `0019C6D0` | ItemMenu_Draw | 0 |  |
| `0019C9B0` | ItemMenu_DrawStats | 0 |  |
| `0019CB90` | ItemMenuProc_DrawGauge | 0 |  |
| `0019CCF0` | ItemMenu_DrawRing | 0 |  |
| `0019CEF0` | ItemMenuProc_DrawInfo | 0 |  |
| `0019D290` | ItemMenu_Open | 0 |  |
| `0019D4A0` | DbItem_FindA | 1 |  |
| `0019D510` | DbItem_Find | 1 |  |
| `0019D580` | ItemMenu_Update | 0 |  |
| `0019DA70` | ItemMenu_UseItem | 0 |  |
| `0019DCF0` | ItemMenu_BuildList | 1 |  |
| `0019DE30` | ItemMenu_IsUsable | 0 |  |
| `0019DE90` | ItemMenuProc_Pos | 0 |  |
| `0019DF80` | ItemMenu_Reset | 0 |  |
| `0019DF90` | Status_Draw | 0 |  |
| `0019E090` | Status_DrawStats | 0 |  |
| `0019E2F0` | PauseMenu_Open | 0 |  |
| `0019E400` | PauseMenu_Update | 0 |  |
| `0019E780` | PauseMenu_GetEntry | 0 |  |
| `0019E7C0` | Pause_DrawText | 2 |  |
| `0019E810` | Pause_HandleEvent | 0 |  |
| `0019E8A0` | GameOver_Reset | 0 |  |
| `0019E8B0` | GameOver_DrawFrame | 0 |  |
| `0019EA60` | GameOverProc_DrawText | 0 |  |
| `0019EDC0` | GameOver_Update | 2 |  |
| `0019EF60` | Notify_DrawBackground | 0 |  |
| `0019F050` | Notify_DrawItemGet | 0 |  |
| `0019F310` | Notify_DrawItemName | 0 |  |
| `0019F410` | Notify_DrawItemCount | 0 |  |
| `0019F690` | Notify_DrawItemCountB | 0 |  |
| `0019F890` | Notify_DrawGold | 0 |  |
| `0019FA00` | Notify_DrawItemGold | 0 |  |
| `0019FD00` | Shop_ApplyTransaction | 2 | applies the shop action pending in shop_bss_004A3318 and clears it: 1 buy (pays Cunes, moves stock to held), 2 sell, 3 deposit, 4 withdraw, 5 the heal point (takes the item, refills HP and MP), 6 repair (pays HP, restores durability) |
| `001A03C0` | Shop_ConfirmRepair | 2 | prices the repair from the durability lost (doubled for a broken item) and checks it against the player's HP; message 164 (not enough HP) |
| `001A06B0` | Shop_ConfirmHeal | 2 | the heal point's confirm: refuses with sound 0x6B while HP and MP are both full, otherwise queues the pending shop action (Shop_ApplyTransaction case 5 refills them) |
| `001A0850` | Shop_WithdrawQuantity | 2 | quantity up to the stored count; refuses with message 162 (cannot receive more) past 99 held |
| `001A0B00` | Shop_DepositQuantity | 2 | quantity up to the held count; refuses with message 161 (cannot deposit more) past 99 stored |
| `001A0DB0` | Shop_ConfirmSell | 2 | prices the sale (ItemDefinition + 7 per unit, 5 or 1 in special cases) and refuses with message 165 (too many Cunes) past 99 |
| `001A1000` | Shop_BuyQuantity | 2 | quantity up to the stock and 99; refuses with message 160 (cannot buy more) past 99 held and 163 (not enough Cunes) |
| `001A1380` | ShopProc_BackA | 0 |  |
| `001A13F0` | ShopProc_BackB | 0 |  |
| `001A1460` | Shop_Draw | 0 |  |
| `001A1550` | Shop_DrawStatus | 0 |  |
| `001A1B40` | Shop_Open | 1 |  |
| `001A1C80` | Shop_Update | 0 |  |
| `001A2C00` | Shop_BuildList | 0 |  |
| `001A2DE0` | Shop_ResetPrices | 0 |  |
| `001A2EA0` | Shop_RecalcPrices | 0 |  |
| `001A2F20` | Shop_LoadIcons | 0 |  |
| `001A2FF0` | ShopProc_Pos | 0 |  |
| `001A30E0` | Storage_Draw | 0 |  |
| `001A31E0` | Storage_DrawStatus | 0 |  |
| `001A32A0` | Storage_Open | 0 |  |
| `001A3380` | Storage_Update | 0 |  |
| `001A3500` | StorageProc_Pos | 0 |  |
| `001A3560` | Storage_GetEntry | 0 |  |
| `001A35A0` | Title_Nop | 2 |  |
| `001A35B0` | Title_LoadGame | 0 |  |
| `001A3B60` | TitleProc_Back | 0 |  |
| `001A3C10` | Title_PlayOpening | 2 |  |
| `001A3C70` | Title_ResetOnEvent | 0 |  |
| `001A3CC0` | Title_DrawLogo | 0 |  |
| `001A3EB0` | Title_UpdateWrap | 0 |  |
| `001A3EC0` | Title_HandleEvent | 0 |  |
| `001A3F80` | Title_Reset | 0 |  |
| `001A3FB0` | Title_Draw | 0 |  |
| `001A4010` | TitleMenu_Update | 1 |  |
| `001A4050` | TitleMenu_GetLabel | 2 |  |
| `001A40A0` | TitleMenu_Select | 1 |  |
| `001A4420` | TitleMenu_Open | 1 |  |
| `001A4570` | Title_CheckSaveData | 1 |  |
| `001A4890` | Title_PlayPrologue | 2 |  |
| `001A4930` | Title_StartNewGame | 0 |  |
| `001A4990` | EnemyMgr_Update | 0 |  |
| `001A5070` | EnemyMgr_FreeSlot | 0 |  |
| `001A51E0` | EnemyMgr_ReleaseData | 0 |  |
| `001A5340` | EnemyMgr_Init | 0 |  |
| `001A5430` | ActorList_GetCount | 1 |  |
| `001A5440` | ActorList_SetCount | 1 |  |
| `001A5460` | ActorList_Next | 2 |  |
| `001A5530` | ActorList_AllocSlot | 0 |  |
| `001A55E0` | ActorList_FindFree | 0 |  |
| `001A5660` | ActorList_NextTargetable | 0 |  |
| `001A5710` | ActorList_NextB | 0 |  |
| `001A5790` | Actor_TransformRay | 0 |  |
| `001A58A0` | Actor_ClosestOnSegment | 0 |  |
| `001A5970` | ActorList_FromHandle | 1 |  |
| `001A5990` | Enemy_DropItems | 0 |  |
| `001A5AA0` | Enemy_GetAttachMatrix | 0 |  |
| `001A5CD0` | ActorList_TranslateAll | 1 |  |
| `001A5DE0` | Enemy_Draw | 1 |  |
| `001A6770` | Enemies_DrawAll | 1 |  |
| `001A6950` | Enemies_ResetFlags | 0 |  |
| `001A6A10` | Enemy_Destroy | 0 |  |
| `001A6C10` | Enemy_Despawn | 0 |  |
| `001A6C90` | Enemy_Respawn | 1 |  |
| `001A6DC0` | Enemy_InitBody | 1 |  |
| `001A6FF0` | Enemy_SetPartModel | 0 |  |
| `001A7030` | Enemy_SetVisible | 1 |  |
| `001A71B0` | Enemy_LoadSfx | 0 |  |
| `001A7420` | Enemy_Spawn | 0 |  |
| `001A7810` | EnemyData_Parse | 0 |  |
| `001A7C60` | EnemyData_ParseWrap | 0 |  |
| `001A7C70` | EnemyData_LoadTextures | 0 |  |
| `001A7D00` | EnemyData_GetFile | 2 |  |
| `001A7D90` | EnemyData_Alloc | 0 |  |
| `001A7E60` | Enemy_UpdateModelMatrix | 0 |  |
| `001A82B0` | ActorList_Init | 1 |  |
| `001A8360` | EnemyType_Get | 0 |  |
| `001A83A0` | EnemyType_LoadTable | 0 |  |
| `001A83E0` | Enemy_UpdateSfxTransform | 0 |  |
| `001A8510` | Enemy_InitPartState | 1 |  |
| `001A8670` | Enemy_ResetPartAnim | 1 |  |
| `001A8700` | Enemy_ScatterPart | 0 |  |
| `001A8B10` | Enemy_HidePart | 1 |  |
| `001A8B90` | Save_ParseOptions | 1 |  |
| `001A8CA0` | Save_WriteOptions | 1 |  |
| `001A8E30` | Save_ApplyLoaded | 0 |  |
| `001A8F00` | Save_ParseOptionsB | 0 |  |
| `001A9080` | Save_ParseGame | 1 |  |
| `001A9400` | Save_GetData | 1 |  |
| `001A9410` | Game_GetFlag54b6 | 0 |  |
| `001A9430` | Option_GetSoundMode | 0 |  |
| `001A9440` | Option_GetMoveEffect | 2 |  |
| `001A9450` | Option_GetControlType | 1 |  |
| `001A9460` | Option_GetOutputMode | 0 |  |
| `001A9470` | Option_GetBgmVolume | 1 |  |
| `001A9480` | Option_GetSeVolume | 1 |  |
| `001A9490` | Option_GetByte3 | 0 |  |
| `001A94A0` | Option_GetByte2 | 0 |  |
| `001A94B0` | Option_Load | 1 |  |
| `001A94E0` | Option_Store | 1 |  |
| `001A9510` | Item_ClearNewFlag | 0 |  |
| `001A95A0` | Inventory_AddItem | 1 |  |
| `001A97D0` | Inventory_GetSlot | 1 |  |
| `001A9810` | MapState_OffsetObjects | 0 |  |
| `001A9900` | MapState_GetObjectPos | 0 |  |
| `001A9A20` | MapState_SetObjectPos | 0 |  |
| `001A9B40` | Save_TestItemBit | 1 |  |
| `001A9B90` | Save_SetItemBit | 1 |  |
| `001A9BE0` | MapState_TestBit | 0 |  |
| `001A9CA0` | MapState_SetBit | 0 |  |
| `001A9D50` | MapState_GetField | 0 |  |
| `001A9E10` | MapState_SetField | 0 |  |
| `001A9EC0` | Bestiary_IsSeen | 2 |  |
| `001A9F10` | Bestiary_SetSeen | 1 |  |
| `001A9F60` | Bestiary_IsKilled | 1 |  |
| `001A9FA0` | Bestiary_SetKilled | 1 |  |
| `001A9FF0` | MapState_GetBestKills | 2 | returns the area's area_best_kills entry (0 for an area with no slot) |
| `001AA090` | MapState_GetKills | 2 | returns the area's area_kills entry, the current count MapState_AddKill increments (0 for an area with no slot) |
| `001AA130` | MapState_AddKill | 2 | increments the area's area_kills and raises area_best_kills to it (Enemy_UpdateParamFlags calls it for the actor's area when its second argument is set) |
| `001AA1E0` | MapState_GetCounter | 0 |  |
| `001AA2A0` | MapState_IncCounter | 0 |  |
| `001AA440` | MapState_IsVisited | 1 |  |
| `001AA4C0` | MapState_SetVisited | 0 |  |
| `001AA540` | MapState_GetWord | 1 |  |
| `001AA5D0` | MapState_SetWord | 1 |  |
| `001AA650` | Inventory_FindItem | 0 |  |
| `001AA6B0` | Inventory_GetSlotFlag | 0 |  |
| `001AA6D0` | Inventory_GetSlotCount | 0 |  |
| `001AA700` | Player_SetStatByte | 0 |  |
| `001AA740` | Save_GetByte2E | 0 |  |
| `001AA750` | Save_GetByte2F | 0 |  |
| `001AA760` | Save_InitNewGame | 1 |  |
| `001AAAE0` | Save_BuildGame | 1 |  |
| `001AB0A0` | Save_BuildOptions | 1 |  |
| `001AB280` | Save_InitOptions | 1 |  |
| `001AB290` | Save_StartNewGame | 0 |  |
| `001AB2C0` | Combat_RandomizeDamage | 0 |  |
| `001AB500` | Combat_SumResist | 0 |  |
| `001AB690` | ItemMdl_Update | 0 |  |
| `001ABB20` | ItemMdl_NextRequest | 0 |  |
| `001ABCC0` | ItemMdl_Spawn | 0 |  |
| `001ABF70` | ItemMdl_SetTransform | 0 |  |
| `001AC0F0` | ItemObj_OffsetAll | 0 |  |
| `001AC200` | ItemObj_TestPickRay | 0 |  |
| `001AC3E0` | ItemObj_FindPickTarget | 0 |  |
| `001AC4A0` | ItemObj_UpdateTransforms | 0 |  |
| `001AC820` | ItemObj_DrawAll | 0 |  |
| `001ACD90` | ItemObj_TestVisible | 0 |  |
| `001ACEB0` | ItemObj_DrawPass | 1 |  |
| `001ACFE0` | ItemObj_FilterOpaque | 0 |  |
| `001AD030` | ItemObj_FilterTranslucent | 0 |  |
| `001AD080` | ItemObj_Draw | 0 |  |
| `001AD0C0` | ItemObj_SetRotation | 0 |  |
| `001AD1C0` | ItemObj_SetAnim | 0 |  |
| `001AD2C0` | ItemObj_SpawnProjectile | 0 |  |
| `001AD390` | ItemObj_ResetAll | 0 |  |
| `001AD4E0` | ItemObj_Animate | 0 |  |
| `001ADA30` | ItemObj_UpdateAll | 1 |  |
| `001ADBA0` | ItemObj_GetScale | 0 |  |
| `001ADC60` | ItemObj_GetMatrix | 0 |  |
| `001ADD30` | ItemObj_BindCaps | 1 |  |
| `001AE0E0` | ItemObj_DropToGround | 0 |  |
| `001AE250` | ItemObj_FindGround | 0 |  |
| `001AE360` | ItemObj_AllocSlot | 1 |  |
| `001AE510` | ItemObj_SaveState | 1 |  |
| `001AE620` | ItemObj_SpawnAt | 0 |  |
| `001AE7C0` | ItemObj_Spawn | 0 |  |
| `001AE900` | ItemObj_Drop | 0 |  |
| `001AEC00` | ItemObj_SpawnThrown | 0 |  |
| `001AEE80` | ItemObj_SpawnFromMap | 0 |  |
| `001AF150` | ItemObj_SpawnFromSource | 0 |  |
| `001AF3F0` | ItemObj_PickUp | 0 |  |
| `001AF4A0` | ItemObj_Free | 1 |  |
| `001AF740` | ItemObj_FreeOwned | 0 |  |
| `001AF840` | ItemObj_FreeAll | 0 |  |
| `001AF970` | ItemObj_SetPools | 0 |  |
| `001AF980` | ItemObj_Init | 0 |  |
| `001AFA20` | ItemObj_ClearTables | 1 |  |
| `001AFBD0` | Item_GetCategory | 0 |  |
| `001AFC40` | Item_GetData | 1 |  |
| `001AFC90` | Item_GetTable | 1 |  |
| `001AFCA0` | Item_LoadTables | 0 |  |
| `001AFFA0` | Item_LoadTableB | 0 |  |
| `001B0020` | Map_StreamUpdate | 0 |  |
| `001B03E0` | Map_StreamFlush | 1 |  |
| `001B0450` | Map_StreamStart | 0 |  |
| `001B0660` | Map_StreamGetResult | 1 |  |
| `001B06E0` | Map_RequestArea | 1 |  |
| `001B07B0` | Map_StreamInit | 0 |  |
| `001B0880` | MapObj_DropItem | 0 |  |
| `001B0990` | MapObj_SpawnItem | 0 |  |
| `001B0A80` | MapObj_SendEvent | 1 |  |
| `001B0AE0` | Map_FindLoaded | 0 |  |
| `001B0B30` | Map_SetVar | 0 |  |
| `001B0BC0` | Map_GetLightIndex | 0 |  |
| `001B0C70` | Map_GetGlowIndex | 0 |  |
| `001B0D60` | MapObj_SpawnSfx | 0 |  |
| `001B0EB0` | MapObj_SetSfxMatrix | 0 |  |
| `001B1050` | MapObj_GetSfxMatrix | 0 |  |
| `001B11F0` | MapObj_SetSfxFlag | 0 |  |
| `001B13B0` | MapObj_SetCamera | 0 |  |
| `001B1560` | MapObj_GetCamera | 0 |  |
| `001B16E0` | MapObj_SetNodeFlag | 0 |  |
| `001B17E0` | MapObj_GetCount | 0 |  |
| `001B18D0` | MapObj_GetCountB | 0 |  |
| `001B19A0` | MapObj_Find | 1 |  |
| `001B1A20` | MapObj_CheckActivate | 0 |  |
| `001B1CB0` | MapObj_GetSection | 0 |  |
| `001B1D00` | MapObj_FindCollider | 0 |  |
| `001B1DF0` | MapObj_QueryColliders | 0 |  |
| `001B2160` | MapColl_ClampIndex | 0 |  |
| `001B2180` | MapColl_RayVsObjects | 0 |  |
| `001B23E0` | MapColl_RayCast | 0 |  |
| `001B2800` | MapColl_CapsuleCast | 1 |  |
| `001B2B90` | MapColl_SphereCast | 0 |  |
| `001B2F30` | MapColl_RayCastAll | 0 |  |
| `001B3240` | MapColl_CapsuleCastAll | 1 |  |
| `001B34B0` | MapColl_SphereCastAll | 0 |  |
| `001B3710` | Map_GetNodeTransform | 0 |  |
| `001B37F0` | Map_DrawArea | 0 |  |
| `001B3F30` | Map_FilterOpaque | 0 |  |
| `001B3F80` | Map_FilterTranslucent | 0 |  |
| `001B3FD0` | Map_Draw | 1 |  |
| `001B40B0` | Map_UpdateTexAnim | 0 |  |
| `001B40F0` | Map_GetFogEntry | 0 |  |
| `001B4100` | Map_UpdateFog | 0 |  |
| `001B41C0` | Map_UpdateSfxVisibility | 0 |  |
| `001B43A0` | Map_UpdateEnemySpawns | 0 |  |
| `001B4AF0` | Map_UpdateBones | 0 |  |
| `001B4B50` | Map_UpdateArea | 0 |  |
| `001B4BD0` | Map_SetOrigin | 1 |  |
| `001B4CB0` | Map_RecenterWorld | 1 |  |
| `001B4F20` | Map_ResetArea | 1 |  |
| `001B51E0` | Map_CopyOrigin | 0 |  |
| `001B51F0` | Map_LoadArea | 1 |  |
| `001B5640` | Map_FreeArea | 1 |  |
| `001B5940` | Map_FreeAll | 1 |  |
| `001B59E0` | Map_DecodeTransform | 0 |  |
| `001B5B30` | Map_BuildNodeMatrix | 0 |  |
| `001B5CA0` | Map_SpawnSfx | 0 |  |
| `001B5FB0` | Map_SpawnItems | 0 |  |
| `001B6130` | Map_InitObjects | 0 |  |
| `001B6190` | Map_FindChunk | 0 |  |
| `001B6800` | Map_OnAreaLoaded | 0 |  |
| `001B6FB0` | Map_OnAreaLoadedWrap | 1 |  |
| `001B6FC0` | Map_LoadTextures | 0 |  |
| `001B7050` | Map_GetFile | 2 |  |
| `001B70E0` | Map_AllocAreaBuf | 1 |  |
| `001B7190` | Map_SetupPointLights | 0 |  |
| `001B7290` | Map_SetupAmbient | 0 |  |
| `001B72F0` | Map_GetDefaultLight | 0 |  |
| `001B7300` | Map_FindSfxEntry | 0 |  |
| `001B7380` | Map_SetupLights | 0 |  |
| `001B7470` | Map_SetPools | 0 |  |
| `001B7480` | MapObj_GetAnimFrame | 1 |  |
| `001B7610` | MapObj_GetAnimFrameB | 1 |  |
| `001B76C0` | MapObj_GetNodeFlags | 0 |  |
| `001B77A0` | MapObj_FindEntry | 2 | returns the MapObjEntry of area a whose id % 100 is k (NULL when there is none); it searches MapObjArea.entries, not the nodes |
| `001B7840` | MapObj_GetNodeIndex | 0 |  |
| `001B78D0` | MapObj_SetNodeMatrix | 0 |  |
| `001B7A30` | MapObj_SetNodeMatrixB | 0 |  |
| `001B7B30` | MapObj_GetNodeMatrix | 0 |  |
| `001B7C10` | MapObj_StopAnim | 1 |  |
| `001B7CC0` | MapObj_PlayAnimWrap | 0 |  |
| `001B7CD0` | MapObj_PlayAnim | 1 |  |
| `001B7D80` | MapObj_GetAnimState | 0 |  |
| `001B7E80` | MapObj_SetAnimState | 0 |  |
| `001B7F90` | MapObj_CheckProximity | 0 |  |
| `001B80B0` | MapObj_StopAnimImpl | 0 |  |
| `001B8350` | MapObj_PlayAnimImpl | 1 |  |
| `001B85B0` | MapObj_Hit | 0 |  |
| `001B87C0` | MapObj_SetAnimFrame | 0 |  |
| `001B8A60` | MapObj_DrawAll | 0 |  |
| `001B8F30` | MapObj_IsSame | 0 |  |
| `001B8F70` | Door_CheckOpen | 0 |  |
| `001B90F0` | Door_UpdateLocked | 0 |  |
| `001B9360` | Chest_CheckOpen | 0 |  |
| `001B9610` | MapObj_CheckFacing | 0 |  |
| `001B9E00` | MapObj_IsActorNear | 0 |  |
| `001B9F10` | MapObj_SnapToGround | 0 |  |
| `001BA3F0` | Trap_Update | 0 |  |
| `001BA680` | Trap_UpdateIdle | 1 |  |
| `001BA850` | Trap_SetState | 0 |  |
| `001BAA10` | Trap_Attack | 0 |  |
| `001BAAA0` | MapObj_ResetBones | 0 |  |
| `001BAB70` | MapObj_UpdateAll | 0 |  |
| `001BB320` | MapObj_InitAnim | 1 |  |
| `001BB760` | MapObj_SpawnContainedItem | 0 |  |
| `001BB8A0` | MapObj_Create | 0 |  |
| `001BBCC0` | Hud_DrawCompass | 0 |  |
| `001BC0E0` | Hud_ResetMarkers | 0 |  |
| `001BC170` | Hud_RandomizeMarker | 0 |  |
| `001BC320` | Hud_AddMarker | 0 |  |
| `001BC610` | Hud_DrawQuad | 1 |  |
| `001BC7A0` | Hud_DrawWarning | 0 |  |
| `001BCB60` | Hud_DrawOverlay | 0 |  |
| `001BCFF0` | Player_DrawWeapon | 0 |  |
| `001BD350` | Player_GetEquipSlot | 0 |  |
| `001BD4E0` | Player_UpdateArea | 0 |  |
| `001BE050` | Player_CheckLadder | 0 |  |
| `001BE390` | Player_CheckCeiling | 0 |  |
| `001BE510` | Player_SpawnStepSfx | 0 |  |
| `001BE7B0` | PlayerProc_UpdateMove | 0 |  |
| `001BEFA0` | PlayerProc_Update | 0 |  |
| `001BF940` | Player_UpdateEquipSounds | 0 |  |
| `001BFB70` | Player_UpdateHeldItem | 0 |  |
| `001C0020` | Player_FireWeapon | 0 |  |
| `001C0550` | Player_TryPickup | 0 |  |
| `001C0660` | Player_GetHandMatrix | 1 |  |
| `001C0860` | Player_BlendHandMatrix | 0 |  |
| `001C0A10` | Player_UpdatePickup | 0 |  |
| `001C0E60` | Player_HandleAction | 0 |  |
| `001C1140` | Player_CheckFrontWall | 0 |  |
| `001C13B0` | Player_CheckLedge | 0 |  |
| `001C1900` | Player_UpdateInput | 0 |  |
| `001C1A00` | Player_HandleAttackInput | 0 |  |
| `001C2190` | Player_HandleMagicInput | 1 |  |
| `001C23E0` | Player_HandleWeaponSwitch | 1 |  |
| `001C2640` | Player_CalcMoveSpeed | 1 |  |
| `001C27C0` | Player_ReadStick | 0 |  |
| `001C2A50` | Player_UpdateHeadBob | 1 |  |
| `001C2DB0` | Player_UpdateWalk | 1 |  |
| `001C34F0` | Player_UpdateTurn | 0 |  |
| `001C39D0` | Player_UpdateFall | 0 |  |
| `001C3EF0` | Player_UpdateSlide | 0 |  |
| `001C4760` | Player_MapControls | 0 |  |
| `001C5150` | PlayerProc_Collide | 0 |  |
| `001C55A0` | PlayerProc_Attack | 0 |  |
| `001C5750` | PlayerProc_Animate | 0 |  |
| `001C5DE0` | Player_UpdateArmBones | 0 |  |
| `001C5FB0` | Player_UpdateAttackState | 0 |  |
| `001C6250` | Player_UpdateMagicState | 0 |  |
| `001C6470` | Player_UpdateSwitchState | 0 |  |
| `001C6590` | Player_StartAttackMotion | 1 |  |
| `001C69A0` | Player_StartMagicMotion | 0 |  |
| `001C6D40` | Player_StartSwitchMotion | 1 |  |
| `001C7020` | Player_SetArmMotion | 1 |  |
| `001C7320` | Player_IsHitTarget | 0 |  |
| `001C73B0` | Player_Nop | 2 |  |
| `001C73C0` | Player_OnHitEnemy | 0 |  |
| `001C7730` | Player_OnHitObject | 0 |  |
| `001C7850` | Player_TraceAttack | 0 |  |
| `001C79B0` | Player_InitAttack | 0 |  |
| `001C7A70` | Player_GetWeaponSegment | 0 |  |
| `001C7CA0` | Player_ClampPitch | 0 |  |
| `001C7DC0` | Player_TakeMagicHit | 2 | the hit Combat_ProcessHit sends when the attack's flag is set: no attacker, reduced by special effect 18 (magic damage taken) |
| `001C8070` | Player_TakePhysicalHit | 2 | the other hit of Combat_ProcessHit: takes the attacker, reduced by special effect 17 (physical damage taken), armour wear scaled by the attacker |
| `001C8320` | Player_ApplyDamage | 2 |  |
| `001C8570` | Player_RollStatusEffect | 1 |  |
| `001C88E0` | Player_AddStatus | 1 |  |
| `001C89E0` | Camera_LookAt | 0 |  |
| `001C8EA0` | Camera_SetPosition | 0 |  |
| `001C8F30` | Camera_SetParams | 0 |  |
| `001C8F90` | Camera_Update | 1 |  |
| `001C92C0` | Player_Warp | 0 |  |
| `001C9320` | Player_SetPosition | 0 |  |
| `001C93A0` | Player_GetHeadPos | 0 |  |
| `001C9410` | Player_GetPos | 1 |  |
| `001C9490` | Player_GetPosB | 0 |  |
| `001C94F0` | Player_SetPosAndGround | 0 |  |
| `001C9630` | Player_SetStartPos | 0 |  |
| `001C96F0` | Player_LoadStartPos | 0 |  |
| `001C9830` | Player_UpdateFrame | 0 |  |
| `001C99A0` | Player_IsBusy | 0 |  |
| `001C99C0` | Player_GetHpS16 | 0 |  |
| `001C9A20` | Player_IsCrouching | 0 |  |
| `001C9A80` | Player_IsMoving | 0 |  |
| `001C9AE0` | Player_IsActionLocked | 0 |  |
| `001C9B40` | Player_GetCameraData | 0 |  |
| `001C9B50` | Player_GetCameraMode | 0 |  |
| `001C9B60` | Player_GetBodyState | 1 |  |
| `001C9BA0` | PlayerData_Get | 2 |  |
| `001C9BB0` | PlayerData_Load | 1 |  |
| `001C9BF0` | Player_Exists | 3 |  |
| `001C9C00` | Player_CopyLightPos | 0 |  |
| `001C9C30` | Player_Destroy | 1 |  |
| `001C9CD0` | Player_LoadModel | 1 |  |
| `001C9E30` | Player_Respawn | 1 |  |
| `001C9EA0` | PlayerData_InitNew | 0 |  |
| `001C9FB0` | Player_PlayLevelUpSe | 0 |  |
| `001C9FF0` | Player_UpdateStatusEffects | 0 |  |
| `001CA1C0` | Player_PlayStatusSe | 0 |  |
| `001CA2B0` | Player_PlayHurtSe | 0 |  |
| `001CA2C0` | Player_PlayLandSe | 0 |  |
| `001CA2D0` | Player_PlayStepSe | 1 |  |
| `001CA4A0` | Player_PlayMoveSe | 1 |  |
| `001CA6F0` | Player_PlayAttackSe | 0 |  |
| `001CA700` | Player_PlayHitObjectSe | 0 |  |
| `001CA7B0` | Player_PlayHitEnemySe | 0 |  |
| `001CA860` | Player_PlaySeA | 1 |  |
| `001CA870` | Player_PlayMagicSe | 0 |  |
| `001CA880` | Player_PlaySwitchSe | 0 |  |
| `001CA930` | Player_PlaySwingSe | 0 |  |
| `001CA940` | Player_PlaySwingSeB | 0 |  |
| `001CA950` | Player_PlayNullSe | 0 |  |
| `001CA960` | Player_ThrowItem | 0 |  |
| `001CAB20` | Player_HoldItem | 0 |  |
| `001CAC30` | Player_DropItem | 0 |  |
| `001CADF0` | Player_PlaceItem | 0 |  |
| `001CAE90` | Player_ReleaseHeldItem | 0 |  |
| `001CAEF0` | Player_UseItem | 1 |  |
| `001CB980` | Player_AddBaseStats | 3 | adds eight u16 to the base stats at PlayerData + 0x20 (clamped 0-999) and recalculates; called on an enemy's death and by the Soul Pot in the item menu |
| `001CBA30` | PlayerData_GetCunes | 3 | returns the count of inventory entry 1 (PlayerData + 0xA6), item 1 being the Cune; the shop compares it with prices |
| `001CBA60` | Inventory_RemoveOne | 1 |  |
| `001CBA80` | Inventory_Consume | 0 |  |
| `001CBC20` | Inventory_HasItem | 0 |  |
| `001CBCD0` | Inventory_Give | 0 |  |
| `001CBE40` | Inventory_CanCarry | 0 |  |
| `001CBED0` | Inventory_ChangeCount | 1 |  |
| `001CC060` | Inventory_GetFlag | 0 |  |
| `001CC0C0` | Inventory_CountItem | 0 |  |
| `001CC250` | Equip_GetMainDamageType | 3 | returns the index (Slash, Break, Pierce, Element, Solvent, Spirit) of the largest of the weapon's six attack values, 0 for an item that is not a weapon |
| `001CC390` | Item_GetMotionId | 0 |  |
| `001CC3F0` | Inventory_GetEntry | 1 |  |
| `001CC450` | Equip_WearRing | 2 | wears the item in slot 6 (the ring) by + 0x3F * (1 - 0.0007 * Concentration) and unequips broken items |
| `001CC5E0` | Equip_WearActiveWeapon | 2 | wears the weapon in the active hand (slot by bit 0 of PlayerData + 0x94) by 1 and unequips broken items |
| `001CC6F0` | Equip_WearWeaponOnHit | 2 | adds the hit's wear (times 1, 2 or 4 by its second argument) to the weapon in the active hand with Equip_AddWear and unequips broken items; Player_OnHitEnemy and Player_OnHitObject call it |
| `001CC830` | Equip_WearArmor | 2 | adds wear to the head, body, arms and legs pieces with Equip_AddWear, three times as much to the part the attack hit (Attack.part, 4 = random), and unequips broken items |
| `001CCC10` | Equip_AddWear | 3 | adds wear to an item, takes one durability point per ItemDefinition + 0x3E of it, keeps the remainder, returns whether the item broke |
| `001CCD30` | Equip_GetSlotEntry | 0 |  |
| `001CCD90` | Equip_GetSlotItem | 1 |  |
| `001CCDE0` | Item_GetType | 0 |  |
| `001CCE30` | Inventory_Recount | 0 |  |
| `001CCF00` | Equip_SetSlot | 0 |  |
| `001CCF50` | Equip_Assign | 1 |  |
| `001CD2D0` | Equip_IsStatusImmune | 2 | true when an equipped armour piece (slots 2-8) has a resist byte of 100 or more for the status (item order, hence the 3/4 swap); Player_AddStatus checks it before applying a status |
| `001CD450` | Player_GetEquipEffect | 2 | scans the equipped items' special effect ids (ItemDefinition + 0x22/0x23) for an id and returns the largest or smallest value (+ 0x24/0x25) |
| `001CD6C0` | Player_UpdateEquipEffects | 2 | per frame, applies the equipped special effects 8, 9, 11, 12 (HP/MP regen and loss every N frames) and 1-6 (inflict a status on the wearer) |
| `001CD980` | Player_GetWorstStatus | 2 | returns the status index and level to show, level 2 effects first, then level 1; 7 is the overweight stage |
| `001CDEC0` | Player_GetOverweightStage | 3 | compares the weight carried (ctl + 0x418) with the limit (+ 0x41A): 0 under, 1 over, 2 at least 10% over |
| `001CDF80` | Player_UpdateStatusDamage | 2 | every 30 frames: Poison (status 0) costs 3 or 6 HP by level, Curse level 2 (status 4) 1 HP and 1 MP, overweight stage 2 at least 5 HP |
| `001CE200` | PlayerData_GetStatusLevel | 3 | returns the level (the top byte of the status word) of a status, 0 while the status's immunity timer runs |
| `001CE270` | PlayerData_ClearStatus | 0 |  |
| `001CE2D0` | PlayerData_TickStatus | 0 |  |
| `001CE370` | Player_ApplyEquipVisualA | 0 |  |
| `001CE4B0` | Player_ApplyEquipVisualB | 0 |  |
| `001CE660` | Player_UpdateEquipModelA | 1 |  |
| `001CE7D0` | Player_UpdateEquipModel | 0 |  |
| `001CEA50` | Player_RefreshEquipModel | 0 |  |
| `001CEAA0` | Player_AddHp | 3 | adds to PlayerData + 4 (HP), clamped to 0 and to + 0 (max HP); at 0 starts the death sequence; the game has no experience |
| `001CEBA0` | PlayerData_TickBuffs | 2 | counts down the six u16 timers at PlayerData + 0x70, which Player_CalcAttack and Player_RecalcStats read as +50% attack and defense per damage type |
| `001CEBF0` | Player_CalcAttack | 1 |  |
| `001CEDC0` | Player_RecalcStats | 1 |  |
| `001CF480` | Player_CalcStatsFor | 0 |  |
| `001CF510` | Stats_CalcAttack | 0 |  |
| `001D0000` | Stats_CalcDefense | 0 |  |
| `001D0610` | Stats_AddWeighted | 1 |  |
| `001D08E0` | Stats_CalcBase | 0 |  |
| `001D10B0` | Stats_CalcMaxMp | 3 | swapped with 001D1110: 500 + 4*s4 + 2*(s5+s6+s7) capped at 9999, the max MP formula Player_RecalcStats stores at PlayerData + 2 |
| `001D1110` | Stats_CalcMaxHp | 3 | swapped with 001D10B0: 500 + 4*s0 + 2*(s1+s2+s3) capped at 9999, the max HP formula Player_RecalcStats stores at PlayerData + 0 |
| `001D1170` | Stats_CalcWeight | 0 |  |
| `001D1240` | Item_GetStatBlock | 0 |  |
| `001D1CB0` | ItemType_IsTwoHanded | 2 | true for weapon types 2, 4, 6, 9, 11-13, 15-19: the two-handed swords, hammers and axes, bows, crossbows and long guns |
| `001D1D50` | ItemType_GetRangedKind | 2 | 1 for the gun types 7, 8, 10-18, 2 for the bow and crossbow (9, 19), 0 for melee weapons |
| `001D1DA0` | ItemType_IsBow | 2 | true for weapon types 9 (bow) and 19 (crossbow); the game has no shields |
| `001D1DD0` | ItemType_IsFullAuto | 2 | true for weapon types 15 (submachine gun) and 16 (machine gun) |
| `001D1E00` | ItemType_IsSniperRifle | 2 | true for weapon type 12, the sniper rifle |
| `001D1E10` | PlayerData_GetEquipEntry | 0 |  |
| `001D1E80` | Attack_PlaySe | 0 |  |
| `001D1F20` | Attack_SpawnSfx | 0 |  |
| `001D21E0` | Attack_TriggerSfxEvent | 0 |  |
| `001D22E0` | Attack_TraceProjectile | 0 |  |
| `001D2890` | Attack_TestActor | 0 |  |
| `001D2A20` | Attack_GetFlagB2 | 0 |  |
| `001D2A40` | Attack_IsActive | 0 |  |
| `001D2A70` | Attack_IsNull | 1 |  |
| `001D2A80` | Attack_GetHitMask | 0 |  |
| `001D2B80` | Attack_GetCollFlags | 0 |  |
| `001D2C60` | Attack_GetParams | 0 |  |
| `001D2CB0` | Attack_SpawnHitEffect | 1 |  |
| `001D31E0` | Attack_Ricochet | 0 |  |
| `001D3810` | Attack_HandleSfxEvent | 1 |  |
| `001D3A90` | Attack_ApplyHit | 0 |  |
| `001D3BF0` | Mc_StepGetInfo | 3 |  |
| `001D3CE0` | Mc_GetInfoStatus | 2 |  |
| `001D3DA8` | Mc_SetErrorStatus | 2 | maps an sceMcSync result to an error code in McState (0x4B6450 is McState + 0x98, the field the step functions set); called by the read and write steps after a failed sync |
| `001D3E30` | Mc_StepCheck | 3 | state machine over sceMcGetInfo + sceMcSync that fills McState's type, free and format slots of the port/slot; command 3 of Mc_Update |
| `001D3FE8` | Mc_StepGetDir | 3 | state machine over sceMcGetDir + sceMcSync; command 4 of Mc_Update |
| `001D4170` | Mc_StepWriteChecked | 3 |  |
| `001D4A78` | Mc_StepReadChecked | 3 |  |
| `001D5280` | Mc_StepWrite | 3 | sceMcOpen (create/write), sceMcWrite of the caller's buffer in 0x400-byte pieces, sceMcClose; command 7 of Mc_Update, started by Mc_StartWrite |
| `001D58C0` | Mc_StepCopyFile | 3 | sceRead of an sceOpen'ed file in 0x400-byte pieces, each written to the card with sceMcWrite, then sceClose/sceMcClose; command 8 of Mc_Update |
| `001D5F88` | Mc_StepRead | 3 | sceMcOpen, sceMcRead, sceMcClose; command 12 of Mc_Update |
| `001D6428` | Mc_StepFormat | 3 | sceMcFormat + sceMcSync; command 9 of Mc_Update |
| `001D6550` | Mc_StepChdir | 3 | sceMcChdir + sceMcSync; command 10 of Mc_Update |
| `001D6688` | Mc_StepMkdir | 3 | sceMcMkdir + sceMcSync; command 11 of Mc_Update |
| `001D67A8` | Mc_StepFindFile | 3 | sceMcGetDir of the name with at most one entry; a result above 0 sets status 0x2E (found), 0 sets 0x2D; command 13 of Mc_Update |
| `001D6910` | Mc_StartFormat | 2 |  |
| `001D6958` | Mc_StartRead | 2 |  |
| `001D69B0` | Mc_StartWriteChecked | 1 |  |
| `001D6A18` | Mc_StartReadChecked | 1 |  |
| `001D6A80` | Mc_StartWrite | 1 |  |
| `001D6AE8` | Mc_StartCopyFile | 1 |  |
| `001D6B50` | Mc_StartReadB | 1 |  |
| `001D6BB8` | Mc_StartCheck | 1 |  |
| `001D6C10` | Mc_StartGetDir | 1 |  |
| `001D6C60` | Mc_StartChdir | 1 |  |
| `001D6CB0` | Mc_StartMkdir | 1 |  |
| `001D6D00` | Mc_Update | 3 | dispatches McState's command to its step function and clears the command when the step ends |
| `001D6E48` | Mc_GetCardStatus | 2 | turns the card type and sceMcGetInfo result Mc_StepCheck stored for a port/slot into an error code; SaveSys_StepSave and SaveSys_StepLoad call it before their card operations |
| `001D6F80` | Mc_Init | 3 |  |
| `001D6FE8` | Mc_GetCardTypeRaw | 0 |  |
| `001D7008` | Mc_GetFreeClusters | 3 |  |
| `001D7078` | Mc_GetFormatRaw | 0 |  |
| `001D7098` | Mc_GetResult | 1 |  |
| `001D70A8` | Mc_GetState | 1 |  |
| `001D70B8` | Mc_CheckRoom | 2 | compares the free clusters from sceMcGetInfo (less 2) with the size asked for; error 30 when full, 31 when too small |
| `001D7110` | Pad_Read | 3 | scePadRead into a local buffer; on a good read checks the terminal id and stores the data with the button word inverted |
| `001D71E0` | Pad_StepRepeat | 3 |  |
| `001D7290` | Pad_Init | 3 |  |
| `001D72F8` | Pad_PortOpen | 3 |  |
| `001D7350` | Pad_UpdateAll | 3 |  |
| `001D7AF0` | Pad_GetState | 3 | returns the slot's scePadGetState result (Pad_UpdateAll stores it; Input_Update compares it with 6, scePadStateStable) |
| `001D7B18` | Pad_GetMode | 0 |  |
| `001D7B40` | Pad_GetReqState | 3 | returns the slot's scePadGetReqState result, stored by Pad_UpdateAll |
| `001D7B68` | Pad_GetRecord | 1 |  |
| `001D7B90` | Pad_GetHeld | 2 | returns the button word of the slot's read record (inverted to active high by Pad_Read) |
| `001D7BB8` | Pad_GetPressed | 2 | returns the buttons that went down this frame (Pad_UpdateAll: buttons & ~previous) |
| `001D7BE0` | Pad_GetRepeated | 2 | returns the auto-repeat edges Pad_StepRepeat computes |
| `001D7C08` | Pad_SetRepeat | 3 |  |
| `001D7C80` | Pad_ClearRepeat | 3 |  |
| `001D7CB8` | Pad_SetActBuffer | 1 |  |
| `001D7D08` | Pad_SetRumble | 3 |  |
| `001D7D58` | Pad_SetRumbleLarge | 2 |  |
| `001D7D90` | Pad_SetEnabled | 0 |  |
| `001D7DB8` | Pad_RequestDigital | 3 |  |
| `001D7DE8` | Pad_RequestAnalog | 3 |  |
| `001D7E38` | Pad_RequestPressure | 2 | asks Pad_UpdateAll for mode 2 (pressure) like Pad_RequestAnalog asks for 1, refusing when the pad is analog without pressure mode |
| `001D7E90` | Pad_GetConnected | 1 |  |
| `001D7EC0` | SndDrv_CallRpcSyncWait | 2 |  |
| `001D7FD0` | SndDrv_CallRpcSyncWaitB | 2 |  |
| `001D80C0` | SndDrv_SetParam | 0 |  |
| `001D80E0` | SndDrv_AllocIopBuffer | 1 |  |
| `001D8210` | SndDrv_StartThread | 1 |  |
| `001D8320` | SndDrv_SetCallback | 1 |  |
| `001D8340` | SndDrv_GetRecvBuffer | 1 |  |
| `001D8350` | SndDrv_CallWithData | 1 |  |
| `001D84F0` | SndDrv_Call1 | 1 |  |
| `001D85D0` | SndDrv_Call | 2 |  |
| `001D8680` | SndDrv_CallArgs | 2 |  |
| `001D87F0` | SndDrv_SetPan | 0 |  |
| `001D8810` | SndDrv_IsInitialized | 1 |  |
| `001D8820` | SndDrv_Shutdown | 1 |  |
| `001D8890` | SndDrv_Bind | 2 |  |
| `001D8960` | SndDrv_CallRpc | 2 |  |
| `001D8AB0` | SndDrv_RpcServerFunc | 1 |  |
| `001D8BE0` | SndDrv_RpcServerThread | 1 |  |
| `001D8C50` | Strm_DrvGetStatus | 1 |  |
| `001D8C60` | Strm_DrvSetParamA | 0 |  |
| `001D8C80` | Strm_DrvStop | 0 |  |
| `001D8CA0` | Strm_DrvSetVolume | 1 |  |
| `001D8CC0` | Strm_DrvSetMode | 1 |  |
| `001D8CE0` | Strm_DrvOpen | 0 |  |
| `001D8D20` | Strm_DrvOpenFile | 1 |  |
| `001D8DF0` | Strm_DrvClose | 1 |  |
| `001D8E30` | Strm_DrvInit | 0 |  |
| `001D8E70` | SndDrv_FlushEffects | 0 |  |
| `001D8EC0` | SndDrv_SetPortParam | 0 |  |
| `001D8F10` | SndDrv_SetReverb | 0 |  |
| `001D8F30` | SndDrv_AllocBuffer | 1 |  |
| `001D8FA0` | Bgm_DrvGetStatus | 0 |  |
| `001D8FB0` | Bgm_GetState | 0 |  |
| `001D8FC0` | Bgm_Play | 0 |  |
| `001D9470` | Bgm_FindTrack | 0 |  |
| `001D95E0` | Bgm_Poll | 0 |  |
| `001D9650` | Bgm_SetVolume | 1 |  |
| `001D9680` | Bgm_Update | 0 |  |
| `001D9710` | Bgm_Stop | 0 |  |
| `001D97A0` | Bgm_Resume | 0 |  |
| `001D9820` | Bgm_ApplyVolume | 0 |  |
| `001D98D0` | Bgm_SetTrackParam | 0 |  |
| `001D9990` | Bgm_UpdateWrap | 0 |  |
| `001D99A0` | Bgm_Init | 0 |  |
| `001D9A80` | Bgm_Tick | 0 |  |
| `001D9BC0` | Bgm_DmaChunk | 0 |  |
| `001D9DC0` | Bgm_RpcCallback | 0 |  |
| `001D9E30` | Se_FlushQueue | 0 |  |
| `001D9EA0` | Se_SetSpuBase | 2 | stores its argument as both the start and the next free address of the sound RAM allocation (SeSpuHeap); Snd_Init passes 0xD010 after Se_Init has set 0x5010 |
| `001D9EC0` | Se_SetMasterVolume | 0 |  |
| `001D9EE0` | Se_StopGroup | 0 |  |
| `001D9F00` | Se_GetFlag | 0 |  |
| `001D9F10` | Se_ReadStatus | 0 |  |
| `001D9FC0` | Se_UpdateStatus | 0 |  |
| `001DA1D0` | Se_SendVoiceParams | 0 |  |
| `001DA340` | Se_CalcVoiceParam | 0 |  |
| `001DA4F0` | Se_IsVoiceActive | 1 |  |
| `001DA530` | Se_StopVoice | 0 |  |
| `001DA620` | Se_SetVoiceParams | 0 |  |
| `001DA720` | Se_SetPortVolume | 0 |  |
| `001DA7D0` | Se_FreeSfx | 2 |  |
| `001DA840` | Se_RegisterSfx | 0 |  |
| `001DA8F0` | Se_SetPortParam | 0 |  |
| `001DA920` | Se_FreeBank | 1 |  |
| `001DA9A0` | Se_BindBank | 0 |  |
| `001DAA50` | Se_PollTransfer | 0 |  |
| `001DAA90` | Se_UploadBank | 1 |  |
| `001DAC30` | Se_FindFreeBank | 0 |  |
| `001DAC70` | Se_SetBankSlot | 0 |  |
| `001DACB0` | Se_UnloadBank | 0 |  |
| `001DAEF0` | Se_SetChannel | 0 |  |
| `001DAF80` | Se_WaitDma | 0 |  |
| `001DB020` | Se_TransferBank | 0 |  |
| `001DB410` | Se_AllocIopHeap | 0 |  |
| `001DB4D0` | Se_PollTransferB | 0 |  |
| `001DB510` | Se_UploadBankB | 1 |  |
| `001DB6B0` | Se_FindFreeSlot | 0 |  |
| `001DB700` | Se_SendCommand | 0 |  |
| `001DB780` | Se_Stop | 0 |  |
| `001DB7F0` | Se_Start | 0 |  |
| `001DB830` | Se_DmaStep | 1 |  |
| `001DB9B0` | Se_DmaBegin | 1 |  |
| `001DBAC0` | Se_Init | 1 |  |
| `001DBD20` | Se_ParseVoiceMap | 0 |  |
| `001DBDB0` | Se_QueueCommand | 1 |  |
| `001DBEA0` | Se_VolumeCurveA | 0 |  |
| `001DC0F0` | Se_VolumeCurveB | 0 |  |
| `001DC328` | Vu0_CopyQword | 3 |  |
| `001DC338` | Vu0_CopyQwordB | 3 |  |
| `001DC348` | Vu0_LoadMatrixVf1 | 3 |  |
| `001DC360` | Vu0_LoadLightVf5 | 2 |  |
| `001DC370` | Vu0_LoadMatrixVf8 | 3 |  |
| `001DC388` | Vu0_LoadVf12Vf13 | 2 |  |
| `001DC398` | Vu0_ProjectToScreen | 3 | VU0: vector times the matrix in vf1-vf4, divide by w, vftoi4 (GS 12.4 fixed point), store |
| `001DC400` | Vu0_ProjectToScreenFog | 2 | as Vu0_ProjectToScreen, with w = vf12.w + vf13.w / w; that this is the fog value is inferred, nothing in the repo reads it as fog |
| `001DC468` | Vu0_ProjectToScreen3 | 3 | Vu0_ProjectToScreen for three vectors, interleaved |
| `001DC510` | Vu0_ProjectToScreenFog3 | 2 | Vu0_ProjectToScreenFog for three vectors, interleaved; the fog reading is inferred as for Vu0_ProjectToScreenFog |
| `001DC5C0` | Vu0_LightColor | 3 | VU0: normal times the light directions in vf5-vf7, clamped at 0, times the light colours and ambient in vf8-vf11, times the vertex colour, vftoi0 |
| `001DC638` | Vu0_LightColor3 | 2 |  |
| `001DC6F8` | Matrix_Multiply | 3 | VU0: 4x4 matrix product |
| `001DC770` | Vector_WeightedSum4 | 3 | VU0: the four rows of a matrix weighted by x, y, z, w of a vector and summed |
| `001DC7A0` | Vector_Mul | 2 |  |
| `001DC7B8` | Vector_FtoI4 | 3 |  |
| `001DC7C8` | Vector_FtoI0 | 3 |  |
| `001DC7D8` | Vector_ItoF4 | 3 |  |
| `001DC7E8` | Vector_ItoF0 | 3 |  |
| `001DC7F8` | Vector_Add3 | 3 |  |
| `001DC810` | Vector_Add4 | 3 |  |
| `001DC828` | Vector_Sub3 | 3 |  |
| `001DC840` | Vector_Sub4 | 2 |  |
| `001DC858` | Vector_Scale3 | 3 | VU0: xyz times a float |
| `001DC870` | Vector_Scale4 | 3 | VU0: xyzw times a float |
| `001DC888` | Vector_Cross | 3 | VU0: vopmula/vopmsub, the cross product |
| `001DC8A0` | Vector_ApplyMatrix | 3 |  |
| `001DC8D0` | Vector_Normalize | 3 |  |
| `001DC900` | Credits_DrawFrame | 0 |  |
| `001DCC30` | Credits_Update | 0 |  |
| `001DCE70` | Credits_DrawBg | 0 |  |
| `001DCF80` | CreditsProc_DrawText | 0 |  |
| `001DD510` | TitleProc_DrawPushStart | 0 |  |
| `001DD650` | Credits_HandleEvent | 0 |  |
| `001DD700` | Menu_DrawHelpText | 1 |  |
| `001DD7F0` | ShopMenu_DrawRingA | 0 |  |
| `001DDA20` | ShopProc_DrawItemInfo | 0 |  |
| `001DE0D0` | ShopMenu_DrawRingB | 0 |  |
| `001DE2D0` | ShopProc_DrawItemStats | 0 |  |
| `001DEB00` | ShopMenu_DrawRingC | 0 |  |
| `001DED50` | ShopProc_DrawCommand | 2 |  |
| `001DF360` | Menu_DrawItemDesc | 1 |  |
| `001DF460` | Menu_ResetDescScroll | 0 |  |
| `001DF470` | Menu_DrawItemFrame | 0 |  |
| `001DF580` | MenuProc_DrawLabel | 0 |  |
| `001DF670` | PlayTime_Update | 1 |  |
| `001DF790` | PlayTime_Diff | 2 |  |
| `001DF910` | PlayTime_DiffNow | 2 |  |
| `001DF930` | PlayTime_CopyClock | 1 |  |
| `001DF960` | PlayTime_Resume | 1 |  |
| `001DF990` | PlayTime_Pause | 1 |  |
| `001DF9A0` | PlayTime_Tick | 1 |  |
| `001DFAA0` | PlayTime_Load | 1 |  |
| `001DFBB0` | PlayTime_Reset | 1 |  |
| `001DFCB0` | Task_RunAll | 1 |  |
| `001DFEE0` | Task_Run | 1 |  |
| `001E0020` | Task_Step | 1 |  |
| `001E0160` | Task_SetPriority | 0 |  |
| `001E0180` | Task_Add | 0 |  |
| `001E01F0` | Task_Remove | 0 |  |
| `001E02A0` | Task_GetState | 0 |  |
| `001E02C0` | Task_Find | 0 |  |
| `001E03C0` | Task_Init | 1 |  |
| `001E0560` | Task_SetCallback | 1 |  |
| `001E0590` | Task_Start | 1 |  |
| `001E0680` | Task_Schedule | 1 |  |
| `001E0AB0` | Task_Dispatch | 0 |  |
| `001E0C10` | GlowFx_Update | 0 |  |
| `001E0D30` | GlowFx_Stop | 0 |  |
| `001E0E80` | GlowFx_StopAll | 0 |  |
| `001E0F30` | GlowFx_SetParams | 0 |  |
| `001E1050` | GlowFx_Start | 0 |  |
| `001E1200` | GlowFx_Init | 0 |  |
| `001E1250` | ImageLoader_Update | 2 | the task ImageLoader_Init registers: reads the file each ImageLoader_Request slot names into the loader's pool, 0x80000 bytes at a time; nothing in it is a sound |
| `001E1570` | ImageLoader_Request | 1 |  |
| `001E1760` | ImageLoader_SetPool | 2 | stores the MemPool the image loader allocates its files from (Pool_Alloc in its task, Pool_Free in ImageLoader_Request); menu.c passes the menu pool |
| `001E1770` | ImageLoader_Init | 0 |  |
| `001E1810` | MapSe_BindBank | 0 |  |
| `001E19A0` | MapSe_LoadTask | 1 |  |
| `001E1CC0` | MapSe_Flush | 0 |  |
| `001E1D20` | MapSe_GetState | 0 |  |
| `001E1D30` | MapSe_Request | 0 |  |
| `001E1D70` | MapSe_Init | 0 |  |
| `001E1E08` | GsText_Alloc | 0 |  |
| `001E1E50` | AlignUp | 3 |  |
| `001E1E70` | GsText_SetFont | 3 | stores its argument as the text state's font, the record GsText_FindGlyph searches and GsText_DrawString takes the line height from |
| `001E1E80` | GsText_SetQword | 0 |  |
| `001E1EA8` | GsText_SetFlag | 0 |  |
| `001E1EE0` | GsText_PackColor | 0 |  |
| `001E1F28` | GsText_SetVram | 0 |  |
| `001E1FC8` | GsText_GetVramOffset | 0 |  |
| `001E1FD8` | GsText_GlyphSize | 0 |  |
| `001E1FF0` | GsText_SetRange | 0 |  |
| `001E2008` | GsText_GetCount | 0 |  |
| `001E2018` | GsText_Init | 1 |  |
| `001E2148` | GsText_ResetState | 0 |  |
| `001E21E0` | GsText_FlushPacket | 0 |  |
| `001E23C8` | GsText_Begin | 1 |  |
| `001E2430` | GsText_End | 1 |  |
| `001E24A0` | GsText_Kick | 1 |  |
| `001E2578` | GsText_Printf | 1 |  |
| `001E2610` | GsText_Print | 3 | converts its argument as a Shift-JIS string (Sjis_ToWide) and draws it at the pen |
| `001E2650` | GsText_PrintfAt | 1 |  |
| `001E26F8` | GsText_PrintAt | 3 | converts its second argument as a Shift-JIS string (Sjis_ToWide) and draws it at the position given first |
| `001E2748` | GsText_DrawString | 2 |  |
| `001E2A08` | GsText_SetEscapeChar | 3 | sets the character GsText_ParseEscape takes as the start of an escape (GsText_Init passes '#') |
| `001E2A18` | GsText_SetLineSpacing | 3 | sets the gap GsText_DrawString and GsText_Measure add to the font height for each new line |
| `001E2A28` | GsText_SetScale | 1 |  |
| `001E2A48` | GsText_SetRubyScale | 3 | sets the two factors GsText_EmitGlyph multiplies into the scale only for ruby glyphs (GsText_ResetState: 1/3) |
| `001E2A68` | GsText_SetScaleUniform | 0 |  |
| `001E2AB0` | GsText_SetColor | 3 | sets the current and the default text colour, the 0xAARRGGBB word GsText_SetVertex copies into each vertex (credits passes its RGBA bytes) |
| `001E2AC8` | GsText_SetItalicSlant | 3 | sets the value GsText_EmitGlyph multiplies by the italic flag and the x scale to shift the top of each glyph |
| `001E2AD8` | GsText_SetAlign | 0 |  |
| `001E2AE8` | GsText_SetBold | 3 | sets the attribute the B/b escapes set; GsText_EmitGlyph draws each glyph twice while it is set |
| `001E2AF8` | GsText_SetItalic | 3 | sets the attribute the I/i escapes set; GsText_EmitGlyph shifts the top vertices by it times the slant |
| `001E2B08` | GsText_SetRuby | 3 | sets the attribute the R/r escapes set; GsText_EmitGlyph then draws above the last glyph at the ruby scale without advancing the pen, and GsText_Measure skips the glyph |
| `001E2B18` | GsText_SetPos | 1 |  |
| `001E2B40` | GsText_GetPos | 1 |  |
| `001E2B60` | GsText_SetClip | 3 | stores its four arguments in the clip rectangle GsText_EmitGlyph tests every glyph against (GsText_Init sets it to 0, 0, 640, 448) |
| `001E2B88` | GsText_Measure | 2 |  |
| `001E2D08` | GsText_GetAttr | 3 | returns the four escape attributes (colour, bold, italic, ruby) that GsText_ParseEscape updates |
| `001E2D38` | GsText_SetAttr | 3 | copies the four escape attributes back into the style after GsText_ParseEscape (GsText_DrawString) |
| `001E2D70` | GsText_ParseEscape | 1 |  |
| `001E2E78` | GsText_ParseHex | 0 |  |
| `001E2FF8` | HexDigit | 3 |  |
| `001E3058` | GsText_FindGlyph | 1 |  |
| `001E3178` | GsText_EmitGlyph | 1 |  |
| `001E3688` | GsText_WaitDma | 1 |  |
| `001E3758` | GsText_SetVertex | 0 |  |
| `001E3790` | GsText_EmitQuad | 1 |  |
| `001E39F8` | GsText_EmitTag | 0 |  |
| `001E3AF8` | Credits_InitText | 0 |  |
| `001E3B48` | Credits_Load | 1 |  |
| `001E3CA0` | Credits_Step | 0 |  |
| `001E3DB8` | Credits_SetSpeed | 0 |  |
| `001E3DD0` | Credits_Nop | 2 |  |
| `001E3DD8` | Credits_Setup | 0 |  |
| `001E3EC0` | Credits_Run | 1 |  |
| `001E3FD8` | Credits_AllocNode | 1 |  |
| `001E4030` | Credits_Alloc | 1 |  |
| `001E4080` | Credits_BindCallbacks | 1 |  |
| `001E40D0` | Credits_ParseHeader | 0 |  |
| `001E41A8` | CreditsCb_DrawImage | 0 |  |
| `001E4318` | CreditsCb_DrawSprites | 0 |  |
| `001E4460` | CreditsCb_DrawRect | 0 |  |
| `001E4518` | CreditsCb_DrawText | 0 |  |
| `001E48E0` | AlignUpB | 3 |  |
| `001E4900` | Credits_EvalAnim | 1 |  |
| `001E4A18` | Credits_EvalRect | 1 |  |
| `001E4BB8` | Credits_InterpRect | 0 |  |
| `001E4C90` | Credits_EvalColor | 1 |  |
| `001E4D18` | Credits_InterpColor | 0 |  |
| `001E4F20` | Ease_Linear | 2 |  |
| `001E4F98` | Ease_In | 1 |  |
| `001E5020` | Ease_Out | 1 |  |
| `001E5098` | Ease_InOut | 1 |  |
| `001E5128` | Ease_Smooth | 1 |  |
| `001E51A8` | GifTag_SetAd | 1 |  |
| `001E51D0` | GifTag_Build | 2 |  |
| `001E52A8` | GifTag_SetReg | 1 |  |
| `001E52B8` | Vec4i_Set | 1 |  |
| `001E52D0` | Gs_DrawSpriteDirect | 0 |  |
| `001E54E8` | Gs_UploadTim | 1 |  |
| `001E5B18` | Sjis_DecodeChar | 2 |  |
| `001E5C60` | Sjis_ToWide | 2 |  |
| `001E5D78` | Sjis_Length | 1 |  |
| `001E5E40` | Sjis_IsLead | 1 |  |
| `001E5E80` | SaveSys_GetSlotCount | 0 |  |
| `001E5F30` | SaveSys_StartRead | 0 |  |
| `001E6040` | SaveSys_GetSlotState | 0 |  |
| `001E6060` | SaveSys_GetCurSlotState | 0 |  |
| `001E6080` | SaveSys_GetResult | 0 |  |
| `001E60C0` | SaveSys_GetCardKind | 0 |  |
| `001E6110` | SaveSys_IsCardReady | 0 |  |
| `001E6170` | SaveSys_StartWrite | 0 |  |
| `001E62A0` | SaveSys_StartLoad | 0 |  |
| `001E6410` | SaveSys_StartFormat | 0 |  |
| `001E64E0` | SaveSys_StepSave | 2 |  |
| `001E72A0` | SaveSys_StepLoad | 2 |  |
| `001E7880` | SaveSys_StepScan | 1 |  |
| `001E7C10` | SaveSys_StepCheckSpace | 0 |  |
| `001E7DF0` | SaveSys_StepUnformat | 1 |  |
| `001E7FA0` | SaveSys_StepCheckCard | 0 |  |
| `001E8290` | SaveSys_GetPort | 1 |  |
| `001E82A0` | SaveSys_SetPort | 1 |  |
| `001E8310` | SaveSys_ClassifyEntry | 2 |  |
| `001E8500` | SaveSys_Update | 2 |  |
| `001E85E0` | SaveSys_Init | 1 |  |
| `001E8710` | MovieFile_Read | 3 |  |
| `001E88C0` | MovieFile_Open | 3 |  |
| `001E8C50` | Movie_VblankHandler | 0 |  |
| `001E8CB0` | Movie_DisplayHandler | 0 |  |
| `001E9020` | Movie_BuildUploadPacket | 0 |  |
| `001E9190` | Movie_BuildClearPacket | 0 |  |
| `001E92C0` | Movie_BuildCopyPacket | 0 |  |
| `001E9420` | Movie_ClearScreen | 1 |  |
| `001E95B0` | Movie_SetupDisplayPackets | 1 |  |
| `001E9AA0` | Movie_InitDisplay | 1 |  |
| `001E9DC0` | MovieCb_Image | 0 |  |
| `001E9E10` | MovieCb_Audio | 0 |  |
| `001E9E40` | MovieCb_Nodata | 0 |  |
| `001E9E70` | MovieCb_Error | 0 |  |
| `001E9EA0` | MovieCb_AudioYield | 0 |  |
| `001E9EE0` | MovieCb_Nop | 2 |  |
| `001E9EF0` | Movie_DecodeFrame | 1 |  |
| `001EA060` | Movie_DecodeWrap | 0 |  |
| `001EA0D0` | MovieVideo_PutData | 0 |  |
| `001EA2E0` | MovieVideo_GetFrame | 0 |  |
| `001EA4D0` | MovieVideo_FindTimestamp | 0 |  |
| `001EA690` | MovieVideo_CheckTs | 0 |  |
| `001EA750` | MovieVideo_DmaHandler | 0 |  |
| `001EAB10` | MovieVideo_Reset | 0 |  |
| `001EAC70` | MovieVideo_IpuHandler | 0 |  |
| `001EAF60` | MovieVideo_GetSpace | 0 |  |
| `001EB060` | MovieVideo_Clear | 0 |  |
| `001EB1A0` | MovieVideo_Create | 0 |  |
| `001EB540` | MovieAudio_Transfer | 0 |  |
| `001EB8B0` | MovieAudio_Send | 0 |  |
| `001EBAB0` | MovieAudio_GetSpace | 0 |  |
| `001EBB70` | MovieAudio_Reset | 3 |  |
| `001EBCC0` | MovieAudio_Create | 1 |  |
| `001EBE10` | MovieCb_AudioStream | 0 |  |
| `001EC070` | MovieCb_VideoStream | 0 |  |
| `001EC3C0` | Movie_IdleThread | 1 |  |
| `001EC3E0` | Movie_Shutdown | 1 |  |
| `001EC5E0` | Movie_Init | 1 |  |
| `001ECAB0` | Movie_ReadLoop | 1 |  |
| `001ED070` | Movie_PlayFile | 2 |  |
| `001ED0C0` | Movie_Start | 2 |  |
| `001ED5D0` | Movie_SetParams | 0 |  |
| `001ED620` | MapSheet_Open | 0 |  |
| `001ED630` | MapSheet_Draw | 0 |  |
| `001ED740` | MapSheet_Update | 0 |  |
| `001ED850` | Ending_DrawText | 0 |  |
| `001ED9A0` | Ending_Update | 0 |  |
| `001EDAD0` | Ending_Draw | 0 |  |
| `001EDCC0` | Ending_HandleEvent | 0 |  |
