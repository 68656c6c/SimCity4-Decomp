#include "cIGZVariant.h"
#include "cSCPropertyHolder.h"

#pragma code_seg(".text$005FD260")
bool cSCPropertyHolder::GetProperty(uint32_t propertyID, cIGZString &value) const
{
	const cISCProperty *property = GetProperty(propertyID);
	if (property)
		return property->GetPropertyValue()->GetValString(value);
	return false;
}
#pragma code_seg()
