#include "cSC4PowerSimulator.h"

unsigned int  FUN_006f0d70();
unsigned int  FUN_006f0e00();
unsigned int  GetRequesterSatisfactionId_006F0E20();
void __fastcall FUN_006f1430(int *arg1);
void RZSTLFree(void *block);

#pragma code_seg(".text$006EFA10")
uint32_t cSC4PowerSimulator::GetPowerPoleCount()
{
  return powerPoleCount;
}

#pragma code_seg(".text$006EFA20")
int32_t cSC4PowerSimulator::GetOverworkedPowerPlantCount()
{
  return overworkedPowerPlantCount;
}

#pragma code_seg(".text$006EFA30")
int32_t cSC4PowerSimulator::GetAgedPowerPlantCount()
{
  return agedPowerPlantCount;
}

#pragma code_seg(".text$006EFA40")
int32_t cSC4PowerSimulator::GetDistressedPowerPlantCount()
{
  return distressedPowerPlantCount;
}

#pragma code_seg(".text$006EFA50")
// The same code is in the slot of the other GetPoweredGrid().
cISC4SimGrid<uint8_t> *cSC4PowerSimulator::GetPoweredGrid() const
{
  return poweredGrid;
}

#pragma code_seg(".text$006EFA60")
SC4Percentage *cSC4PowerSimulator::GetStrikeEfficiencyPercent()
{
  return &strikeEfficiency;
}

#pragma code_seg(".text$006F0D70")
unsigned int  FUN_006f0d70()
{
  return 0x89c48f47;
}

#pragma code_seg(".text$006F0E00")
unsigned int  FUN_006f0e00()
{
  return 0x89c49986;
}

#pragma code_seg(".text$006F0E20")
unsigned int  GetRequesterSatisfactionId_006F0E20()
{
  return 0x49a1e995;
}

#pragma code_seg(".text$006F1430")
void __fastcall FUN_006f1430(int *arg1)
{
  int *pi1;
  int i2;
  int *pi3;
  
  pi1 = *(int **)(*arg1 + 4);
  i2 = *pi1;
  pi3 = (int *)pi1[1];
  *pi3 = i2;
  *(int **)(i2 + 4) = pi3;
  RZSTLFree(pi1);
  return;
}
#pragma code_seg()
