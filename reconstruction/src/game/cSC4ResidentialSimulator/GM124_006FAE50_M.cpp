#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006FAE50")
void cSC4ResidentialSimulator::GetHospitalBuildings(tOccupantList &buildings, std::vector<uint32_t> *requiredOccupantGroups)
{
	for (unsigned i = 0; i < hospitals.size(); i++)
		GetBuildings(hospitals[i], buildings, requiredOccupantGroups);
	GetBuildings(newHospitals, buildings, requiredOccupantGroups);
}
#pragma code_seg()
