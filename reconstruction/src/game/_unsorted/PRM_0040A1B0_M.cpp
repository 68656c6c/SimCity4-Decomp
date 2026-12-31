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
#include "cRZRandom.h"
#include "cISCLua.h"
#include "cIGZString.h"
#include "cSC4AdvisorSystemI.h"

// ---- game.* Lua extensions at 0x409690-0x40AD10 (w25).
// Stand-in interfaces use offsets only; names from the Mac build / gzcom-dll headers.
struct lua_State_0040A1B0;
extern "C" double atan(double);
#pragma intrinsic(atan)

class cISC4AdviceSubjectI_0040A1B0 : public cIGZUnknown
{
public:
	virtual void S03() = 0;
	virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0; virtual void S07() = 0;
	virtual cIGZUnknown *GetObject() = 0;                  // +0x20
	virtual uint32_t GetData1() = 0;                       // +0x24
	virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0;
	virtual bool Clone(cISC4AdviceSubjectI_0040A1B0 **out) = 0;     // +0x34
};

class cISC4AdviceI_0040A1B0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual int GetAdvisorID() = 0;                        // +0x2C
	virtual void S12() = 0; virtual void S13() = 0;
	virtual bool SetFlags(int flags, bool on) = 0;         // +0x38
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
	virtual void S18() = 0; virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0;
	virtual void S22() = 0; virtual void S23() = 0; virtual void S24() = 0;
	virtual cISC4AdviceSubjectI_0040A1B0 *GetEventSubject() = 0;    // +0x64
	virtual int GetEventID() = 0;                          // +0x68
};

class cISC4AdviceI_0040A1B0;

class cISC4GroupObjectI_0040A1B0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsInGroup(int group) = 0;                 // +0x58
};

extern cSC4AdvisorSystemI *gAdvisorSystem;   // 0x00B207C0

struct sLuaRef_0040A1B0
{
	cISCLua *p;
	sLuaRef_0040A1B0(lua_State_0040A1B0 *L) : p(0)
	{
		cIGZUnknown *w = ((cIGZUnknown **)L)[-1];
		if (w)
			w->QueryInterface(0xEA10C4A2, (void **)&p);
	}
	~sLuaRef_0040A1B0() { if (p) p->Release(); }
	cISCLua *operator->() const { return p; }
};

#pragma code_seg(".text$0040A1B0")
int __cdecl LUAExtension_building_is_group(lua_State_0040A1B0 *L)
{
    sLuaRef_0040A1B0 lua(L);
    gAdvisorSystem->GetContextAdvice();
    if (lua->GetTop() > 1 && lua->IsUserData(1) && lua->IsNumber(2))
    {
        cISC4AdviceSubjectI_0040A1B0 *subject = reinterpret_cast<cISC4AdviceSubjectI_0040A1B0 *>(lua->ToUserTag(1));
        int group = (int)lua->ToNumber(2);
        cRZAutoRefCount<cISC4GroupObjectI_0040A1B0> obj;
        if (subject && subject->GetObject())
        {
            if ((subject->GetObject())->QueryInterface(0x26BB767E, obj.AsPPVoid()) && obj->IsInGroup(group))
            {
                lua->PushNumber(1.0);
                return 1;
            }
        }
    }
    lua->PushNil();
    return 1;
}
#pragma code_seg()
