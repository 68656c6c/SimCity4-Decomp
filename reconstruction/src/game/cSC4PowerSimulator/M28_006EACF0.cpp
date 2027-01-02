#include "cSC4PowerSimulator.h"


#pragma code_seg(".text$006EACF0")
uint32_t cSC4PowerSimulator::GetAnnualConsumption()
{
  return annualConsumption[9] + annualConsumption[8] + annualConsumption[7] +
         annualConsumption[6] + annualConsumption[5] + annualConsumption[4] +
         annualConsumption[3] + annualConsumption[2] + annualConsumption[1] +
         annualConsumption[0];
}

#pragma code_seg(".text$006EAD30")
uint32_t cSC4PowerSimulator::GetAnnualConsumptionByPowerType(int32_t powerType)
{
  return annualConsumption[powerType];
}

#pragma code_seg(".text$006EAD40")
void cSC4PowerSimulator::GetMonthlyConsumptionMapPtr(std::vector<std::vector<int16_t> > *&vector)
{
  vector = &consumptionMap;
}

#pragma code_seg(".text$006EAD60")
void cSC4PowerSimulator::GetSupplyValueMapPtr(cISC4SimGrid<uint8_t> *&grid)
{
  grid = poweredGrid;
}

#pragma code_seg(".text$006EB140")
int cSC4PowerSimulator::GetStrikeStartDate()
{
  return strikeStartDate;
}

#pragma code_seg(".text$006EBA10")
int cSC4PowerSimulator::GetMonthlyConsumption(int32_t x, int32_t z)
{
  return consumptionMap[x][z];
}

#pragma code_seg(".text$006EF9F0")
int cSC4PowerSimulator::GetPowerPlantCount()
{
  return powerPlantCount;
}

#pragma code_seg(".text$006EFA00")
int cSC4PowerSimulator::GetPowerPlantCount(int32_t powerType)
{
  return powerPlantCountByType[powerType];
}
#pragma code_seg()
