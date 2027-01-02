#include "cSC4TrafficAutomataManager.h"
#include "cSC4ResponseCurve.h"

extern cSC4ResponseCurve DAT_00b21bf4;   // layers 1, 7 and 8
extern cSC4ResponseCurve DAT_00b21c08;   // buses
extern cSC4ResponseCurve DAT_00b21c1c;   // freight trains
extern cSC4ResponseCurve DAT_00b21c30;   // other trains
extern cSC4ResponseCurve DAT_00b21c44;   // freight trucks

#pragma code_seg(".text$0054D560")
const cSC4ResponseCurve &cSC4TrafficAutomataManager::GetEdgeDensityCurve(int32_t layer)
{
	switch (layer)
	{
	case 2:
		return DAT_00b21c08;
	case 3:
		return DAT_00b21c44;
	case 5:
		return DAT_00b21c1c;
	case 4:
	case 6:
	case 9:
	case 10:
		return DAT_00b21c30;
	default:
		return DAT_00b21bf4;
	}
}
#pragma code_seg()
