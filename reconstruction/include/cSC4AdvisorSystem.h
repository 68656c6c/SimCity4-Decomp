#ifndef SC4_CSC4ADVISORSYSTEM_H
#define SC4_CSC4ADVISORSYSTEM_H
// cSC4AdvisorSystem (class ID 0x4A0DD616): keeps the advisors, their script interpreter, and the advisor window. 0xA8 bytes (0x0041B220 allocates
// them), constructor 0x0041A990, destructor 0x0041A0D0. QueryInterface (0x00418640) shows the interfaces.
//   base                                vtable
//   +0x00 cISC4AdvisorSystem            0x00A82AC8, 29 slots: 23 of the interface and 6 of this class
//   +0x04 cIGZMessageTarget2            0x00A82AB4
//   +0x08 cIGZMessageTarget             0x00A82AA4
//   +0x0C cSC4AdvisorSystemSingleton    0x00A82AA0
//   +0x10 cIGZSerializable              0x00A82A88
//   +0x14 cRZUnknown                    0x00A82A70
//
// Names of functions: those of the Mac build. names/mac64_pairs.tsv and mac64_pairs_2.tsv give the address of about half of
// them, those of the interface are in cISC4AdvisorSystem.h, and the others follow from what they do:
// slot 25 (0x00418820) calls ShowWindow, slot 26 HideWindow, slot 27 returns the byte that says whether the window is visible, and slot 28 gives the
// window up. The names of the members are ours; the comments say what shows them.
#include <stddef.h>
#include <functional>
#include <map>
#include <set>
#include <vector>
#include "gzcom.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cIGZWinProc.h"
#include "cISC4Advice.h"
#include "cISC4Advisor.h"
#include "cISC4AdvisorSystem.h"
#include "cISCLua.h"
#include "cRZAutoRefCount.h"
#include "cRZRandom.h"
#include "cRZTimer.h"
#include "cRZUnknown.h"

class cISC4AdviceSubject;

// Replaces the tokens of a text by their values (Mac class cSCStringDetokenizer). Only its references are counted here; the methods are not
// written out. Init (0x0041B570) calls slot 7, AddUnknownTokenReplacementMethod.
class cISCStringDetokenizer : public cIGZUnknown
{
};

extern cISC4AdvisorSystem *gAdvisorSystem;   // 0x00B207C0, the one instance

// The advisor window. Here only what the advisor system calls; the constructor source (0x0041DB50) shows the members. 0x70 bytes (0x004187B0
// allocates them), vtable 0x00A83548 and, for the messages, 0x00A83538.
class cSC4AdvisorUIAdvisorWinProc : public cIGZWinProc, public cIGZMessageTarget2
{
public:
	cSC4AdvisorUIAdvisorWinProc();                                           // 0x0041DB50
	virtual ~cSC4AdvisorUIAdvisorWinProc();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);                // 0x0041D400
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoWinProcMessage(cIGZWin *window, cGZMessage &message);
	virtual bool DoWinMsg(cIGZWin *window, uint32_t messageID, uint32_t data1, uint32_t data2, uint32_t data3);
	virtual bool DoMessage(cIGZMessage2 *message);
	void Init();                                                             // 0x0041E320
	void Shutdown();                                                         // 0x0041D830, releases the windows that Init takes
	void ShowWindow();                                                       // 0x0041D650
	void HideWindow();                                                       // 0x0041D710
	bool IsVisible();                                                        // 0x0041D480, returns mVisible

protected:
	char unknown_0x08[0x56 - 0x08];
	bool mVisible;                                                           // +0x56
	char unknown_0x57[0x70 - 0x57];
};

// Sets gAdvisorSystem while the advisor system exists. Its vtable 0x00A829AC has only the destructor (0x00418A10). The name is ours.
class cSC4AdvisorSystemSingleton
{
public:
	cSC4AdvisorSystemSingleton();
	virtual ~cSC4AdvisorSystemSingleton() { gAdvisorSystem = 0; }
};

class cSC4AdvisorSystem : public cISC4AdvisorSystem, public cIGZMessageTarget2, public cIGZMessageTarget, public cSC4AdvisorSystemSingleton,
	public cIGZSerializable, public cRZUnknown
{
public:
	typedef std::map<int32_t, cRZAutoRefCount<cISC4Advisor> > tAdvisors;     // advisor ID -> advisor
	typedef std::set<cISC4Advisor *> tSubscribers;
	typedef std::map<int32_t, tSubscribers> tEventSubscribers;               // event ID -> advisors

	cSC4AdvisorSystem();                                                     // 0x0041A990
	virtual ~cSC4AdvisorSystem();                                            // 0x0041A0D0

	virtual bool QueryInterface(uint32_t iid, void **outPtr);                // 0x00418640
	virtual uint32_t AddRef() { return cRZUnknown::AddRef(); }               // 0x004186E0
	virtual uint32_t Release() { return cRZUnknown::Release(); }             // 0x00449310

	virtual bool Init();                                                     // 0x0041B570
	virtual bool Shutdown();                                                 // 0x0041A3B0
	virtual bool AddAdvisor(cISC4Advisor *advisor);                          // 0x004197E0
	virtual bool RemoveAdvisor(int32_t advisorID);                           // 0x00419BC0
	virtual cISC4Advisor *GetAdvisor(int32_t advisorID);                     // 0x00419070
	virtual std::map<int32_t, cRZAutoRefCount<cISC4Advisor> > &GetAdvisors();   // 0x00520080
	virtual cRZRandom *GetRandom();                                          // 0x00800640
	virtual cISCLua *GetScriptingContext();                                  // 0x0040D390
	virtual bool DoLink(const cIGZString &link);                             // 0x0041B080
	virtual bool SetGlobalValue(const char *name, double value);             // 0x004188E0, slot 13
	virtual bool SetGlobalValue(const char *name, cIGZString *value);        // 0x00418870, slot 12
	virtual bool SetLocalValue(const char *name, double value, cISC4AdviceSubject *subject);   // 0x00419520
	virtual bool PushEvent(int32_t eventID, cISC4AdviceSubject *subject);    // 0x004190B0
	virtual bool SubscribeToEvent(int32_t eventID, cISC4Advisor *advisor);   // 0x0041B370
	virtual bool UnsubscribeFromEvent(int32_t eventID, cISC4Advisor *advisor);   // 0x00419EB0
	virtual void PushContextAdvice(cISC4Advice *advice);                     // 0x00419840
	virtual cISC4Advice *PopContextAdvice();                                 // 0x00418CE0
	virtual cISC4Advice *GetContextAdvice();                                 // 0x00418C10
	virtual int32_t GetAdvicePopupPriorityThreshold();                       // 0x00418780
	virtual int32_t GetDataTag(int32_t kind);                                // 0x00418C30

	virtual cSC4AdvisorUIAdvisorWinProc *GetAdvisorWinProc();                // slot 23, 0x006A0050
	virtual void startAdvisorWindow();                                       // slot 24, 0x004187B0
	virtual void ShowAdvisorWindow();                                        // slot 25, 0x00418820
	virtual void HideAdvisorWindow();                                        // slot 26, 0x00418830
	virtual bool IsAdvisorWindowVisible();                                   // slot 27, 0x00418810
	virtual void RemoveWinProcs();                                           // slot 28, 0x00418840

	virtual bool DoMessage(cIGZMessage2 *message);                           // 0x0041AAC0
	virtual bool DoMessage(cGZMessage &message);                             // 0x004FC900, only returns true

	virtual bool Write(cIGZOStream &out);                                    // 0x00418D10
	virtual bool Read(cIGZIStream &in);                                      // 0x004198B0
	virtual uint32_t GetGZCLSID();                                           // 0x00418630

	static int32_t gc_tag_method(lua_State *state);                          // 0x00418B50, Init sets it as the "gc" method of both tags
	bool register_api(bool global);                                          // 0x00418940, the functions in gLuaRegs
	bool reload_data();                                                      // 0x0041A4F0
	bool load_advisors();                                                    // 0x00419B10
	bool load_advisor(int32_t row);                                          // 0x004199B0
	bool update_advisors();                                                  // 0x00419D60
	void kill_advisors();                                                    // 0x0041A2C0
	void init_advice_popup_priority_thresholds();                            // 0x0041B3A0
	void simulate_all_advisors(int32_t mode);                                // 0x00418C80, calls Simulate(mode) of each
	void tick_self();                                                        // 0x00418730, posts the message 0xCA5501F2, which DoMessage handles

protected:
	friend struct cSC4AdvisorSystemLayout;
	int32_t mPopupThresholds[3];              // +0x1C, "low", "medium" and "high" in ADVICE_POPUP_PRIORITIES_BY_SKILL_LEVEL, 100 without it
	bool mLoadedFromSave;                     // +0x28, set by Read: Init keeps the advisors then. Cleared by the message 0x26D31EC1
	bool mInitialized;                        // +0x29
	cRZRandom mRandom;                        // +0x30
	int32_t mLastDate;                        // +0x48, day number of the last daily run in DoMessage, 0 before the first
	tAdvisors mAdvisors;                      // +0x4C
	cRZAutoRefCount<cISCLua> mScriptingContext;                     // +0x58
	cRZAutoRefCount<cSC4AdvisorUIAdvisorWinProc> mAdvisorWinProc;   // +0x5C
	bool mReloadPending;                      // +0x60, DoMessage reloads the scripts and advisors when it is set
	cRZAutoRefCount<cISCStringDetokenizer> mDetokenizer;            // +0x64, calls gAdviceDetokenizerFunction (0x00417AF0) for unknown tokens
	tEventSubscribers mEventSubscribers;      // +0x68
	std::vector<cRZAutoRefCount<cISC4Advice> > mContextAdvices;     // +0x74, the last one is the current one
	std::vector<long> mDataTags;              // +0x80, Lua tags: [0] advice subjects, [1] strings. Not int: Init calls 0x0051CA60, vector<int> has 0x006151B0
	cRZTimer mTickTimer;                      // +0x90, in milliseconds: while the clock is paused, DoMessage runs the advisors again after 500
};

inline cSC4AdvisorSystemSingleton::cSC4AdvisorSystemSingleton()
{
	gAdvisorSystem = static_cast<cSC4AdvisorSystem *>(this);
}

// compile-time checks of the layout
struct cSC4AdvisorSystemLayout
{
	typedef char Thresholds[offsetof(cSC4AdvisorSystem, mPopupThresholds) == 0x1C ? 1 : -1];
	typedef char Random[offsetof(cSC4AdvisorSystem, mRandom) == 0x30 ? 1 : -1];
	typedef char Advisors[offsetof(cSC4AdvisorSystem, mAdvisors) == 0x4C ? 1 : -1];
	typedef char Detokenizer[offsetof(cSC4AdvisorSystem, mDetokenizer) == 0x64 ? 1 : -1];
	typedef char Subscribers[offsetof(cSC4AdvisorSystem, mEventSubscribers) == 0x68 ? 1 : -1];
	typedef char Contexts[offsetof(cSC4AdvisorSystem, mContextAdvices) == 0x74 ? 1 : -1];
	typedef char Tags[offsetof(cSC4AdvisorSystem, mDataTags) == 0x80 ? 1 : -1];
	typedef char Timer[offsetof(cSC4AdvisorSystem, mTickTimer) == 0x90 ? 1 : -1];
	typedef char Size[sizeof(cSC4AdvisorSystem) == 0xA8 ? 1 : -1];
};

#endif
