#include <string.h>
#include "GameVector.h"
#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$005FFB40")
bool cSCPropertyHelp::GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, std::vector<uint8_t> &values)
{
	const cISCProperty *property = holder->GetProperty(propertyID);
	if (property)
	{
		const cIGZVariant *variant = property->GetPropertyValue();
		const uint8_t *data = variant->RefUint8();
		uint32_t count = variant->GetCount();
		ResizeVector(values, count, uint8_t());
		if (count)
			memcpy(&values[0], data, count * sizeof(uint8_t));
		if (values.capacity() != count)
			std::vector<uint8_t>(values).swap(values);
		return true;
	}
	return false;
}
#pragma code_seg()
