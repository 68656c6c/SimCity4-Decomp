#include "cSC4ModelMaker.h"

#pragma code_seg(".text$00494290")
void cSC4ModelMaker::DoOccupantInserted(cISC4Occupant *occupant, bool visible, uint32_t occupantType)
{
	if (modelTypes->IsOccupantTypeIncluded(occupantType) && visible)
	{
		if (deferCount)
			deferredOperations.push_back(DeferredOccupantOperation(occupant, kOperationInserted));
		else
			DoOccupantShown(occupant, visible, occupantType);
	}
}
#pragma code_seg()
