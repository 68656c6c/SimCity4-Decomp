#include "cSC4Airplane.h"

#pragma code_seg(".text$004FCFC0")
void cSC4Airplane::SetDispatchState(uint32_t value)
{
	if (dispatchState != value)
	{
		dispatchState = value;
		SendCallbackMessage(7, value);
	}
}
#pragma code_seg()
