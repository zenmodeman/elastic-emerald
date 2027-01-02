#include "global.h"
#include "event_data.h"
#include "field_specials.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "constants/flags.h"
#include "constants/species.h"
#include "constants/vars.h"

bool8 DepositPartyMonToPC_Auto(u8 partyId)
{
    s32 boxNo, boxPos;

    SetPCBoxToSendMon(VarGet(VAR_PC_BOX_TO_SEND_MON));
    boxNo = StorageGetCurrentBox();

    do {
        for (boxPos = 0; boxPos < IN_BOX_COUNT; boxPos++) {
            struct BoxPokemon *slot = GetBoxedMonPtr(boxNo, boxPos);
            if (GetBoxMonData(slot, MON_DATA_SPECIES, NULL) == SPECIES_NONE) {
                CopyMon(slot, &gParties[B_TRAINER_PLAYER][partyId].box, sizeof(gParties[B_TRAINER_PLAYER][partyId].box));

                // Move all slots after the boxed mon back by 1 slot
                for (u8 i = partyId; i + 1 < gPartiesCount[B_TRAINER_PLAYER]; i++)
                    CopyMon(&gParties[B_TRAINER_PLAYER][i], &gParties[B_TRAINER_PLAYER][i + 1], sizeof(struct Pokemon));
                ZeroMonData(&gParties[B_TRAINER_PLAYER][--gPartiesCount[B_TRAINER_PLAYER]]);

                gSpecialVar_MonBoxId  = boxNo;
                gSpecialVar_MonBoxPos = boxPos;

                if (GetPCBoxToSendMon() != boxNo)
                    FlagClear(FLAG_SHOWN_BOX_WAS_FULL_MESSAGE);
                VarSet(VAR_PC_BOX_TO_SEND_MON, boxNo);
                return TRUE;
            }
        }
        boxNo++;
        if (boxNo == TOTAL_BOXES_COUNT)
            boxNo = 0;
    } while (boxNo != StorageGetCurrentBox());

    return FALSE;
}


u8 GetMonoType(void)
{
    u8 varValue = VarGet(VAR_MONOTYPE);

    if (varValue == 0 || varValue >= NUMBER_OF_MON_TYPES)
        return TYPE_NONE;
    if (varValue >= 10)
        return varValue + 1;
    return varValue;
}
