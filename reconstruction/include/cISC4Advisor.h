#ifndef SC4_CISC4ADVISOR_H
#define SC4_CISC4ADVISOR_H
// cISC4Advisor: 21 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cISC4Advice.h"

class cIGZString;
class cISC4AdviceSubject;
template <class T> class cRZAutoRefCount;
class cRZString;

// The order of the advices in GetCurrentAdvices(); the name is ours.
struct cAdviceLess
{
	bool operator()(const cRZAutoRefCount<cISC4Advice> &a, const cRZAutoRefCount<cISC4Advice> &b) const;   // 0x0040D990
};

// Slots 7 and 9 set no result (0x0040D3B0, 0x0040D3C0). Slots 10 and 11 return the map at +0x78 of cSC4Advisor (0x0040D3D0), not the list of gzcom-dll.
class cISC4Advisor : public cIGZUnknown
{
public:
	virtual bool Init(int32_t dwUnknown) = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual int32_t GetID() const = 0;
	virtual cRZString *GetName() const = 0;
	virtual void SetName(const cIGZString &szName) = 0;
	virtual cRZString *GetPersonalName() const = 0;
	virtual void SetPersonalName(const cIGZString &szName) = 0;
	virtual std::map<cRZAutoRefCount<cISC4Advice>, int32_t, cAdviceLess> *GetCurrentAdvices() const = 0;   // slot 11
	virtual std::map<cRZAutoRefCount<cISC4Advice>, int32_t, cAdviceLess> *GetCurrentAdvices() = 0;   // slot 10
	virtual cISC4Advice *GetAdviceByGUID(int32_t dwGUID) = 0;
	virtual cISC4Advice *GetAdviceBySessionID(int32_t dwSessionID) const = 0;
	virtual bool Simulate(int32_t dwUnknown) = 0;
	virtual int32_t GetHeadAnimCount(bool bUnknown) = 0;
	virtual bool SetHeadAnim(bool bUnknown, int32_t dwAnimID) = 0;
	virtual int32_t GetHeadAnimID(int32_t dwUnknown) = 0;
	virtual bool PushEvent(int32_t dwGUID, cISC4AdviceSubject *pSubject) = 0;
	virtual bool CommandWouldTrigger(uint32_t dwCommandID) = 0;
	virtual bool RetireAdvice(cISC4Advice *pAdvice) = 0;   // slot 20
};

#endif
