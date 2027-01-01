#include "cSC4PollutionSimulator.h"

int FUN_006e16e0(...);

#pragma code_seg(".text$006E20F0")
unsigned int __fastcall FUN_006e20f0(unsigned int arg1, int _edx, unsigned char arg2)
{
  FUN_006e16e0();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$006E2CC0")
uint32_t cSC4PollutionSimulator::GetGZCLSID()
{
	return 0x8990c065;
}

#pragma code_seg(".text$006E3000")
int32_t cSC4PollutionSimulator::GetTotalGarbageUncollected()
{
	return totalGarbageUncollected;
}

#pragma code_seg(".text$006E3010")
int32_t cSC4PollutionSimulator::GetAverageWaterValue()
{
	return averageWater;
}

#pragma code_seg(".text$006E3150")
const SC4Percentage &cSC4PollutionSimulator::GetRecyclingCenterEffect()
{
	return recyclingCenterEffect;
}
#pragma code_seg()
