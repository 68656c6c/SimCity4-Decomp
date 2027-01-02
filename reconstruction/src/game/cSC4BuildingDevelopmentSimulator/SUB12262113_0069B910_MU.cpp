#define SC4_MODEL_RZSTRING_INLINE_CTOR
// codegen-only: the shared string model with novtable interface bases; plain form: rel 0.004 (extra interface vtable stores)
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"

#include <vector>
#include <map>
#include <hash_map>
#include <algorithm>
#include "cIGZVariant.h"
#include "cISC4BudgetSimulator.h"
#include "cISCProperty.h"
#include "cISCPropertyHolder.h"
#include "cSC4BuildingDevelopmentSimulator.h"
#include "cSCPropertyHelp.h"

typedef std::map<unsigned long, unsigned short> tCapacityMap_0069B910;

struct tBuildingInfo_0069B910 {
	int purpose;
	int wealth;
	uint16_t capacity;
	uint8_t field_0x0a;
	std::vector<tCapacityMap_0069B910> capacities;
	bool field_0x18;
	uint32_t categoryFlags;
	uint32_t size[3];
	int64_t field_0x30;
	int64_t totalCost;
	tBuildingInfo_0069B910() : purpose(0), wealth(0), capacity(0), field_0x0a(0), field_0x18(false), categoryFlags(0), field_0x30(0), totalCost(0) {
		size[2] = 0; size[1] = 0; size[0] = 0;
	}
};

struct tIdList_0069B910 : std::vector<uint32_t>
{
	tIdList_0069B910() {}
	// codegen-only: noinline. The original calls the copy constructor (0x00462F00) for the map entry and has no
	// destructor test for the empty temporary, so the body was visible but not expanded (as in integrated 0x004A3DB0).
	// This body is not byte-verified: 0x00462F00 is integrated from GM1529_00462F00_MU.cpp.
	__declspec(noinline) tIdList_0069B910(const tIdList_0069B910 &other) : std::vector<uint32_t>(other) {}
};
typedef std::hash_map<uint32_t, tIdList_0069B910> tListMap_0069B910;
typedef std::hash_map<uint32_t, cRZString> tNameMap_0069B910;
typedef std::hash_map<uint32_t, tBuildingInfo_0069B910> tInfoMap_0069B910;

extern cISC4BudgetSimulator *gCostSource_0069B910;
extern tNameMap_0069B910 gBuildingNames;      // mBuildingNameMap
extern tNameMap_0069B910 gExemplarNames;      // mExemplarNameMap
extern tInfoMap_0069B910 gBuildingRecords;             // mBuildingProfileMap
extern tListMap_0069B910 gBuildingFamilyLists;   // mBuildingFamilyMap, name not certain
bool GetLocalizedString_0069B910(cIGZString& out, cISCPropertyHolder* holder, uint32_t propertyID, int flags);

#pragma code_seg(".text$0069B910")
void cSC4BuildingDevelopmentSimulator::LoadBuildingProperties(cISCPropertyHolder *holder, uint32_t buildingType, bool isNew)
{
	tBuildingInfo_0069B910 profile;
	cRZString name;
	cRZString exemplarName;

	const cISCProperty *prop = holder->GetProperty(0x20);
	if (prop)
		prop->GetPropertyValue()->GetValString(exemplarName);
	else
		exemplarName = "Building";

	if (!GetLocalizedString_0069B910(name, holder, 0x8a416a99, 0)) {
		prop = holder->GetProperty(0x899afbad);
		if (prop)
			prop->GetPropertyValue()->GetValString(name);
		else
			name = "Building";
	}

	prop = holder->GetProperty(0x27812832);
	if (prop) {
		uint8_t wealth;
		prop->GetPropertyValue()->GetValUint8(wealth);
		profile.wealth = wealth;
		if (profile.wealth < 0 || profile.wealth >= 4) {
			cRZString msg;
			msg.Sprintf("Building %s has a bad wealth property.", name.ToChar());
			profile.wealth = 0;
		}
	}
	else
		profile.wealth = 0;

	prop = holder->GetProperty(0x27812833);
	if (prop) {
		uint8_t purpose;
		prop->GetPropertyValue()->GetValUint8(purpose);
		profile.purpose = purpose;
	}
	else
		profile.purpose = 0;

	prop = holder->GetProperty(0x27812834);
	if (prop) {
		const cIGZVariant *v = prop->GetPropertyValue();
		uint32_t count = v->GetCount();
		const uint32_t* data = v->RefUint32();
		tCapacityMap_0069B910 capacities;
		for (uint32_t i = 0; i < count; i++) {
			unsigned long key = data[i];
			uint16_t value = (uint16_t)data[++i];
			capacities[key] = value;
		}
		profile.capacities.push_back(capacities);
		profile.capacity = capacities[GetDeveloperType_Static(profile.purpose, profile.wealth)];
	}
	else
		profile.capacity = 0;

	profile.field_0x18 = false;
	prop = holder->GetProperty(0x27812836);
	if (prop)
		profile.field_0x18 = prop->GetPropertyValue()->AsBool();

	prop = holder->GetProperty(0x499afa38);
	if (prop)
		prop->GetPropertyValue()->GetValUint8(profile.field_0x0a);
	else
		profile.field_0x0a = 30;

	SetBuildingCategoryFlags(reinterpret_cast<cISC4BuildingOccupant::BuildingProfile &>(profile), holder);

	prop = holder->GetProperty(0x27812810);
	if (prop) {
		const cIGZVariant *v = prop->GetPropertyValue();
		uint32_t count = v->GetCount();
		const uint32_t *data = reinterpret_cast<const uint32_t *>(v->RefFloat32());
		for (uint32_t i = 0; i < count; i++)
			profile.size[i] = data[i];
	}
	else {
		memset(profile.size, 0, sizeof profile.size);
	}

	if (!cSCPropertyHelp::GetPropertyValue(holder, 0x49cac341, profile.field_0x30))
		profile.field_0x30 = 0;

	profile.totalCost = 0;
	std::vector<cISC4BudgetSimulator::BudgetItem> costs;
	gCostSource_0069B910->GetBudgetItemInfo(holder, costs);
	for (std::vector<cISC4BudgetSimulator::BudgetItem>::iterator it = costs.begin(); it != costs.end(); ++it)
		profile.totalCost += it->cost;

	if (!isNew) {
		{
			tNameMap_0069B910::iterator it = gBuildingNames.find(buildingType);
			if (it != gBuildingNames.end())
				gBuildingNames.erase(it);
		}
		{
			tNameMap_0069B910::iterator it = gExemplarNames.find(buildingType);
			if (it != gExemplarNames.end())
				gExemplarNames.erase(it);
		}
		{
			tInfoMap_0069B910::iterator it = gBuildingRecords.find(buildingType);
			if (it != gBuildingRecords.end())
				gBuildingRecords.erase(it);
		}
		for (tListMap_0069B910::iterator it = gBuildingFamilyLists.begin(); it != gBuildingFamilyLists.end(); ++it) {
			tIdList_0069B910& v = (*it).second;
			std::vector<uint32_t>::iterator f = std::find(v.begin(), v.end(), buildingType);
			if (f != v.end())
				v.erase(f);
		}
	}

	gBuildingNames[buildingType] = name;
	gExemplarNames[buildingType] = exemplarName;
	gBuildingRecords[buildingType] = profile;

	prop = holder->GetProperty(0x27812870);
	if (prop) {
		const cIGZVariant *v = prop->GetPropertyValue();
		uint32_t count = v->GetCount();
		const uint32_t* data = v->RefUint32();
		for (uint32_t i = 0; i < count; i++) {
			uint32_t key = data[i];
			tListMap_0069B910::iterator it = gBuildingFamilyLists.find(key);
			if (it == gBuildingFamilyLists.end()) {
				tListMap_0069B910::value_type entry(key, tIdList_0069B910());	// freed only after the second find
				gBuildingFamilyLists.insert(entry);
				it = gBuildingFamilyLists.find(key);
			}
			tIdList_0069B910& list = it->second;
			if (std::find(list.begin(), list.end(), buildingType) == list.end())
				list.push_back(buildingType);
		}
	}
}
#pragma code_seg()
