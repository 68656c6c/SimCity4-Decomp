// cSC4LotConfiguration, 0x00478AC0: writes the lot configuration into a property holder. It is the counterpart of the matched
// Load (0x00479F70) and is called by Save (0x00479580); the property ids are those of Load, the function name is that of the Mac build.
// The library copies of 0x00461A10 and 0x004618E0 that the STLport 4.6.0 headers emit differ from the game (201 against 200 and 285 against 259 bytes);
// the first one also in the matched 0x008E1F00.
#include "cISCPropertyHolder.h"
#include "cSC4LotConfiguration.h"

// cSCPropertyHelp: each one adds the property when the holder does not have it yet, then sets its value
void SetPropertyUint8_00478AC0(cISCPropertyHolder *holder, uint32_t property, uint8_t value);                             // 0x005FE2A0
void SetPropertyUint32_00478AC0(cISCPropertyHolder *holder, uint32_t property, uint32_t value);                           // 0x005FE3C0
void SetPropertyFloat_00478AC0(cISCPropertyHolder *holder, uint32_t property, float value);                               // 0x005FE4F0
void SetPropertyString_00478AC0(cISCPropertyHolder *holder, uint32_t property, const cIGZString &value);                  // 0x005FE580
void SetPropertyUint8Array_00478AC0(cISCPropertyHolder *holder, uint32_t property, const std::vector<signed char> &values);   // 0x005FE610
void SetPropertyUint32Array_00478AC0(cISCPropertyHolder *holder, uint32_t property, const std::vector<uint32_t> &values); // 0x005FE6B0

// The elements are signed char, as in the matched 0x0060E810, which passes the same kind of vector to 0x005FE610: the growth function
// 0x00461A10 fills with a byte loop (0x00461A88); with unsigned char the call lists differ (rel 0.382).
// The game's STL takes resize's fill value by reference (as in the matched 0x0052B200 and 0x00484850); this build's STLport takes it by
// value, which puts the byte temporaries of this function at another offset (12 instructions differ).
class cByteVector_00478AC0 : public std::vector<signed char>
{
public:
	void resize(size_type count) { resize(count, value_type()); }
	void resize(size_type count, const value_type &value)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
};

#pragma code_seg(".text$00478AC0")
bool cSC4LotConfiguration::SaveToPropertyHolder(cISCPropertyHolder *holder)
{
	if (holder)
	{
		cByteVector_00478AC0 bytes;
		std::vector<uint32_t> values;
		uint32_t i, count;   // one pair for all loops: the stack slots are the only reason
		holder->RemoveAllProperties(false);
		SetPropertyUint32_00478AC0(holder, 0x10, 0x10);
		SetPropertyString_00478AC0(holder, 0x20, name);
		SetPropertyUint8_00478AC0(holder, 0x88edc789, 2);
		bytes.resize(2);
		bytes[0] = width;
		bytes[1] = depth;
		SetPropertyUint8Array_00478AC0(holder, 0x88edc790, bytes);
		if (!familyIDs.empty())
			SetPropertyUint32Array_00478AC0(holder, 0x88edc791, familyIDs);
		SetPropertyFloat_00478AC0(holder, 0x88edc792, maximumSlopeBeforeFoundation);
		SetPropertyFloat_00478AC0(holder, 0xe99b068c, maximumSlope);
		SetPropertyFloat_00478AC0(holder, 0x699b08a4, minimumSlope);
		SetPropertyUint8_00478AC0(holder, 0x27812837, growthStage);
		if (compatibleWithWater)
			SetPropertyUint8_00478AC0(holder, 0x89136440, compatibleWithWater);
		if (!zoneTypes.empty())
		{
			bytes.clear();
			for (i = 0, count = zoneTypes.size(); i < count; ++i)
			{
				if (zoneTypes[i])
					bytes.push_back(i);
			}
			SetPropertyUint8Array_00478AC0(holder, 0x88edc793, bytes);
		}
		if (!wealthTypes.empty())
		{
			bytes.clear();
			for (i = 0, count = wealthTypes.size(); i < count; ++i)
			{
				if (wealthTypes[i])
					bytes.push_back(i);
			}
			SetPropertyUint8Array_00478AC0(holder, 0x88edc795, bytes);
		}
		if (!purposeTypes.empty())
		{
			bytes.clear();
			for (i = 0, count = purposeTypes.size(); i < count; ++i)
			{
				if (purposeTypes[i])
					bytes.push_back(i);
			}
			SetPropertyUint8Array_00478AC0(holder, 0x88edc796, bytes);
		}
		if (doConstruction)
			SetPropertyUint8_00478AC0(holder, 0xe99b068d, doConstruction);
		for (i = 0, count = objects.size(); i < count; ++i)
		{
			if (objects[i].type == 3)
			{
				if (objects[i].id)
				{
					SetPropertyUint32_00478AC0(holder, 0x88fcd877, objects[i].id);
					break;
				}
				if (!objects[i].parameters.empty())
				{
					SetPropertyUint32_00478AC0(holder, 0x88fcd877, objects[i].parameters[0]);
					break;
				}
			}
		}
		if (!retainingWallIDs.empty())
			SetPropertyUint32Array_00478AC0(holder, 0x88edc798, retainingWallIDs);
		if (!fenceIDs.empty())
		{
			values.clear();
			values.push_back(fenceIDs.size());
			for (i = 0, count = fenceIDs.size(); i < count; ++i)
				values.push_back(fenceIDs[i]);
			values.push_back(fenceSegments.size());
			for (i = 0, count = fenceSegments.size(); i < count; ++i)
			{
				values.push_back(fenceSegments[i].left);
				values.push_back(fenceSegments[i].top);
				values.push_back(fenceSegments[i].right);
				values.push_back(fenceSegments[i].bottom);
			}
			SetPropertyUint32Array_00478AC0(holder, 0x88edc797, values);
		}
		SetPropertyUint8_00478AC0(holder, 0x4a4a88f0, requiredRoads);
		ConvertObjectArrayToProperties(holder, &objects);
		return true;
	}
	return false;
}
#pragma code_seg()
