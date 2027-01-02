#include "cIGZOStream.h"
#include "cISC4Occupant.h"
#include "cSC4PlumbingSimulator.h"
#include "SC4LoadSave.h"

class cSC4PlumbingSimulator_006DA4F0 : public cSC4PlumbingSimulator
{
public:
	struct WaterProducer
	{
		int32_t field_0x00, field_0x04, field_0x08, field_0x0c, field_0x10, field_0x14;
		char pad_0x18[4];
		uint32_t field_0x1c, field_0x20;
		char pad_0x24[8];
		cISC4Occupant *occupant;   // +0x2c
	};

	bool WriteWaterProducer(cIGZOStream &stream, const WaterProducer &producer) const;
};

#pragma code_seg(".text$006DA4F0")
bool cSC4PlumbingSimulator_006DA4F0::WriteWaterProducer(cIGZOStream &stream, const WaterProducer &producer) const
{
	stream.SetSint32(producer.field_0x00);
	stream.SetSint32(producer.field_0x04);
	stream.SetSint32(producer.field_0x08);
	stream.SetSint32(producer.field_0x0c);
	stream.SetSint32(producer.field_0x10);
	stream.SetSint32(producer.field_0x14);
	stream.SetUint32(producer.field_0x1c);
	stream.SetUint32(producer.field_0x20);
	SC4WriteGZSerializable(stream, producer.occupant);
	return true;
}
#pragma code_seg()
