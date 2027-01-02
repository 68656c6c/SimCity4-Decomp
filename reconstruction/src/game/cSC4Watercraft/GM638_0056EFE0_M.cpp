#include "cRZString.h"
#include "cSC4Watercraft.h"

#pragma code_seg(".text$0056EFE0")
void cSC4Watercraft::StopRegularEffects()
{
	StopNamedEffects(cRZString("SMLWake"), 0);
	StopNamedEffects(cRZString("SMLWash"), 0);
	StopNamedEffects(cRZString("MEDWake"), 0);
	StopNamedEffects(cRZString("MEDWash"), 0);
	StopNamedEffects(cRZString("LargeWake"), 0);
	StopNamedEffects(cRZString("LargeWash"), 0);
}
#pragma code_seg()
