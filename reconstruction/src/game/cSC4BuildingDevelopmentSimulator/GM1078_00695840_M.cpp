#include "cSC4BuildingDevelopmentSimulator.h"

#pragma code_seg(".text$00695840")
int32_t cSC4BuildingDevelopmentSimulator::GetWealth_Static(int32_t developerType)
{
	switch (developerType) {
	case 0x1010: case 0x3110: case 0x4100: return 1;
	case 0x1020: case 0x3120: case 0x3320: case 0x4200: case 0x4300: return 2;
	case 0x1030: case 0x3130: case 0x3330: case 0x4400: return 3;
	}
	return 0;
}
#pragma code_seg()
