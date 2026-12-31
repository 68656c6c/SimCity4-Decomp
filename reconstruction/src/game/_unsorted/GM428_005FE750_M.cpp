#include "cISCPropertyHolder.h"
#include "cSCProperty.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$005FE750")
void cSCPropertyHelp::SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, const std::vector<float> &values)
{
	cISCProperty *property = holder->GetProperty(propertyID);
	if (!property)
	{
		property = new cSCProperty(propertyID);
		holder->AddProperty(property, false);
	}
	GetValueToSet(property)->RefFloat32(values.begin(), values.size());
}
#pragma code_seg()
