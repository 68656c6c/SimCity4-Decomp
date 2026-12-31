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
#include "cISC4Automaton.h"
#include "cISCLua.h"
#include "cSLString.h"
#include "cSC4CitySituationAdvice.h"
#include "cISC4Occupant.h"


// gAdviceCounter: 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)


extern cISCLua *gLuaMgr;            // 0x00B43CE8
extern const float gFloatMin;       // 0x00A81054
void __cdecl LuaGetUint32Field(cISCLua *lua, const char *key, uint32_t *out, int32_t index);   // 0x005FB550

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
uint32_t cSC4CitySituationAdvice::ReadUint32FromTable(const char *key) const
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
bool cSC4CitySituationAdvice::IsAutomatonRelevant(cISC4Automaton *automaton) const
{
	bool result = false;
	if (automaton)
	{
		for (std::vector<uint32_t>::const_iterator it = mAutomataGroups.begin(); it != mAutomataGroups.end(); ++it)
		{
			if (automaton->AsOccupant()->IsOccupantGroup(*it))
			{
				result = true;
				break;
			}
		}
	}
	return result;
}

#pragma code_seg(".text$004231F0")
bool cSC4CitySituationAdvice::IsGroupRelevant(const std::vector<uint32_t> &groups) const
{
	bool found = false;
	uint32_t n = groups.size();
	if (n > 0)
	{
		for (std::vector<uint32_t>::const_iterator it = mAutomataGroups.begin(); it != mAutomataGroups.end() && !found; ++it)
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
uint32_t cSC4CitySituationAdvice::GetSituationImageId() const
{
	return ReadUint32FromTable("image");
}

#pragma code_seg(".text$00423280")
uint32_t cSC4CitySituationAdvice::GetSuccessImageId() const
{
	uint32_t id = ReadUint32FromTable("success_image");
	if (!id)
		return GetSituationImageId();
	return id;
}

#pragma code_seg(".text$004232A0")
uint32_t cSC4CitySituationAdvice::GetRewardUnlockedImageId() const
{
	uint32_t id = ReadUint32FromTable("reward_unlocked_image");
	if (!id)
		return GetSuccessImageId();
	return id;
}

#pragma code_seg(".text$004232C0")
uint32_t cSC4CitySituationAdvice::GetSuccessMood() const
{
	uint32_t mood = ReadUint32FromTable("success_mood");
	if (!mood)
		return GetMood();
	return mood;
}

#pragma code_seg(".text$004232E0")
uint32_t cSC4CitySituationAdvice::GetFailureImageId() const
{
	uint32_t id = ReadUint32FromTable("failure_image");
	if (!id)
		return GetSituationImageId();
	return id;
}

#pragma code_seg(".text$00423300")
uint32_t cSC4CitySituationAdvice::GetFailureMood() const
{
	uint32_t mood = ReadUint32FromTable("failure_mood");
	if (!mood)
		return GetMood();
	return mood;
}

#pragma code_seg(".text$004235F0")
uint32_t cSC4CitySituationAdvice::GetSuccessCondition() const
{
	return mSuccessCondition;
}

#pragma code_seg(".text$00423600")
float cSC4CitySituationAdvice::GetTimeLimit() const
{
	return mTimeLimit;
}

#pragma code_seg(".text$00423610")
float cSC4CitySituationAdvice::GetSuccessDistance() const
{
	return mSuccessDistance;
}

#pragma code_seg(".text$00423620")
float cSC4CitySituationAdvice::GetMinTargetDistance() const
{
	return mMinTargetDistance;
}

#pragma code_seg(".text$00423630")
float cSC4CitySituationAdvice::GetSuccessTimeout() const
{
	return mSuccessTimeout;
}

#pragma code_seg(".text$00423640")
float cSC4CitySituationAdvice::GetDelayAfterDisabled() const
{
	return mDelayAfterDisabled;
}

#pragma code_seg(".text$00423650")
uint32_t cSC4CitySituationAdvice::GetSituationFlags() const
{
	return mSituationFlags.all;
}

#pragma code_seg(".text$00423660")
bool cSC4CitySituationAdvice::CheckSituationFlag(uint32_t flags) const
{
	return (mSituationFlags.all & flags) != 0;
}

#pragma code_seg(".text$00423680")
std::vector<uint32_t> *cSC4CitySituationAdvice::GetAutomataGroups() const
{
	return const_cast<std::vector<uint32_t> *>(&mAutomataGroups);
}

#pragma code_seg(".text$00423690")
std::vector<uint32_t> *cSC4CitySituationAdvice::GetTargetGroups() const
{
	return const_cast<std::vector<uint32_t> *>(&mTargetGroups);
}

#pragma code_seg(".text$004236A0")
std::vector<uint32_t> *cSC4CitySituationAdvice::GetTargetSequence() const
{
	return const_cast<std::vector<uint32_t> *>(&mTargetSequence);
}

#pragma code_seg(".text$004236B0")
bool cSC4CitySituationAdvice::HasTargetSequence() const
{
	return mSituationFlags.bits.b2 ? true : false;
}

#pragma code_seg(".text$004236C0")
float cSC4CitySituationAdvice::GetEvadeDistance() const
{
	return mEvadeDistance;
}

#pragma code_seg(".text$004236D0")
float cSC4CitySituationAdvice::GetEvadeTimeout() const
{
	return mEvadeTimeout;
}

#pragma code_seg(".text$004236E0")
float cSC4CitySituationAdvice::GetActiveRadius() const
{
	return mActiveRadius;
}

#pragma code_seg(".text$004236F0")
uint32_t cSC4CitySituationAdvice::GetEvilTwinGuid() const
{
	return mEvilTwinGuid;
}

#pragma code_seg(".text$00423700")
uint32_t cSC4CitySituationAdvice::GetRewardGuid() const
{
	return mRewardGuid;
}

#pragma code_seg(".text$00423710")
int32_t cSC4CitySituationAdvice::GetCoverageType() const
{
	return mCoverageType;
}

#pragma code_seg(".text$00423720")
uint32_t cSC4CitySituationAdvice::GetCoverageNetworkType() const
{
	return mCoverageNetworkType;
}

#pragma code_seg(".text$00423730")
SC4Rect<int16_t> *cSC4CitySituationAdvice::GetCoverageRect() const
{
	return reinterpret_cast<SC4Rect<int16_t> *>(const_cast<int16_t *>(mCoverageRect));
}

#pragma code_seg(".text$00423740")
std::list<SC4Point<uint16_t> > *cSC4CitySituationAdvice::GetCellCoverageList() const
{
	return const_cast<std::list<SC4Point<uint16_t> > *>(&mCellCoverage);
}

#pragma code_seg(".text$00423750")
uint32_t cSC4CitySituationAdvice::GetCoverageCellsMax() const
{
	return mCoverageCellsMax;
}

#pragma code_seg(".text$00423760")
SC4Percentage cSC4CitySituationAdvice::GetCoverageSuccessPct() const
{
	return mCoverageSuccessPct;
}

#pragma code_seg(".text$00423770")
bool cSC4CitySituationAdvice::GetSuccessAura(float &radius, float &magnitude) const
{
	radius = mSuccessAuraRadius;
	magnitude = mSuccessAuraMagnitude;
	return radius > gFloatMin;
}

#pragma code_seg(".text$004237B0")
bool cSC4CitySituationAdvice::GetSuccessMoney(int64_t &value) const
{
	value = mSuccessMoney;
	return value != 0;
}

#pragma code_seg(".text$004237E0")
bool cSC4CitySituationAdvice::GetFailureAura(float &radius, float &magnitude) const
{
	radius = mFailureAuraRadius;
	magnitude = mFailureAuraMagnitude;
	return radius > gFloatMin;
}

#pragma code_seg(".text$00423820")
bool cSC4CitySituationAdvice::GetFailureMoney(int64_t &value) const
{
	value = mFailureMoney;
	return value != 0;
}

#pragma code_seg(".text$00423850")
int32_t cSC4CitySituationAdvice::GetScriptTableRef() const
{
	return mTableRef;
}

#pragma code_seg(".text$00423900")
bool cSC4CitySituationAdvice::HasEvadeList() const
{
	return mEvadeList.begin() != mEvadeList.end() ? true : false;
}

#pragma code_seg(".text$004243B0")
bool cSC4CitySituationAdvice::GetSuccessEffectName(cRZString &text) const
{
	text = mSuccessEffectName;
	return text.size() > 0;
}

#pragma code_seg(".text$00424400")
bool cSC4CitySituationAdvice::GetFailureEffectName(cRZString &text) const
{
	text = mFailureEffectName;
	return text.size() > 0;
}

#pragma code_seg(".text$004249D0")
cIGZString *cSC4CitySituationAdvice::GetSuccessText() const
{
	return ReadStringFromTable("success_text");
}

#pragma code_seg(".text$004249E0")
cIGZString *cSC4CitySituationAdvice::GetFailureText() const
{
	return ReadStringFromTable("failure_text");
}

#pragma code_seg(".text$004249F0")
cIGZString *cSC4CitySituationAdvice::GetRewardProgressText() const
{
	return ReadStringFromTable("reward_progress_text");
}

#pragma code_seg(".text$00424A00")
cIGZString *cSC4CitySituationAdvice::GetRewardUnlockedText() const
{
	return ReadStringFromTable("reward_unlocked_text");
}

#pragma code_seg(".text$00424750")
cIGZString *cSC4CitySituationAdvice::GetTextTitle() const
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
bool cSC4CitySituationAdvice::GetSuccessConditionText(cIGZString &text) const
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
