#include "cISC4GrowthDeveloper.h"
#include "cRZRandom.h"
#include "cSC4TractDeveloper.h"

extern cRZRandom gXRandom_00705750;

#pragma code_seg(".text$00705750")
void cSC4TractDeveloper::ScoreCandidateLots()
{
	float roadWeight = 0.0f;
	float avenueWeight = 0.0f;
	float railroadWeight = 0.0f;
	float randomWeight = 0.0f;
	bool countLots = true;   // also for the bonus of a subdivision
	switch (mState.developer->GetType())
	{
	case 1:
		roadWeight = 1.0f;
		avenueWeight = 2.0f;
		railroadWeight = 10.0f;
		break;
	case 2:
		roadWeight = -2.0f;
		avenueWeight = -5.0f;
		railroadWeight = 0.0f;
		break;
	case 3:
		roadWeight = -1.0f;
		avenueWeight = -1.0f;
		railroadWeight = -5.0f;
		randomWeight = 20.0f;
		countLots = false;
		break;
	}
	for (std::vector<CandidateLot *>::iterator it = mState.candidateLots.begin(); it != mState.candidateLots.end(); ++it)
	{
		CandidateLot *candidate = *it;
		candidate->score = 0.0f;
		if (candidate->action != CandidateLot::kReoccupy)
		{
			FindExistingCapacity(candidate);
			candidate->score += (float)candidate->abandonedCapacity * mAbandonedCapacityWeight + (float)candidate->existingCapacity * mExistingCapacityWeight;
		}
		if (countLots)
		{
			if (candidate->action == CandidateLot::kAggregate)
				candidate->score = (float)(candidate->lots.size() - 1) * mAggregationWeight + candidate->score;
			if (candidate->action == CandidateLot::kSubdivide)
				candidate->score += mSubdivisionWeight;
		}
		if (railroadWeight != 0.0f)
		{
			for (int side = 0; side < 4; side++)
				candidate->score += (int32_t)candidate->roads[side] * roadWeight + (int32_t)candidate->avenues[side] * avenueWeight + (int32_t)candidate->railroads[side] * railroadWeight;
		}
		if (randomWeight != 0.0f)
			candidate->score += gXRandom_00705750.RandomDoubleUniform() * randomWeight;
	}
}
#pragma code_seg()
