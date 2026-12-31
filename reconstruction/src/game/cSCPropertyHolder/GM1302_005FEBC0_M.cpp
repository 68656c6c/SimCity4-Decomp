#include <algorithm>
#include "cSCPropertyHolder.h"

#pragma code_seg(".text$005FEBC0")
bool cSCPropertyHolder::RemoveProperty(uint32_t propertyID, bool)
{
	PropertyData wanted;
	wanted.id = propertyID;
	PropertyLess less;   // (a named object: the program passes it without writing it first)
	tProperties::iterator it = std::lower_bound(properties.begin(), properties.end(), wanted, less);
	if (it != properties.end() && it->id == propertyID)
	{
		properties.erase(it);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
