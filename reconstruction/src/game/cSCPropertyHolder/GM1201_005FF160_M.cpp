#include "cSCPropertyHolder.h"

#pragma code_seg(".text$005FF160")
void cSCPropertyHolder::CompactProperties()
{
	if (properties.size() != properties.capacity())
		tProperties(properties).swap(properties);
}
#pragma code_seg()
