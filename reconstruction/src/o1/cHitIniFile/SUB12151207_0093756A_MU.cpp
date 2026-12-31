// flags: o1
// The sound system's configuration object (inferred name cSndConfig): see below.
#include <string.h>
#include <stdio.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "models/RZSysServPtr.h"
#include "cSndConfig.h"


unsigned long RZStringToULong_0093756A(const char *text);   // 0x0090FE93

#include <set>
#include <map>
#include "cRZAutoRefCount.h"

// ---- the sound system's configuration object (inferred name cSndConfig; created
// by the director 0x9B2D3D2F as class 3D802D67 through 0x00936480) ----
// A settings file (cRZIniFile) plus a second interface at +0x3C (vtable 0x00AD2394,
// reference counted at +0x40) that reads the "Config" section and then the
// "DBSegments" / "ResourceFactories" sections.

typedef std::map<uint32_t, cRZString> tSndEntryMap_0093756A;
void __cdecl CollectEntry_0093756A(cRZString *key, cRZString *value, void *context);   // 0x009368C0

class cIGZSndDataSourceFinder_0093756A : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void SetDefault2DClassId(uint32_t id) = 0;   // +0x20
	virtual void Unused09() = 0;
	virtual void SetDefault3DClassId(uint32_t id) = 0;   // +0x28
};
class cIGZSndFileSourceRegistry_0093756A : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual void Unused09() = 0;
	virtual void Unused10() = 0;
	virtual void Unused11() = 0;
	virtual void Unused12() = 0;
	virtual void Unused13() = 0;
	virtual void Unused14() = 0;
	virtual void Unused15() = 0;
	virtual void Unused16() = 0;
	virtual void Unused17() = 0;
	virtual void Unused18() = 0;
	virtual void Unused19() = 0;
	virtual void Unused20() = 0;
	virtual void Unused21() = 0;
	virtual void Unused22() = 0;
	virtual void AddDefaultSource(const cRZString &extension, uint32_t classId_0093756A) = 0;   // +0x5C
};
typedef cRZSysServPtrGame<cIGZSndDataSourceFinder_0093756A, 1, 1> cSndFinderPtr_0093756A;       // ctor 0x004EDFD0
typedef cRZSysServPtrGame<cIGZSndFileSourceRegistry_0093756A, 2, 2> cSndFileRegPtr_0093756A;   // ctor 0x004302E0

#pragma code_seg(".text$0093756A")
bool cSndConfig::EnumDefaultEntries()
{
	cSndFinderPtr_0093756A finder;
	if (finder)
	{
		cRZString section("Config");
		cRZString key("DefaultSndDataSourcePlayer2DClassId");
		cRZString value;
		if (ReadEntry(section, key, value))
		{
			uint32_t id = RZStringToULong_0093756A(value.ToChar());
			finder->SetDefault2DClassId(id);
		}
		key = cRZString("DefaultSndDataSourcePlayer3DClassId");
		if (ReadEntry(section, key, value))
		{
			uint32_t id = RZStringToULong_0093756A(value.ToChar());
			finder->SetDefault3DClassId(id);
		}
	}
	cSndFileRegPtr_0093756A registry;
	if (registry)
	{
		tSndEntryMap_0093756A entries;
		cRZString section("SndFileDefaultDataSourceClassIds");
		EnumEntries(section, CollectEntry_0093756A, &entries);
		for (tSndEntryMap_0093756A::iterator it = entries.begin(); it != entries.end(); ++it)
		{
			cRZString extension(it->second, 0, (uint32_t)-1);
			cRZString classId_0093756A(extension.SplitToken(","), 0, (uint32_t)-1);
			uint32_t id = RZStringToULong_0093756A(classId_0093756A.ToChar());
			registry->AddDefaultSource(extension, id);
		}
	}
	LoadPackedDbSegments();
	InitDBSegments();
	LoadTrackDataBlocks();
	LoadHitManTypeGroups();
	LoadSndDataSourceCreators();
	LoadSndCreators();
	return LoadResourceFactories();
}
#pragma code_seg()
// submitted: noratheexplora
