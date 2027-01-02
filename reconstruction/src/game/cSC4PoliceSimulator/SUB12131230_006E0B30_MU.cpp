#include "cSC4PoliceSimulator.h"

extern SC4Percentage gFullPercentage_00B0D3FC;

#pragma code_seg(".text$006E0B30")
SC4Percentage cSC4PoliceSimulator::GetJailedPercentage()
{
	return criminals <= jailCapacity ? SC4Percentage((float)criminals / jailCapacity) : gFullPercentage_00B0D3FC;
}
#pragma code_seg()
