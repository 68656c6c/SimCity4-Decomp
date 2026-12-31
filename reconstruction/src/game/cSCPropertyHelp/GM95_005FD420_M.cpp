#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$005FD420")
bool cSCPropertyHelp::GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, uint16_t &value)
{
	bool found = false;
	const cISCProperty *property = holder->GetProperty(propertyID);
	if (property)
		found = property->GetPropertyValue()->GetValUint16(value);
	return found;
}
#pragma code_seg()
