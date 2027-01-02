#include "cSC4TrafficAutomataManager.h"

#pragma code_seg(".text$0054D3C0")
int32_t cSC4TrafficAutomataManager::GetPathTypeForLayer(int32_t layer) const
{
	int32_t pathType = defaultPathType;
	switch (layer)
	{
	case 4:
	case 5:
		return 3;
	case 6:
		return 4;
	case 9:
		return 6;
	case 10:
		pathType = 7;
	}
	return pathType;
}
#pragma code_seg()
