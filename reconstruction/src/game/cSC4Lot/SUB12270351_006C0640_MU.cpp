#include "cSC4Lot.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cSC4LotDeveloper.h"

extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68;

inline int32_t RoundToInt_006C0640(float value)
{
	float biased = value + 12582912.0f;
	return reinterpret_cast<int32_t &>(biased) - 0x4b400000;
}

#pragma code_seg(".text$006C0640")
// The capacity for one developer type, less the share that the other types of the same map use; 0 if they use any and the profile is not scaled.
uint16_t cSC4Lot::GetAvailableCapacity(int32_t eDeveloperType, bool bForceCalculation) const
{
	if (bForceCalculation)
	{
		if (mState < kStateOccupied || mState > kStateAbandoned)
			return 0;
	}
	else
	{
		if (mState < kStateOccupied || mState >= kStateAbandoned)
			return 0;
	}
	// a local, because the original loads the global before it calls GetBuildingType()
	cISC4BuildingDevelopmentSimulator *simulator = DAT_00b43d68;
	const cISC4BuildingOccupant::BuildingProfile &profile = simulator->GetBuildingProfile(GetBuildingType(true));
	const PopulationVector &capacities = profile.capacities;
	for (uint32_t i = 0, count = capacities.size(); i < count; ++i)
	{
		const PopulationMap &map = capacities[i];
		PopulationMap::const_iterator found = map.find(eDeveloperType);
		if (found != map.end())
		{
			uint16_t capacity = found->second;
			float available = 1.0f;
			for (PopulationMap::const_iterator it = map.begin(); it != map.end(); ++it)
			{
				unsigned long otherType = it->first;
				if (otherType != eDeveloperType)
				{
					PopulationMap &populations = mPopulations[i];
					PopulationMap::iterator used = populations.find(otherType);
					if (used != populations.end())
					{
						float population = used->second;
						float otherCapacity = it->second;
						available -= population / otherCapacity;
					}
				}
			}
			if (available == 1.0f)
				return capacity;
			if (profile.scaled)
				return RoundToInt_006C0640(capacity * available);
			break;
		}
	}
	return 0;
}
#pragma code_seg()
