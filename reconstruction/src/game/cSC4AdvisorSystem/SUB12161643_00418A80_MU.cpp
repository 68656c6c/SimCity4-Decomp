#include "cRZString.h"
#include "cIGZCOM.h"
#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4AdvisorSystem.h"
#include "SC4MessageIDs.h"

// Reads one row of a script table.
class cTablePropertyReader
{
public:
	// codegen-only: the constructor is 0x004084E0. Its body stands here, not expanded, so that cl knows the reader does not escape and may keep mLua in a
	// register.
	__declspec(noinline) cTablePropertyReader(cISCLua *lua, const char *tableName, int row)
		: mTop(lua->GetTop()), mRow(row), mLua(lua), mValid(false)
	{
		lua->GetGlobal(tableName);
		int count = lua->GetN(-1);
		mValid = mRow <= count && mRow >= 0;
		if (mValid && row) {
			lua->PushNumber((double)row);
			lua->GetTable(-2);
			mValid = lua->IsTable(-1);
		}
	}
	uint32_t GetNumber(const char *field)
	{
		mLua->PushString(field);
		mLua->GetTable(-2);
		uint32_t value = mLua->ToSint32(-1);
		mLua->Pop(1);
		return value;
	}
	int mTop;
	int mRow;
	cISCLua *mLua;
	bool mValid;
	cRZString mName;
};

cIGZCOM *GZCOM();
extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC
extern const char *DAT_00b07d08;             // name of the script table that lists the advisors

// The smart pointer of load_advisor. Its copy assignment is a call there, not expanded.
template <class T> class cRZAdvisorRef
{
public:
	cRZAdvisorRef() : mObj(0) {}
	~cRZAdvisorRef() { if (mObj) mObj->Release(); }
	cRZAdvisorRef &operator=(const cRZAdvisorRef &other);   // 0x0054DB10
	inline void **AsPPVoid()
	{
		if (mObj) { T *old = mObj; mObj = 0; old->Release(); }
		return (void **)&mObj;
	}
	T *operator->() const { return mObj; }
	operator T *() const { return mObj; }
	T *mObj;
};

typedef std::map<long, cRZAdvisorRef<cISC4Advisor> > tAdvisorMap;   // mAdvisors with that pointer

// Posts or sends a message of this type about the object.
#pragma code_seg(".text$00418A80")
static __declspec(noinline) void sNotify(bool post, cIGZUnknown *object, uint32_t type)
{
	cRZAutoRefCount<cIGZUnknown> unknown;
	if (object && !object->QueryInterface(1, reinterpret_cast<void **>(&unknown)))
		return;
	cRZMessage2Standard *message = new cRZMessage2Standard;
	if (message)
		message->AddRef();
	message->SetType(type);
	message->SetIGZUnknown(unknown);
	if (post)
		gMessageServer->MessagePost(message, false);
	else
		gMessageServer->MessageSend(message);
	message->Release();
}
#pragma code_seg()

// Makes the advisor of one row of the script table. The row names its class and its ID.
#pragma code_seg(".text$004199B0")
bool cSC4AdvisorSystem::load_advisor(int32_t row)
{
	cTablePropertyReader reader(mScriptingContext, DAT_00b07d08, row);
	if (reader.mValid) {
		uint32_t classID = reader.GetNumber("class_id");
		long advisorID = reader.GetNumber("id");
		if (advisorID) {
			cRZAdvisorRef<cISC4Advisor> advisor;
			GZCOM()->GetClassObject(classID, 0xCA09F544, advisor.AsPPVoid());
			if (advisor) {
				reinterpret_cast<tAdvisorMap &>(mAdvisors)[advisorID] = advisor;
				if (advisor->Init(row))
					sNotify(true, advisor, kSC4MessageAdvisors_AdvisorAdded);
				else
					RemoveAdvisor(advisorID);
			}
		}
		reader.mLua->SetTop(reader.mTop);
	}
	return false;
}
#pragma code_seg()

#pragma code_seg(".text$004197E0")
bool cSC4AdvisorSystem::AddAdvisor(cISC4Advisor *advisor)
{
	if (advisor) {
		mAdvisors[advisor->GetID()] = advisor;
		sNotify(true, advisor, kSC4MessageAdvisors_AdvisorAdded);
	}
	return true;
}
#pragma code_seg()

// a subscription of the advisor that leaves
struct sSubscription
{
	cSC4AdvisorSystem::tEventSubscribers::iterator event;
	cSC4AdvisorSystem::tSubscribers::iterator subscriber;
	sSubscription(cSC4AdvisorSystem::tEventSubscribers::iterator e, cSC4AdvisorSystem::tSubscribers::iterator s) : event(e), subscriber(s) {}
};

__forceinline void FindSubscriptions(cSC4AdvisorSystem::tEventSubscribers &events, cISC4Advisor *advisor, std::vector<sSubscription> &found)
{
	for (cSC4AdvisorSystem::tEventSubscribers::iterator event = events.begin(); event != events.end(); ++event) {
		cSC4AdvisorSystem::tSubscribers &subscribers = event->second;
		cSC4AdvisorSystem::tSubscribers::iterator subscriber = subscribers.find(advisor);
		if (subscriber != subscribers.end())
			found.push_back(sSubscription(event, subscriber));
	}
}

__forceinline void RemoveSubscriptions(cSC4AdvisorSystem::tEventSubscribers &events, std::vector<sSubscription> &found)
{
	while (!found.empty()) {
		sSubscription &last = found.back();
		cSC4AdvisorSystem::tSubscribers &subscribers = last.event->second;
		subscribers.erase(last.subscriber);
		if (subscribers.empty())
			events.erase(last.event);
		found.pop_back();
	}
}

#pragma code_seg(".text$00419BC0")
bool cSC4AdvisorSystem::RemoveAdvisor(int32_t advisorID)
{
	tAdvisors::iterator it = mAdvisors.find(advisorID);
	if (it != mAdvisors.end()) {
		cISC4Advisor *advisor = it->second;
		sNotify(false, advisor, kSC4MessageAdvisors_AdvisorRemoved);
		std::vector<sSubscription> found;
		FindSubscriptions(mEventSubscribers, advisor, found);
		RemoveSubscriptions(mEventSubscribers, found);
		mAdvisors.erase(it);
		return true;
	}
	return false;
}
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
