#include "cSC4ResidentialSimulator.h"

#pragma code_seg(".text$006FADE0")
void cSC4ResidentialSimulator::GetSchoolBuildings(tOccupantList &buildings, std::vector<uint32_t> *requiredOccupantGroups)
{
	for (unsigned i = 0; i < schools.size(); ++i)
		GetBuildings(schools[i], buildings, requiredOccupantGroups);
	GetBuildings(newSchools, buildings, requiredOccupantGroups);
}
#pragma code_seg()
