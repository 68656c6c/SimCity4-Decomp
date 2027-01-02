#include "cISC4GrowthDeveloper.h"
#include "cISC4SimGrid.h"
#include "cSC4TractDeveloper.h"

extern cISC4BuildingDevelopmentSimulator *g_b43d68;            // the building development simulator

#pragma code_seg(".text$00705FA0")
const cSC4TractDeveloper::GrowthAttemptRecord *cSC4TractDeveloper::GetLastFailedBuild(int32_t cellX, int32_t cellZ, int32_t developerType) const
{
	if (mBuildingDevelopmentSimulator->CheatDebugGrowth())
	{
		tGrowthDatabase::const_iterator it = mGrowthDatabase.find(developerType);
		if (it != mGrowthDatabase.end())
		{
			const tTractRecordMap &records = it->second;
			int32_t shift = g_b43d68->GetDeveloper(developerType)->GetDesirabilityMap()->GetTractShift();
			tTractRecordMap::const_iterator record = records.find(std::pair<int32_t, int32_t>(cellX >> shift, cellZ >> shift));
			if (record != records.end() && record->second.lastFailure.date.dateCode > 0)
				return &record->second.lastFailure;
		}
	}
	return 0;
}
#pragma code_seg()
