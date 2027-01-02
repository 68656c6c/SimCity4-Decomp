#include "cIGZIStream.h"
#include "cRZRandom.h"
#include "cSC4FloraSimulator.h"
#include "RandomIterator.h"
#include "SC4LoadSave.h"

class cSC4FloraSimulator_006AFFE0 : public cSC4FloraSimulator
{
public:
	virtual bool Read(cIGZIStream &stream);

private:
	char pad_0x0c[0x20];
	bool field_0x2c;
	bool field_0x2d;
	bool field_0x2e;
	bool field_0x2f;
	float field_0x30;
	float field_0x34;
	int32_t field_0x38;
	int32_t field_0x3c;
	uint32_t field_0x40;
	uint32_t field_0x44;
	uint32_t field_0x48;
	uint32_t field_0x4c;
	uint8_t field_0x50;
	char pad_0x51[0x3];
	RandomIterator iterator;   // +0x54
	char pad_0x84[0x4];
	cRZRandom random;   // +0x88
	char pad_0xa0[0x4];
	SC4OccupantList occupants;   // +0xa4
	float field_0xa8;
	float field_0xac;
};

#pragma code_seg(".text$006AFFE0")
bool cSC4FloraSimulator_006AFFE0::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version != 2)
		return false;

	stream >> field_0x2c;
	stream >> field_0x2d;
	stream >> field_0x2e;
	stream >> field_0x2f;
	stream.GetFloat32(field_0x30);
	stream.GetFloat32(field_0x34);
	stream.GetSint32(field_0x38);
	stream.GetSint32(field_0x3c);
	stream.GetUint32(field_0x40);
	stream.GetUint32(field_0x44);
	stream.GetUint32(field_0x48);
	stream.GetUint32(field_0x4c);
	stream.GetUint8(field_0x50);
	stream >> iterator;
	stream >> random;
	stream >> occupants;
	stream.GetFloat32(field_0xa8);
	stream.GetFloat32(field_0xac);
	return !stream.GetError();
}
#pragma code_seg()
