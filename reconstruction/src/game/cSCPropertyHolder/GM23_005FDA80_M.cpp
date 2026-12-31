#include "cSCPropertyHolder.h"

#pragma code_seg(".text$005FDA80")
void cSCPropertyHolder::EnumProperties(FunctionPtr2 filter, FunctionPtr1 callback, void *data) const
{
	tProperties::const_iterator last = properties.end();
	for (tProperties::const_iterator it = properties.begin(); it != last; ++it)
	{
		if (filter(it->property, data))
			callback(it->property, data);
	}
}
#pragma code_seg()
