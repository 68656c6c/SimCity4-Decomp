#include "cIGZOStream.h"
#include "cRZRandom.h"
#include "cSC4FloraSimulator.h"
#include "RandomIterator.h"
#include "SC4LoadSave.h"

class cSC4FloraSimulator_006AFEE0 : public cSC4FloraSimulator
{
public:
	virtual bool Write(cIGZOStream &stream);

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

#pragma code_seg(".text$006AFEE0")
bool cSC4FloraSimulator_006AFEE0::Write(cIGZOStream &stream)
{
	stream.SetUint16(2);
	stream << field_0x2c;
	stream << field_0x2d;
	stream << field_0x2e;
	stream << field_0x2f;
	stream.SetFloat32(field_0x30);
	stream.SetFloat32(field_0x34);
	stream.SetSint32(field_0x38);
	stream.SetSint32(field_0x3c);
	stream.SetUint32(field_0x40);
	stream.SetUint32(field_0x44);
	stream.SetUint32(field_0x48);
	stream.SetUint32(field_0x4c);
	stream.SetUint8(field_0x50);
	stream << iterator;
	stream << random;
	stream << occupants;
	stream.SetFloat32(field_0xa8);
	stream.SetFloat32(field_0xac);
	return !stream.GetError();
}
#pragma code_seg()
