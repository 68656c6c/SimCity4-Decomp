#include <map>
#include <set>
#include <vector>
#include <hash_map>
#include <hash_set>
#include "cRZAutoRefCount.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cIGZVariant.h"
#include "cISC4City.h"
#include "cISC4LotConfiguration.h"
#include "cISC4LotConfigurationManager.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cISCResExemplar.h"
#include "cS3DVector3.h"
#include "cSC4BuildingDevelopmentSimulator.h"
#include "cSC4LotConfigurationObject.h"

typedef std::hash_map<uint32_t, cISC4LotConfiguration *> LotMap;
extern cISC4LotConfigurationManager *gLotConfigurationManager;                  // 0xB43D18
extern cIGZPersistResourceManager *gResourceManager;  // 0xB43CA8
extern cISC4City *gCity;                              // 0xB43CEC

// Properties of one building type, the map value of 0xB48584; the implicit copy constructor is 0x4D1230.
struct sBuildingRecord
{
	int purpose;                            // +0x00
	int wealth;                             // +0x04
	uint16_t capacity;                      // +0x08
	bool field_0x0a;
	std::vector<std::set<uint32_t> > sets;  // +0x0c, really maps from developer type to capacity, 0x0069B910
	bool field_0x18;
	int field_0x1c;
	float field_0x20[3];                    // +0x20
	__int64 field_0x30, field_0x38;
	sBuildingRecord() : purpose(0), wealth(0), capacity(0), field_0x0a(false), field_0x18(false), field_0x1c(0), field_0x30(0), field_0x38(0)
	{
		field_0x20[0] = field_0x20[1] = field_0x20[2] = 0.0f;
	}
};
typedef std::hash_map<uint32_t, sBuildingRecord> BuildingRecordMap;
typedef std::hash_map<uint32_t, cGZPersistResourceKey> BuildingKeyMap;   // building ID to exemplar key
typedef std::pair<int, uint8_t> ZonePurposeKey;
extern BuildingKeyMap gBuildingKeys;                                             // 0xB48548
extern BuildingRecordMap gBuildingRecords;                                       // 0xB48584
extern std::hash_map<uint32_t, std::vector<uint32_t> > gBuildingFamilies;        // 0xB48598
extern std::map<ZonePurposeKey, float> gMaxCapacities;                           // 0xB485AC

// The game's own copies of the bucket vector's functions (0x0045D4F0, 0x004FBA20) are bound to an allocator of its own, as in 0x00709BA0.
template <class T> struct cBuildingSetAllocator : std::allocator<T>
{
	template <class U> struct rebind { typedef cBuildingSetAllocator<U> other; };
	cBuildingSetAllocator() {}
	template <class U> cBuildingSetAllocator(const cBuildingSetAllocator<U> &) {}
};
typedef std::hash_set<uint32_t, std::hash<uint32_t>, std::equal_to<uint32_t>, cBuildingSetAllocator<uint32_t> > cBuildingSet;

#pragma code_seg(".text$0069C370")
// For every lot configuration and building that fits on it: the largest capacity per cell of each zone type and each purpose and wealth, as in GetBuildingMapKey().
void cSC4BuildingDevelopmentSimulator::CalculateMaxCapacity()
{
	LotMap &lots = *static_cast<LotMap *>(gLotConfigurationManager->GetLotConfigurationMap());
	cIGZPersistResourceManager *resourceManager = gResourceManager;
	cISC4City *city = gCity;
	for (LotMap::const_iterator lotIt = lots.begin(); lotIt != lots.end(); ++lotIt)
	{
		cISC4LotConfiguration *lot = lotIt->second;
		uint32_t sizeX, sizeZ;
		lot->GetSize(sizeX, sizeZ);
		int area = sizeX * sizeZ;
		float lotWidth = city->CellWidthX() * sizeX;
		float lotDepth = city->CellWidthZ() * sizeZ;
		cSC4LotConfigurationObject *configuration = lot->GetPrimaryBuildingConfigurationObject();
		if (configuration)
		{
			for (std::vector<uint32_t>::iterator idIt = configuration->parameters.begin(); idIt != configuration->parameters.end(); ++idIt)
			{
				uint32_t id = *idIt;
				cBuildingSet buildings;
				std::hash_map<uint32_t, std::vector<uint32_t> >::iterator family = gBuildingFamilies.find(id);
				if (family != gBuildingFamilies.end())
				{
					const std::vector<uint32_t> &members = family->second;
					int count = members.size();
					for (int i = 0; i < count; ++i)
						buildings.insert(members[i]);
				}
				else if (gBuildingKeys.find(id) != gBuildingKeys.end())
				{
					buildings.insert(id);
				}
				for (cBuildingSet::iterator building = buildings.begin(); building != buildings.end(); ++building)
				{
					uint32_t buildingID = *building;
					const cGZPersistResourceKey &key = gBuildingKeys[buildingID];
					cRZAutoRefCount<cISCResExemplar> exemplar;
					bool fits = true;
					if (resourceManager->GetResource(key, 0xa52160f5, exemplar.AsPPVoid(), 0, 0))
					{
						cISCProperty *property = exemplar->AsISCPropertyHolder()->GetProperty(0x27812810);
						const cS3DVector3 *size = reinterpret_cast<const cS3DVector3 *>(property->GetPropertyValue()->RefFloat32());
						const cSC4LotConfigurationObject *position = lot->GetPrimaryBuildingConfigurationObject();
						float left, top, right, bottom;
						switch (position->orientation)
						{
							case 1:
							case 3:
								left = position->x - size->z * 0.5f;
								right = position->x + size->z * 0.5f;
								top = position->z - size->x * 0.5f;
								bottom = position->z + size->x * 0.5f;
								break;
							default:
								left = position->x - size->x * 0.5f;
								right = position->x + size->x * 0.5f;
								top = position->z - size->z * 0.5f;
								bottom = position->z + size->z * 0.5f;
								break;
						}
						left += 0.001f;
						right -= 0.001f;
						top += 0.001f;
						bottom -= 0.001f;
						fits = left >= 0.0f && right <= lotWidth && top >= 0.0f && bottom <= lotDepth;
					}
					if (fits)
					{
						sBuildingRecord &profile = gBuildingRecords[buildingID];
						if (profile.purpose != 0)
						{
							// The brackets round the divisor matter: with them cl loads both integers (fild, fild, fdivp) as the original
							// does, without them it emits fidiv. Found by trial.
							float capacity = (float)profile.capacity / ((float)area) + 0.5f;
							if (capacity < 1.0f && profile.capacity > 0)
								capacity = 1.0f;
							for (int zone = 0; zone < 16; ++zone)
							{
								if (lot->IsCompatibleWithZoneType(zone))
								{
									int buildingMapKey = profile.purpose * 4 + profile.wealth + 1;
									ZonePurposeKey zoneKey(zone, buildingMapKey);
									if (gMaxCapacities.find(zoneKey) == gMaxCapacities.end() || gMaxCapacities[zoneKey] < capacity)
										gMaxCapacities[zoneKey] = capacity;
								}
							}
						}
					}
				}
			}
		}
	}
}
#pragma code_seg()
