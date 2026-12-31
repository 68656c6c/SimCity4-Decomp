#ifndef SC4_SC4RENDERPROPERTYDESCRIPTIONS_H
#define SC4_SC4RENDERPROPERTYDESCRIPTIONS_H

#include <string>
#include <vector>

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

extern std::vector<tBoolProperty> gBoolProperties;     // 0x00B4E3A4
extern std::vector<tNumberProperty> gIntProperties;       // 0x00B4E3B0
extern std::vector<tNumberProperty> gFloatProperties;   // 0x00B4E3BC

enum ePropertyTable { kBoolProperties, kIntProperties, kFloatProperties };

template <ePropertyTable kTable, int kId> struct tPropertyDescription
{
	tPropertyDescription();
};

#endif
