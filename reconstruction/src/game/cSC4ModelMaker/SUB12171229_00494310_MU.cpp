#include "cSC4ModelMaker.h"

#pragma code_seg(".text$00494310")
void cSC4ModelMaker::DoOccupantRemoved(cISC4Occupant *occupant, bool visible, uint32_t occupantType)
{
	if (modelTypes->IsOccupantTypeIncluded(occupantType))
	{
		if (deferCount)
		{
			DeferredOccupantOperation operation;
			operation.occupant = occupant;
			operation.type = kOperationRemoved;
			deferredOperations.push_back(operation);
		}
		else
		{
			DoOccupantShown(occupant, false, occupantType);
		}
	}
}
#pragma code_seg()
