// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cGZPersistResourceKey.h"
#include "cSLString.h"
#include "cSC4Advice.h"
#include "cISC4AdvisorSystem.h"
#include "cISCLua.h"


extern "C" void __cdecl RZStringSprintf(cRZString *string, const char *format, ...);   // 0x0090F574

// the advisor system singleton (cISC4AdvisorSystem, global at 0x00B207C0)

// effects manager singleton (global at 0x00B43DC4), only the used slots
class cSC4EffectsMgrI : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0;
	virtual void S27() = 0; virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0;
	virtual void S31() = 0; virtual void S32() = 0; virtual void S33() = 0; virtual void S34() = 0;
	virtual void S35() = 0; virtual void S36() = 0; virtual void S37() = 0; virtual void S38() = 0;
	virtual void S39() = 0; virtual void S40() = 0; virtual void S41() = 0; virtual void S42() = 0;
	virtual void S43() = 0; virtual void S44() = 0; virtual void S45() = 0; virtual void S46() = 0;
	virtual void S47(int32_t id) = 0; virtual void S48(int32_t id) = 0; virtual void S49() = 0; virtual void S50() = 0;
	virtual void S51() = 0; virtual void S52() = 0; virtual void S53() = 0; virtual void S54() = 0;
	virtual void S55() = 0; virtual void S56() = 0; virtual void S57() = 0; virtual void S58() = 0;
	virtual void S59() = 0; virtual void S60() = 0; virtual void S61() = 0; virtual void S62() = 0;
	virtual void S63() = 0; virtual void S64() = 0; virtual void S65() = 0; virtual void S66() = 0;
	virtual void S67() = 0; virtual void S68() = 0; virtual void S69() = 0; virtual void S70() = 0;
	virtual void S71() = 0; virtual void S72() = 0; virtual void S73() = 0; virtual void S74() = 0;
	virtual void S75() = 0; virtual void S76() = 0; virtual void S77() = 0; virtual void S78() = 0;
	virtual void S79() = 0; virtual void S80() = 0; virtual void S81() = 0; virtual void S82() = 0;
	virtual void S83() = 0; virtual void S84() = 0; virtual void S85() = 0; virtual void S86() = 0;
	virtual void S87() = 0; virtual void S88() = 0; virtual void S89() = 0; virtual void S90() = 0;
	virtual void S91() = 0; virtual void S92() = 0; virtual void S93() = 0; virtual void S94() = 0;
	virtual void S95() = 0; virtual void S96() = 0; virtual void S97() = 0; virtual void S98() = 0;
	virtual void S99() = 0; virtual void S100() = 0; virtual void S101() = 0; virtual void S102() = 0;
	virtual void S103() = 0; virtual void S104() = 0; virtual void S105() = 0; virtual void S106() = 0;
	virtual void S107() = 0; virtual void S108() = 0; virtual void S109() = 0; virtual void S110() = 0;
	virtual void S111() = 0; virtual void S112() = 0; virtual void S113() = 0; virtual void S114() = 0;
	virtual void S115() = 0; virtual void S116() = 0; virtual void S117() = 0; virtual void S118() = 0;
	virtual void S119() = 0; virtual void S120() = 0; virtual void S121() = 0; virtual void S122() = 0;
	virtual void S123() = 0; virtual void S124() = 0; virtual void S125() = 0; virtual void S126() = 0;
	virtual void S127() = 0; virtual void S128() = 0; virtual void S129() = 0; virtual void S130() = 0;
	virtual void S131() = 0; virtual void S132() = 0; virtual void S133() = 0; virtual void S134() = 0;
	virtual void S135() = 0; virtual void S136() = 0; virtual void S137() = 0; virtual void S138() = 0;
	virtual void S139() = 0; virtual void S140() = 0; virtual void S141() = 0; virtual void S142() = 0;
	virtual void S143() = 0; virtual void S144() = 0; virtual void S145() = 0; virtual void S146() = 0;
	virtual void S147() = 0; virtual void S148() = 0; virtual void S149() = 0; virtual void S150() = 0;
};

extern cISC4AdvisorSystem *gAdvisorSystem;   // 0x00B207C0
extern cSC4EffectsMgrI *gEffectsMgr;         // 0x00B43DC4
void __cdecl WriteSubject(cIGZOStream *out, cISC4AdviceSubject *subject);        // 0x005D99A0
// gAdviceCounter: 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)


#pragma code_seg(".text$00407A90")
uint32_t cSC4Advice::GetGZCLSID()
{
	return 0x8A09F5F4;
}

#pragma code_seg(".text$00407AA0")
int32_t cSC4Advice::GetMood() const
{
	return mMood;
}

#pragma code_seg(".text$00407AB0")
int32_t cSC4Advice::GetPriority() const
{
	return mPriority;
}

#pragma code_seg(".text$00407AC0")
int32_t cSC4Advice::GetAdvisorID() const
{
	return mAdvisorID;
}

#pragma code_seg(".text$00407AD0")
void cSC4Advice::SetAdvisorID(int32_t id)
{
	mAdvisorID = id;
}

#pragma code_seg(".text$00407AE0")
bool cSC4Advice::SetFlags(int32_t flags, bool on)
{
	bool wasCurrent = ((uint32_t)mFlags >> 1) & 1;
	if (on)
	{
		mFlags |= flags;
		if (flags & 2)
		{
			if (CheckFlags(0x10))
				refresh_text();
			if (!wasCurrent)
				NotifyGlobalEffectTriggerChanged();
		}
	}
	else
	{
		mFlags &= ~flags;
		if (flags & 2)
		{
			SetFlags(0x10, true);
			if (wasCurrent)
				NotifyGlobalEffectTriggerChanged();
		}
	}
	if (flags & 0x200)
		SetFlags(0x10, true);
	return true;
}

#pragma code_seg(".text$00407B70")
bool cSC4Advice::CheckFlags(int32_t flags) const
{
	return (mFlags & flags) == flags;
}

#pragma code_seg(".text$00407B90")
bool cSC4Advice::IsCurrent()
{
	return CheckFlags(2);
}

#pragma code_seg(".text$00407BA0")
int32_t cSC4Advice::GetFrequencyInDays() const
{
	return mFrequency;
}

#pragma code_seg(".text$00407BB0")
cIGZString *cSC4Advice::GetTextMessage() const
{
	return const_cast<cADVString *>(&mMessage);
}

#pragma code_seg(".text$00407BC0")
bool cSC4Advice::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 0x8A09F5F5:
		*outPtr = this;
		AddRef();
		return true;
	case 0xE4FDA3D4:
		*outPtr = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	}
	return cRZUnknown::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$00407C20")
int32_t cSC4Advice::GetCommandID()
{
	return mCommandID;
}

#pragma code_seg(".text$00407C30")
bool cSC4Advice::UpdateText()
{
	return refresh_text();
}

#pragma code_seg(".text$00407D70")
int32_t cSC4Advice::GetTextTitleGUID() const
{
	cGZPersistResourceKey key;
	mTitle.GetKey(key);
	return key.instance;
}

#pragma code_seg(".text$00407DA0")
int32_t cSC4Advice::GetTextMessageGUID() const
{
	cGZPersistResourceKey key;
	mMessage.GetKey(key);
	return key.instance;
}

#pragma code_seg(".text$00407DD0")
bool cSC4Advice::SetEventSubject(cISC4AdviceSubject *subject)
{
	SetFlags(0x10, true);
	mSubject = subject;
	return true;
}

#pragma code_seg(".text$00407E90")
bool cSC4Advice::Shutdown()
{
	if (mLuaRef != -2 && gAdvisorSystem)
	{
		cISCLua *lua = gAdvisorSystem->GetScriptingContext();
		if (lua)
			lua->Unref(mLuaRef);
		mLuaRef = -2;
	}
	return true;
}

#pragma code_seg(".text$00407ED0")
bool cSC4Advice::DoLink(const cIGZString &name)
{
	if (!CheckFlags(8) && CheckFlags(2))
	{
		cISC4AdvisorSystem *sys = gAdvisorSystem;
		sys->PushContextAdvice(const_cast<cSC4Advice *>(this));
		cISCLua *lua = sys->GetScriptingContext();
		const char *text = name.ToChar();
		lua->DoBuffer(text, strlen(text), text);
		sys->PopContextAdvice();
	}
	return true;
}

#pragma code_seg(".text$00407F40")
void cSC4Advice::NotifyGlobalEffectTriggerChanged()
{
	if (!mEffects.empty())
	{
		cSC4EffectsMgrI *mgr = gEffectsMgr;
		if (mgr)
		{
			bool current = CheckFlags(2);
			for (std::list<int>::iterator it = mEffects.begin(); it != mEffects.end(); ++it)
			{
				if (current)
					mgr->S47(*it);
				else
					mgr->S48(*it);
			}
		}
	}
}

#pragma code_seg(".text$00408090")
bool cSC4Advice::Write(cIGZOStream &out)
{
	out.SetUint16(4);
	out.SetSint32(m88);
	out.SetSint32(mGUID);
	out.SetSint32(mFlags);
	out.SetSint32(mAdvisorID);
	out.SetSint32(mPriority);
	out.SetSint32(mFrequency);
	out.SetSint32(mTimeOut);
	out.SetSint32(mMood);
	out.SetSint32(mEffects.size());
	for (std::list<int>::iterator it = mEffects.begin(); it != mEffects.end(); )
		out.SetSint32(*it++);
	WriteSubject(&out, mSubject);
	return !out.GetError();
}

#pragma code_seg(".text$00408970")
bool cSC4Advice::GetTrigger() const
{
	if (CheckFlags(0x400))
		return true;
	bool r = get_raw_trigger();
	if (r)
		r = !CheckFlags(0x80);
	return r;
}

#pragma code_seg(".text$00408750")
cSC4Advice::~cSC4Advice()
{
}

#pragma code_seg(".text$00408A50")
cSC4Advice *CreateAdvice()
{
	return new cSC4Advice;
}

#pragma code_seg(".text$00408800")
bool cSC4Advice::get_raw_trigger() const
{
	cISC4AdvisorSystem *sys = gAdvisorSystem;
	sys->PushContextAdvice(const_cast<cSC4Advice *>(this));
	bool result = false;
	cISCLua *lua = sys->GetScriptingContext();
	if (mLuaRef != -2)
	{
		lua->GetRef(mLuaRef);
		if (lua->IsFunction(-1) && lua->CallProtected(0, 1) == 0)
		{
			if (lua->IsBoolean(-1))
			{
				result = lua->ToBoolean(-1);
			}
			else if (lua->IsNumber(-1))
			{
				result = lua->ToNumber(-1) != 0.0;
			}
			lua->Pop(1);
		}
		else
		{
			cRZString msg;
			RZStringSprintf(&msg, "cSC4Advice::GetTrigger() -- error while executing a trigger script.\n Script GUID %0X.", mGUID);
		}
	}
	sys->PopContextAdvice();
	return result;
}

#pragma code_seg()
