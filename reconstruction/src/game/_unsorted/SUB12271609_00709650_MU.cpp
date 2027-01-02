#include <hash_set>
#include "cISC4GrowthDeveloper.h"
#include "cISC4LotConfiguration.h"
#include "cISC4LotConfigurationFilter.h"
#include "cISC4LotConfigurationManager.h"
#include "cSC4TractDeveloper.h"

_STLP_BEGIN_NAMESPACE
template <> struct hash<cISC4LotConfiguration *>
{
	size_t operator()(cISC4LotConfiguration *lotConfiguration) const { return reinterpret_cast<size_t>(lotConfiguration) >> 2; }
};
_STLP_END_NAMESPACE

#pragma code_seg(".text$00709650")
// Collects the lot configurations for the wealth and the purpose of the developer that pass IsLotConfigurationSuitable(). The result is the
// highest outcome, or kOutcomeNoLotConfiguration if the manager finds none.
cSC4TractDeveloper::Outcome cSC4TractDeveloper::ListPossibleLotConfigurations()
{
	std::hash_set<cISC4LotConfiguration *> found(100);
	std::pair<int32_t, int32_t> key;
	key.first = mState.developer->GetWealth();
	key.second = mState.developer->GetPurpose();
	cISC4LotConfigurationFilter *&filter = mLotConfigurationFilters[key];
	if (!filter)
	{
		filter = new cLotSizesFilter(mState.developer);
		mLotConfigurationManager->RegisterLotConfigurationFilter(filter);
	}
	if (!mLotConfigurationManager->GetLotConfigurationsByFilter(found, filter))
		return kOutcomeNoLotConfiguration;
	Outcome best = kOutcomeUnknownFailure;
	// declared first and assigned in the loop line: the original copies the result of begin() into the iterator
	std::hash_set<cISC4LotConfiguration *>::iterator it;
	for (it = found.begin(); it != found.end(); ++it)
	{
		cISC4LotConfiguration *lotConfiguration = *it;
		Outcome outcome = IsLotConfigurationSuitable(lotConfiguration);
		++mGrowthAttempt.outcomeCounts[kStepListPossibleLotConfigurations][outcome];
		if (outcome > best)
			best = outcome;
		if (outcome == kOutcomeSuccess)
			mState.lotConfigurations.insert(lotConfiguration);
		lotConfiguration->Release();
	}
	return best;
}
#pragma code_seg()
