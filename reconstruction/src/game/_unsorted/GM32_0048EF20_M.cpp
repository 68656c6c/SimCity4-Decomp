#include "cSC4ModelMaker.h"

#pragma code_seg(".text$0048EF20")
cSC4ModelMaker::DeferredOccupantOperation::DeferredOccupantOperation(cISC4Occupant *newOccupant, OperationType newType)
{
	occupant = newOccupant;
	type = newType;
}
#pragma code_seg()
