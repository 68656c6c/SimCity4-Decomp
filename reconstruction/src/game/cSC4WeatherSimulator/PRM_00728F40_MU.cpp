#include <vector>
#include "cIGZIStream.h"
#include "cRZRandom.h"
#include "cRZRect.h"
#include "cS3DVector2.h"
#include "cSC4WeatherSimulator.h"
#include "GameVector.h"
#include "RandomIterator.h"
#include "SC4LoadSave.h"

class cSC4WeatherSimulator_00728F40 : public cSC4WeatherSimulator
{
public:
	struct tVectorPair
	{
		tVectorPair() : first(0.0f, 0.0f), second(0.0f, 0.0f) {}

		cS3DVector2 first, second;
	};

	virtual bool Read(cIGZIStream &stream);

private:
	char pad_0x10[0x8];
	bool isLoaded;   // +0x18
	char pad_0x19[0x13];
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

#pragma code_seg(".text$00728F40")
bool cSC4WeatherSimulator_00728F40::Read(cIGZIStream &stream)
{
	isLoaded = true;
	uint16_t version;
	stream.GetUint16(version);
	if (version > 2)
		return false;

	stream.GetSint32(field_0x2c);
	stream.GetSint32(field_0x30);
	stream.GetFloat32(field_0x34);
	stream.GetFloat32(field_0x38);
	stream.GetFloat32(field_0x3c);
	stream.GetFloat32(field_0x40);
	stream.GetFloat32(field_0x44);
	stream.GetFloat32(field_0x48);
	stream.GetSint32(field_0x4c);
	stream.GetSint32(field_0x50);
	stream.GetSint32(field_0x54);
	stream.GetSint32(field_0x58);
	stream.GetSint32(field_0x5c);
	stream.GetSint32(field_0x60);
	stream.GetFloat32(field_0x64);
	stream.GetFloat32(field_0x68);
	stream.GetFloat32(field_0x6c);
	stream.GetFloat32(field_0x70);
	stream >> rows_0x74;
	stream >> rows_0x80;
	uint32_t rectCount;
	stream.GetUint32(rectCount);
	ResizeVector(rects, rectCount);
	int32_t i;
	for (i = 0; i < rectCount; i++)
		stream >> rects[i];
	stream >> iterator;
	stream.GetSint32(field_0xc8);
	stream.GetSint32(field_0xcc);
	stream.GetFloat32(field_0xd0);
	stream.GetFloat32(field_0xd4);
	stream.GetFloat32(field_0xd8);
	stream >> rows_0xdc;
	stream >> rows_0xe8;
	stream.GetFloat32(field_0xf4);
	stream.GetFloat32(field_0xf8);
	stream.GetFloat32(field_0xfc);
	stream.GetFloat32(field_0x100);
	stream.GetFloat32(field_0x104);
	stream.GetFloat32(field_0x108);
	stream.GetFloat32(field_0x10c);
	stream.GetUint32(field_0x110);
	stream.GetFloat32(field_0x118);
	stream >> vector_0x11c;
	stream.GetFloat32(field_0x124);
	stream >> vector_0x128;
	stream.GetFloat32(field_0x130);
	stream >> vector_0x134;
	stream.GetFloat32(field_0x13c);
	stream >> vector_0x140;
	if (version <= 1)
	{
		// values that older versions saved, read and dropped
		uint32_t count;
		stream.GetUint32(count);
		std::vector<tVectorPair> vectors;
		vectors.resize(count);   // 0x00728AE0
		for (uint32_t k = 0; k < count; k++)
		{
			stream >> vectors[k].first;
			stream >> vectors[k].second;
		}
		std::vector<std::vector<uint8_t> > rows;
		stream >> rows;
		ClearVector(rows);
		stream >> rows;
	}
	stream >> random;
	stream.GetSint32(field_0x160);
	return !stream.GetError();
}
#pragma code_seg()
