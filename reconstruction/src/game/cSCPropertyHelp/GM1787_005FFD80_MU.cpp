#include <string.h>
#include "GameVector.h"
#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$005FFD80")
bool cSCPropertyHelp::GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, std::vector<int64_t> &values)
{
	const cISCProperty *property = holder->GetProperty(propertyID);
	if (property)
	{
		values.clear();
		const cIGZVariant *variant = property->GetPropertyValue();
		const int64_t *data = variant->RefSint64();
		uint32_t count = variant->GetCount();
		ResizeVector(values, count, int64_t());
		if (count)
			memcpy(&values[0], data, count * sizeof(int64_t));
		if (values.capacity() != count)
			tGameVector<int64_t>(values).swap(values);
		return true;
	}
	return false;
}
#pragma code_seg()
