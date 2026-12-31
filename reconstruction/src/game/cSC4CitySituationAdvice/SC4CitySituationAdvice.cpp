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
#include "cRZString.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cISC4AdviceSubject.h"
#include "cISC4Automaton.h"
#include "cISCLua.h"
#include "cSLString.h"

class cISC4Advice;

// gAdviceCounter: 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)
struct sTextKey
{
	int32_t a, b, c;
	sTextKey() : a(0), b(0), c(0) {}
};

// interface cISC4Advice (0x8A09F5F5), method order as in the vtable at 0x00A808B8
class cISC4Advice : public cIGZUnknown
{
public:
	virtual bool Init(int32_t id) = 0;
	virtual bool Shutdown() = 0;
	virtual bool Clone(cISC4Advice **out) = 0;
	virtual int32_t GetMood() = 0;
	virtual int32_t GetPriority() = 0;
	virtual bool GetTrigger() = 0;
	virtual cIGZString *GetTriggerString() = 0;
	virtual int32_t GetGUID() = 0;
	virtual int32_t GetAdvisorID() = 0;
	virtual int32_t SetAdvisorID(int32_t id) = 0;
	virtual int32_t GetSessionID() = 0;
	virtual bool SetFlags(int32_t flags, bool on) = 0;
	virtual bool CheckFlags(int32_t flags) = 0;
	virtual int32_t GetFrequencyInDays() = 0;
	virtual int32_t GetTimeOutInDays() = 0;
	virtual cIGZString *GetTextTitle() = 0;
	virtual int32_t GetTextTitleGUID() = 0;
	virtual cIGZString *GetTextMessage() = 0;
	virtual int32_t GetTextMessageGUID() = 0;
	virtual bool DoLink(const cIGZString &name) = 0;
	virtual void NotifyGlobalEffectTriggerChanged() = 0;
	virtual bool SetEventSubject(cISC4AdviceSubject *subject) = 0;
	virtual cISC4AdviceSubject *GetEventSubject() = 0;
	virtual int32_t GetEventID() = 0;
	virtual int32_t GetCommandID() = 0;
	virtual bool UpdateText() = 0;
};

class cSC4Advice : public cISC4Advice, public cRZUnknown, public cIGZSerializable
{
public:
	cSC4Advice();                    // 0x004085D0
	virtual ~cSC4Advice();           // 0x00408750

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool Clone(cISC4Advice **out);
	virtual int32_t GetMood();
	virtual int32_t GetPriority();
	virtual bool GetTrigger();
	virtual cIGZString *GetTriggerString();
	virtual int32_t GetGUID();
	virtual int32_t GetAdvisorID();
	virtual int32_t SetAdvisorID(int32_t id);
	virtual int32_t GetSessionID();
	virtual bool SetFlags(int32_t flags, bool on);
	virtual bool CheckFlags(int32_t flags);
	virtual int32_t GetFrequencyInDays();
	virtual int32_t GetTimeOutInDays();
	virtual cIGZString *GetTextTitle();
	virtual int32_t GetTextTitleGUID();
	virtual cIGZString *GetTextMessage();
	virtual int32_t GetTextMessageGUID();
	virtual bool DoLink(const cIGZString &name);
	virtual void NotifyGlobalEffectTriggerChanged();
	virtual bool SetEventSubject(cISC4AdviceSubject *subject);
	virtual cISC4AdviceSubject *GetEventSubject();
	virtual int32_t GetEventID();
	virtual int32_t GetCommandID();
	virtual bool UpdateText();
	virtual bool IsCurrent();
	virtual bool refresh_text();

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	bool get_raw_trigger();          // 0x00408800

protected:
	std::vector<int> m10;
	cRZString m1c;
	cSLString mTitle;                 // +0x30
	cSLString mMessage;               // +0x50
	int32_t mFlags;                  // +0x70
	int32_t mAdvisorID;              // +0x74
	int32_t mPriority;               // +0x78
	int32_t mFrequency;              // +0x7C
	int32_t mTimeOut;                // +0x80
	int32_t mMood;                   // +0x84
	int32_t m88;
	int32_t mGUID;                   // +0x8C
	cRZString mTrigger;              // +0x90
	bool mA4;
	int32_t mEventID;                // +0xA8
	cRZAutoRefCount<cISC4AdviceSubject> mSubject;   // +0xAC
	int32_t mSessionID;              // +0xB0
	int32_t mCommandID;              // +0xB4
	int32_t mLuaRef;                 // +0xB8
	std::list<int> mEffects;         // +0xBC
};

// ---- cSC4CitySituationAdvice (clsid 0x8BE3753B, interface 0x6BEB1E8A): a cSC4Advice
// (at +4) whose parameters are read from a Lua table (Mac: cSC4CitySituationAdvice).
// Vtable 0x00A845B8 (interface order below), sub-vtable 0x00A84508.
struct sRect16 { int16_t left, top, right, bottom; };

class cISC4Occupant
{
public:
	virtual void S0() = 0; virtual void S1() = 0; virtual void S2() = 0; virtual void S3() = 0;
	virtual void S4() = 0; virtual void S5() = 0; virtual void S6() = 0; virtual void S7() = 0;
	virtual void S8() = 0; virtual void S9() = 0; virtual void S10() = 0; virtual void S11() = 0;
	virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0;
	virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual bool HasGroup(uint32_t group) = 0;   // +0x58
};

union sSituationFlags
{
	uint32_t all;
	sSituationFlags() : all(0) {}
	struct { unsigned b0 : 1, b1 : 1, b2 : 1, b3 : 1; } bits;
};

struct sPercent { float v; sPercent() {} };

class __declspec(novtable) cISC4CitySituationAdvice : public cIGZUnknown
{
public:
	virtual cISC4Advice *AsAdvice() = 0;
	virtual uint32_t GetSuccessCondition() = 0;
	virtual bool GetSuccessConditionText(cIGZString &text) = 0;
	virtual float GetTimeLimit() = 0;
	virtual float GetSuccessDistance() = 0;
	virtual float GetMinTargetDistance() = 0;
	virtual float GetMaxTargetDistance() = 0;
	virtual float GetSuccessTimeout() = 0;
	virtual float GetDelayAfterDisabled() = 0;
	virtual std::vector<uint32_t> *GetAutomataGroups() = 0;
	virtual std::vector<uint32_t> *GetTargetGroups() = 0;
	virtual uint32_t GetSituationFlags() = 0;
	virtual bool CheckSituationFlag(uint32_t flags) = 0;
	virtual std::vector<uint32_t> *GetTargetSequence() = 0;
	virtual bool HasTargetSequence() = 0;
	virtual std::vector<uint32_t> *GetEvadeList() = 0;
	virtual bool HasEvadeList() = 0;
	virtual float GetEvadeDistance() = 0;
	virtual float GetEvadeTimeout() = 0;
	virtual cIGZString *GetSuccessText() = 0;
	virtual cIGZString *GetFailureText() = 0;
	virtual cIGZString *GetProgressText(uint16_t unknown) = 0;
	virtual uint32_t GetSituationImageId() = 0;
	virtual uint32_t GetSuccessImageId() = 0;
	virtual uint32_t GetSuccessMood() = 0;
	virtual uint32_t GetFailureImageId() = 0;
	virtual uint32_t GetFailureMood() = 0;
	virtual int32_t GetScriptTableRef() = 0;
	virtual uint32_t GetEvilTwinGuid() = 0;
	virtual uint32_t GetRewardGuid() = 0;
	virtual cIGZString *GetRewardProgressText() = 0;
	virtual cIGZString *GetRewardUnlockedText() = 0;
	virtual uint32_t GetRewardUnlockedImageId() = 0;
	virtual uint32_t GetCoverageType() = 0;
	virtual uint32_t GetCoverageZone() = 0;
	virtual uint32_t GetCoverageOccupantGroup() = 0;
	virtual uint32_t GetCoverageNetworkType() = 0;
	virtual sRect16 *GetCoverageRect() = 0;
	virtual std::list<uint32_t> *GetCellCoverageList() = 0;
	virtual uint32_t GetCoverageCellsMin() = 0;
	virtual uint32_t GetCoverageCellsMax() = 0;
	virtual uint32_t GetCoverageSuccessCount() = 0;
	virtual sPercent GetCoverageSuccessPct() = 0;
	virtual bool GetSuccessAura(float &radius, float &magnitude) = 0;
	virtual bool GetSuccessEffectName(cRZString &text) = 0;
	virtual bool GetSuccessMoney(int64_t &value) = 0;
	virtual bool GetFailureAura(float &radius, float &magnitude) = 0;
	virtual bool GetFailureEffectName(cRZString &text) = 0;
	virtual bool GetFailureMoney(int64_t &value) = 0;
	virtual float GetActiveRadius() = 0;
	virtual bool IsAutomatonRelevant(cISC4Automaton *automaton) = 0;
	virtual bool IsGroupRelevant(const std::vector<uint32_t> &groups) = 0;
	virtual void UpdateSituationFields() = 0;
};

extern cISCLua *gLuaMgr;            // 0x00B43CE8
extern const float gFloatMin;       // 0x00A81054
void __cdecl LuaGetUint32Field(cISCLua *lua, const char *key, uint32_t *out, int32_t index);   // 0x005FB550

class cSC4CitySituationAdvice : public cISC4CitySituationAdvice, public cSC4Advice
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cSC4Advice::AddRef(); }
	virtual uint32_t Release() { return cSC4Advice::Release(); }

	virtual cISC4Advice *AsAdvice();
	virtual uint32_t GetSuccessCondition();
	virtual bool GetSuccessConditionText(cIGZString &text);
	virtual float GetTimeLimit();
	virtual float GetSuccessDistance();
	virtual float GetMinTargetDistance();
	virtual float GetMaxTargetDistance();
	virtual float GetSuccessTimeout();
	virtual float GetDelayAfterDisabled();
	virtual std::vector<uint32_t> *GetAutomataGroups();
	virtual std::vector<uint32_t> *GetTargetGroups();
	virtual uint32_t GetSituationFlags();
	virtual bool CheckSituationFlag(uint32_t flags);
	virtual std::vector<uint32_t> *GetTargetSequence();
	virtual bool HasTargetSequence();
	virtual std::vector<uint32_t> *GetEvadeList();
	virtual bool HasEvadeList();
	virtual float GetEvadeDistance();
	virtual float GetEvadeTimeout();
	virtual cIGZString *GetSuccessText();
	virtual cIGZString *GetFailureText();
	virtual cIGZString *GetProgressText(uint16_t unknown);
	virtual uint32_t GetSituationImageId();
	virtual uint32_t GetSuccessImageId();
	virtual uint32_t GetSuccessMood();
	virtual uint32_t GetFailureImageId();
	virtual uint32_t GetFailureMood();
	virtual int32_t GetScriptTableRef();
	virtual uint32_t GetEvilTwinGuid();
	virtual uint32_t GetRewardGuid();
	virtual cIGZString *GetRewardProgressText();
	virtual cIGZString *GetRewardUnlockedText();
	virtual uint32_t GetRewardUnlockedImageId();
	virtual uint32_t GetCoverageType();
	virtual uint32_t GetCoverageZone();
	virtual uint32_t GetCoverageOccupantGroup();
	virtual uint32_t GetCoverageNetworkType();
	virtual sRect16 *GetCoverageRect();
	virtual std::list<uint32_t> *GetCellCoverageList();
	virtual uint32_t GetCoverageCellsMin();
	virtual uint32_t GetCoverageCellsMax();
	virtual uint32_t GetCoverageSuccessCount();
	virtual sPercent GetCoverageSuccessPct();
	virtual bool GetSuccessAura(float &radius, float &magnitude);
	virtual bool GetSuccessEffectName(cRZString &text);
	virtual bool GetSuccessMoney(int64_t &value);
	virtual bool GetFailureAura(float &radius, float &magnitude);
	virtual bool GetFailureEffectName(cRZString &text);
	virtual bool GetFailureMoney(int64_t &value);
	virtual float GetActiveRadius();
	virtual bool IsAutomatonRelevant(cISC4Automaton *automaton);
	virtual bool IsGroupRelevant(const std::vector<uint32_t> &groups);
	virtual void UpdateSituationFields();

	cSC4CitySituationAdvice();                 // 0x00423470
	virtual ~cSC4CitySituationAdvice();        // 0x00423910

	// cSC4Advice overrides
	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool GetTrigger();
	virtual cIGZString *GetTextTitle();
	virtual cIGZString *GetTextMessage();
	virtual uint32_t GetGZCLSID();

	uint32_t ReadUint32FromTable(const char *key);     // 0x004230D0
	cIGZString *ReadStringFromTable(const char *key);  // 0x00424600

protected:
	uint32_t mSuccessCondition;                 // +0xC4
	float mTimeLimit;                           // +0xC8
	float mSuccessDistance;                     // +0xCC
	float mMinTargetDistance;                   // +0xD0
	float mMaxTargetDistance;                   // +0xD4
	float mSuccessTimeout;                      // +0xD8
	float mDelayAfterDisabled;                  // +0xDC
	sSituationFlags mSituationFlags;            // +0xE0
	std::vector<uint32_t> mAutomataGroups;      // +0xE4
	std::vector<uint32_t> mTargetGroups;        // +0xF0
	std::vector<uint32_t> mTargetSequence;      // +0xFC
	uint32_t mEvilTwinGuid;                     // +0x108
	uint32_t m10C;
	uint32_t mRewardGuid;                       // +0x110
	float mActiveRadius;                        // +0x114
	std::vector<uint32_t> mEvadeList;           // +0x118
	float mEvadeDistance;                       // +0x124
	float mEvadeTimeout;                        // +0x128
	uint32_t mCoverageType;                     // +0x12C
	uint32_t mCoverageZone;                     // +0x130
	uint32_t mCoverageOccupantGroup;            // +0x134
	uint32_t mCoverageNetworkType;              // +0x138
	sRect16 mCoverageRect;                      // +0x13C
	std::list<uint32_t> mCellCoverage;          // +0x144
	uint32_t mCoverageCellsMin;                 // +0x148
	uint32_t mCoverageCellsMax;                 // +0x14C
	uint32_t mCoverageSuccessCount;             // +0x150
	float mCoverageSuccessPct;                  // +0x154
	float mSuccessAuraRadius;                   // +0x158
	float mSuccessAuraMagnitude;                // +0x15C
	cRZString mSuccessEffectName;               // +0x160
	int32_t mSuccessMoney;                      // +0x174
	float mFailureAuraRadius;                   // +0x178
	float mFailureAuraMagnitude;                // +0x17C
	cRZString mFailureEffectName;               // +0x180
	int32_t mFailureMoney;                      // +0x194
	int32_t mTableRef;                          // +0x198
};

#pragma code_seg(".text$00423000")
uint32_t cSC4CitySituationAdvice::GetGZCLSID()
{
	return 0x8BE3753B;
}

#pragma code_seg(".text$00423020")
bool cSC4CitySituationAdvice::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0x6BEB1E8A)
	{
		*outPtr = static_cast<cISC4CitySituationAdvice *>(this);
		AddRef();
		return true;
	}
	return cSC4Advice::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$00423090")
bool cSC4CitySituationAdvice::Shutdown()
{
	cSC4Advice::Shutdown();
	if (gLuaMgr && mTableRef != -2)
	{
		gLuaMgr->Unref(mTableRef);
		mTableRef = -2;
	}
	return true;
}

#pragma code_seg(".text$004230D0")
uint32_t cSC4CitySituationAdvice::ReadUint32FromTable(const char *key)
{
	uint32_t result = 0;
	if (mTableRef != -2)
	{
		cISCLua *lua = gLuaMgr;
		if (lua)
		{
			int32_t top = lua->GetTop();
			lua->GetRef(mTableRef);
			int32_t now = lua->GetTop();
			if (now != top)
				LuaGetUint32Field(lua, key, &result, now);
			lua->SetTop(top);
		}
	}
	return result;
}

#pragma code_seg(".text$00423190")
bool cSC4CitySituationAdvice::IsAutomatonRelevant(cISC4Automaton *automaton)
{
	bool result = false;
	if (automaton)
	{
		for (std::vector<uint32_t>::iterator it = mAutomataGroups.begin(); it != mAutomataGroups.end(); ++it)
		{
			if (automaton->AsOccupant()->HasGroup(*it))
			{
				result = true;
				break;
			}
		}
	}
	return result;
}

#pragma code_seg(".text$004231F0")
bool cSC4CitySituationAdvice::IsGroupRelevant(const std::vector<uint32_t> &groups)
{
	bool found = false;
	uint32_t n = groups.size();
	if (n > 0)
	{
		for (std::vector<uint32_t>::iterator it = mAutomataGroups.begin(); it != mAutomataGroups.end() && !found; ++it)
		{
			uint32_t group = *it;
			for (uint32_t i = 0; i < n; ++i)
			{
				if (groups[i] == group)
				{
					found = true;
					break;
				}
			}
		}
	}
	return found;
}

#pragma code_seg(".text$00423270")
uint32_t cSC4CitySituationAdvice::GetSituationImageId()
{
	return ReadUint32FromTable("image");
}

#pragma code_seg(".text$00423280")
uint32_t cSC4CitySituationAdvice::GetSuccessImageId()
{
	uint32_t id = ReadUint32FromTable("success_image");
	if (!id)
		return GetSituationImageId();
	return id;
}

#pragma code_seg(".text$004232A0")
uint32_t cSC4CitySituationAdvice::GetRewardUnlockedImageId()
{
	uint32_t id = ReadUint32FromTable("reward_unlocked_image");
	if (!id)
		return GetSuccessImageId();
	return id;
}

#pragma code_seg(".text$004232C0")
uint32_t cSC4CitySituationAdvice::GetSuccessMood()
{
	uint32_t mood = ReadUint32FromTable("success_mood");
	if (!mood)
		return GetMood();
	return mood;
}

#pragma code_seg(".text$004232E0")
uint32_t cSC4CitySituationAdvice::GetFailureImageId()
{
	uint32_t id = ReadUint32FromTable("failure_image");
	if (!id)
		return GetSituationImageId();
	return id;
}

#pragma code_seg(".text$00423300")
uint32_t cSC4CitySituationAdvice::GetFailureMood()
{
	uint32_t mood = ReadUint32FromTable("failure_mood");
	if (!mood)
		return GetMood();
	return mood;
}

#pragma code_seg(".text$004235F0")
uint32_t cSC4CitySituationAdvice::GetSuccessCondition()
{
	return mSuccessCondition;
}

#pragma code_seg(".text$00423600")
float cSC4CitySituationAdvice::GetTimeLimit()
{
	return mTimeLimit;
}

#pragma code_seg(".text$00423610")
float cSC4CitySituationAdvice::GetSuccessDistance()
{
	return mSuccessDistance;
}

#pragma code_seg(".text$00423620")
float cSC4CitySituationAdvice::GetMinTargetDistance()
{
	return mMinTargetDistance;
}

#pragma code_seg(".text$00423630")
float cSC4CitySituationAdvice::GetSuccessTimeout()
{
	return mSuccessTimeout;
}

#pragma code_seg(".text$00423640")
float cSC4CitySituationAdvice::GetDelayAfterDisabled()
{
	return mDelayAfterDisabled;
}

#pragma code_seg(".text$00423650")
uint32_t cSC4CitySituationAdvice::GetSituationFlags()
{
	return mSituationFlags.all;
}

#pragma code_seg(".text$00423660")
bool cSC4CitySituationAdvice::CheckSituationFlag(uint32_t flags)
{
	return (mSituationFlags.all & flags) != 0;
}

#pragma code_seg(".text$00423680")
std::vector<uint32_t> *cSC4CitySituationAdvice::GetAutomataGroups()
{
	return &mAutomataGroups;
}

#pragma code_seg(".text$00423690")
std::vector<uint32_t> *cSC4CitySituationAdvice::GetTargetGroups()
{
	return &mTargetGroups;
}

#pragma code_seg(".text$004236A0")
std::vector<uint32_t> *cSC4CitySituationAdvice::GetTargetSequence()
{
	return &mTargetSequence;
}

#pragma code_seg(".text$004236B0")
bool cSC4CitySituationAdvice::HasTargetSequence()
{
	return mSituationFlags.bits.b2 ? true : false;
}

#pragma code_seg(".text$004236C0")
float cSC4CitySituationAdvice::GetEvadeDistance()
{
	return mEvadeDistance;
}

#pragma code_seg(".text$004236D0")
float cSC4CitySituationAdvice::GetEvadeTimeout()
{
	return mEvadeTimeout;
}

#pragma code_seg(".text$004236E0")
float cSC4CitySituationAdvice::GetActiveRadius()
{
	return mActiveRadius;
}

#pragma code_seg(".text$004236F0")
uint32_t cSC4CitySituationAdvice::GetEvilTwinGuid()
{
	return mEvilTwinGuid;
}

#pragma code_seg(".text$00423700")
uint32_t cSC4CitySituationAdvice::GetRewardGuid()
{
	return mRewardGuid;
}

#pragma code_seg(".text$00423710")
uint32_t cSC4CitySituationAdvice::GetCoverageType()
{
	return mCoverageType;
}

#pragma code_seg(".text$00423720")
uint32_t cSC4CitySituationAdvice::GetCoverageNetworkType()
{
	return mCoverageNetworkType;
}

#pragma code_seg(".text$00423730")
sRect16 *cSC4CitySituationAdvice::GetCoverageRect()
{
	return &mCoverageRect;
}

#pragma code_seg(".text$00423740")
std::list<uint32_t> *cSC4CitySituationAdvice::GetCellCoverageList()
{
	return &mCellCoverage;
}

#pragma code_seg(".text$00423750")
uint32_t cSC4CitySituationAdvice::GetCoverageCellsMax()
{
	return mCoverageCellsMax;
}

#pragma code_seg(".text$00423760")
sPercent cSC4CitySituationAdvice::GetCoverageSuccessPct()
{
	sPercent p;
	p.v = mCoverageSuccessPct;
	return p;
}

#pragma code_seg(".text$00423770")
bool cSC4CitySituationAdvice::GetSuccessAura(float &radius, float &magnitude)
{
	radius = mSuccessAuraRadius;
	magnitude = mSuccessAuraMagnitude;
	return radius > gFloatMin;
}

#pragma code_seg(".text$004237B0")
bool cSC4CitySituationAdvice::GetSuccessMoney(int64_t &value)
{
	value = mSuccessMoney;
	return value != 0;
}

#pragma code_seg(".text$004237E0")
bool cSC4CitySituationAdvice::GetFailureAura(float &radius, float &magnitude)
{
	radius = mFailureAuraRadius;
	magnitude = mFailureAuraMagnitude;
	return radius > gFloatMin;
}

#pragma code_seg(".text$00423820")
bool cSC4CitySituationAdvice::GetFailureMoney(int64_t &value)
{
	value = mFailureMoney;
	return value != 0;
}

#pragma code_seg(".text$00423850")
int32_t cSC4CitySituationAdvice::GetScriptTableRef()
{
	return mTableRef;
}

#pragma code_seg(".text$00423900")
bool cSC4CitySituationAdvice::HasEvadeList()
{
	return mEvadeList.begin() != mEvadeList.end() ? true : false;
}

#pragma code_seg(".text$004243B0")
bool cSC4CitySituationAdvice::GetSuccessEffectName(cRZString &text)
{
	text = mSuccessEffectName;
	return text.size() > 0;
}

#pragma code_seg(".text$00424400")
bool cSC4CitySituationAdvice::GetFailureEffectName(cRZString &text)
{
	text = mFailureEffectName;
	return text.size() > 0;
}

#pragma code_seg(".text$004249D0")
cIGZString *cSC4CitySituationAdvice::GetSuccessText()
{
	return ReadStringFromTable("success_text");
}

#pragma code_seg(".text$004249E0")
cIGZString *cSC4CitySituationAdvice::GetFailureText()
{
	return ReadStringFromTable("failure_text");
}

#pragma code_seg(".text$004249F0")
cIGZString *cSC4CitySituationAdvice::GetRewardProgressText()
{
	return ReadStringFromTable("reward_progress_text");
}

#pragma code_seg(".text$00424A00")
cIGZString *cSC4CitySituationAdvice::GetRewardUnlockedText()
{
	return ReadStringFromTable("reward_unlocked_text");
}

#pragma code_seg(".text$00424750")
cIGZString *cSC4CitySituationAdvice::GetTextTitle()
{
	return ReadStringFromTable("title");
}

#pragma code_seg(".text$00423470")
cSC4CitySituationAdvice::cSC4CitySituationAdvice()
	: mSuccessCondition(1), mTimeLimit(0), mSuccessDistance(16.0f), mMinTargetDistance(0), mMaxTargetDistance(0),
	  mSituationFlags(), mEvilTwinGuid(0), mRewardGuid(0), mActiveRadius(0), mEvadeDistance(0), mEvadeTimeout(0),
	  mCoverageCellsMin(0), mCoverageCellsMax(0), mCoverageSuccessPct(0), mTableRef(-2)
{
}

#pragma code_seg(".text$00423910")
cSC4CitySituationAdvice::~cSC4CitySituationAdvice()
{
}

#pragma code_seg(".text$00423DD0")
cISC4Advice *CreateCitySituationAdvice()
{
	cSC4CitySituationAdvice *advice = new cSC4CitySituationAdvice;
	return advice ? static_cast<cSC4Advice *>(advice) : 0;
}

#pragma code_seg(".text$00423D20")
bool cSC4CitySituationAdvice::GetSuccessConditionText(cIGZString &text)
{
	uint32_t instance;
	switch (GetSuccessCondition())
	{
	case 1:
		instance = 0x0C2BD5FB;
		break;
	case 2:
		instance = 0x2C2BD613;
		break;
	case 3:
		instance = 0x0C2BD605;
		break;
	case 5:
		instance = 0x8C2BD60A;
		break;
	default:
		return false;
	}
	text = cSLString(0x6A231EA4, instance, true);
	return true;
}

#pragma code_seg()
