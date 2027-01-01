#include "cSC4NetworkTool.h"

struct cSC4LandfillDeveloper { char unknown_0x00[0x40]; unsigned capacity, used; void GetLandfillUsage(unsigned *a, unsigned *b); };

#pragma code_seg(".text$0062CA10")
void cSC4NetworkTool::SetValidStepCount(uint32_t count) { validStepCount = count; SetTerrainHilight(count); }
#pragma code_seg(".text$006B9820")
void cSC4LandfillDeveloper::GetLandfillUsage(unsigned *a, unsigned *b)
{
	*b = capacity;
	*a = used;
	if (*a > *b) *a = *b;
}
#pragma code_seg()
