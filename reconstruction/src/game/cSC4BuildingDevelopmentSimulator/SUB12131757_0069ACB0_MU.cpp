#include <map>
#include <set>
#include "cIGZIStream.h"
#include "SC4LoadSave.h"
#include "cSC4BuildingDevelopmentSimulator.h"

typedef std::map<uint32_t, std::set<std::pair<int, int> > > GrowthMarkMap_0069ACB0;
extern GrowthMarkMap_0069ACB0 DAT_00b485e0_0069B0B0;   // mGrowthMarks: the tracts already tried, by developer type

#pragma code_seg(".text$0069ACB0")
bool cSC4BuildingDevelopmentSimulator::Read(cIGZIStream &stream)
{
	bool read = false;
	if (!stream.GetError())
	{
		uint16_t version;
		uint32_t count;
		uint32_t i;
		stream.GetUint16(version);
		if (version != 4)
			return false;
		isLoaded = true;
		SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&buildingMap), false);
		SC4ReadGZSerializable(stream, 0x0797a4e8, reinterpret_cast<void **>(&constructionResources), false);
		stream.GetUint32(count);
		for (i = 0; i < count; i++)
		{
			uint32_t developerType;
			stream.GetUint32(developerType);
			cISC4GrowthDeveloper *developer = 0;
			SC4ReadGZSerializable(stream, 0xe7cdd662, reinterpret_cast<void **>(&developer), false);
			developers[developerType] = developer;
		}
		stream.GetUint32(count);
		for (i = 0; i < count; i++)
		{
			cISC4Occupant *occupant = 0;
			SC4ReadGZSerializable(stream, 0x26bb767e, reinterpret_cast<void **>(&occupant), false);
			specialBuildings.push_back(occupant);
		}
		stream.GetUint32(count);
		for (i = 0; i < count; i++)
		{
			uint32_t developerType;
			uint8_t stage;
			stream.GetUint32(developerType);
			int32_t key = developerType;
			stream.GetUint8(stage);
			highestStages[key] = stage;
		}
		stream.GetUint32(count);
		for (i = 0; i < count; i++)
		{
			uint32_t developerType;
			uint32_t tractCount;
			stream.GetUint32(developerType);
			std::set<std::pair<int, int> > &marks = DAT_00b485e0_0069B0B0[developerType];
			stream.GetUint32(tractCount);
			for (uint32_t j = 0; j < tractCount; j++)
			{
				int32_t tractX, tractZ;
				stream.GetSint32(tractX);
				stream.GetSint32(tractZ);
				marks.insert(std::pair<int, int>(tractX, tractZ));
			}
		}
		stream.GetUint32(count);
		for (i = 0; i < count; i++)
		{
			cISC4GrowthDeveloper *developer = 0;
			GrowthProfile profile;
			uint32_t day;
			SC4ReadGZSerializable(stream, 0xe7cdd662, reinterpret_cast<void **>(&developer), false);
			profile.developer = developer;
			stream.GetSint32(profile.tractX);
			stream.GetSint32(profile.tractZ);
			stream.GetUint8(profile.stage);
			stream.GetUint32(day);
			failedGrowth[profile] = day;
			if (developer)
				developer->Release();
		}
		stream >> cheatIgnorePlumbing;
		stream >> cheatIgnorePower;
		stream >> cheatIgnoreCaps;
		read = !stream.GetError();
	}
	return read;
}
#pragma code_seg()
