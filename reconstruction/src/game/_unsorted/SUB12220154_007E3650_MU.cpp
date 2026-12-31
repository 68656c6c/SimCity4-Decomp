// cSC4RenderProperties_007E3650::cSC4RenderProperties_007E3650 (007E3650)
#include <algorithm>
#include <ctype.h>
#include <string>
#include <vector>
#include "cRZUnknown.h"
#include "SC4RenderPropertyDescriptions.h"

// vtable 0x00ABB660, 18 slots that are all 0x005D4A10. Declared without "= 0": the pure-call
// handler of the build is a different function.
class cISC4RenderProperties_007E3650
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
};

class cRenderPropertyDescriptions_007E3650   // one byte per property description
{
public:
	cRenderPropertyDescriptions_007E3650();                       // 0x007E3210
	char pad_0x00[0x50];
};

// collects the upper-case letters of the name in lower case
void MakeShortName_007E3650(const std::string &name, std::string &shortName);   // 0x007DDF80

class cSC4RenderProperties_007E3650 : public cISC4RenderProperties_007E3650, public cRZUnknown
{
public:
	cSC4RenderProperties_007E3650();
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
	virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();

	std::vector<tBoolProperty> boolProperties;           // +0x0c
	std::vector<tNumberProperty> intProperties;          // +0x18
	std::vector<tNumberProperty> floatProperties;        // +0x24
};
#pragma code_seg(".text$007E3650")
cSC4RenderProperties_007E3650::cSC4RenderProperties_007E3650()
{
	cRenderPropertyDescriptions_007E3650 descriptions;

	boolProperties.resize(gBoolProperties.size());
	std::copy(gBoolProperties.begin(), gBoolProperties.end(), boolProperties.begin());
	gBoolProperties.clear();
	intProperties.resize(gIntProperties.size());
	std::copy(gIntProperties.begin(), gIntProperties.end(), intProperties.begin());
	gIntProperties.clear();
	floatProperties.resize(gFloatProperties.size());
	std::copy(gFloatProperties.begin(), gFloatProperties.end(), floatProperties.begin());
	gFloatProperties.clear();

	uint32_t i;
	for (i = 0; i < boolProperties.size(); ++i)
	{
		std::string &name = boolProperties[i].name;
		name.erase(0, 1);
		MakeShortName_007E3650(name, boolProperties[i].shortName);
		std::transform(name.begin(), name.end(), name.begin(), tolower);
	}
	for (i = 0; i < intProperties.size(); ++i)
	{
		std::string &name = intProperties[i].name;
		name.erase(0, 1);
		MakeShortName_007E3650(name, intProperties[i].shortName);
		std::transform(name.begin(), name.end(), name.begin(), tolower);
	}
	for (i = 0; i < floatProperties.size(); ++i)
	{
		std::string &name = floatProperties[i].name;
		name.erase(0, 1);
		MakeShortName_007E3650(name, floatProperties[i].shortName);
		std::transform(name.begin(), name.end(), name.begin(), tolower);
	}
}
#pragma code_seg()
