#include <algorithm>
#include "cSCProperty.h"
#include "cSCPropertyHolder.h"

#pragma code_seg(".text$005FF860")
void cSCPropertyHolder::AddProperty(uint32_t propertyID, const cIGZString &value, bool)
{
	PropertyData entry;
	entry.id = propertyID;
	PropertyLess less;   // (a named object: the program passes it without writing it first)
	tProperties::iterator last = properties.end();
	tProperties::iterator it = std::lower_bound(properties.begin(), last, entry, less);
	if (it != last && it->id == propertyID)
	{
		GetValueToSet(it->property)->SetValString(value);
		return;
	}
	entry.property = new cSCProperty(propertyID);
	GetValueToSet(entry.property)->SetValString(value);
	properties.insert(it, entry);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
