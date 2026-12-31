#include <algorithm>
#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$005FF000")
bool cSCPropertyHelp::GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, std::vector<bool> &values)
{
	const cISCProperty *property = holder->GetProperty(propertyID);
	if (property)
	{
		const cIGZVariant *variant = property->GetPropertyValue();
		const bool *data = variant->RefBool();
		uint32_t count = variant->GetCount();
		values.resize(count, false);
		std::copy(data, data + count, values.begin());
		if (values.capacity() != count)
			std::vector<bool>(values).swap(values);
		return true;
	}
	return false;
}
#pragma code_seg()
