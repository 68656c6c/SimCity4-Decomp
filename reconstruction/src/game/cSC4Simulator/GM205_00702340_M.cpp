#include "cIGZIStream.h"
#include "cIGZSerializable.h"
#include "cISC4Simulator.h"
#include "cRZDate.h"
#include "cRZTimer.h"
#include "SC4LoadSave.h"

class cSC4Simulator_00702340 : public cISC4Simulator, public cIGZSerializable
{
public:
	virtual bool Read(cIGZIStream &stream);

private:
	char pad_0x08[0x25];
	uint8_t field_0x2d;
	uint8_t field_0x2e;
	char pad_0x2f[0x1];
	int32_t field_0x30;
	char pad_0x34[0x8];
	int32_t field_0x3c;
	int32_t field_0x40;
	char pad_0x44[0x34];
	uint32_t field_0x78;
	char pad_0x7c[0x34];
	uint32_t field_0xb0[11];
	bool field_0xdc[11];
	char pad_0xe7[0x1];
	cRZDate date;   // +0xe8
};

#pragma code_seg(".text$00702340")
bool cSC4Simulator_00702340::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version > 4)
		return false;

	stream.GetUint8(field_0x2d);
	stream.GetUint8(field_0x2e);
	stream.GetSint32(field_0x30);
	stream.GetSint32(field_0x3c);
	stream.GetSint32(field_0x40);
	stream.GetUint32(field_0x78);
	for (int32_t i = 0; i < 11; i++)
	{
		stream.GetUint32(field_0xb0[i]);
		stream >> field_0xdc[i];
	}
	if (version < 4)
	{
		cRZTimer oldTimer(4);
		stream >> oldTimer;
	}
	stream >> date;
	return !stream.GetError();
}
#pragma code_seg()
