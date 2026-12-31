// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cIGZIStream.h"
#include "cIGZMessageTarget2.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cIGZString.h"
#include "cISC4Advice.h"
#include "cSLString.h"

// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived_0040F3A0 from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)


// ---- cSC4Advisor (Mac: cSC4Advisor, 0x40D380-0x411000) and its derived_0040F3A0 class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget2 (0xA81184), members from +0x14.
#include <map>
#include <list>
#include "cISCLua.h"
#include "cISC4AdvisorSystem.h"
#include "cSC4Advisor.h"

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)

class cGZMessage;

// the entries of the current-advice list (16 bytes)

extern cISC4AdvisorSystem *gAdvisorSystemX;   // 0x00B207C0
extern const char *gHeadTableName;             // 0x00B07C98

// Table reader (Mac-less; names inferred): +0 lua stack top, +4 stack index, +8 Lua wrapper,
// +0xC valid flag, +0x10 a cRZString holding the last string read.
struct sLuaStr_0040F3A0
{
	const void *vptr;
	std::string str;
	uint32_t refCount;
};

class cLuaTableReader_0040F3A0
{
public:
	cLuaTableReader_0040F3A0(cISCLua *lua, const char *globalName, int index);   // 0x004084E0
	__forceinline ~cLuaTableReader_0040F3A0() {}
	int GetInt(int index);                    // 0x0040D330
	int mTop;
	int mTable;
	cISCLua *mLua;
	bool mValid;
	sLuaStr_0040F3A0 mString;
};

#pragma code_seg(".text$0040F3A0")
int32_t cSC4Advisor::GetHeadAnimID(int32_t index)
{
	std::vector<int32_t> &heads = mHeadGender ? mMaleHeads : mFemaleHeads;
	if (mHeadIndex >= 0 && (uint32_t)mHeadIndex < heads.size())
	{
		cISCLua *lua = gAdvisorSystemX->GetScriptingContext();
		cLuaTableReader_0040F3A0 reader(lua, gHeadTableName, heads[mHeadIndex]);
		if (reader.mValid)
		{
			int value = reader.GetInt(index);
			reader.mLua->SetTop(reader.mTop);
			return value;
		}
	}
	return 0;
}




#pragma code_seg()
