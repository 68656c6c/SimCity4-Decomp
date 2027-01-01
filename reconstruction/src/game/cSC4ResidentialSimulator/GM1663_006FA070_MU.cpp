#include "cISC4Occupant.h"
#include "cSC4ResidentialSimulator.h"

extern SC4Percentage DAT_00b4af90_006FA070;

#pragma code_seg(".text$006FA070")
int32_t cSC4ResidentialSimulator::GetSystemTotals(std::vector<tOccupantList> &buildings, tQueryData &data, bool isSchool, const std::vector<uint32_t> &requiredOccupantGroups)
{
	tQueryData one;
	data.capacity = 0;
	data.demand = 0;
	data.capacityUnits = 0;
	data.demandUnits = 0;
	data.covered = 0;
	data.grade = DAT_00b4af90_006FA070;
	int count = 0;
	for (unsigned i = 0; i < buildings.size(); ++i)
	{
		for (tOccupantList::iterator it = buildings[i].begin(), end = buildings[i].end(); it != end; ++it)
		{
			cISC4Occupant *occupant = *it;
			bool found = false;
			for (unsigned j = 0; j < requiredOccupantGroups.size(); ++j)
			{
				if (found)
					break;
				if (occupant->IsOccupantGroup(requiredOccupantGroups[j]))
					found = true;
			}
			if (found)
			{
				if (isSchool)
					GetSchoolQueryData(occupant, &one);
				else
					GetHospitalQueryData(occupant, &one);
				data.capacity += one.capacity;
				data.demand += one.demand;
				data.capacityUnits += one.capacityUnits;
				data.demandUnits += one.demandUnits;
				data.covered += one.covered;
				data.grade += one.grade;
				++count;
			}
		}
	}
	return count;
}
#pragma code_seg()
