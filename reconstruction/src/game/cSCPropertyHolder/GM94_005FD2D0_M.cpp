#include "cSCProperty.h"
#include "cSCPropertyHolder.h"

#pragma code_seg(".text$005FD2D0")
bool cSCPropertyHolder::GetProperty(uint32_t propertyID, uint32_t riid, void **ppvObj) const
{
	const cISCProperty *property = GetProperty(propertyID);
	if (property)
		return GetValueToSet(property)->GetValUnknown(riid, ppvObj);
	return false;
}
#pragma code_seg()
