#include <list>
#include <map>
#include "cIGZOStream.h"
#include "cSC4AuraSimulator.h"
#include "SC4LoadSave.h"
#include "SC4Point.h"

class cSC4AuraSimulator_0068CC50 : public cSC4AuraSimulator
{
public:
	struct tEntry
	{
		int32_t field_0x00, field_0x04, field_0x08;
	};

	virtual bool Write(cIGZOStream &stream);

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
	char pad_0xd4[0x74];
	SC4Point<int32_t> point_0x148;
	int16_t field_0x150;
	char pad_0x152[0x2];
	SC4Point<int32_t> point_0x154;
	int16_t field_0x15c;
};

#pragma code_seg(".text$0068CC50")
bool cSC4AuraSimulator_0068CC50::Write(cIGZOStream &stream)
{
	stream.SetUint16(9);
	SC4WriteGZSerializable(stream, grid_0x40);
	SC4WriteGZSerializable(stream, grid_0x58);
	SC4WriteGZSerializable(stream, grid_0x54);
	SC4WriteGZSerializable(stream, grid_0x48);
	SC4WriteGZSerializable(stream, grid_0x4c);
	SC4WriteGZSerializable(stream, grid_0x50);
	SC4WriteGZSerializable(stream, grid_0x68);
	stream.SetUint32(grids.size());
	std::map<uint32_t, cIGZUnknown *>::iterator end = grids.end();
	for (std::map<uint32_t, cIGZUnknown *>::iterator it = grids.begin(); it != end; ++it)
	{
		cIGZUnknown *grid = (*it).second;
		stream.SetUint32((*it).first);
		SC4WriteGZSerializable(stream, grid);
	}
	stream.SetSint32(field_0x80);
	stream.SetSint32(field_0x84);
	stream.SetSint32(point_0x148.x);
	stream.SetSint32(point_0x148.y);
	stream.SetSint16(field_0x150);
	stream.SetSint32(point_0x154.x);
	stream.SetSint32(point_0x154.y);
	stream.SetSint16(field_0x15c);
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
