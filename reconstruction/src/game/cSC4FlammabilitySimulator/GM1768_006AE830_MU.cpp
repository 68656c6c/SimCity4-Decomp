#include <list>
#include "cIGZIStream.h"
#include "cSC4FlammabilitySimulator.h"
#include "SC4LoadSave.h"

class cSC4FlammabilitySimulator_006AE830 : public cSC4FlammabilitySimulator
{
public:
	struct tEntry
	{
		int32_t field_0x00, field_0x04, field_0x08;
	};

	virtual bool Read(cIGZIStream &stream);

private:
	char pad_0x0c[0x4c];
	cIGZUnknown *grid_0x58;
	cIGZUnknown *grid_0x5c;
	uint8_t field_0x60;
	char pad_0x61[0x3];
	float field_0x64;
	char pad_0x68[0x14];
	std::list<tEntry> entries;   // +0x7c
};

#pragma code_seg(".text$006AE830")
bool cSC4FlammabilitySimulator_006AE830::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version != 2)
		return false;

	SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&grid_0x58), false);
	SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&grid_0x5c), false);
	stream.GetFloat32(field_0x64);
	stream.GetUint8(field_0x60);
	uint32_t count;
	stream.GetUint32(count);
	while (count--)
	{
		tEntry entry;
		stream.GetSint32(entry.field_0x00);
		stream.GetSint32(entry.field_0x04);
		stream.GetSint32(entry.field_0x08);
		entries.push_back(entry);
	}
	return !stream.GetError();
}
