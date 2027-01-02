#ifndef SC4_SC4RENDERPROPERTYDESCRIPTIONS_H
#define SC4_SC4RENDERPROPERTYDESCRIPTIONS_H

#include <string>
#include <vector>
#include "gzcom.h"

// The descriptions of the render properties (kForceNoAlphaBlend, kViewOffsetY ...). cSC4RenderProperties
// constructs one empty object per property; its constructor adds a row to the table of its type, and
// cSC4RenderProperties (0x007E3650) takes the three tables over. The names are ours.
struct tBoolProperty
{
	int id;
	std::string name;
	std::string shortName;
	bool value, field_0x1d, field_0x1e;
};
// whole numbers and fractions share the row type: the original has one copy of its vector functions
union uPropertyNumber
{
	int integer;
	float real;
};
struct tNumberProperty
{
	int id;
	std::string name;
	std::string shortName;
	uPropertyNumber value, field_0x20, field_0x24;
};

// The properties as the game uses them (vtable 0x00ABB6C0, constructor 0x007E3650). An id is the index in the vector of its type. The object
// of the game is at 0x00B43CC4.
class cSC4RenderProperties
{
public:
	virtual bool QueryInterface(uint32_t iid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
	virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();

	char pad_0x04[0x0c - 0x04];                    // the base cRZUnknown
	std::vector<tBoolProperty> boolProperties;     // +0x0C
	std::vector<tNumberProperty> intProperties;    // +0x18
	std::vector<tNumberProperty> floatProperties;  // +0x24
};

extern std::vector<tBoolProperty> gBoolProperties;     // 0x00B4E3A4
extern std::vector<tNumberProperty> gIntProperties;       // 0x00B4E3B0
extern std::vector<tNumberProperty> gFloatProperties;   // 0x00B4E3BC

enum ePropertyTable { kBoolProperties, kIntProperties, kFloatProperties };

template <ePropertyTable kTable, int kId> struct tPropertyDescription
{
	tPropertyDescription();
};

#endif
