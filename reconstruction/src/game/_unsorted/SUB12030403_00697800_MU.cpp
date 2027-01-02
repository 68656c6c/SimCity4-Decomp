#include <map>
#include <set>
#include "cIGZOStream.h"
#include "cISC4Demand.h"
#include "cISC4Occupant.h"
#include "SC4LoadSave.h"
#include "cSC4BuildingDevelopmentSimulator.h"

typedef std::map<uint32_t, std::set<std::pair<int, int> > > GrowthMarkMap_00697800;
extern GrowthMarkMap_00697800 DAT_00b485e0_0069B0B0;   // mGrowthMarks: the tracts already tried, by developer type

#pragma code_seg(".text$00697800")
bool cSC4BuildingDevelopmentSimulator::Write(cIGZOStream &stream)
{
	bool written = false;
	if (!stream.GetError())
	{
		stream.SetUint16(4);
		SC4WriteGZSerializable(stream, buildingMap);
		SC4WriteGZSerializable(stream, constructionResources);
		stream.SetUint32(developers.size());
		for (tDeveloperMap::iterator it = developers.begin(); it != developers.end(); ++it)
		{
			cISC4GrowthDeveloper *developer = it->second;
			stream.SetUint32(it->first);
			SC4WriteGZSerializable(stream, developer);
		}
		stream.SetUint32(specialBuildings.size());
		for (tOccupantList::iterator it = specialBuildings.begin(); it != specialBuildings.end(); ++it)
			SC4WriteGZSerializable(stream, *it);
		stream.SetUint32(highestStages.size());
		for (std::map<int32_t, uint8_t>::iterator it = highestStages.begin(); it != highestStages.end(); ++it)
		{
			uint8_t stage = it->second;
			stream.SetUint32(it->first);
			stream.SetUint8(stage);
		}
		stream.SetUint32(DAT_00b485e0_0069B0B0.size());
		for (GrowthMarkMap_00697800::iterator it = DAT_00b485e0_0069B0B0.begin(); it != DAT_00b485e0_0069B0B0.end(); ++it)
		{
			stream.SetUint32(it->first);
			stream.SetUint32(it->second.size());
			for (std::set<std::pair<int, int> >::iterator tract = it->second.begin(); tract != it->second.end(); ++tract)
			{
				int z = tract->second;
				stream.SetSint32(tract->first);
				stream.SetSint32(z);
			}
		}
		stream.SetUint32(failedGrowth.size());
		for (std::hash_map<GrowthProfile, uint32_t, GrowthProfileHashFunction>::const_iterator it = failedGrowth.begin(); it != failedGrowth.end(); ++it)
		{
			uint32_t day = it->second;
			SC4WriteGZSerializable(stream, it->first.developer);
			stream.SetSint32(it->first.tractX);
			stream.SetSint32(it->first.tractZ);
			stream.SetUint8(it->first.stage);
			stream.SetUint32(day);
		}
		stream << cheatIgnorePlumbing;
		stream << cheatIgnorePower;
		stream << cheatIgnoreCaps;
		written = !stream.GetError();
	}
	return written;
}
#pragma code_seg()
