#include "cSC4TrafficAutomataManager.h"

extern float DAT_00b21c04;   // layers 1, 7 and 8
extern float DAT_00b21c18;   // buses
extern float DAT_00b21c2c;   // freight trains
extern float DAT_00b21c40;   // other trains
extern float DAT_00b21c54;   // freight trucks

#pragma code_seg(".text$0054D5C0")
float cSC4TrafficAutomataManager::GetMaxAutosPerSecond(int32_t layer)
{
	switch (layer)
	{
	case 2:
		return DAT_00b21c18;
	case 3:
		return DAT_00b21c54;
	case 5:
		return DAT_00b21c2c;
	case 4:
	case 6:
	case 9:
	case 10:
		return DAT_00b21c40;
	}
	return DAT_00b21c04;
}
#pragma code_seg()
