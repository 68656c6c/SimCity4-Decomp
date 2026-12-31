#include "cISCPropertyHolder.h"
#include "cSCProperty.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$005FE450")
void cSCPropertyHelp::SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, int64_t value)
{
	cISCProperty *property = holder->GetProperty(propertyID);
	if (!property)
	{
		property = new cSCProperty(propertyID);
		holder->AddProperty(property, false);
	}
	GetValueToSet(property)->SetValSint64(value);
}
#pragma code_seg()
