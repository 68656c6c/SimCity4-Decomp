#include <list>
#include <map>
#include "cIGZIStream.h"
#include "cISC4SimGrid.h"
#include "cSC4AuraSimulator.h"
#include "SC4LoadSave.h"
#include "SC4Point.h"

inline void ReadPoint_0068E340(cIGZIStream &stream, SC4Point<int32_t> &point)
{
	stream.GetSint32(point.x);
	stream.GetSint32(point.y);
}

class cSC4AuraSimulator_0068E340 : public cSC4AuraSimulator
{
public:
	struct tEntry
	{
		int32_t field_0x00, field_0x04, field_0x08;
	};

	virtual bool Read(cIGZIStream &stream);

private:
	char pad_0x0c[0x34];
	cIGZUnknown *grid_0x40;
	char pad_0x44[0x4];
	cIGZUnknown *grid_0x48;
	cIGZUnknown *grid_0x4c;
	cIGZUnknown *grid_0x50;
	cIGZUnknown *grid_0x54;
	cIGZUnknown *grid_0x58;
	std::map<uint32_t, cIGZUnknown *> grids;   // +0x5c
	cIGZUnknown *grid_0x68;
	char pad_0x6c[0x14];
	int32_t field_0x80;
	int32_t field_0x84;
	char pad_0x88[0x48];
	std::list<tEntry> entries;   // +0xd0
	bool field_0xd4;
	char pad_0xd5[0x73];
	SC4Point<int32_t> point_0x148;
	int16_t field_0x150;
	char pad_0x152[0x2];
	SC4Point<int32_t> point_0x154;
	int16_t field_0x15c;
};

#pragma code_seg(".text$0068E340")
bool cSC4AuraSimulator_0068E340::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version < 8)
		return false;

	SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&grid_0x40), false);
	SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&grid_0x58), false);
	SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&grid_0x54), false);
	SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&grid_0x48), false);
	SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&grid_0x4c), false);
	SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&grid_0x50), false);
	SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&grid_0x68), false);
	if (version < 9)
	{
		cISC4SimGrid<short> *oldGrid;   // the type of its values is a guess, as it is not used
		SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&oldGrid), false);
		oldGrid->Shutdown();
		oldGrid->Release();
		field_0xd4 = true;
	}
	else
	{
		uint32_t gridCount;
		stream.GetUint32(gridCount);
		for (uint32_t i = 0; i < gridCount; ++i)
		{
			uint32_t key;
			cIGZUnknown *grid;
			stream.GetUint32(key);
			SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&grid), false);
			grids[key] = grid;
		}
	}
	stream.GetSint32(field_0x80);
	stream.GetSint32(field_0x84);
	ReadPoint_0068E340(stream, point_0x148);
	stream.GetSint16(field_0x150);
	ReadPoint_0068E340(stream, point_0x154);
	stream.GetSint16(field_0x15c);
	uint32_t entryCount;
	stream.GetUint32(entryCount);
	while (entryCount--)
	{
		tEntry entry;
		stream.GetSint32(entry.field_0x00);
		stream.GetSint32(entry.field_0x04);
		stream.GetSint32(entry.field_0x08);
		entries.push_back(entry);
	}
	return !stream.GetError();
}
#pragma code_seg()
