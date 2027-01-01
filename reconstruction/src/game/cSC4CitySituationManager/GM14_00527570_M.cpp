#include "cSC4CitySituationManager.h"
#pragma code_seg(".text$00527570")
float cSC4CitySituationManager::GetCurrentTimeRemainingSeconds() const { return GetCurrentTimeLimitSeconds() - currentTime; }
#pragma code_seg()
