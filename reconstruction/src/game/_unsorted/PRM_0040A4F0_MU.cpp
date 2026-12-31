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
#include "cRZRandom.h"
#include "cISCLua.h"
#include "cISC4AdviceSubject.h"
#include "cISC4Advice.h"
#include "cISC4MySim.h"
#include "cISC4Advisor.h"

// ---- game.* Lua extensions at 0x409690-0x40AD10 (w25).
// Stand-in interfaces use offsets only; names from the Mac build / gzcom-dll headers.
struct lua_State_0040A4F0;
extern "C" double atan(double);
#pragma intrinsic(atan)



struct sPct_0040A4F0 { sPct_0040A4F0() {} float v; };   // SC4Percentage (0..1)


class cSC4AdvisorSystemI_0040A4F0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_0040A4F0() = 0; virtual void S06_0040A4F0() = 0;
	virtual cISC4Advisor *GetAdvisor(int id) = 0;         // +0x1C
	virtual void S08() = 0;
	virtual cRZRandom *GetRandom_0040A4F0() = 0;                    // +0x24
	virtual void S10_0040A4F0() = 0; virtual void S11_0040A4F0() = 0; virtual void S12() = 0; virtual void S13_0040A4F0() = 0;
	virtual void S14_0040A4F0() = 0; virtual void S15_0040A4F0() = 0; virtual void S16() = 0; virtual void S17_0040A4F0() = 0;
	virtual void S18() = 0; virtual void S19() = 0;
	virtual cISC4Advice *GetContextAdvice() = 0;          // +0x50
	virtual void S21() = 0;
	virtual int S22(int index) = 0;                        // +0x58
};
extern cSC4AdvisorSystemI_0040A4F0 *gAdvisorSystem_0040A4F0;   // 0x00B207C0

struct sLuaRef_0040A4F0
{
	cISCLua *p;
	sLuaRef_0040A4F0(lua_State_0040A4F0 *L) : p(0)
	{
		cIGZUnknown *w = ((cIGZUnknown **)L)[-1];
		if (w)
			w->QueryInterface(0xEA10C4A2, (void **)&p);
	}
	~sLuaRef_0040A4F0() { if (p) p->Release(); }
	cISCLua *operator->() const { return p; }
};

#pragma code_seg(".text$0040A4F0")
int __cdecl LUAExtension_mysim_closest_special_0040A4F0(lua_State_0040A4F0 *L)
{
    int type;
    sLuaRef_0040A4F0 lua_0040A4F0(L);
    cSC4AdvisorSystemI_0040A4F0 *sys = gAdvisorSystem_0040A4F0;
    cISC4Advisor *advisor = sys->GetAdvisor(sys->GetContextAdvice()->GetAdvisorID());
    cISC4MySim *mysim;
    if (lua_0040A4F0->GetTop() <= 0 || !(lua_0040A4F0->IsNumber(-1)) || !(advisor->QueryInterface(0x0A1DA42F, (void **)&mysim)))
    {
        lua_0040A4F0->PushNil();
        return 1;
    }
    else
    {
        type = (int)lua_0040A4F0->ToNumber(-1);
        lua_0040A4F0->PushNumber((double)(uint32_t)mysim->DistanceToClosestSpecial(type));
        mysim->Release();
    }
    return 1;
}
#pragma code_seg()
