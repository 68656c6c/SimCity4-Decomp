#include "cSC4PathFinder.h"

#pragma code_seg(".text$006D6EC0")
uint8_t cSC4PathFinder::GetLastTravelType() const
{
	if (lastNode)
		return lastNode->travelType;
	return 0;
}
#pragma code_seg()
