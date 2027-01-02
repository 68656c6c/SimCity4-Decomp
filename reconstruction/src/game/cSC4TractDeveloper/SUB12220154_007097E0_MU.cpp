#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
#include "cISC4ZoneManager.h"
#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$007097E0")
// For each lot and each bigger configuration, tries two candidates: one at the location of the lot, one shifted sideways by the extra width.
cSC4TractDeveloper::Outcome cSC4TractDeveloper::ListCandidateLots_Aggregation()
{
	Outcome outcome = kOutcomeUnknownFailure;
	for (std::set<cISC4Lot *>::iterator it = mState.lots.begin(); it != mState.lots.end(); ++it)
	{
		cISC4Lot *lot = *it;
		uint8_t width, depth;
		int32_t x, z;
		lot->GetSize(width, depth);
		lot->GetLocation(x, z);
		float slope = lot->GetSlope();
		for (std::set<cISC4LotConfiguration *>::iterator it2 = mState.lotConfigurations.begin(); it2 != mState.lotConfigurations.end(); ++it2)
		{
			cISC4LotConfiguration *lotConfiguration = *it2;
			uint32_t newWidth, newDepth;
			lotConfiguration->GetSize(newWidth, newDepth);
			if (width <= newWidth && depth <= newDepth && (width != newWidth || depth != newDepth))
			{
				int32_t stage = lotConfiguration->GetGrowthStage();
				int32_t zoneType = mZoneManager->GetZoneType(x, z);
				if (!cSC4BuildingDevelopmentSimulator::GrowthStageFitsInZone(stage, zoneType))
				{
					++mGrowthAttempt.outcomeCounts[kStepListCandidateLotsAggregation][kOutcomeWrongZone];
					if (outcome < kOutcomeNoLotConfiguration)
						outcome = kOutcomeNoLotConfiguration;
				}
				else
				{
					{
						float minSlope = lotConfiguration->GetMinimumSlope();
						float maxSlope = lotConfiguration->GetMaximumSlope();
						if (slope < minSlope || slope > maxSlope)
						{
							++mGrowthAttempt.outcomeCounts[kStepListCandidateLotsAggregation][kOutcomeTooSteep];
							if (outcome < kOutcomeNoLotConfiguration)
								outcome = kOutcomeNoLotConfiguration;
							continue;
						}
					}
					{
						CandidateLot *candidate = NewCandidateLot();
						candidate->action = CandidateLot::kAggregate;
						candidate->width = (uint8_t)newWidth;
						candidate->depth = (uint8_t)newDepth;
						candidate->facing = lot->GetFacing();
						lot->GetLocation(candidate->cellX, candidate->cellZ);
						FindNetworks(candidate);
						if (!IsAggregationLegal(candidate) || IsLotConfigurationCompatible(lotConfiguration, candidate, false) != kOutcomeSuccess)
						{
							DeleteCandidateLot(candidate);
							if (outcome < kOutcomeNoLotConfiguration)
								outcome = kOutcomeNoLotConfiguration;
						}
						else
						{
							mState.candidateLots.push_back(candidate);
							++mGrowthAttempt.outcomeCounts[kStepListCandidateLotsAggregation][kOutcomeSuccess];
							outcome = kOutcomeSuccess;
						}
						CandidateLot *second = NewCandidateLot();
						second->action = CandidateLot::kAggregate;
						second->width = (uint8_t)newWidth;
						second->depth = (uint8_t)newDepth;
						second->facing = lot->GetFacing();
						int32_t *cellZ = &second->cellZ;
						int32_t *cellX = &second->cellX;
						lot->GetLocation(*cellX, *cellZ);
						int32_t extra = newWidth - width;
						if (extra > 0)
						{
							switch (second->facing)
							{
							case 0:
								*cellX += extra;
								break;
							case 1:
								*cellZ += extra;
								break;
							case 2:
								*cellX -= extra;
								break;
							case 3:
								*cellZ -= extra;
								break;
							}
						}
						second->bounds.top = -1;   // GetBoundingRect() works it out again
						FindNetworks(second);
						if (!IsAggregationLegal(second) || IsLotConfigurationCompatible(lotConfiguration, second, false) != kOutcomeSuccess)
						{
							DeleteCandidateLot(second);
							if (outcome < kOutcomeNoLotConfiguration)
								outcome = kOutcomeNoLotConfiguration;
						}
						else
						{
							mState.candidateLots.push_back(second);
							++mGrowthAttempt.outcomeCounts[kStepListCandidateLotsAggregation][kOutcomeSuccess];
							outcome = kOutcomeSuccess;
						}
					}
				}
			}
			else
			{
				++mGrowthAttempt.outcomeCounts[kStepListCandidateLotsAggregation][kOutcomeNoLotConfiguration];
				if (outcome < kOutcomeNoLotConfiguration)
					outcome = kOutcomeNoLotConfiguration;
			}
		}
	}
	return outcome;
}
#pragma code_seg()
