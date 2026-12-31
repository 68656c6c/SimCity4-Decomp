// flags: o1
// Near misses of dec/w10_config.cpp (this file repeats that file, then adds four functions that differ).
#include <string.h>
#include <stdio.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "models/RZSysServPtr.h"
#include "cSndConfig.h"


unsigned long RZStringToULong_00936707(const char *text);   // 0x0090FE93

class cIGZServiceBB1BD9A8_00936707 : public cIGZUnknown
{
public:
	virtual void Unused03() = 0;
	virtual void Unused04() = 0;
	virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual void Unused07() = 0;
	virtual void Unused08() = 0;
	virtual bool Slot9_00936707(const cIGZString &path) = 0;   // +0x24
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
	virtual void Unused23() = 0;
	virtual void Unused24() = 0;
	virtual void Unused25() = 0;
	virtual void Unused26() = 0;
	virtual void Unused27() = 0;
	virtual void Unused28() = 0;
	virtual void Unused29() = 0;
	virtual void Unused30() = 0;
	virtual void Unused31() = 0;
	virtual void Unused32() = 0;
	virtual void Unused33() = 0;
	virtual void Unused34() = 0;
	virtual void Unused35() = 0;
	virtual void Unused36() = 0;
	virtual void Unused37() = 0;
	virtual void Unused38() = 0;
	virtual void Unused39() = 0;
	virtual void Unused40() = 0;
	virtual void Unused41() = 0;
	virtual void Unused42() = 0;
	virtual void Slot43_00936707(uint32_t id, void *object) = 0;   // +0xAC
	virtual bool Slot44(uint32_t id, uint32_t iid, void **outPtr) = 0;   // +0xB0
	virtual void Unused45() = 0;
	virtual void Slot46(uint32_t id, uint32_t value) = 0;   // +0xB8
};

typedef cRZSysServPtrGame<cIGZServiceBB1BD9A8_00936707, 0xBB1BD9A8, 0x1B2CE671> cSoundLogServicePtr_00936707;

#include <set>
#include <map>
#include "cRZAutoRefCount.h"

// ---- the sound system's configuration object (inferred name cSndConfig; created
// by the director 0x9B2D3D2F as class 3D802D67 through 0x00936480) ----
// A settings file (cRZIniFile) plus a second interface at +0x3C (vtable 0x00AD2394,
// reference counted at +0x40) that reads the "Config" section and then the
// "DBSegments" / "ResourceFactories" sections.

// (the game's copy of this template function, 0x00408AE0, is used, not a new one)
namespace std {
template <> string operator+<char, char_traits<char>, allocator<char> >(const string &, const string &);
}

class cISndTarget_00936707
{
public:
	virtual void Unused00();
	virtual void Unused01_00936707();
	virtual void Unused02_00936707();
	virtual void Slot3(uint32_t value, cRZString &text) = 0;
};

class cISndGroup_00936707 : public cIGZUnknown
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
	virtual cISndTarget_00936707 *Slot12() = 0;
};

#pragma code_seg(".text$00936707")
bool cSndConfig::AddGroupEntry(uint32_t id, cRZString &text)
{
	cSoundLogServicePtr_00936707 service;
	if (service)
	{
	cRZAutoRefCount<cISndGroup_00936707> group;
	if (!service->Slot44(id, 0x856C8CF7, group.AsPPVoid()))
		return false;
	cISndTarget_00936707 *target = group->Slot12();
	if (!target)
		return false;
	cRZString first(text.SplitToken(","), 0, (uint32_t)-1);
	while (first.Strlen())
	{
		cRZString item(first.SplitToken(":"), 0, (uint32_t)-1);
		uint32_t value = RZStringToULong_00936707(item.ToChar());
		target->Slot3(value, first);
		first = text.SplitToken(",");
		service->Slot46(value, id);
	}
	cRZString last(text.SplitToken(":"), 0, (uint32_t)-1);
	uint32_t value = RZStringToULong_00936707(last.ToChar());
	target->Slot3(value, text);
	service->Slot46(value, id);
	return true;
	}
	return false;
}





#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
// submitted: e7-a; model claude-fable-5-2
