#include "cSCProperty.h"
#include "cSCPropertyHolder.h"

#pragma code_seg(".text$005FDFD0")
void cSCPropertyHolder::CopyAddProperty(cISCProperty *property, bool unused)
{
	cSCProperty *copy = new cSCProperty(property->GetPropertyID());
	copy->AddRef();
	copy->SetPropertyValue(*const_cast<const cISCProperty *>(property)->GetPropertyValue());
	AddProperty(copy, unused);
	copy->Release();
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
