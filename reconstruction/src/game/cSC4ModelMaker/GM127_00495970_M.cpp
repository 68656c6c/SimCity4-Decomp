#include "cSC4ModelMaker.h"

#pragma code_seg(".text$00495970")
void cSC4ModelMaker::EnableDeferredOccupantOperations(bool enable)
{
	bool wasDeferring = deferCount > 0;
	if (enable)
		deferCount++;
	else
		deferCount--;
	bool isDeferring = deferCount > 0;
	if (isDeferring != wasDeferring && !isDeferring && !deferredOperations.empty())
		CommitDeferredOccupantOperations();
}
#pragma code_seg()
