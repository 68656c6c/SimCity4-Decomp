#ifndef SC4_CSC4CITYSITUATIONADVICE_H
#define SC4_CSC4CITYSITUATIONADVICE_H
// ---- cSC4CitySituationAdvice (clsid 0x8BE3753B, interface 0x6BEB1E8A): a cSC4Advice
// (at +4) whose parameters are read from a Lua table (Mac: cSC4CitySituationAdvice).
// Vtable 0x00A845B8 (interface order below), sub-vtable 0x00A84508.
#include <list>
#include <vector>
#include "SC4Percentage.h"
#include "SC4Point.h"
#include "cISC4CitySituationAdvice.h"
#include "cSC4Advice.h"

union sSituationFlags
{
	uint32_t all;
	sSituationFlags() : all(0) {}
	struct { unsigned b0 : 1, b1 : 1, b2 : 1, b3 : 1; } bits;
};

class cSC4CitySituationAdvice : public cISC4CitySituationAdvice, public cSC4Advice
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cSC4Advice::AddRef(); }
	virtual uint32_t Release() { return cSC4Advice::Release(); }

	virtual cISC4Advice *AsAdvice();
	virtual uint32_t GetSuccessCondition() const;
	virtual bool GetSuccessConditionText(cIGZString &text) const;
	virtual float GetTimeLimit() const;
	virtual float GetSuccessDistance() const;
	virtual float GetMinTargetDistance() const;
	virtual float GetMaxTargetDistance() const;
	virtual float GetSuccessTimeout() const;
	virtual float GetDelayAfterDisabled() const;
	virtual std::vector<uint32_t> *GetAutomataGroups() const;
	virtual std::vector<uint32_t> *GetTargetGroups() const;
	virtual uint32_t GetSituationFlags() const;
	virtual bool CheckSituationFlag(uint32_t flags) const;
	virtual std::vector<uint32_t> *GetTargetSequence() const;
	virtual bool HasTargetSequence() const;
	virtual std::vector<uint32_t> *GetEvadeList() const;
	virtual bool HasEvadeList() const;
	virtual float GetEvadeDistance() const;
	virtual float GetEvadeTimeout() const;
	virtual cIGZString *GetSuccessText() const;
	virtual cIGZString *GetFailureText() const;
	virtual cIGZString *GetProgressText(uint16_t unknown) const;
	virtual uint32_t GetSituationImageId() const;
	virtual uint32_t GetSuccessImageId() const;
	virtual uint32_t GetSuccessMood() const;
	virtual uint32_t GetFailureImageId() const;
	virtual uint32_t GetFailureMood() const;
	virtual int32_t GetScriptTableRef() const;
	virtual uint32_t GetEvilTwinGuid() const;
	virtual uint32_t GetRewardGuid() const;
	virtual cIGZString *GetRewardProgressText() const;
	virtual cIGZString *GetRewardUnlockedText() const;
	virtual uint32_t GetRewardUnlockedImageId() const;
	virtual int32_t GetCoverageType() const;
	virtual int32_t GetCoverageZone() const;
	virtual uint32_t GetCoverageOccupantGroup() const;
	virtual uint32_t GetCoverageNetworkType() const;
	virtual SC4Rect<int16_t> *GetCoverageRect() const;
	virtual std::list<SC4Point<uint16_t> > *GetCellCoverageList() const;
	virtual uint32_t GetCoverageCellsMin() const;
	virtual uint32_t GetCoverageCellsMax() const;
	virtual uint32_t GetCoverageSuccessCount() const;
	virtual SC4Percentage GetCoverageSuccessPct() const;
	virtual bool GetSuccessAura(float &radius, float &magnitude) const;
	virtual bool GetSuccessEffectName(cRZString &text) const;
	virtual bool GetSuccessMoney(int64_t &value) const;
	virtual bool GetFailureAura(float &radius, float &magnitude) const;
	virtual bool GetFailureEffectName(cRZString &text) const;
	virtual bool GetFailureMoney(int64_t &value) const;
	virtual float GetActiveRadius() const;
	virtual bool IsAutomatonRelevant(cISC4Automaton *automaton) const;
	virtual bool IsGroupRelevant(const std::vector<uint32_t> &groups) const;
	virtual void UpdateSituationFields();

	cSC4CitySituationAdvice();                 // 0x00423470
	virtual ~cSC4CitySituationAdvice();        // 0x00423910

	// cSC4Advice overrides
	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual bool GetTrigger() const;
	virtual cIGZString *GetTextTitle() const;
	virtual cIGZString *GetTextMessage() const;
	virtual uint32_t GetGZCLSID();

	uint32_t ReadUint32FromTable(const char *key) const;     // 0x004230D0
	cIGZString *ReadStringFromTable(const char *key) const;  // 0x00424600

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
	int16_t mCoverageRect[4];                   // +0x13C (SC4Rect<int16_t>: left, top, right, bottom)
	std::list<SC4Point<uint16_t> > mCellCoverage;          // +0x144
	uint32_t mCoverageCellsMin;                 // +0x148
	uint32_t mCoverageCellsMax;                 // +0x14C
	uint32_t mCoverageSuccessCount;             // +0x150
	SC4Percentage mCoverageSuccessPct;          // +0x154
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

#endif
