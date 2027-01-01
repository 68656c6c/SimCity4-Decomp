#include "cSC4CitySituationManager.h"
extern unsigned char DAT_00b21d34;
#pragma code_seg(".text$005245D0")
bool cSC4CitySituationManager::HandleTuningParametersChanged() { SetMaxCSI(DAT_00b21d34); return true; }
#pragma code_seg()
