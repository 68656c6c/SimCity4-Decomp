// cSC4LotConfiguration::ConvertPropertiesToObjectArray (name of the Mac build): reads the objects of a lot from the properties
// 0x88edc900 to 0x88edcdff, one array of numbers for each object.
#include <vector>
#include "cIGZCOM.h"

class cISCPropertyHolder;

// The binary copies the numbers with a loop, not with memmove (0x00479EA0).
namespace _STL {
template <> struct _OKToMemCpy<unsigned long, unsigned long> {
	typedef __false_type _Type;
	static _Type _Ret() { return _Type(); }
};
}

// The maximum corner comes first. The default constructor sets all four fields, also in the copy constructor (seen in 0x004788D0).
struct cSC4LotRect_00479D10
{
	float maximumX, maximumZ;
	float minimumX, minimumZ;
	cSC4LotRect_00479D10() : maximumX(0.0f), maximumZ(0.0f), minimumX(0.0f), minimumZ(0.0f) {}
	cSC4LotRect_00479D10(const cSC4LotRect_00479D10 &other) : maximumX(0.0f), maximumZ(0.0f), minimumX(0.0f), minimumZ(0.0f)
	{
		maximumX = other.maximumX;
		maximumZ = other.maximumZ;
		minimumX = other.minimumX;
		minimumZ = other.minimumZ;
	}
	cSC4LotRect_00479D10 &operator=(const cSC4LotRect_00479D10 &other)
	{
		maximumX = other.maximumX;
		maximumZ = other.maximumZ;
		minimumX = other.minimumX;
		minimumZ = other.minimumZ;
		return *this;
	}
};

struct cSC4LotConfigurationObject_00479D10
{
	uint8_t type;
	uint8_t levelOfDetail;
	uint8_t orientation;
	uint8_t orientationSign;       // the top bit of the orientation property
	float x;                       // +0x04
	float y;
	float z;
	cSC4LotRect_00479D10 bounds;   // +0x10
	uint32_t field_0x20;
	uint32_t id;                   // +0x24
	std::vector<unsigned long> values;  // +0x28
	// the copy constructor (0x004788D0) is the one the compiler writes
};

class cSC4LotConfiguration_00479D10
{
public:
	static void ConvertPropertiesToObjectArray(cISCPropertyHolder *properties, std::vector<cSC4LotConfigurationObject_00479D10> *objects,
		uint8_t version, uint8_t detail);
};

cIGZCOM *GZCOM();              // 0x0090DDF1
bool GetPropertyValues(cISCPropertyHolder *properties, uint32_t id, std::vector<unsigned long> &values);   // 0x005FF510
extern uint32_t DAT_00b2166c;   // last object id handed out

// Property values are 16.16 fixed point.
inline float FixedToFloat(int value)
{
	double result = value;
	result *= 1.52587890625e-05;   // 1 / 65536
	return (float)result;
}

#pragma code_seg(".text$00479D10")
void cSC4LotConfiguration_00479D10::ConvertPropertiesToObjectArray(cISCPropertyHolder *properties,
	std::vector<cSC4LotConfigurationObject_00479D10> *objects, uint8_t version, uint8_t detail)
{
	uint32_t minimumDetail = (uint32_t)detail << 4;
	objects->clear();
	std::vector<unsigned long> data;
	bool needsId = version < 2;
	for (uint32_t property = 0x88edc900; property < 0x88edce00; ++property)
	{
		if (!GetPropertyValues(properties, property, data))
			break;
		if (data.size() >= 10)
		{
			cSC4LotConfigurationObject_00479D10 object;
			object.type = (uint8_t)data[0];
			object.levelOfDetail = (uint8_t)data[1];
			object.orientation = (uint8_t)data[2];
			object.orientationSign = (uint8_t)((data[2] >> 31) & 1);
			object.x = FixedToFloat(data[3]);
			object.y = FixedToFloat(data[4]);
			object.z = FixedToFloat(data[5]);
			object.bounds.minimumX = FixedToFloat(data[6]);
			object.bounds.minimumZ = FixedToFloat(data[7]);
			object.bounds.maximumX = FixedToFloat(data[8]);
			object.bounds.maximumZ = FixedToFloat(data[9]);
			object.field_0x20 = data[10];
			uint32_t valuesStart;
			if (needsId)
			{
				valuesStart = 11;
				if (DAT_00b2166c == 0)
					GZCOM()->CreateGuid(&DAT_00b2166c);
				object.id = ++DAT_00b2166c;
			}
			else
			{
				object.id = data[11];
				valuesStart = 12;
			}
			object.values.resize(data.size() - valuesStart);
			std::copy(data.begin() + valuesStart, data.end(), object.values.begin());
			if (!object.type || (uint32_t)(object.levelOfDetail & 0x30) < minimumDetail)
				objects->push_back(object);
		}
	}
}
#pragma code_seg()
