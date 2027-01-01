#include "cSC4CitySituationManager.h"
#pragma code_seg(".text$00527530")
uint32_t cSC4CitySituationManager::GetNumTargetsRemaining() const { int count = GetNumTargets(); return count - GetCurrentTargetIndex(); }
#pragma code_seg()
