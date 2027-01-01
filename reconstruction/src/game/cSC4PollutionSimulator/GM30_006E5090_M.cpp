#include "cSC4PollutionSimulator.h"

extern int32_t DAT_00b49b94;

#pragma code_seg(".text$006E5090")
int32_t cSC4PollutionSimulator::GetMaxRadiationPollutionLevelForUI() { return DAT_00b49b94; }
#pragma code_seg()
