// flags: o1
#include <map>
#include "gzcom.h"
#include "cRZString.h"

class cIGZFile;

class cRZIniFile_00936B57   // vtable 0x00ACF150
{
public:
	typedef void (__cdecl *EntryCallback)(const cRZString &key, const cRZString &value, void *context);

	virtual ~cRZIniFile_00936B57();
	virtual const cIGZString &GetPath() const;
	virtual void SetPath(const cRZString &path);
	virtual cIGZFile *GetFile() const;
	virtual bool SetFile(cIGZFile *file);
	virtual bool Close();
	virtual bool ReadEntry(const cRZString &section, const cRZString &key, cRZString &value);
	virtual bool ReadNumber(const cRZString &section, const cRZString &key, long &value);
	virtual uint32_t ReadBinaryEntry(const cRZString &section, const cRZString &key, unsigned char **data);                      // +0x24
	virtual uint32_t ReadBinaryEntry(const cRZString &section, const cRZString &key, unsigned char *data, unsigned long size);   // +0x20 (cl puts overloads in reverse order)
	virtual bool WriteEntry(const cRZString &section, const cRZString &key, const cRZString &value);
	virtual bool WriteNumber(const cRZString &section, const cRZString &key, long value);
	virtual bool WriteBinaryEntry(const cRZString &section, const cRZString &key, const unsigned char *data, unsigned long size);
	virtual bool EnumEntries(const cRZString &section, EntryCallback callback, void *context);   // +0x34
};

// (its second interface, at +0x3C, and its members are not used here)
class cHitIniFile_00936B57 : public cRZIniFile_00936B57
{
public:
	bool InitDataSourceCreators();
};

typedef std::map<uint32_t, cRZString> tSectionNameMap_00936B57;
extern tSectionNameMap_00936B57 gSndNames_00936B57;   // 0x00B633A8, filled by 0x009368ED

void __cdecl IniFileCallbackSndDataSourceCreators_00936B57(const cRZString &key, const cRZString &value, void *context);   // 0x009368ED
void __cdecl IniFileCallbackSndDataSourceEntry_00936B57(const cRZString &key, const cRZString &value, void *context);      // 0x009364FA

// Creates the data sources listed in "SndDataSourceCreators", then hands the
// entries of each one's own section to it.
#pragma code_seg(".text$00936B57")
bool cHitIniFile_00936B57::InitDataSourceCreators()
{
	cRZString section("SndDataSourceCreators");
	EnumEntries(section, IniFileCallbackSndDataSourceCreators_00936B57, 0);

	tSectionNameMap_00936B57::iterator it = gSndNames_00936B57.begin();
	tSectionNameMap_00936B57::iterator end = gSndNames_00936B57.end();
	// The first test compares with the map's end as just read (eax), the test
	// at the bottom with the stored copy (ebx). With `it != end` in both
	// places cl joins them into one test at the bottom.
	if (it != gSndNames_00936B57.end())
	{
		for (; it != end; ++it)
			EnumEntries(it->second, IniFileCallbackSndDataSourceEntry_00936B57, reinterpret_cast<void *>(it->first));
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
