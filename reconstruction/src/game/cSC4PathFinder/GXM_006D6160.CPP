#include "cSC4PathFinder.h"

#pragma code_seg(".text$006D6160")
float cSC4PathFinder::EstimateCost(int32_t x, int32_t z)
{
	if (nearStartRect.Contains(x, z))
		return 0.0f;
	return (float)(distanceX[x] + distanceZ[z]);
}
#pragma code_seg()
