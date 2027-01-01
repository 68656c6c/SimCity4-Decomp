#include "cIGZIStream.h"
#include "GameVector.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$005DB350")
cIGZIStream &operator>>(cIGZIStream &stream, std::vector<uint32_t> &values)
{
	uint32_t count;
	stream.GetUint32(count);
	if (count < 1000000)
	{
		ResizeVector(values, count, uint32_t());
		for (uint32_t i = 0; i < count; i++)
		{
			uint32_t value;
			stream.GetUint32(value);
			values[i] = value;
		}
	}
	return stream;
}
#pragma code_seg()
