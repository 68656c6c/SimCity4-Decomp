#include "cSCProperty.h"
#include "cSCPropertyHolder.h"

#pragma code_seg(".text$005FDEF0")
void cSCPropertyHolder::AddProperty(uint32_t propertyID, const cIGZVariant *value, bool unused)
{
	if (value)
	{
		cSCProperty *property = new cSCProperty(propertyID);
		property->AddRef();
		property->SetPropertyValue(*value);
		AddProperty(property, unused);
		property->Release();
	}
}
#pragma code_seg()
