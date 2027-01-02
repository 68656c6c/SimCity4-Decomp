#include <list>
#include "cIGZOStream.h"
#include "cSC4FlammabilitySimulator.h"
#include "SC4LoadSave.h"

class cSC4FlammabilitySimulator_006AE620 : public cSC4FlammabilitySimulator
{
public:
	struct tEntry
	{
		int32_t field_0x00, field_0x04, field_0x08;
	};

	virtual bool Write(cIGZOStream &stream);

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

#pragma code_seg(".text$006AE620")
bool cSC4FlammabilitySimulator_006AE620::Write(cIGZOStream &stream)
{
	stream.SetUint16(2);
	SC4WriteGZSerializable(stream, grid_0x58);
	SC4WriteGZSerializable(stream, grid_0x5c);
	stream.SetFloat32(field_0x64);
	stream.SetUint8(field_0x60);
	stream.SetUint32(entries.size());
	for (std::list<tEntry>::iterator entry = entries.begin(); entry != entries.end(); ++entry)
	{
		stream.SetSint32((*entry).field_0x00);
		stream.SetSint32((*entry).field_0x04);
		stream.SetSint32((*entry).field_0x08);
	}
	return !stream.GetError();
}
#pragma code_seg()
