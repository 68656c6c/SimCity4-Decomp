#include "cSC4PathFinder.h"

#pragma code_seg(".text$006D6000")
uint8_t cSC4PathFinder::EdgeTo(int32_t x, int32_t z, int32_t toX, int32_t toZ)
{
	if (toX < x)
		return 0;
	if (toX > x)
		return 2;
	bool isSouth = toZ >= z;   // the sum has the bytes of the original, a conditional does not
	return isSouth + isSouth + 1;
}
#pragma code_seg()
