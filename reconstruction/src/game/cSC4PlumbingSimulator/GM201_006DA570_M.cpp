#include "cIGZIStream.h"
#include "cISC4Occupant.h"
#include "cSC4PlumbingSimulator.h"
#include "SC4LoadSave.h"

class cSC4PlumbingSimulator_006DA570 : public cSC4PlumbingSimulator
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

	bool ReadWaterProducer(cIGZIStream &stream, WaterProducer &producer);
};

#pragma code_seg(".text$006DA570")
bool cSC4PlumbingSimulator_006DA570::ReadWaterProducer(cIGZIStream &stream, WaterProducer &producer)
{
	int32_t value;
	stream.GetSint32(producer.field_0x00);
	stream.GetSint32(producer.field_0x04);
	stream.GetSint32(value);
	producer.field_0x08 = value;
	stream.GetSint32(value);
	producer.field_0x0c = value;
	stream.GetSint32(value);
	producer.field_0x10 = value;
	stream.GetSint32(value);
	producer.field_0x14 = value;
	stream.GetUint32(producer.field_0x1c);
	stream.GetUint32(producer.field_0x20);
	SC4ReadGZSerializable(stream, 0x26bb767e, reinterpret_cast<void **>(&producer.occupant), false);
	return true;
}
#pragma code_seg()
