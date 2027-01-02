#include "cSC4Watercraft.h"

#pragma code_seg(".text$00567E80")
void cSC4Watercraft::EndTowing()
{
	if (towedBoat)
		towedBoat->PopState();
	towedBoat.AsPPVoid();   // releases it
	towingBoat.AsPPVoid();
}
#pragma code_seg()
