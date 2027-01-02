#include "cISC4GrowthDeveloper.h"
#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$0070CFA0")
// Keeps the current attempt as the last success or the last failure of this developer on the tract.
void cSC4TractDeveloper::RecordGrowthAttempt()
{
	if (mBuildingDevelopmentSimulator->CheatDebugGrowth())
	{
		if (mState.builtCapacity > 0)
		{
			int32_t developerType = mState.developer->GetSubType();
			tGrowthDatabase::iterator it = mGrowthDatabase.find(developerType);
			if (it != mGrowthDatabase.end())
			{
				tTractRecordMap &records = it->second;
				tTractRecordMap::iterator record = records.find(std::pair<int32_t, int32_t>(mState.tractX, mState.tractZ));
				if (record != records.end())
					FreeGrowthAttempt(record->second.lastSuccess);
			}
			mGrowthDatabase[mState.developer->GetSubType()][std::pair<int32_t, int32_t>(mState.tractX, mState.tractZ)].lastSuccess = mGrowthAttempt;
		}
		else
		{
			int32_t developerType = mState.developer->GetSubType();
			tGrowthDatabase::iterator it = mGrowthDatabase.find(developerType);
			if (it != mGrowthDatabase.end())
			{
				tTractRecordMap &records = it->second;
				tTractRecordMap::iterator record = records.find(std::pair<int32_t, int32_t>(mState.tractX, mState.tractZ));
				if (record != records.end())
					FreeGrowthAttempt(record->second.lastFailure);
			}
			mGrowthDatabase[mState.developer->GetSubType()][std::pair<int32_t, int32_t>(mState.tractX, mState.tractZ)].lastFailure = mGrowthAttempt;
		}
	}
}
#pragma code_seg()
