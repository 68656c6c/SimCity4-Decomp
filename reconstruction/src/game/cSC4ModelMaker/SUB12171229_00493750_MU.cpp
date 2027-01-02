#include "cSC4ModelMaker.h"

#pragma code_seg(".text$00493750")
void cSC4ModelMaker::DoOccupantDestroyed(cISC4Occupant *occupant, bool visible, uint32_t occupantType)
{
	if (modelTypes->IsOccupantTypeIncluded(occupantType))
	{
		if (deferCount)
		{
			DeferredOccupantOperation operation;
			operation.occupant = occupant;
			operation.type = kOperationDestroyed;
			deferredOperations.push_back(operation);
		}
		else
		{
			RemoveModels(occupant, occupantType);
		}
	}
}
#pragma code_seg()
