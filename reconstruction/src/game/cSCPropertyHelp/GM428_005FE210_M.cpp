#include "cISCPropertyHolder.h"
#include "cSCProperty.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$005FE210")
void cSCPropertyHelp::SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, bool value)
{
	cISCProperty *property = holder->GetProperty(propertyID);
	if (!property)
	{
		property = new cSCProperty(propertyID);
		holder->AddProperty(property, false);
	}
	GetValueToSet(property)->SetValBool(value);
}
#pragma code_seg()
