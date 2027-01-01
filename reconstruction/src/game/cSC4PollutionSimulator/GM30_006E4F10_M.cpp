#include "cSC4PollutionSimulator.h"

extern int32_t DAT_00b49ba4;

#pragma code_seg(".text$006E4F10")
int32_t cSC4PollutionSimulator::GetLandfillTileCapacity() { return DAT_00b49ba4; }
#pragma code_seg()
