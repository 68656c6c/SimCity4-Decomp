#ifndef SC4_CSC4ADVICE_H
#define SC4_CSC4ADVICE_H
// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable (vtable 0xA80884), members from +0x10.
#include <list>
#include <string>
#include <vector>
#include "cIGZSerializable.h"
#include "cISC4Advice.h"
#include "cISC4AdviceSubject.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cRZUnknown.h"
#include "cADVString.h"

class cIGZIStream;
class cIGZOStream;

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
	virtual int32_t GetMood() const;
	virtual int32_t GetPriority() const;
	virtual bool GetTrigger() const;
	virtual cIGZString *GetTriggerString();
	virtual uint32_t GetGUID() const;
	virtual int32_t GetAdvisorID() const;
	virtual void SetAdvisorID(int32_t id);
	virtual int32_t GetSessionID() const;
	virtual bool SetFlags(int32_t flags, bool on);
	virtual bool CheckFlags(int32_t flags) const;
	virtual int32_t GetFrequencyInDays() const;
	virtual int32_t GetTimeOutInDays() const;
	virtual cIGZString *GetTextTitle() const;
	virtual int32_t GetTextTitleGUID() const;
	virtual cIGZString *GetTextMessage() const;
	virtual int32_t GetTextMessageGUID() const;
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

	bool get_raw_trigger() const;          // 0x00408800

protected:
	std::vector<int> m10;
	cRZString m1c;
	cADVString mTitle;                 // +0x30
	cADVString mMessage;               // +0x50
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

#endif
