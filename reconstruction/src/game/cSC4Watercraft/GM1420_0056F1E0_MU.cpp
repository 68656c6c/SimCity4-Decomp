#include "cRZString.h"
#include "cSC4Watercraft.h"

#pragma code_seg(".text$0056F1E0")
void cSC4Watercraft::StartRegularEffects()
{
	StartNamedEffects(cRZString("SMLWake"), 0, false);
	StartNamedEffects(cRZString("SMLWash"), 0, false);
	StartNamedEffects(cRZString("MEDWake"), 0, false);
	StartNamedEffects(cRZString("MEDWash"), 0, false);
	StartNamedEffects(cRZString("LargeWake"), 0, false);
	StartNamedEffects(cRZString("LargeWash"), 0, false);
}
#pragma code_seg()
