#include "cISC4LotConfiguration.h"
#include "cISC4LotConfigurationFilter.h"

#pragma code_seg(".text$00704950")
bool cLotSizesFilter::IsLotConfigurationIncluded(cISC4LotConfiguration *pConfig)
{
	return pConfig->IsCompatibleWithPurposeType(purpose) && pConfig->IsCompatibleWithWealthType(wealth);
}
#pragma code_seg()
