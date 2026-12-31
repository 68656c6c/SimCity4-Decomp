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
#include "cIGZCOM.h"
#include "cRZIniFileEntries.h"
#include "cRZIniFileSections.h"
#include "cSndConfig.h"


cIGZCOM *GZCOM();   // 0x0090DDF1

class cIGZService3AF85BB7_00936BCC : public cIGZUnknown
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
	virtual void Slot15(void *object) = 0;   // +0x3C
	virtual void Unused16() = 0;
	virtual void Unused17() = 0;
	virtual void Unused18() = 0;
	virtual void Unused19() = 0;
	virtual void Unused20() = 0;
	virtual void Unused21() = 0;
	virtual void Unused22() = 0;
	virtual void Unused23() = 0;
	virtual void Unused24() = 0;
	virtual void Slot25(cIGZUnknown *object, uint32_t id) = 0;   // +0x64
	virtual void Unused26() = 0;
	virtual void Unused27() = 0;
	virtual bool Slot28(uint32_t id, uint32_t iid, void **outPtr) = 0;   // +0x70
};

typedef cRZSysServPtrGame<cIGZService3AF85BB7_00936BCC, 0x3AF85BB7, 0x1AF85BFB> cSoundCreateServicePtr_00936BCC;

#include <set>
#include <map>
#include "cRZAutoRefCount.h"
#include "cIGZSoundConfig.h"

// ---- the sound system's configuration object (inferred name cSndConfig; created
// by the director 0x9B2D3D2F as class 3D802D67 through 0x00936480) ----
// A settings file (cRZIniFile) plus a second interface at +0x3C (vtable 0x00AD2394,
// reference counted at +0x40) that reads the "Config" section and then the
// "DBSegments" / "ResourceFactories" sections.

typedef std::map<uint32_t, cRZString> tSndEntryMap_00936BCC;
void __cdecl CollectEntry_00936BCC(cRZString *key, cRZString *value, void *context);   // 0x009368C0
void __cdecl SetEntry_00936BCC(cRZString *key, cRZString *value, void *context);       // 0x00936253

// creator handle: cRZAutoRefCount-like, assignment called out of line
struct cSndCreatorRef_00936BCC
{
	cIGZUnknown *p;
	cSndCreatorRef_00936BCC() : p(0) {}
	~cSndCreatorRef_00936BCC() { if (p) p->Release(); }
	cSndCreatorRef_00936BCC &operator=(cIGZUnknown *q);   // 0x0094909A (out of line)
	void **AsPPVoid()
	{
		if (p)
		{
			cIGZUnknown *old = p;
			p = 0;
			old->Release();
		}
		return (void **)&p;
	}
};

#pragma code_seg(".text$00936BCC")
bool cSndConfig::LoadSndCreators()
{
	tSndEntryMap_00936BCC entries;
	cRZString section("SndCreators");
	EnumEntries(section, CollectEntry_00936BCC, &entries);
	tSndEntryMap_00936BCC::iterator end = entries.end();
	for (tSndEntryMap_00936BCC::iterator it = entries.begin(); it != end; ++it)
	{
		uint32_t clsid = it->first;
		cRZString text(it->second, 0, (uint32_t)-1);
		cRZString first(text.SplitToken(","));
		cRZString empty;
		if (!first.Strlen())
			first = text;
		else
			empty = text;
		cSndCreatorRef_00936BCC creator;
		if (GZCOM()->GetClassObject(clsid, 0x3AF9866F, creator.AsPPVoid()) && creator.p)
		{
			cSoundCreateServicePtr_00936BCC service;
			if (service)
			{
				service->Slot15(creator.p);
				if (first.Strlen())
					EnumEntries(first, SetEntry_00936BCC, creator.p);
			}
		}
		creator = 0;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora
