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
#include "cIGZString.h"
#include "cISCLua.h"
#include "cISC4AdviceSubject.h"
#include "cISC4Advice.h"
#include "cISC4AdvisorSystem.h"

// ---- game.* Lua extensions at 0x409690-0x40AD10 (w25).
// Stand-in interfaces use offsets only; names from the Mac build / gzcom-dll headers.
struct lua_State_0040A2F0;
extern "C" double atan(double);
#pragma intrinsic(atan)




extern cISC4AdvisorSystem *gAdvisorSystem;   // 0x00B207C0

struct sLuaRef_0040A2F0
{
	cISCLua *p;
	sLuaRef_0040A2F0(lua_State_0040A2F0 *L) : p(0)
	{
		cIGZUnknown *w = ((cIGZUnknown **)L)[-1];
		if (w)
			w->QueryInterface(0xEA10C4A2, (void **)&p);
	}
	~sLuaRef_0040A2F0() { if (p) p->Release(); }
	cISCLua *operator->() const { return p; }
};

#pragma code_seg(".text$0040A2F0")
int __cdecl LUAExtension_building_distance_0040A2F0(lua_State_0040A2F0 *L)
{
    sLuaRef_0040A2F0 lua_0040A2F0(L);
    cISC4Advice *advice = gAdvisorSystem->GetContextAdvice();
    cISC4AdviceSubject *subject = advice->GetEventSubject();
    if (subject && advice->GetEventID() == 0xCA4E8986)
    {
        lua_0040A2F0->PushNumber((double)subject->GetData1());
        return 1;
    }
    lua_0040A2F0->PushNil();
    return 1;
}
#pragma code_seg()






