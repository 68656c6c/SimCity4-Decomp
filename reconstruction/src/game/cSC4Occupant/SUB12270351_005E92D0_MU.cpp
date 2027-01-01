#include <algorithm>
#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cSC4Occupant.h"

#pragma code_seg(".text$005E92D0")
bool cSC4Occupant::IsOccupantGroup(uint32_t group)
{
	bool found = false;
	const cISCProperty *property = AsPropertyHolder()->GetProperty(0xaa1dd396);
	if (property)
	{
		const cIGZVariant *value = property->GetPropertyValue();
		const uint32_t *first = value->RefUint32();
		const uint32_t *last = first + value->GetCount();
		found = std::find(first, last, group) != last;
	}
	return found;
}
#pragma code_seg()
