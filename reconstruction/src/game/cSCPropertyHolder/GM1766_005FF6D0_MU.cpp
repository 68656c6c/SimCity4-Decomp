#include <algorithm>
#include "cSCPropertyHolder.h"

#pragma code_seg(".text$005FF6D0")
void cSCPropertyHolder::AddProperty(cISCProperty *property, bool)
{
	uint32_t propertyID = property->GetPropertyID();
	PropertyData entry;
	entry.id = propertyID;
	PropertyLess less;
	tProperties::iterator last = properties.end();
	tProperties::iterator it = std::lower_bound(properties.begin(), last, entry, less);
	if (it != last && it->id == propertyID)
	{
		it->property = property;
		return;
	}
	entry.property = property;
	properties.insert(it, entry);
}
#pragma code_seg()
