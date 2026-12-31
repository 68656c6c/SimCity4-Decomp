#ifndef SC4_CSC4ADVISOR_H
#define SC4_CSC4ADVISOR_H
// cSC4Advisor (class ID 0xEAC937B4): the base class of all advisors and of cSC4MySim, 0xB8 bytes, constructor 0x0040FEA0.
// cSC4AdvisorBase: the base class of the seven city advisors, 0xC0 bytes, constructor 0x0040FFF0. It subscribes to five more messages and
// keeps the Lua variables of its advisor up to date.
//
// Both are classes of the original: the class tables of the Mac build have them with these bases, and each has vtables of its own.
//   base                      cSC4Advisor   cSC4AdvisorBase
//   +0x00 cRZUnknown          0x00A81204    0x00A812CC
//   +0x08 cISC4Advisor        0x00A811B0    0x00A81278
//   +0x0C cIGZSerializable    0x00A81194    0x00A81260
//   +0x10 cIGZMessageTarget2  0x00A81184    0x00A81250
// QueryInterface (0x0040D430) answers 0x452294AA with the last base; that is the ID of cIGZMessageTarget2.
//
// Layout: the constructors set and the destructor (0x0040F250) destroys the members at these offsets. The names of virtual functions, and of the
// functions marked "Mac", are those of the Mac build. The names of the members are ours; the comments say what shows them.
// Include cISC4Advice.h as well: cISC4Advice is only declared here.
#include <stddef.h>
#include <list>
#include <map>
#include <utility>
#include <vector>
#include "gzcom.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4Advisor.h"
#include "cRZAutoRefCount.h"
#include "cRZUnknown.h"
#include "cSLString.h"

// The string of a text resource, as advisors and advices use it (vtable 0x00A812F8: 29 slots, all the same as in that of cSLString, 0x00A85478).
// The Mac build calls it cADVString, with the base cSLString. The name here is still our own, because reconstruction/decompiled.txt has it for
// the deleting destructor 0x00440F00.
class cTextRef : public cSLString
{
public:
	cTextRef() {}
	cTextRef(const char *s);     // 0x00417A30, Mac: the constructor of cADVString
	void Assign(const char *s);   // 0x00417A00, Mac: cADVString::FromScriptText
	virtual cIGZString &operator=(const cIGZString &other) { return cRZString::operator=(other); }   // slot 13, 0x0040FE90, also in cSLString
};

// The pointers to advices are assigned with a test for self-assignment, as in the out of line copy at 0x0054DB10; 0x00422B40 shows it expanded.
template <> inline cRZAutoRefCount<cISC4Advice> &cRZAutoRefCount<cISC4Advice>::operator=(const cRZAutoRefCount<cISC4Advice> &other)
{
	if (&other != this)
		*this = other.p;
	return *this;
}

// the order of the current advices: by priority, then by address
struct cAdviceLess
{
	bool operator()(const cRZAutoRefCount<cISC4Advice> &a, const cRZAutoRefCount<cISC4Advice> &b) const;   // 0x0040D990
};

class cSC4Advisor : public cRZUnknown, public cISC4Advisor, public cIGZSerializable, public cIGZMessageTarget2
{
public:
	// one advice of this advisor (Mac: cSC4Advisor::cAdviceInfo), 16 bytes
	struct cAdviceInfo
	{
		cRZAutoRefCount<cISC4Advice> advice;
		int32_t nextDay;      // +0x04, not considered before this day: today + GetFrequencyInDays() when the advice is retired, 0x7FFFFFFF if it has flag 4
		int32_t timeOutDay;   // +0x08, retired on this day unless it has flag 0x8000: today + GetTimeOutInDays() when it becomes current
		int32_t lastMonth;    // +0x0C, mMonth when its trigger was last evaluated: once a month at most
	};

	cSC4Advisor();                           // 0x0040FEA0
	virtual ~cSC4Advisor();                  // 0x0040F250

	virtual bool QueryInterface(uint32_t iid, void **outPtr);                 // 0x0040D430
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }
	virtual uint32_t Release() { return cRZUnknown::Release(); }

	virtual bool Init(int32_t advisorRow);                                    // 0x00410100
	virtual bool Shutdown();                                                 // 0x0040ED30
	virtual int32_t GetID() const;                                           // 0x0040D390
	virtual cRZString *GetName() const;                                      // 0x0040D3A0
	virtual void SetName(const cIGZString &name);                            // 0x0040D3B0
	virtual cRZString *GetPersonalName() const;                              // 0x00800640
	virtual void SetPersonalName(const cIGZString &name);                    // 0x0040D3C0
	virtual tCurrentAdvices &GetCurrentAdvices() const;                      // 0x0040D3D0, both
	virtual tCurrentAdvices &GetCurrentAdvices();
	virtual cISC4Advice *GetAdviceByGUID(int32_t guid);                      // 0x0040D7A0
	virtual cISC4Advice *GetAdviceBySessionID(int32_t sessionID) const;      // 0x0040D7E0
	virtual bool Simulate(int32_t mode);                                     // 0x0040D820, 0: a day, 1: a month
	virtual int32_t GetHeadAnimCount(bool male);                             // 0x0040D870
	virtual bool SetHeadAnim(bool male, int32_t index);                      // 0x0040D3E0
	virtual int32_t GetHeadAnimID(int32_t unknown);                          // 0x0040F3A0
	virtual bool PushEvent(int32_t eventID, cISC4AdviceSubject *subject);    // 0x0040EEC0
	virtual bool CommandWouldTrigger(uint32_t commandID);                    // 0x0040D8A0
	virtual bool RetireAdvice(cISC4Advice *advice);                          // 0x0040E9B0

	virtual bool Write(cIGZOStream &out);                                    // 0x0040E2E0
	virtual bool Read(cIGZIStream &in);                                      // 0x00410AF0
	virtual uint32_t GetGZCLSID();                                           // 0x0040D380

	virtual bool DoMessage(cIGZMessage2 *msg);                               // 0x00410F30

	virtual void simulate_day();                                             // slot 6, 0x0040F460
	virtual void simulate_day_events();                                      // slot 7, 0x0040F710
	virtual void simulate_month();                                           // slot 8, 0x00407990 (empty)

	void on_advice_activation(cAdviceInfo &info);                            // 0x0040DF20, Mac
	void on_advice_deactivation(cAdviceInfo &info);                          // 0x0040DF90, Mac
	bool load_heads();                                                       // 0x0040FA10, Mac
	bool IsHeadValid() const;                                                // our name, inline: the original expands it in load_heads

protected:
	friend struct cSC4AdvisorLayout;
	int32_t mRow;                             // +0x14, row in the Lua table "advisors" (the argument of Init)
	cTextRef mName;                           // +0x18, "caption" there
	cTextRef mPersonalName;                   // +0x38, "name" there
	int32_t mMonth;                           // +0x58, counted up by Simulate(1)
	int32_t mDay;                             // +0x5C, day of the last Simulate(0)
	int32_t mID;                              // +0x60, "id" in the table
	int32_t mCursor;                          // +0x64, index of the advice that simulate_day looks at next: it takes a 30th of them each day
	int32_t mAdviceType;                      // +0x68, "advice_type" in the table: the advices with this "type" belong to the advisor
	std::multimap<int32_t, int32_t> mEventAdvices;   // +0x6C, event ID -> index in mAdvices
	tCurrentAdvices mCurrentAdvices;          // +0x78, advice -> index in mAdvices
	std::vector<cAdviceInfo> mAdvices;        // +0x84
	int32_t mHeadIndex;                       // +0x90, -1: none
	bool mHeadMale;                           // +0x94
	std::vector<long> mMaleHeads;             // +0x98, rows with "advisor_gender" 1. Not int: 0x0040FA10 calls 0x0051CA60, vector<int> has 0x006151B0
	std::vector<long> mFemaleHeads;           // +0xA4
	std::list<std::pair<int32_t, cRZAutoRefCount<cIGZUnknown> > > mEvents;   // +0xB0, from PushEvent, handled by simulate_day_events
	bool mSubscribed;                         // +0xB4, to its four messages (Init, Shutdown)
};

class cSC4AdvisorBase : public cSC4Advisor
{
public:
	cSC4AdvisorBase();                       // 0x0040FFF0
	virtual ~cSC4AdvisorBase();              // 0x0040FCC0

	virtual bool Init(int32_t advisorRow);    // 0x00410E30
	virtual bool Shutdown();                 // 0x0040EF30
	virtual bool DoMessage(cIGZMessage2 *msg);   // 0x00411570
	virtual void simulate_day();             // 0x0040FCE0
	virtual void simulate_month();           // 0x00420130
	virtual void update_variables();         // slot 9, 0x00407990 (empty)

	void post_self_update(uint32_t data1, uint32_t data2);   // 0x0040D910, Mac: posts the message 0xCA8F3DB6 to this advisor

protected:
	friend struct cSC4AdvisorLayout;
	bool mUpdateVariables;                    // +0xB8, the next simulate_day calls update_variables
	bool mBaseSubscribed;                     // +0xB9, to the five messages of this class (Init, Shutdown)
	int32_t mUpdateFlags;                     // +0xBC, what the self-update that is under way has to do; 0: none was posted. The bits differ by advisor
};

// compile-time checks of the layout
struct cSC4AdvisorLayout
{
	typedef char Entry[sizeof(cSC4Advisor::cAdviceInfo) == 0x10 ? 1 : -1];
	typedef char Name[offsetof(cSC4Advisor, mName) == 0x18 ? 1 : -1];
	typedef char Month[offsetof(cSC4Advisor, mMonth) == 0x58 ? 1 : -1];
	typedef char Current[offsetof(cSC4Advisor, mCurrentAdvices) == 0x78 ? 1 : -1];
	typedef char Heads[offsetof(cSC4Advisor, mMaleHeads) == 0x98 ? 1 : -1];
	typedef char Subscribed[offsetof(cSC4Advisor, mSubscribed) == 0xB4 ? 1 : -1];
	typedef char Size[sizeof(cSC4Advisor) == 0xB8 ? 1 : -1];
	typedef char Flags[offsetof(cSC4AdvisorBase, mUpdateFlags) == 0xBC ? 1 : -1];
	typedef char BaseSize[sizeof(cSC4AdvisorBase) == 0xC0 ? 1 : -1];
};

#endif
