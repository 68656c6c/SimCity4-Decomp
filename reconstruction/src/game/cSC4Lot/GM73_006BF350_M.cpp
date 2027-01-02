#include "cSC4Lot.h"
extern const float DAT_00a81054;   // 0

#pragma code_seg(".text$006BF350")
float cSC4Lot::GetTravelJobs(int32_t eWealthType) const
{
	switch (eWealthType)
	{
	case 1:
		return mTravelJobs[0];
	case 2:
		return mTravelJobs[1];
	case 3:
		return mTravelJobs[2];
	}
	return DAT_00a81054;
}
#pragma code_seg()
