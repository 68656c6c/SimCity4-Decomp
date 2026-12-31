#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include <vector>
#include <algorithm>
#include <hash_map>
#include "cIGZVariant.h"
#include "cRZString.h"
typedef unsigned int uint32_t;
#include "gzcom.h"

class cISCProperty_004A3DB0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10_004A3DB0();
	virtual cIGZVariant *GetPropertyValue();        // +0x14
};

class cISCPropertyHolder_004A3DB0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20_004A3DB0();
	virtual cISCProperty_004A3DB0 *GetProperty(uint32_t id); // +0x24
};

bool GetPropertyValue(cISCPropertyHolder_004A3DB0 *properties, uint32_t id, uint32_t &value);   // 0x005FD480
bool GetPropertyValue(cISCPropertyHolder_004A3DB0 *properties, uint32_t id, bool &value);       // 0x005FD3C0

struct cPropProperties_004A3DB0
{
	uint32_t type;      // +0x00
	float size[3];      // +0x04
	uint32_t m10;       // +0x10 property 0x49a1e05a
	bool m14;           // +0x14 property 0xe9a316eb
	uint32_t m18;       // +0x18 property 0x8aa864d5
};

typedef std::hash_map<uint32_t, cPropProperties_004A3DB0> PropertiesMap_004A3DB0;
struct cPropIdList_004A3DB0 : std::vector<uint32_t>
{
	cPropIdList_004A3DB0() {}
	// codegen-only: noinline. The original calls the copy constructor (0x00462F00) for the map entry and has no
	// destructor test for the empty temporary, so the body was visible but not expanded; plain form: rel 0.179.
	// This body is not byte-verified: 0x00462F00 is integrated from GM1529_00462F00_MU.cpp.
	__declspec(noinline) cPropIdList_004A3DB0(const cPropIdList_004A3DB0 &src) : std::vector<uint32_t>(src) {}
};
typedef std::hash_map<uint32_t, cPropIdList_004A3DB0> FamilyMap_004A3DB0;
extern PropertiesMap_004A3DB0 gPropProperties_004A3DB0;   // 0x00B2179C
extern FamilyMap_004A3DB0 gPropFamilies_004A3DB0;         // 0x00B21774

#pragma code_seg(".text$004A3DB0")
void __stdcall LoadPropProperties_004A3DB0(cISCPropertyHolder_004A3DB0 *properties, uint32_t propId, bool isNew)
{
	cPropProperties_004A3DB0 info;
	cISCProperty_004A3DB0 *sizeProperty = properties->GetProperty(0x27812810);
	if (sizeProperty)
	{
		cIGZVariant *value = sizeProperty->GetPropertyValue();
		uint32_t count = value->GetCount();
		const float *size = value->RefFloat32();
		for (uint32_t i = 0; i < count; i++)
			info.size[i] = size[i];
	}
	else
	{
		memset(info.size, 0, sizeof(info.size));
	}

	info.type = 0x2977aa47;
	GetPropertyValue(properties, 0xa977a86b, info.type);
	info.m10 = 0;
	GetPropertyValue(properties, 0x49a1e05a, info.m10);
	info.m14 = false;
	GetPropertyValue(properties, 0xe9a316eb, info.m14);
	info.m18 = 0;
	GetPropertyValue(properties, 0x8aa864d5, info.m18);

	cRZString name;
	cISCProperty_004A3DB0 *nameProperty = properties->GetProperty(0x20);
	if (nameProperty)
		nameProperty->GetPropertyValue()->GetValString(name);

	if (!isNew)
	{
		PropertiesMap_004A3DB0::iterator old = gPropProperties_004A3DB0.find(propId);
		if (old != gPropProperties_004A3DB0.end())
			gPropProperties_004A3DB0.erase(old);

		for (FamilyMap_004A3DB0::iterator it = gPropFamilies_004A3DB0.begin(); it != gPropFamilies_004A3DB0.end(); ++it)
		{
			std::vector<uint32_t> &members = it->second;
			std::vector<uint32_t>::iterator member = std::find(members.begin(), members.end(), propId);
			if (member != members.end())
				members.erase(member);
		}
	}

	gPropProperties_004A3DB0[propId] = info;

	cISCProperty_004A3DB0 *familyProperty = properties->GetProperty(0x27812870);
	if (familyProperty)
	{
		cIGZVariant *value = familyProperty->GetPropertyValue();
		uint32_t count = value->GetCount();
		const uint32_t *families = value->RefUint32();
		for (uint32_t i = 0; i < count; i++)
		{
			uint32_t family = families[i];
			FamilyMap_004A3DB0::iterator it = gPropFamilies_004A3DB0.find(family);
			if (it == gPropFamilies_004A3DB0.end())
			{
				FamilyMap_004A3DB0::value_type entry(family, cPropIdList_004A3DB0());
				gPropFamilies_004A3DB0.insert(entry);
				it = gPropFamilies_004A3DB0.find(family);
			}
			std::vector<uint32_t> &members = it->second;
			if (std::find(members.begin(), members.end(), propId) == members.end())
				members.push_back(propId);
		}
	}
}
#pragma code_seg()
