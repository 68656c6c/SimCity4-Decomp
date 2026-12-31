#include <string.h>
#include "GameVector.h"
#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$005FF510")
bool cSCPropertyHelp::GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, std::vector<uint32_t> &values)
{
	const cISCProperty *property = holder->GetProperty(propertyID);
	if (property)
	{
		const cIGZVariant *variant = property->GetPropertyValue();
		const uint32_t *data = variant->RefUint32();
		uint32_t count = variant->GetCount();
		ResizeVector(values, count, uint32_t());
		if (count)
			memcpy(&values[0], data, count * sizeof(uint32_t));
		if (values.capacity() != count)
			tGameVector<uint32_t>(values).swap(values);
		return true;
	}
	return false;
}
#pragma code_seg()
