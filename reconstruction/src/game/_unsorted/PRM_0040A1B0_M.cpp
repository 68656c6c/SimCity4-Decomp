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
class __declspec(novtable) cIGZUnknownNV_0040A1B0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
};

class __declspec(novtable) cIGZString_0040A1B0 : public cIGZUnknownNV_0040A1B0
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString_0040A1B0 *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString_0040A1B0 &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString_0040A1B0 &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString_0040A1B0 &operator=(const cIGZString_0040A1B0 &other) = 0;
	virtual void Copy(const cIGZString_0040A1B0 &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString_0040A1B0 &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString_0040A1B0 &Append(const cIGZString_0040A1B0 &src) = 0;
	virtual cIGZString_0040A1B0 &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString_0040A1B0 &Insert(uint32_t position, const cIGZString_0040A1B0 &src) = 0;
	virtual cIGZString_0040A1B0 &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString_0040A1B0 &Replace(uint32_t position, const cIGZString_0040A1B0 &src) = 0;
	virtual cIGZString_0040A1B0 &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString_0040A1B0 &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString_0040A1B0 &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual cIGZString_0040A1B0 &Sprintf(const char *format, ...) = 0;
};


// ---- game.* Lua extensions at 0x409690-0x40AD10 (w25).
// Stand-in interfaces use offsets only; names from the Mac build / gzcom-dll headers.
struct lua_State_0040A1B0;
extern "C" double atan(double);
#pragma intrinsic(atan)

class cISCLua_0040A1B0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0;
	virtual int GetTop() = 0;                              // +0x18
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0;
	virtual int Type(int index) = 0;                       // +0x30
	virtual void S13() = 0;
	virtual bool IsNumber(int index) = 0;                  // +0x38
	virtual void S15() = 0; virtual void S16() = 0;
	virtual int S17(int index) = 0;                        // +0x44
	virtual void S18() = 0; virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual double ToNumber(int index) = 0;                // +0x5c
	virtual const char *ToString(int index) = 0;           // +0x60
	virtual void S25() = 0; virtual void S26() = 0;
	virtual int S27(int index) = 0;                        // +0x6c
	virtual class cISC4AdviceSubjectI_0040A1B0 *S28(int index) = 0; // +0x70
	virtual void S29() = 0;
	virtual void PushNil() = 0;                            // +0x78
	virtual void PushNumber(double v) = 0;                 // +0x7c
	virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0;
	virtual void S35() = 0; virtual void S36() = 0; virtual void S37() = 0; virtual void S38() = 0;
	virtual void S39() = 0; virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0;
	virtual void S43() = 0; virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0;
	virtual void S47() = 0; virtual void S48() = 0; virtual void S49() = 0; virtual void S50() = 0;
	virtual void S51() = 0; virtual void S52() = 0; virtual void S53() = 0; virtual void S54() = 0;
	virtual void S55() = 0; virtual void S56() = 0; virtual void S57() = 0; virtual void S58() = 0;
	virtual void S59() = 0; virtual void S60() = 0; virtual void S61() = 0; virtual void S62() = 0;
	virtual void S63() = 0; virtual void S64() = 0; virtual void S65() = 0; virtual void S66() = 0;
	virtual void S67() = 0; virtual void S68() = 0;
	virtual void PushUserData(cIGZUnknown *obj, int tag) = 0;   // +0x114
	virtual void S70() = 0; virtual void S71() = 0; virtual void S72() = 0;
	virtual bool S73(int index) = 0;                       // +0x124
};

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
class cISC4AdvisorI_0040A1B0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0;
	virtual cIGZString_0040A1B0 *GetName() = 0;                     // +0x18
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0;
	virtual void S19() = 0;
	virtual bool RetireAdvice(cISC4AdviceI_0040A1B0 *advice) = 0;   // +0x50
};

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
class cRZRandom_0040A1B0
{
public:
	double RandomDoubleRangeUniform(double lower, double upper);   // 0x00913761
};

class cSC4AdvisorSystemI_0040A1B0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual cISC4AdvisorI_0040A1B0 *GetAdvisor(int id) = 0;         // +0x1C
	virtual void S08() = 0;
	virtual cRZRandom_0040A1B0 *GetRandom() = 0;                    // +0x24
	virtual void S10() = 0; virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0;
	virtual void S14() = 0; virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0;
	virtual void S18() = 0; virtual void S19() = 0;
	virtual cISC4AdviceI_0040A1B0 *GetContextAdvice() = 0;          // +0x50
	virtual void S21() = 0;
	virtual int S22(int index) = 0;                        // +0x58
};
extern cSC4AdvisorSystemI_0040A1B0 *gAdvisorSystem;   // 0x00B207C0

struct sLuaRef_0040A1B0
{
	cISCLua_0040A1B0 *p;
	sLuaRef_0040A1B0(lua_State_0040A1B0 *L) : p(0)
	{
		cIGZUnknown *w = ((cIGZUnknown **)L)[-1];
		if (w)
			w->QueryInterface(0xEA10C4A2, (void **)&p);
	}
	~sLuaRef_0040A1B0() { if (p) p->Release(); }
	cISCLua_0040A1B0 *operator->() const { return p; }
};

#pragma code_seg(".text$0040A1B0")
int __cdecl LUAExtension_building_is_group(lua_State_0040A1B0 *L)
{
    sLuaRef_0040A1B0 lua(L);
    gAdvisorSystem->GetContextAdvice();
    if (lua->GetTop() > 1 && lua->S73(1) && lua->IsNumber(2))
    {
        cISC4AdviceSubjectI_0040A1B0 *subject = lua->S28(1);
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
