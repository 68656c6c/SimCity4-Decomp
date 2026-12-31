#include <string>
#include <map>
#include "gzcom.h"

#include <vector>
#include <stdio.h>
#include "cIGZVariant.h"
#include "cRZString.h"
#pragma function(sprintf)

struct sResourceKey_00680320 { uint32_t type, group, instance; sResourceKey_00680320() : type(0), group(0), instance(0) {} };

class cIGZPersistDBSerialRecord_00680320
{
public:
	virtual void vfn_0x00_00680320(); virtual void vfn_0x04_00680320(); virtual void vfn_0x08_00680320(); virtual void vfn_0x0c_00680320(); virtual void vfn_0x10_00680320(); virtual void vfn_0x14_00680320(); virtual void vfn_0x18_00680320(); virtual void vfn_0x1c_00680320(); virtual void vfn_0x20_00680320(); virtual void vfn_0x24_00680320(); virtual void vfn_0x28_00680320(); virtual void vfn_0x2c_00680320(); virtual void vfn_0x30_00680320(); virtual void vfn_0x34_00680320(); virtual void vfn_0x38_00680320(); virtual void vfn_0x3c_00680320(); virtual void vfn_0x40_00680320(); virtual void vfn_0x44_00680320(); virtual void vfn_0x48_00680320(); virtual void vfn_0x4c_00680320(); virtual void vfn_0x50_00680320(); virtual void vfn_0x54_00680320(); virtual void vfn_0x58_00680320(); virtual void vfn_0x5c_00680320(); virtual void vfn_0x60_00680320(); virtual void vfn_0x64_00680320(); virtual void vfn_0x68_00680320(); virtual void vfn_0x6c_00680320();
	virtual bool SetFieldVoid_00680320(const void *data, uint32_t size); // +0x70
	virtual bool SetFieldBool_00680320(bool value);                      // +0x74
	virtual void vfn_0x78_00680320(); virtual void vfn_0x7c_00680320(); virtual void vfn_0x80_00680320(); virtual void vfn_0x84_00680320(); virtual void vfn_0x88_00680320(); virtual void vfn_0x8c_00680320(); virtual void vfn_0x90_00680320();
	virtual bool SetFieldUint32_00680320(uint32_t value);                // +0x94
	virtual void vfn_0x98_00680320(); virtual void vfn_0x9c_00680320(); virtual void vfn_0xa0_00680320(); virtual void vfn_0xa4_00680320(); virtual void vfn_0xa8_00680320(); virtual void vfn_0xac_00680320(); virtual void vfn_0xb0_00680320(); virtual void vfn_0xb4_00680320(); virtual void vfn_0xb8_00680320(); virtual void vfn_0xbc_00680320(); virtual void vfn_0xc0_00680320();
	virtual bool SetFieldResKey_00680320(const sResourceKey_00680320 &key);          // +0xc4
	virtual bool SetFieldVariant_00680320(cIGZVariant *value);           // +0xc8
};
class cIGZPersistResource_00680320 { public: virtual void vfn_0x00_00680320(); virtual void vfn_0x04_00680320(); virtual void vfn_0x08_00680320(); virtual void vfn_0x0c_00680320(); virtual void vfn_0x10_00680320(); virtual uint32_t GetType_00680320(); };   // +0x14
class cSCResExemplarCohortFactory_00680320
{
public:
	void *vtable;
	char pad_0x04[0xc];                                         // TODO(layout)
	bool textMode;                                              // +0x10
	bool namesLoaded;                                           // +0x11
	bool GetPropertyReadableName(uint32_t id, cRZString *name); // 0x00680320
	bool SerialWrite_00680320(cIGZPersistResource_00680320 &resource, cIGZPersistDBSerialRecord_00680320 &record);
};
bool RZSplitString_00680320(const char *text, uint32_t length, char separator, cRZString *fields, uint32_t *count);   // 0x00910BD3
class cRZIniFile_00680320
{
public:
	cRZIniFile_00680320(const cRZString &path);                          // 0x0091CEE3
	~cRZIniFile_00680320();                                              // 0x0091CDE3
	bool EnumEntries(const cRZString &section, void (*callback)(cRZString *, cRZString *, void *), void *context);   // 0x0091D91C
	char pad_0x00[0x3c];                                        // TODO(layout)
};
extern cRZString gCohortPropertyIniPath_00680320;                        // 0x00B47AA0
extern std::map<uint32_t, cRZString> gCohortPropertyNames_00680320;      // 0x00B47AB4, property id -> "name,..."
void CohortPropertyNameCallback_00680320(cRZString *key, cRZString *value, void *context);   // 0x0067FE00
static const char kBinaryExemplarTag[8] = { 'E', 'Q', 'Z', 'B', '1', '#', '#', '#' };   // 0xAAF390, no terminator

#pragma code_seg(".text$00680320")
bool cSCResExemplarCohortFactory_00680320::GetPropertyReadableName(uint32_t id, cRZString *name)
{
	if (!namesLoaded && !gCohortPropertyIniPath_00680320.empty())
	{
		cRZIniFile_00680320 ini_00680320(gCohortPropertyIniPath_00680320);
		ini_00680320.EnumEntries(cRZString("Properties"), CohortPropertyNameCallback_00680320, this);
		namesLoaded = true;
	}
	std::map<uint32_t, cRZString>::iterator it = gCohortPropertyNames_00680320.find(id);
	if (it != gCohortPropertyNames_00680320.end())
	{
		cRZString fields[6];
		uint32_t count = 6;
		RZSplitString_00680320((*it).second.data(), (*it).second.size(), ',', fields, &count);
		if (count >= 5)
		{
			*name = fields[4];
			return true;
		}
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
