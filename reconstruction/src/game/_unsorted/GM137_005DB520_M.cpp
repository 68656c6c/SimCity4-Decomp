#include "cIGZIStream.h"
#include "GameVector.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DB520")
cIGZIStream &operator>>(cIGZIStream &stream, std::vector<uint8_t> &values)
{
	uint32_t count;
	stream.GetUint32(count);
	if (count < 1000000)
	{
		ResizeVector(values, count, uint8_t());
		for (uint32_t i = 0; i < count; i++)
		{
			uint8_t value;
			stream.GetUint8(value);
			values[i] = value;
		}
	}
	return stream;
}
#pragma code_seg()
