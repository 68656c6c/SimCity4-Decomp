#include "SC4Percentage.h"
#include "cIGZVariant.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$005FDAC0")
bool cSCPropertyHelp::GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, SC4Percentage &value)
{
	bool found = false;
	const cISCProperty *property = holder->GetProperty(propertyID);
	if (property)
	{
		const cIGZVariant *variant = property->GetPropertyValue();
		switch (variant->GetType())
		{
		case tagRZVariant::Uint8:
		{
			uint8_t number;
			found = variant->GetValUint8(number);
			if (found)
				value.SetPercent(static_cast<float>(number));
			break;
		}
		case tagRZVariant::Sint8:
		{
			int8_t number;
			found = variant->GetValSint8(number);
			if (found)
				value.SetPercent(static_cast<float>(number));
			break;
		}
		case tagRZVariant::Uint16:
		{
			uint16_t number;
			found = variant->GetValUint16(number);
			if (found)
				value.SetPercent(static_cast<float>(number));
			break;
		}
		case tagRZVariant::Sint16:
		{
			int16_t number;
			found = variant->GetValSint16(number);
			if (found)
				value.SetPercent(static_cast<float>(number));
			break;
		}
		case tagRZVariant::Uint32:
		{
			uint32_t number;
			found = variant->GetValUint32(number);
			if (found)
				value.SetPercent(static_cast<float>(number));
			break;
		}
		case tagRZVariant::Sint32:
		{
			int32_t number;
			found = variant->GetValSint32(number);
			if (found)
				value.SetPercent(static_cast<float>(number));
			break;
		}
		case tagRZVariant::Sint64:
		{
			int64_t number;
			found = variant->GetValSint64(number);
			if (found)
				value.SetPercent(static_cast<float>(number));
			break;
		}
		case tagRZVariant::Float32:
		{
			float number;
			found = variant->GetValFloat32(number);
			if (found)
				value.SetPercent(static_cast<float>(number));
			break;
		}
		case tagRZVariant::Float64:
		{
			double number;
			found = variant->GetValFloat64(number);
			if (found)
				value.SetPercent(static_cast<float>(number));
			break;
		}
		}
	}
	return found;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
