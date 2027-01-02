#include "cSC4PowerSimulator.h"

extern SC4Percentage gFullPercentage_00B4A5B0;   // 100%

#pragma code_seg(".text$006EB130")
SC4Percentage cSC4PowerSimulator::GetChanceOfStrike()
{
	return gFullPercentage_00B4A5B0;
}
#pragma code_seg()
