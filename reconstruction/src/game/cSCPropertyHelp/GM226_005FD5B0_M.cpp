#include "cGZPersistResourceKey.h"
#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$005FD5B0")
bool cSCPropertyHelp::GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, cGZPersistResourceKey &value)
{
	bool found = false;
	const cISCProperty *property = holder->GetProperty(propertyID);
	if (property)
	{
		value = *reinterpret_cast<const cGZPersistResourceKey *>(property->GetPropertyValue()->RefUint32());
		found = true;
	}
	return found;
}
#pragma code_seg()
