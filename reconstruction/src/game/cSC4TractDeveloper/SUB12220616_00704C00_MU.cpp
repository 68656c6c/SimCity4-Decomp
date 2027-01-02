#include "cISC4GrowthDeveloper.h"
#include "cISC4LotConfiguration.h"
#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$00704C00")
cSC4TractDeveloper::Outcome cSC4TractDeveloper::IsLotConfigurationSuitable(cISC4LotConfiguration *lotConfiguration)
{
	int32_t purpose = mState.developer->GetPurpose();
	if (!lotConfiguration->IsCompatibleWithPurposeType(purpose))
		return CountOutcome(kStepIsLotConfigurationSuitable, kOutcomeWrongPurpose);
	int32_t wealth = mState.developer->GetWealth();
	if (!lotConfiguration->IsCompatibleWithWealthType(wealth))
		return CountOutcome(kStepIsLotConfigurationSuitable, kOutcomeWrongWealth);
	uint8_t stage = lotConfiguration->GetGrowthStage();
	if (stage > mState.growthStage)
		return CountOutcome(kStepIsLotConfigurationSuitable, kOutcomeStageTooBig);
	if (!mActiveStyles.empty() && purpose > 0 && purpose <= 3)
	{
		bool compatible = false;
		if (mbUseOneStyleAtATime)
		{
			uint32_t style = mActiveStyles[mCurrentStyleIndex];
			compatible = lotConfiguration->IsCompatibleWithStyleType(style);
		}
		else
		{
			for (std::vector<uint32_t>::iterator it = mActiveStyles.begin(); it != mActiveStyles.end(); ++it)
			{
				uint32_t style = *it;
				if (lotConfiguration->IsCompatibleWithStyleType(style))
				{
					compatible = true;
					break;
				}
			}
		}
		if (!compatible)
			return CountOutcome(kStepIsLotConfigurationSuitable, kOutcomeWrongStyle);
	}
	if (lotConfiguration->GetPrimaryBuildingConfigurationObject())
	{
		uint16_t minCapacity = stage == 1 ? 0 : lotConfiguration->GetMinBuildingCapacity();
		uint16_t maxCapacity = lotConfiguration->GetMaxBuildingCapacity();
		if (!mState.isNotFussy && maxCapacity < mState.wantedCapacity && lotConfiguration->GetGrowthStage() < mState.growthStage)
			return CountOutcome(kStepIsLotConfigurationSuitable, kOutcomeNoBuildingBigEnough);
		if (minCapacity > mState.maxWantedCapacity + mState.existingCapacity)
			return CountOutcome(kStepIsLotConfigurationSuitable, kOutcomeBuildingsTooBig);
		return CountOutcome(kStepIsLotConfigurationSuitable, kOutcomeSuccess);
	}
	return CountOutcome(kStepIsLotConfigurationSuitable, kOutcomeUnknownFailure);
}
#pragma code_seg()
