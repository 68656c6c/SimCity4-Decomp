#include "cISC4City.h"
#include "cSC4AdvisorSystem.h"

extern cISC4City *gCity;   // 0x00B43CEC

#pragma code_seg(".text$00418780")
int32_t cSC4AdvisorSystem::GetAdvicePopupPriorityThreshold()
{
	switch (gCity->GetDifficultyLevel()) {
	case 0: return mPopupThresholds[0];
	case 1: return mPopupThresholds[1];
	case 2: return mPopupThresholds[2];
	default: return mPopupThresholds[0];
	}
}
#pragma code_seg()
