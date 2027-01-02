#include "cISC4Occupant.h"
#include "cSC4PowerSimulator.h"

#pragma code_seg(".text$006ED120")
void cSC4PowerSimulator::GetPowerPlants(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list)
{
	std::list<PowerPlantNode>::iterator end = powerPlants.end();
	for (std::list<PowerPlantNode>::iterator it = powerPlants.begin(); it != end; ++it)
	{
		cISC4Occupant *plant = (*it).plant;
		plant->AddRef();
		list.push_back(plant);
	}
}
#pragma code_seg()
