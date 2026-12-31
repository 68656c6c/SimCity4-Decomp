#ifndef SC4_CSC4ADVISOR_H
#define SC4_CSC4ADVISOR_H
// cSC4Advisor (Mac: cSC4Advisor, 0x40D380-0x411000). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget2 (0xA81184), members from +0x14.
#include <list>
#include <map>
#include <vector>
#include "cADVString.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4Advice.h"
#include "cISC4AdviceSubject.h"
#include "cISC4Advisor.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"

class cIGZIStream;
class cIGZMessage2;
class cIGZOStream;

// The copy assignment that tests this != &other first (cRZAutoRefCount.h describes both forms): 0x0040E260, which copies the advices, shows it.
template <> inline cRZAutoRefCount<cISC4Advice> &cRZAutoRefCount<cISC4Advice>::operator=(const cRZAutoRefCount<cISC4Advice> &other)
{
	if (&other != this)
	{
		cISC4Advice *object = other.p;
		cISC4Advice *old = p;
		if (object != old)
		{
			if (object)
				object->AddRef();
			p = object;
			if (old)
				old->Release();
		}
	}
	return *this;
}

class cSC4Advisor : public cRZUnknown, public cISC4Advisor, public cIGZSerializable, public cIGZMessageTarget2
{
public:
	// an entry of the advices (16 bytes); the names of the numbers are not known
	struct cAdviceInfo
	{
		cRZAutoRefCount<cISC4Advice> advice;
		int32_t f4, f8, fc;
	};

	cSC4Advisor();                           // 0x0040FEA0
	virtual ~cSC4Advisor();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t id);
	virtual bool Shutdown();
	virtual int32_t GetID() const;
	virtual cRZString *GetName() const;
	virtual void SetName(const cIGZString &name);
	virtual cRZString *GetPersonalName() const;
	virtual void SetPersonalName(const cIGZString &name);
	virtual std::map<cRZAutoRefCount<cISC4Advice>, int32_t, cAdviceLess> *GetCurrentAdvices() const;
	virtual std::map<cRZAutoRefCount<cISC4Advice>, int32_t, cAdviceLess> *GetCurrentAdvices();
	virtual cISC4Advice *GetAdviceByGUID(int32_t guid);
	virtual cISC4Advice *GetAdviceBySessionID(int32_t sessionID) const;
	virtual bool Simulate(int32_t mode);
	virtual int32_t GetHeadAnimCount(bool gender);
	virtual bool SetHeadAnim(bool gender, int32_t anim);
	virtual int32_t GetHeadAnimID(int32_t index);
	virtual bool PushEvent(int32_t guid, cISC4AdviceSubject *subject);
	virtual bool CommandWouldTrigger(uint32_t commandID);
	virtual bool RetireAdvice(cISC4Advice *advice);

	virtual bool Write(cIGZOStream &out);
	virtual bool Read(cIGZIStream &in);
	virtual uint32_t GetGZCLSID();

	virtual bool DoMessage(cIGZMessage2 *msg);

	virtual void simulate_day();             // 0x0040F460
	virtual void simulate_day_events();
	virtual void simulate_month();

	void on_advice_activation(cAdviceInfo &info);     // 0x0040DF20
	void on_advice_deactivation(cAdviceInfo &info);   // 0x0040DF90
	bool load_heads();                       // 0x0040FA10

protected:
	int32_t m14;                              // +0x14
	cADVString mName;                           // +0x18
	cADVString mPersonalName;                   // +0x38
	int32_t m58, mDay, mID, mCursor, m68;     // +0x58 .. +0x68 (+0x5C = current day, +0x60 = id)
	std::multimap<int32_t, int32_t> m6c;     // +0x6C, event id -> index of the advice
	std::map<cRZAutoRefCount<cISC4Advice>, int32_t, cAdviceLess> mPending;   // +0x78
	std::vector<cAdviceInfo> mAdvices;       // +0x84
	int32_t mHeadIndex;                       // +0x90
	bool mHeadGender;                         // +0x94
	std::vector<int32_t> mMaleHeads;             // +0x98
	std::vector<int32_t> mFemaleHeads;             // +0xA4
	std::list<std::pair<int32_t, cRZAutoRefCount<cIGZUnknown> > > mB0;   // +0xB0
	bool mB4;                                 // +0xB4
};

#endif
