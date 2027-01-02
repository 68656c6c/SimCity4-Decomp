#include "cSC4PowerPoleOccupant.h"

// (bound to the original's 00B46770: a definition here adds a separate 8-aligned .bss)
extern uint64_t DAT_00b46770;   // snCostOfDemolition in the Mac builds

#pragma code_seg(".text$0064DD60")
int64_t cSC4PowerPoleOccupant::GetCostOfDemolition() const
{
	return DAT_00b46770;
}
#pragma code_seg()
