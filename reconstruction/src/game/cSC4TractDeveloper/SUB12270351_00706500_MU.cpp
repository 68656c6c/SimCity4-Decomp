#include "cISC4AuraSimulator.h"
#include "cISC4FireProtectionSimulator.h"
#include "cISC4GrowthDeveloper.h"
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
#include "cISC4LotDeveloper.h"
#include "cISC4PlumbingSimulator.h"
#include "cISC4PowerSimulator.h"
#include "cISC4SimGrid.h"
#include "cISC4ZoneManager.h"
#include "cSC4TractDeveloper.h"

extern cISC4FireProtectionSimulator *DAT_00b43d78_00706500;
extern cISC4AuraSimulator *DAT_00b43d60_00706500;

#pragma code_seg(".text$00706500")
cSC4TractDeveloper::Outcome cSC4TractDeveloper::IsLotConfigurationCompatible(cISC4LotConfiguration *lotConfiguration, CandidateLot *candidate, bool needsCorner)
{
	int32_t x = candidate->cellX;
	int32_t z = candidate->cellZ;
	FindExistingCapacity(candidate);
	uint32_t width, depth;
	lotConfiguration->GetSize(width, depth);
	if (width != candidate->width || depth != candidate->depth)
	{
		++mGrowthAttempt.outcomeCounts[kStepIsLotConfigurationCompatible][kOutcomeNoLotConfiguration];
		return kOutcomeUnknownFailure;
	}
	int32_t zoneType = mZoneManager->GetZoneType(x, z);
	if (!lotConfiguration->IsCompatibleWithZoneType(zoneType))
		return CountOutcome(kStepIsLotConfigurationCompatible, kOutcomeWrongZone);
	uint8_t stage = lotConfiguration->GetGrowthStage();
	bool stageOK;
	if (lotConfiguration->IsCompatibleWithWealthType(candidate->wealth))
		stageOK = stage > candidate->growthStage;
	else
		stageOK = stage >= candidate->growthStage;
	if (!stageOK)
		return CountOutcome(kStepIsLotConfigurationCompatible, kOutcomeStageTooSmall);
	float slope;
	if (candidate->lot)
		slope = candidate->lot->GetSlope();
	else
		slope = mLotDeveloper->GetAreaSlope(candidate->bounds, false);
	float minSlope = lotConfiguration->GetMinimumSlope();
	float maxSlope = lotConfiguration->GetMaximumSlope();
	if (slope < minSlope || slope > maxSlope)
		return CountOutcome(kStepIsLotConfigurationCompatible, kOutcomeTooSteep);
	if (!mBuildingDevelopmentSimulator->CheatIgnoreCaps())
	{
		cISC4GrowthDeveloper *developer = mState.developer;
		if (stage > developer->GetPowerSupplyCap() && !mBuildingDevelopmentSimulator->CheatIgnorePower() && mPowerSimulator->GetPoweredGrid()->GetCellValue(x, z) < 2)
			return CountOutcome(kStepIsLotConfigurationCompatible, kOutcomeNoPower);
		if (stage > mState.developer->GetWaterSupplyCap() && !mBuildingDevelopmentSimulator->CheatIgnorePlumbing() && !mPlumbingSimulator->IsCellWatered(x, z))
			return CountOutcome(kStepIsLotConfigurationCompatible, kOutcomeNoWater);
		if (stage > mState.developer->GetFireCoverageCap() && !DAT_00b43d78_00706500->GetFireProtectionGrid()->GetCellValue(x, z))
			return CountOutcome(kStepIsLotConfigurationCompatible, kOutcomeNoFireCoverage);
		if (stage > mState.developer->GetParkCap() && DAT_00b43d60_00706500->GetParkMap()->GetCellValue(x, z) == 0)
			return CountOutcome(kStepIsLotConfigurationCompatible, kOutcomeNoPark);
	}
	if (mState.developer->GetType() != 3)
	{
		bool needsSideRoads = false;
		std::vector<bool> requiredRoads;
		lotConfiguration->GetRequiredRoads(requiredRoads);
		for (int i = 0; i < 3; i++)   // the fourth side is the front
		{
			if (requiredRoads[i])
			{
				needsSideRoads = true;
				break;
			}
		}
		if (needsCorner && !needsSideRoads)
			return CountOutcome(kStepIsLotConfigurationCompatible, kOutcomePoorRoads);
		if (TestForCornerLot(lotConfiguration, candidate))
		{
			if (needsSideRoads)
				candidate->isCornerLot = true;
		}
		else
			return CountOutcome(kStepIsLotConfigurationCompatible, kOutcomePoorRoads);
	}
	return CountOutcome(kStepIsLotConfigurationCompatible, kOutcomeSuccess);
}
#pragma code_seg()
