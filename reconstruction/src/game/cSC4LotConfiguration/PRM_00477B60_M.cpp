#include "cSC4LotConfiguration.h"

#pragma code_seg(".text$00477B60")
bool cSC4LotConfiguration::HasObjectsOfType(uint32_t type)
{
	for (int i = 0, count = objects.size(); i < count; i++)
	{
		if (objects[i].type == type)
			return true;
	}
	return false;
}
#pragma code_seg()
