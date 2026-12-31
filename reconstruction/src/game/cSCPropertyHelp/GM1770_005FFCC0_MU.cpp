#include <string.h>
#include "GameVector.h"
#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$005FFCC0")
bool cSCPropertyHelp::GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, std::vector<float> &values)
{
	const cISCProperty *property = holder->GetProperty(propertyID);
	if (property)
	{
		const cIGZVariant *variant = property->GetPropertyValue();
		const float *data = variant->RefFloat32();
		uint32_t count = variant->GetCount();
		ResizeVector(values, count, float());
		if (count)
			memcpy(&values[0], data, count * sizeof(float));
		if (values.capacity() != count)
			std::vector<float>(values).swap(values);
		return true;
	}
	return false;
}
#pragma code_seg()
