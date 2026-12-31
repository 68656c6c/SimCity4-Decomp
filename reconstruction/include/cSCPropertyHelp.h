#ifndef SC4_CSCPROPERTYHELP_H
#define SC4_CSCPROPERTYHELP_H

// cSCPropertyHelp: reads and writes one property of a property holder. SC4000/SC4Lib/source/SCProperty.cpp in the Mac builds, which also give the
// names and the parameter types; the overloads marked "by its slot" have no such pairing and take the type of the cIGZVariant slot they call.
#include <vector>
#include "gzcom.h"

struct cGZPersistResourceKey;
struct SC4Percentage;
class cIGZString;
class cISCPropertyHolder;

class cSCPropertyHelp
{
public:
	// False without the property, or when its value does not convert to the type asked for.
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, bool &value);                    // 0x005FD390
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, uint8_t &value);                 // 0x005FD3C0
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, int16_t &value);                 // 0x005FD3F0, by its slot
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, uint16_t &value);                // 0x005FD420, by its slot
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, int32_t &value);                 // 0x005FD450
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, uint32_t &value);                // 0x005FD480
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, int64_t &value);                 // 0x005FD4B0
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, float &value);                   // 0x005FD4F0
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, double &value);                  // 0x005FD530, by its slot
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, cIGZString &value);              // 0x005FD570
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, cGZPersistResourceKey &value);   // 0x005FD5B0
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, SC4Percentage &value);           // 0x005FDAC0

	// The property's array of values; false without the property.
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, std::vector<bool> &values);       // 0x005FF000
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, std::vector<uint32_t> &values);   // 0x005FF510
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, std::vector<uint8_t> &values);    // 0x005FFB40
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, std::vector<int32_t> &values);    // 0x005FFC00
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, std::vector<float> &values);      // 0x005FFCC0
	static bool GetPropertyValue(const cISCPropertyHolder *holder, uint32_t propertyID, std::vector<int64_t> &values);    // 0x005FFD80

	// These add the property when the holder has none.
	static void SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, bool value);   // 0x005FE210
	static void SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, uint8_t value);   // 0x005FE2A0
	static void SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, int32_t value);   // 0x005FE330
	static void SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, uint32_t value);   // 0x005FE3C0
	static void SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, int64_t value);   // 0x005FE450
	static void SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, float value);   // 0x005FE4F0
	static void SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, const cIGZString &value);   // 0x005FE580
	static void SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, const std::vector<uint8_t> &values);   // 0x005FE610
	static void SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, const std::vector<uint32_t> &values);   // 0x005FE6B0
	static void SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, const std::vector<float> &values);   // 0x005FE750
	static void SetPropertyValue(cISCPropertyHolder *holder, uint32_t propertyID, const std::vector<int64_t> &values);   // 0x005FE7F0
};

#endif
