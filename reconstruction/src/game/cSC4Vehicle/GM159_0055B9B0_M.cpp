#include "cSC4Vehicle.h"

struct G159_Sv_0055B9B0 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual bool A24(); };
extern G159_Sv_0055B9B0* DAT_00b43ddc;
extern bool DAT_00b0a0a8;
extern char DAT_00b2296c;

#pragma code_seg(".text$0055B9B0")
bool cSC4Vehicle::Init()
{
	bool result = true;
	if (!IsInitialized())
	{
		SetAutomataFlag(8, DAT_00b0a0a8);
		RecalculatePathOffset();
		result = cSC4TrafficAutomaton::Init();
		if (DAT_00b43ddc->A24() || DAT_00b2296c)
			ShowHeadlights(true, false);
	}
	return result;
}
#pragma code_seg()
