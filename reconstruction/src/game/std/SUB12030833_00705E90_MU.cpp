#include "cISC4GrowthDeveloper.h"
#include "cISC4SimGrid.h"
#include "cSC4TractDeveloper.h"

extern cISC4BuildingDevelopmentSimulator *g_b43d68;            // the building development simulator

#pragma code_seg(".text$00705E90")
// The last one of the given developer types.
const cSC4TractDeveloper::GrowthAttemptRecord *cSC4TractDeveloper::GetLastSuccessfulBuild(int32_t cellX, int32_t cellZ, std::list<int32_t> developerTypes) const
{
	const GrowthAttemptRecord *result = 0;
	if (mBuildingDevelopmentSimulator->CheatDebugGrowth())
	{
		cRZDate lastDate(0u);
		for (std::list<int32_t>::iterator type = developerTypes.begin(); type != developerTypes.end(); ++type)
		{
			int32_t developerType = *type;
			tGrowthDatabase::const_iterator it = mGrowthDatabase.find(developerType);
			if (it != mGrowthDatabase.end())
			{
				const tTractRecordMap &records = it->second;
				int32_t shift = g_b43d68->GetDeveloper(developerType)->GetDesirabilityMap()->GetTractShift();
				tTractRecordMap::const_iterator record = records.find(std::pair<int32_t, int32_t>(cellX >> shift, cellZ >> shift));
				if (record != records.end())
				{
					const GrowthAttemptRecord *success = &record->second.lastSuccess;
					if (success->date.dateCode > lastDate.dateCode)
					{
						lastDate = success->date;
						result = success;
					}
				}
			}
		}
	}
	return result;
}
#pragma code_seg()
