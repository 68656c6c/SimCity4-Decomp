#include "cIGZVariant.h"
#include "cSCPropertyHolder.h"

#pragma code_seg(".text$005FD230")
bool cSCPropertyHolder::GetProperty(uint32_t propertyID, uint32_t &value) const
{
	const cISCProperty *property = GetProperty(propertyID);
	if (property)
		return property->GetPropertyValue()->GetValUint32(value);
	return false;
}
#pragma code_seg()
