#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
#include "cSC4BuildingDevelopmentSimulator.h"

extern std::hash_map<uint32_t, cGZPersistResourceKey> gBuildingKeys;   // mBuildingExemplarKeyMap
extern cIGZPersistResourceManager *DAT_00b43ca8;

#pragma code_seg(".text$0069D0A0")
bool cSC4BuildingDevelopmentSimulator::AddBuildingData(const cGZPersistResourceKey &key)
{
	bool added = false;
	cISCResExemplar *exemplar;
	if (DAT_00b43ca8->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0)) {
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		uint32_t buildingType = key.instance;
		gBuildingKeys[buildingType] = key;
		LoadBuildingProperties(properties, buildingType, true);
		exemplar->Release();
		added = true;
	}
	return added;
}
#pragma code_seg()
