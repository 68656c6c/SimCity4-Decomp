#include <algorithm>
#include "cSCPropertyHolder.h"

#pragma code_seg(".text$005FEB20")
bool cSCPropertyHolder::HasProperty(uint32_t propertyID) const
{
	PropertyData wanted;
	wanted.id = propertyID;
	PropertyLess less;   // (a named object: the program passes it without writing it first)
	tProperties::const_iterator it = std::lower_bound(properties.begin(), properties.end(), wanted, less);
	if (it != properties.end() && it->id == propertyID)
		return true;
	return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
