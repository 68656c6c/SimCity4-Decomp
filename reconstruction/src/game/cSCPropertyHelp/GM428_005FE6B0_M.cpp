#include "cISCPropertyHolder.h"
#include "cSCProperty.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$005FE6B0")
void cSCPropertyHelp::SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, const std::vector<uint32_t> &values)
{
	cISCProperty *property = holder->GetProperty(propertyID);
	if (!property)
	{
		property = new cSCProperty(propertyID);
		holder->AddProperty(property, false);
	}
	GetValueToSet(property)->RefUint32(values.begin(), values.size());
}
#pragma code_seg()
