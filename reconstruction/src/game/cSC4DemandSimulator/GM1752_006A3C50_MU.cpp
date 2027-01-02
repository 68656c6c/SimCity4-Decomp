#include <map>
#include "cIGZIStream.h"
#include "cSC4DemandSimulator.h"
#include "SC4LoadSave.h"

class cSC4DemandSimulator_006A3C50 : public cSC4DemandSimulator
{
public:
	virtual bool Read(cIGZIStream &stream);

private:
	bool isLoaded;   // +0x0c
	char pad_0x0d[0x1b];
	std::map<uint32_t, float> values;   // +0x28
	char pad_0x34[0x1c];
	std::map<uint32_t, cIGZUnknown *> demands;   // +0x50
	char pad_0x5c[0x44];
	float field_0xa0;
	float field_0xa4;
	float field_0xa8;
	float field_0xac;
};

#pragma code_seg(".text$006A3C50")
bool cSC4DemandSimulator_006A3C50::Read(cIGZIStream &stream)
{
	bool result = false;
	if (!stream.GetError())
	{
		uint16_t version;
		stream.GetUint16(version);
		if (version > 2)
			return false;
		isLoaded = true;
		if (version < 2)
		{
			uint32_t unused;
			stream.GetUint32(unused);
			stream.GetUint32(unused);
			stream.GetUint32(unused);
			stream.GetUint32(unused);
		}
		uint32_t count;
		stream.GetFloat32(field_0xa0);
		stream.GetFloat32(field_0xa4);
		stream.GetFloat32(field_0xa8);
		stream.GetFloat32(field_0xac);
		stream.GetUint32(count);
		uint32_t i;
		for (i = 0; i < count; i++)
		{
			uint32_t key;
			stream.GetUint32(key);
			cIGZUnknown *demand = 0;
			SC4ReadGZSerializable(stream, 0x0797a4e8, reinterpret_cast<void **>(&demand), false);
			demands[key] = demand;
		}
		stream.GetUint32(count);
		for (i = 0; i < count; i++)
		{
			uint32_t key;
			float value;
			stream.GetUint32(key);
			stream.GetFloat32(value);
			values[key] = value;
		}
		result = !stream.GetError();
	}
	return result;
}
#pragma code_seg()
