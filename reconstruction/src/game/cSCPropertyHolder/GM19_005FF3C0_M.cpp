#include "cSCPropertyHolder.h"

#pragma code_seg(".text$005FF3C0")
void cSCPropertyHolder::RemoveAllProperties(bool)
{
	tProperties &all = properties;
	all.erase(all.begin(), all.end());
}
#pragma code_seg()
