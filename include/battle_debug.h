#ifndef GUARD_BATTLE_DEBUG_H
#define GUARD_BATTLE_DEBUG_H

void CB2_BattleDebugMenu(void);

#if TESTING
void Test_InitBattleDebugSprites(void);
u16 Test_CreateBattleDebugMonPic(enum Species species, bool8 isShiny, u32 personality);
bool32 Test_BattleInfoDamageWindowFitsVram(void);
u32 Test_BattleInfoAiColumns(u32 attacker, u32 defender, const enum Ability *abilities, enum Ability *headings);
struct SimulatedDamage;
struct SimulatedDamage Test_BattleInfoCalcPlayerDamage(u32 move, u32 battlerAtk, u32 battlerDef, bool32 critical);
struct SimulatedDamage Test_BattleInfoCalcAiDamage(u32 move, u32 battlerAtk, u32 battlerDef, enum Ability abilityDef, bool32 critical);
#endif

#endif // GUARD_BATTLE_DEBUG_H
