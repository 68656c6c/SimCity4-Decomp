#include "cSC4TrafficAutomataManager.h"

#pragma code_seg(".text$0054D420")
uint32_t cSC4TrafficAutomataManager::GetAutomataGroupForLayer(int32_t layer) const
{
	uint32_t group = defaultGroup;
	switch (layer)
	{
	case 2:
		group = 0x4200;
		break;
	case 3:
		group = 0x4204;
		break;
	case 8:
		group = 0x4102;
		break;
	case 5:
		group = 0x4216;
		break;
	case 4:
		group = 0x4215;
		break;
	case 6:
		group = 0x4217;
		break;
	case 9:
		group = 0x422c;
		break;
	case 10:
		group = 0x422e;
		break;
	}
	return group;
}
#pragma code_seg()
