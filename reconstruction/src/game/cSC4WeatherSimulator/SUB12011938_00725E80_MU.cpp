#include <vector>
#include "cIGZOStream.h"
#include "cRZRandom.h"
#include "cRZRect.h"
#include "cS3DVector2.h"
#include "cSC4WeatherSimulator.h"
#include "RandomIterator.h"
#include "SC4LoadSave.h"

class cSC4WeatherSimulator_00725E80 : public cSC4WeatherSimulator
{
public:
	virtual bool Write(cIGZOStream &stream);

private:
	char pad_0x10[0x1c];
	int32_t field_0x2c;
	int32_t field_0x30;
	float field_0x34;
	float field_0x38;
	float field_0x3c;
	float field_0x40;
	float field_0x44;
	float field_0x48;
	int32_t field_0x4c;
	int32_t field_0x50;
	int32_t field_0x54;
	int32_t field_0x58;
	int32_t field_0x5c;
	int32_t field_0x60;
	float field_0x64;
	float field_0x68;
	float field_0x6c;
	float field_0x70;
	std::vector<std::vector<uint8_t> > rows_0x74;
	std::vector<std::vector<bool> > rows_0x80;
	std::vector<cRZRect> rects;   // +0x8c
	RandomIterator iterator;   // +0x98
	int32_t field_0xc8;
	int32_t field_0xcc;
	float field_0xd0;
	float field_0xd4;
	float field_0xd8;
	std::vector<std::vector<uint8_t> > rows_0xdc;
	std::vector<std::vector<uint8_t> > rows_0xe8;
	float field_0xf4;
	float field_0xf8;
	float field_0xfc;
	float field_0x100;
	float field_0x104;
	float field_0x108;
	float field_0x10c;
	uint32_t field_0x110;
	char pad_0x114[0x4];
	float field_0x118;
	cS3DVector2 vector_0x11c;
	float field_0x124;
	cS3DVector2 vector_0x128;
	float field_0x130;
	cS3DVector2 vector_0x134;
	float field_0x13c;
	cS3DVector2 vector_0x140;
	cRZRandom random;   // +0x148
	int32_t field_0x160;
};

#pragma code_seg(".text$00725E80")
bool cSC4WeatherSimulator_00725E80::Write(cIGZOStream &stream)
{
	stream.SetUint16(2);
	stream.SetSint32(field_0x2c);
	stream.SetSint32(field_0x30);
	stream.SetFloat32(field_0x34);
	stream.SetFloat32(field_0x38);
	stream.SetFloat32(field_0x3c);
	stream.SetFloat32(field_0x40);
	stream.SetFloat32(field_0x44);
	stream.SetFloat32(field_0x48);
	stream.SetSint32(field_0x4c);
	stream.SetSint32(field_0x50);
	stream.SetSint32(field_0x54);
	stream.SetSint32(field_0x58);
	stream.SetSint32(field_0x5c);
	stream.SetSint32(field_0x60);
	stream.SetFloat32(field_0x64);
	stream.SetFloat32(field_0x68);
	stream.SetFloat32(field_0x6c);
	stream.SetFloat32(field_0x70);
	stream << rows_0x74;
	stream << rows_0x80;
	stream.SetUint32(rects.size());
	int32_t rectCount = rects.size();
	for (int32_t i = 0; i < rectCount; i++)
		stream << rects[i];
	stream << iterator;
	stream.SetSint32(field_0xc8);
	stream.SetSint32(field_0xcc);
	stream.SetFloat32(field_0xd0);
	stream.SetFloat32(field_0xd4);
	stream.SetFloat32(field_0xd8);
	stream << rows_0xdc;
	stream << rows_0xe8;
	stream.SetFloat32(field_0xf4);
	stream.SetFloat32(field_0xf8);
	stream.SetFloat32(field_0xfc);
	stream.SetFloat32(field_0x100);
	stream.SetFloat32(field_0x104);
	stream.SetFloat32(field_0x108);
	stream.SetFloat32(field_0x10c);
	stream.SetUint32(field_0x110);
	stream.SetFloat32(field_0x118);
	stream << vector_0x11c;
	stream.SetFloat32(field_0x124);
	stream << vector_0x128;
	stream.SetFloat32(field_0x130);
	stream << vector_0x134;
	stream.SetFloat32(field_0x13c);
	stream << vector_0x140;
	stream << random;
	stream.SetSint32(field_0x160);
	return !stream.GetError();
}
#pragma code_seg()
