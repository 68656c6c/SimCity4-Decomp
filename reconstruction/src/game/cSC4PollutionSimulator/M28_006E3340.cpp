#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E3340")
uint32_t cSC4PollutionSimulator::GetGarbageSupply()
{
	if (garbageSupply < 0) {
		garbageSupply = 0;
	}
	return garbageSupply;
}

#pragma code_seg(".text$006E3360")
cISC4SimGrid<short> *cSC4PollutionSimulator::GetPollutionGrid(uint32_t pollutionType)
{
	if (pollutionType == 3) {
		return sourceGrids[3];
	}
	return pollutionGrids[pollutionType];
}

#pragma code_seg(".text$006E4FA0")
void cSC4PollutionSimulator::GetWorstAirTract(uint32_t &cellX, uint32_t &cellZ, int32_t &value)
{
	cellX = worstAir.cellX;
	cellZ = worstAir.cellZ;
	value = worstAir.value;
}

#pragma code_seg(".text$006E4FD0")
void cSC4PollutionSimulator::GetWorstWaterTract(uint32_t &cellX, uint32_t &cellZ, int32_t &value)
{
	cellX = worstWater.cellX;
	cellZ = worstWater.cellZ;
	value = worstWater.value;
}

#pragma code_seg(".text$006E5000")
void cSC4PollutionSimulator::GetWorstGarbageTract(uint32_t &cellX, uint32_t &cellZ, int32_t &value)
{
	cellX = worstGarbage.cellX;
	cellZ = worstGarbage.cellZ;
	value = worstGarbage.value;
}

#pragma code_seg(".text$006E5030")
uint32_t cSC4PollutionSimulator::GetRequesterSatisfactionId() const
{
	return 0xe9a4300b;
}

#pragma code_seg(".text$006E5040")
int32_t cSC4PollutionSimulator::GetGarbageCapacity()
{
	return garbageCapacity;
}

#pragma code_seg(".text$006E50D0")
uint32_t cSC4PollutionSimulator::GetIncineratorCount()
{
	return incinerators.size();
}

#pragma code_seg(".text$006E50F0")
uint32_t cSC4PollutionSimulator::GetWasteToEnergyBuildingCount()
{
	return wasteToEnergyBuildings.size();
}

#pragma code_seg(".text$006E5110")
uint32_t cSC4PollutionSimulator::GetRecyclingCenterCount()
{
	return recyclingCenters.size();
}

#pragma code_seg(".text$006E5130")
uint32_t cSC4PollutionSimulator::GetWaterTreatmentPlantCount()
{
	return waterTreatmentPlants.size();
}
#pragma code_seg()
