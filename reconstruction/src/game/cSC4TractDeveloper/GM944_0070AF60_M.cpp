#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$0070AF60")
void cSC4TractDeveloper::FreeGrowthDatabase()
{
	for (tGrowthDatabase::iterator type = mGrowthDatabase.begin(); type != mGrowthDatabase.end(); ++type)
	{
		for (tTractRecordMap::iterator it = type->second.begin(); it != type->second.end(); ++it)
		{
			GrowthRecord &record = it->second;
			std::list<BuildAttemptRecord>::iterator attempt;
			for (attempt = record.lastSuccess.buildAttempts.begin(); attempt != record.lastSuccess.buildAttempts.end(); ++attempt)
				FreeBuildAttempt(*attempt);
			record.lastSuccess.outcomeCounts.clear();
			for (attempt = record.lastFailure.buildAttempts.begin(); attempt != record.lastFailure.buildAttempts.end(); ++attempt)
				FreeBuildAttempt(*attempt);
			record.lastFailure.outcomeCounts.clear();
		}
	}
}
#pragma code_seg()
