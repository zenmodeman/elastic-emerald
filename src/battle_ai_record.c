#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "battle_controllers.h"
#include "battle_factory.h"
#include "battle_ai_record.h"
#include "constants/abilities.h"
#include "constants/hold_effects.h"
#include "constants/battle_ai.h"
#include "constants/battle_move_effects.h"

void RecordLastUsedMoveBy(enum BattlerId battlerId, enum Move move)
{
    u8 *index = &gBattleHistory->moveHistoryIndex[battlerId];

    if (++(*index) >= AI_MOVE_HISTORY_COUNT)
        *index = 0;
    gBattleHistory->moveHistory[battlerId][*index] = move;
}

void RecordKnownMove(enum BattlerId battler, enum Move move)
{
    s32 moveIndex;

    for (moveIndex = 0; moveIndex < MAX_MON_MOVES; moveIndex++)
    {
        if (gBattleMons[battler].moves[moveIndex] == move)
            break;
    }

    if (moveIndex < MAX_MON_MOVES && gBattleHistory->usedMoves[battler][moveIndex] == MOVE_NONE)
    {
        gBattleHistory->usedMoves[battler][moveIndex] = move;
        GetRecordedPartyMonData(battler)->moves[moveIndex] = move;
    }
}

void RecordAllMoves(enum BattlerId battler)
{
    memcpy(GetRecordedPartyMonData(battler)->moves, gBattleMons[battler].moves, MAX_MON_MOVES * sizeof(u16));
}

void RecordAbilityBattle(enum BattlerId battlerId, enum Ability abilityId)
{
    gAiPartyData->mons[GetBattlerTrainer(battlerId)][gBattlerPartyIndexes[battlerId]].revealedAbility = abilityId;
    gBattleHistory->abilities[battlerId] = abilityId;
    GetRecordedPartyMonData(battlerId)->ability = abilityId;
}

void RecordItemEffectBattle(enum BattlerId battlerId, enum HoldEffect itemEffect)
{
    gAiPartyData->mons[GetBattlerTrainer(battlerId)][gBattlerPartyIndexes[battlerId]].revealedHoldEffect = itemEffect;
    gBattleHistory->itemEffects[battlerId] = itemEffect;
    GetRecordedPartyMonData(battlerId)->holdEffect = itemEffect;
}

void ClearBattlerAbilityHistory(enum BattlerId battlerId)
{
    gBattleHistory->abilities[battlerId] = ABILITY_NONE;
}

void UpdateCounterplayHistory(void)
{
    struct BattleHistory *history = gBattleHistory;
    for (enum BattlerId user = 0; user < gBattlersCount; user++)
    {
        enum Move move = history->announced[user];
        if (move == MOVE_NONE || move == MOVE_UNAVAILABLE)
            continue;

        // A sleeping, flinched or recharging foe never announced an action.
        // A voluntary alternative (e.g. Shadow Ball instead of Fire) counts.
        u32 eligible = 0;
        for (enum BattlerId foe = 0; foe < gBattlersCount; foe++)
            if (history->announced[foe] != MOVE_NONE)
                eligible |= history->replyOpportunities[user][foe];

        bool32 protected = GetMoveEffect(move) == EFFECT_PROTECT
                         && GetProtectType(GetMoveProtectMethod(move)) == PROTECT_TYPE_SINGLE;
        for (u32 i = 0; i < MAX_MON_MOVES; i++)
        {
            if (history->usedMoves[user][i] == move)
                history->replyWindow[user][i] = 2;
            else if (!protected && (eligible & (1u << i)) && history->replyWindow[user][i])
                history->replyWindow[user][i]--;
        }
    }
    memset(history->announced, 0, sizeof(history->announced));
    memset(history->replyOpportunities, 0, sizeof(history->replyOpportunities));
}

void ClearBattlerMoveHistory(enum BattlerId battlerId)
{
    gBattleHistory->announced[battlerId] = MOVE_NONE;
    for (u32 i = 0; i < MAX_BATTLERS_COUNT; i++)
    {
        gBattleHistory->replyOpportunities[battlerId][i] = 0;
        gBattleHistory->replyOpportunities[i][battlerId] = 0;
    }
    memset(gBattleHistory->replyWindow[battlerId], 0, sizeof(gBattleHistory->replyWindow[battlerId]));
    memset(gBattleHistory->usedMoves[battlerId], 0, sizeof(gBattleHistory->usedMoves[battlerId]));
    memset(gBattleHistory->moveHistory[battlerId], 0, sizeof(gBattleHistory->moveHistory[battlerId]));
    gBattleHistory->moveHistoryIndex[battlerId] = 0;
}

void ClearBattlerItemEffectHistory(enum BattlerId battlerId)
{
    gBattleHistory->itemEffects[battlerId] = HOLD_EFFECT_NONE;
}

struct AiPartyMon *GetRecordedPartyMonData(enum BattlerId battler)
{
    return &gAiPartyData->mons[GetBattlerSide(battler)][gBattlerPartyIndexes[battler]];
}
