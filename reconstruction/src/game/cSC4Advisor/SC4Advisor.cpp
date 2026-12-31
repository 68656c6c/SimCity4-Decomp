// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable (vtable 0xA80884), members from +0x10.
#include "cIGZCOM.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cISC4AdviceSubject.h"
#include "cISC4AdvisorSystem.h"
#include "cISCLua.h"
#include "cRZString.h"
#include "cSC4Advisor.h"

cIGZCOM *GZCOM();

extern const char *gTitleKey;    // 0x00B07C68
extern const char *gMessageKey;  // 0x00B07C64

// interface cISC4Advice (0x8A09F5F5), method order as in the vtable at 0x00A808B8. Not the one of cISC4Advice.h: that has char * for GetTriggerString, GetTextTitle and GetTextMessage, but
// DoMessage (0x00410F30) calls virtual functions of what they return.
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

class cIGZMessage2 : public cIGZUnknown
{
public:
	virtual bool Create(uint32_t iid, void **outPtr) const = 0;
	virtual uint32_t GetType() const = 0;                // +0x10
	virtual void SetType(uint32_t type) = 0;
	virtual bool OpEq(const cIGZMessage2 &other) const = 0;
	virtual bool OpLess(const cIGZMessage2 &other) const = 0;
	virtual bool GetHasData1() const = 0;
	virtual uint32_t GetData1() const = 0;               // +0x24
};

class cRZMessage2Standard : public cIGZUnknown
{
public:
	cRZMessage2Standard();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad_0x4[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType(uint32_t type);                 // +0x14
	virtual bool OpEq(const cRZMessage2Standard &other) const;
	virtual bool OpLess(const cRZMessage2Standard &other) const;
	virtual bool GetHasData1() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1(uint32_t data);                // +0x2C
	virtual void SetVoid1(void *data);
	virtual bool GetHasData2() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2() const;
	virtual void SetData2(uint32_t data);                // +0x40
	virtual void SetVoid2(void *data);
	virtual bool GetHasData3() const;
	virtual uint32_t GetData3() const;
	virtual void *GetVoid3() const;
	virtual void SetData3(uint32_t data);
	virtual void SetVoid3(void *data);
	virtual bool GetHasData4() const;
	virtual uint32_t GetData4() const;
	virtual void *GetVoid4() const;
	virtual void SetData4(uint32_t data);
	virtual void SetVoid4(void *data);
	virtual bool GetHasString() const;
	virtual bool GetString(uint32_t iid, void **outPtr);
	virtual void SetString(cIGZString *str);
	virtual bool GetHasIGZUnknown() const;
	virtual cIGZUnknown *GetIGZUnknown();
	virtual void SetIGZUnknown(cIGZUnknown *unknown);    // +0x84
};

class cIGZMessageServer2 : public cIGZUnknown
{
public:
	virtual bool MessageSend(cRZMessage2Standard *msg) = 0;
	virtual bool MessagePost(cRZMessage2Standard *msg, bool pushFront) = 0;
	virtual bool AddNotification(cIGZMessageTarget2 *target, uint32_t msgType) = 0;
	virtual bool RemoveNotification(cIGZMessageTarget2 *target, uint32_t msgType) = 0;
	virtual void GeneralMessagePostToTarget(cRZMessage2Standard *msg, cIGZMessageTarget2 *target) = 0;
};
extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC
void __cdecl WriteObjectRef(cIGZOStream *out, cIGZUnknown *object);   // 0x005D99A0

class cISC4Simulator : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual class cICalendar *GetSimDate() = 0;         // +0x1C
};
class cICalendar : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void S06() = 0;
	virtual void S07() = 0; virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0;
	virtual void S11() = 0; virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0;
	virtual void S15() = 0; virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0;
	virtual void S19() = 0; virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0;
	virtual void S23() = 0; virtual void S24() = 0; virtual void S25() = 0;
	virtual int32_t GetDay() = 0;                   // +0x68
};
extern cISC4Simulator *gSimulator;   // 0x00B43D5C

// reads the fields of one row of a Lua table (row 0: of the table itself)
class cTablePropertyReader
{
public:
	cTablePropertyReader(cISCLua *lua, const char *tableName, int32_t row)   // 0x004084E0
		: mTop(lua->GetTop()), mRow(row), mLua(lua), mValid(false)
	{
		lua->GetGlobal(tableName);
		int32_t count = lua->GetN(-1);
		mValid = mRow <= count && mRow >= 0;
		if (mValid && row)
		{
			lua->PushNumber((double)row);
			lua->GetTable(-2);
			mValid = lua->IsTable(-1);
		}
	}
	~cTablePropertyReader()                                                 // 0x004085A0
	{
		if (mValid)
			mLua->SetTop(mTop);
	}
	int32_t GetInt(const char *key)                                          // 0x004079A0
	{
		if (mValid)
		{
			mLua->PushString(key);
			mLua->GetTable(-2);
			int32_t value = mLua->ToSint32(-1);
			mLua->Pop(1);
			return value;
		}
		return 0;
	}
	cRZString *GetString(const char *key);                                   // 0x004079F0

	int32_t mTop;
	int32_t mRow;
	cISCLua *mLua;
	bool mValid;
	cRZString mString;
};

bool RZStringFromEncoding(const cIGZString *src, int encoding, cIGZString *dest);   // 0x00911466
static const char *gAdviceTable = "advices";   // 0x00B07C90
static const char *gAdvisorTable = "advisors";   // 0x00B07C94

// where an advice comes from: its row in the advice table and its class
struct sAdviceRow
{
	int32_t row, classID;
	sAdviceRow() : row(0), classID(0) {}
	sAdviceRow(int32_t r, int32_t id) : row(r), classID(id) {}
};

extern cISC4AdvisorSystem *gAdvisorSys;   // 0x00B207C0

#pragma code_seg(".text$0040D380")
uint32_t cSC4Advisor::GetGZCLSID()
{
	return 0xEAC937B4;
}

#pragma code_seg(".text$0040D390")
int32_t cSC4Advisor::GetID() const
{
	return mID;
}

#pragma code_seg(".text$0040D3B0")
void cSC4Advisor::SetName(const cIGZString &name)
{
	mName.Copy(name);
}

#pragma code_seg(".text$0040D3C0")
void cSC4Advisor::SetPersonalName(const cIGZString &name)
{
	mPersonalName.Copy(name);
}

#pragma code_seg(".text$0040D3D0")
tCurrentAdvices &cSC4Advisor::GetCurrentAdvices()
{
	return mCurrentAdvices;
}

#pragma code_seg(".text$0040D3E0")
bool cSC4Advisor::SetHeadAnim(bool male, int32_t anim)
{
	if (anim >= 0 && anim < GetHeadAnimCount(male))
	{
		mHeadIndex = anim;
		mHeadMale = male;
		return true;
	}
	mHeadIndex = -1;
	return false;
}

#pragma code_seg(".text$0040D430")
bool cSC4Advisor::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	case 0x452294AA:
		*outPtr = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	case 0xCA09F544:
		*outPtr = static_cast<cISC4Advisor *>(this);
		AddRef();
		return true;
	case 0xE4FDA3D4:
		*outPtr = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	}
	return cRZUnknown::QueryInterface(iid, outPtr);
}

#pragma code_seg(".text$0040D4B0")
uint32_t GetAdvisorInterfaceID()   // (inferred name) cISC4Advisor-related class id 0xCA09F543
{
	return 0xCA09F543;
}

#pragma code_seg(".text$0040D7A0")
cISC4Advice *cSC4Advisor::GetAdviceByGUID(int32_t guid)
{
	for (std::vector<cAdviceInfo>::iterator it = mAdvices.begin(); it != mAdvices.end(); ++it)
		if (it->advice->GetGUID() == guid)
			return it->advice;
	return 0;
}

#pragma code_seg(".text$0040D7E0")
cISC4Advice *cSC4Advisor::GetAdviceBySessionID(int32_t sessionID) const
{
	for (std::vector<cAdviceInfo>::const_iterator it = mAdvices.begin(); it != mAdvices.end(); ++it)
		if (it->advice->GetSessionID() == sessionID)
			return it->advice;
	return 0;
}

#pragma code_seg(".text$0040D820")
bool cSC4Advisor::Simulate(int32_t mode)
{
	if (mode == 0)
	{
		mDay = gSimulator->GetSimDate()->GetDay();
		simulate_day();
	}
	else if (mode == 1)
	{
		++mMonth;
		simulate_month();
	}
	return true;
}

#pragma code_seg(".text$0040D870")
int32_t cSC4Advisor::GetHeadAnimCount(bool male)
{
	if (male)
		return mMaleHeads.size();
	return mFemaleHeads.size();
}

#pragma code_seg(".text$0040D8A0")
bool cSC4Advisor::CommandWouldTrigger(uint32_t commandID)
{
	for (int n = (int)mAdvices.size(); n != 0;)
	{
		cAdviceInfo *e = &mAdvices[--n];
		if (!e->advice->CheckFlags(0x40) && (uint32_t)e->advice->GetCommandID() == commandID && e->advice->GetTrigger())
			return true;
	}
	return false;
}

#pragma code_seg(".text$0040D910")
void cSC4AdvisorBase::post_self_update(uint32_t a, uint32_t b)
{
	cRZMessage2Standard *msg = new cRZMessage2Standard;
	if (msg)
		msg->AddRef();
	msg->SetType(0xCA8F3DB6);
	msg->SetData1(a);
	msg->SetData2(b);
	gMessageServer->GeneralMessagePostToTarget(msg, static_cast<cIGZMessageTarget2 *>(this));
	msg->Release();
}

#pragma code_seg(".text$0040DA10")
// (parameter order: DoMessage loads target between the pushes of type and post)
static void SendNotification(bool post, cIGZUnknown *target, uint32_t type, uint32_t data)
{
	cRZAutoRefCount<cIGZUnknown> self;
	if (target && !target->QueryInterface(1, self.AsPPVoid()))
		return;
	cRZMessage2Standard *msg = new cRZMessage2Standard;
	if (msg)
		msg->AddRef();
	msg->SetType(type);
	msg->SetIGZUnknown(self);
	msg->SetData1(data);
	if (post)
		gMessageServer->MessagePost(msg, false);
	else
		gMessageServer->MessageSend(msg);
	msg->Release();
}

#pragma code_seg(".text$0040DF20")
void cSC4Advisor::on_advice_activation(cAdviceInfo &info)
{
	info.nextDay = 0;
	info.timeOutDay = info.advice->GetTimeOutInDays() + mDay;
	info.advice->SetFlags(2, true);
	info.advice->SetFlags(8, false);
	SendNotification(true, info.advice, 0x8A09FA64, 0);
	int32_t cmd = info.advice->GetCommandID();
	if (cmd)
		SendNotification(true, static_cast<cRZUnknown *>(this), 0x8A09FA6C, cmd);
}

#pragma code_seg(".text$0040DF90")
void cSC4Advisor::on_advice_deactivation(cAdviceInfo &info)
{
	info.advice->SetFlags(0x40A, false);
	if (info.advice->CheckFlags(4))
		info.nextDay = 0x7FFFFFFF;
	else
		info.nextDay = info.advice->GetFrequencyInDays() + mDay;
	info.timeOutDay = 0;
	info.advice->SetEventSubject(0);
	SendNotification(false, info.advice, 0x8A09FA65, 0);
}

#pragma code_seg(".text$0040D990")
bool cAdviceLess::operator()(const cRZAutoRefCount<cISC4Advice> &a, const cRZAutoRefCount<cISC4Advice> &b) const
{
	int32_t pa = a->GetPriority();
	int32_t pb = b->GetPriority();
	bool r;
	if (pa != pb)
		r = pa < pb;
	else
		r = a.p < b.p;
	return r;
}

#pragma code_seg(".text$0040E9B0")
bool cSC4Advisor::RetireAdvice(cISC4Advice *advice)
{
	if (advice && advice->CheckFlags(2))
	{
		std::map<cRZAutoRefCount<cISC4Advice>, int32_t, cAdviceLess>::iterator it = mCurrentAdvices.find(advice);
		cAdviceInfo *entry = &mAdvices[it->second];
		mCurrentAdvices.erase(it);
		on_advice_deactivation(*entry);
		return true;
	}
	return false;
}

#pragma code_seg(".text$0040EEC0")
bool cSC4Advisor::PushEvent(int32_t eventID, cISC4AdviceSubject *subject)
{
	cRZAutoRefCount<cIGZUnknown> rc(subject);
	std::pair<int32_t, cRZAutoRefCount<cIGZUnknown> > p(eventID, rc);
	mEvents.push_back(p);
	return true;
}

#pragma code_seg(".text$0040E2E0")
bool cSC4Advisor::Write(cIGZOStream &out)
{
	out.SetUint16(3);
	out.SetSint32(mRow);
	out.SetGZStr(mName);
	out.SetGZStr(mPersonalName);
	out.SetSint32(mMonth);
	out.SetSint32(mDay);
	out.SetSint32(mID);
	out.SetSint32(mCursor);
	int n = (int)mAdvices.size();
	out.SetSint32(n);
	for (int i = 0; i < n; ++i)
	{
		cAdviceInfo *e = &mAdvices[i];
		WriteObjectRef(&out, e->advice);
		out.SetSint32(e->timeOutDay);
		out.SetSint32(e->lastMonth);
		out.SetSint32(e->nextDay);
		bool cur = e->advice->CheckFlags(2) != 0;
		out.SetSint8(cur);
		int32_t ev = e->advice->GetEventID();
		out.SetSint32(ev);
	}
	int count = 0;
	for (std::list<std::pair<int32_t, cRZAutoRefCount<cIGZUnknown> > >::iterator it = mEvents.begin(); it != mEvents.end(); ++it)
		++count;
	out.SetSint32(count);
	for (std::list<std::pair<int32_t, cRZAutoRefCount<cIGZUnknown> > >::iterator it = mEvents.begin(); it != mEvents.end(); ++it)
	{
		out.SetSint32(it->first);
		WriteObjectRef(&out, it->second);
	}
	return !out.GetError();
}

#pragma code_seg(".text$0040ED30")
bool cSC4Advisor::Shutdown()
{
	if (mSubscribed)
	{
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEA917750);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x8A917759);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x4A91DD6E);
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x4A92ECEF);
		mSubscribed = false;
	}
	mDay = 0;
	mMonth = 0;
	mCurrentAdvices.clear();
	SendNotification(false, static_cast<cRZUnknown *>(this), 0x8A09FA67, 0);
	uint32_t lastEvent = 0;
	cISC4AdvisorSystem *system = gAdvisorSys;
	while (!mEventAdvices.empty())
	{
		uint32_t event = mEventAdvices.begin()->first;
		if (lastEvent != event)
		{
			lastEvent = event;
			system->UnsubscribeFromEvent(event, static_cast<cISC4Advisor *>(this));
		}
		mEventAdvices.erase(mEventAdvices.begin());
	}
	while (!mAdvices.empty())
	{
		mAdvices.back().advice->Shutdown();
		mAdvices.pop_back();
	}
	return true;
}

#pragma code_seg(".text$0040F460")
void cSC4Advisor::simulate_day()
{
	int32_t count = mAdvices.size();
	if (count == 0)
		return;
	for (int32_t n = (int32_t)(count * 0.033333335f + 1.0f); n != 0; --n)
	{
		if (mCursor >= count)
			mCursor = 0;
		cAdviceInfo *entry = &mAdvices[mCursor];
		if (!entry->advice->CheckFlags(2) && !entry->advice->CheckFlags(0x40) &&
			entry->nextDay <= mDay && entry->lastMonth < mMonth)
		{
			entry->lastMonth = mMonth;
			if (entry->advice->GetTrigger())
			{
				mCurrentAdvices[entry->advice] = mCursor;
				on_advice_activation(*entry);
			}
		}
		mCursor++;
	}
	std::map<cRZAutoRefCount<cISC4Advice>, int32_t, cAdviceLess>::iterator it = mCurrentAdvices.begin();
	if (it != mCurrentAdvices.end())
	{
		// a do loop: with while or for cl also expands the second SendNotification, which the original calls
		do
		{
			std::map<cRZAutoRefCount<cISC4Advice>, int32_t, cAdviceLess>::iterator cur = it++;
			cAdviceInfo *entry = &mAdvices[cur->second];
			if ((entry->timeOutDay <= mDay && !entry->advice->CheckFlags(0x8000)) ||
				entry->advice->CheckFlags(8) ||
				(!entry->advice->CheckFlags(0x100) && !entry->advice->GetTrigger()))
			{
				mCurrentAdvices.erase(cur);
				on_advice_deactivation(*entry);
			}
			else if (entry->advice->CheckFlags(0x10))
			{
				entry->advice->UpdateText();
				SendNotification(false, entry->advice, 0x8A09FA66, 0);
			}
		} while (it != mCurrentAdvices.end());
	}
	simulate_day_events();
}

#pragma code_seg(".text$0040FEA0")
cSC4Advisor::cSC4Advisor()
	: mRow(0), mName(), mPersonalName(), mMonth(0), mDay(0), mID(0), mCursor(0), mAdviceType(0),
	  mHeadIndex(-1), mHeadMale(true), mSubscribed(false)
{
}

#pragma code_seg(".text$0040F250")
cSC4Advisor::~cSC4Advisor()
{
}

#pragma code_seg(".text$004100D0")
cISC4Advisor *CreateAdvisor()
{
	return new cSC4Advisor;
}

#pragma code_seg(".text$00410100")
// reads the advisor's row and its advices from the Lua tables: advices that are gone are removed, new ones created
bool cSC4Advisor::Init(int32_t advisorRow)
{
	cISC4AdvisorSystem *system = gAdvisorSys;
	cISCLua *lua = system->GetScriptingContext();
	mRow = advisorRow;
	{
		cTablePropertyReader reader(lua, gAdvisorTable, advisorRow);
		if (reader.mValid)
		{
			int32_t advisorID = reader.GetInt("id");
			if (mID != 0 && mID != advisorID)
				return false;
			mID = advisorID;

			cRZString caption(*reader.GetString("caption"));
			mName.Assign(caption.ToChar());
			if (!mName.Load(true, 0))
			{
				RZStringFromEncoding(&caption, 1252, &caption);
				mName.Copy(caption);
			}
			int32_t separator = mName.Find("|", 0, true);
			if (separator != -1)
				mName.Copy(mName.Left(separator));

			cRZString name(*reader.GetString("name"));
			if (!name.empty())
			{
				mPersonalName.Assign(name.ToChar());
				if (!mPersonalName.Load(true, 0))
				{
					RZStringFromEncoding(&name, 1252, &name);
					mPersonalName.Copy(name);
				}
			}
			mAdviceType = reader.GetInt("advice_type");
			SendNotification(true, static_cast<cRZUnknown *>(this), 0x8A09FA68, 0);
		}
		else
			return false;
	}

	std::map<uint32_t, sAdviceRow> rows;
	{
		cTablePropertyReader table(lua, gAdviceTable, 0);
		if (!table.mValid)
			return false;
	}
	lua->GetGlobal(gAdviceTable);
	int32_t count = lua->GetN(-1);
	lua->Pop(1);
	for (int32_t row = 1; row <= count; ++row)
	{
		cTablePropertyReader reader(lua, gAdviceTable, row);
		if (reader.mValid && reader.GetInt("type") == mAdviceType)
		{
			int32_t guid = reader.GetInt("guid");
			int32_t classID = reader.GetInt("class_id");
			if (guid && classID)
				rows[guid] = sAdviceRow(row, classID);
		}
	}

	while (!mCurrentAdvices.empty())
	{
		mCurrentAdvices.begin()->first->SetFlags(2, false);
		mCurrentAdvices.erase(mCurrentAdvices.begin());
	}
	SendNotification(false, static_cast<cRZUnknown *>(this), 0x8A09FA67, 0);

	std::vector<cAdviceInfo *> removed;
	std::vector<cAdviceInfo>::iterator it = mAdvices.begin();
	std::vector<cAdviceInfo>::iterator end = mAdvices.end();
	while (it != end)
	{
		cISC4Advice *advice = it->advice;
		std::map<uint32_t, sAdviceRow>::iterator found = rows.find(advice->GetGUID());
		if (found == rows.end())
		{
			removed.push_back(it);
		}
		else
		{
			int32_t row = found->second.row;
			if (!advice->Init(row))
			{
				advice->SetFlags(0x800, false);
				removed.push_back(it);
			}
			else if (advice->CheckFlags(0x800))
			{
				removed.push_back(it);
			}
			if (!advice->CheckFlags(0x800))
				rows.erase(found);
		}
		++it;
	}
	while (!removed.empty())
	{
		cAdviceInfo *entry = removed.back();
		cISC4Advice *advice = entry->advice;
		RetireAdvice(advice);
		advice->Shutdown();
		mAdvices.erase(entry);
		removed.pop_back();
	}

	std::map<uint32_t, sAdviceRow>::iterator added = rows.begin();
	std::map<uint32_t, sAdviceRow>::iterator lastAdded = rows.end();
	while (added != lastAdded)
	{
		int32_t row = added->second.row;
		int32_t classID = added->second.classID;
		cRZAutoRefCount<cISC4Advice> advice;
		if (GZCOM()->GetClassObject(classID, 0x8A09F5F5, advice.AsPPVoid()) && advice->Init(row))
		{
			cAdviceInfo entry;
			advice->SetAdvisorID(GetID());
			entry.advice = advice;
			entry.nextDay = mDay;
			entry.timeOutDay = 0;
			entry.lastMonth = mMonth - 1;
			mAdvices.push_back(entry);
		}
		++added;
	}

	mEventAdvices.clear();
	int32_t adviceCount = mAdvices.size();
	for (int32_t i = 0; i < adviceCount; ++i)
	{
		cISC4Advice *advice = mAdvices[i].advice;
		if (advice->CheckFlags(0x40))
		{
			int32_t event = advice->GetEventID();
			mEventAdvices.insert(std::pair<const int32_t, int32_t>(event, i));
			system->SubscribeToEvent(event, static_cast<cISC4Advisor *>(this));
		}
	}
	load_heads();
	if (!mSubscribed)
	{
		gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEA917750);
		gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x8A917759);
		gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x4A91DD6E);
		gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x4A92ECEF);
		mSubscribed = true;
	}
	return true;
}

#pragma code_seg(".text$0040FFF0")
cSC4AdvisorBase::cSC4AdvisorBase()
	: mUpdateVariables(true), mBaseSubscribed(false), mUpdateFlags(0)
{
}

#pragma code_seg(".text$0040FCC0")
cSC4AdvisorBase::~cSC4AdvisorBase()
{
}

#pragma code_seg(".text$00410DD0")
cISC4Advisor *CreateAdvisorBase()
{
	return new cSC4AdvisorBase;
}

#pragma code_seg(".text$00420130")
void cSC4AdvisorBase::simulate_month()
{
	update_variables();
}

#pragma code_seg(".text$00410E30")
bool cSC4AdvisorBase::Init(int32_t advisorRow)
{
	if (cSC4Advisor::Init(advisorRow))
	{
		mUpdateVariables = true;
		if (!mBaseSubscribed)
		{
			mBaseSubscribed = true;
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x99EF1142);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x99EF1143);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x26D31EC1);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEA8AE29A);
			gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0xC2C09554);
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$00410F30")
bool PostMessageWithData(uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3, uint32_t data4, uint32_t data5);   // 0x005F98C0

bool cSC4Advisor::DoMessage(cIGZMessage2 *msg)
{
	// The first three vector loops are do loops: with for loops cl also expands ~cRZString (0x00414250) and SendNotification
	// outside the loops, where the original calls them.
	switch (msg->GetType())
	{
	case 0x4A92ECEF:
	{
		uint32_t guid = msg->GetData1();
		cISC4Advice *advice = 0;
		std::vector<cAdviceInfo>::iterator it = mAdvices.begin();
		if (it != mAdvices.end())
		{
			do
			{
				if (it->advice->GetGUID() == guid || it->advice->GetTextTitleGUID() == guid || it->advice->GetTextMessageGUID() == guid)
				{
					advice = it->advice;
					break;
				}
				++it;
			} while (it != mAdvices.end());
		}
		if (advice)
		{
			cRZString text;
			advice->UpdateText();
			text.reserve(0x800);
			text.append("------------------------------------------\n");
			text.Append(cRZString().Sprintf("-- Advice %08x -----------------------\n", advice->GetGUID()));
			text.append("\t\t\t*Trigger*==\n");
			text.Append(cRZString().Sprintf("\t%s\n", advice->GetTriggerString()->ToChar()));
			text.append("\t\t\t*Title*==\n");
			text.Append(cRZString().Sprintf("\t%s\n", advice->GetTextTitle()->ToChar()));
			text.append("\t\t\t*Message*==\n");
			text.Append(cRZString().Sprintf("\t%s\n\n", advice->GetTextMessage()->ToChar()));
		}
		break;
	}
	case 0x4A91DD6E:
	{
		uint32_t guid = msg->GetData1();
		std::vector<cAdviceInfo>::iterator it = mAdvices.begin();
		int32_t index;
		if (guid != mID)
		{
			cISC4Advice *advice = 0;
			if (it != mAdvices.end())
			{
				do
				{
					if (it->advice->GetGUID() == guid || it->advice->GetTextTitleGUID() == guid || it->advice->GetTextMessageGUID() == guid)
					{
						advice = it->advice;
						index = it - mAdvices.begin();
						break;
					}
					++it;
				} while (it != mAdvices.end());
			}
			if (advice && !advice->CheckFlags(2))
			{
				cAdviceInfo *entry = &mAdvices[index];
				if (!advice->CheckFlags(0x80) && advice->GetTriggerString()->Find(cRZString("=(0)"), 0, true) == -1)
				{
					advice->SetFlags(0x600, true);
					entry->lastMonth = mMonth;
					entry->advice->SetEventSubject(0);
					mCurrentAdvices[entry->advice] = index;
					on_advice_activation(*entry);
				}
			}
		}
		else
		{
			if (it != mAdvices.end())
			{
				do
				{
					cISC4Advice *advice = it->advice;
					index = it - mAdvices.begin();
					if (advice && !advice->CheckFlags(2))
					{
						cAdviceInfo *entry = &mAdvices[index];
						if (!advice->CheckFlags(0x80) && advice->GetTriggerString()->Find(cRZString("=(0)"), 0, true) == -1)
						{
							advice->SetFlags(0x400, true);
							entry->lastMonth = mMonth;
							entry->advice->SetEventSubject(0);
							mCurrentAdvices[entry->advice] = index;
							on_advice_activation(*entry);
						}
					}
					++it;
				} while (it != mAdvices.end());
			}
			PostMessageWithData(0xEA917750, 1, 0, 0, 0, 0);
		}
		break;
	}
	case 0xEA917750:
	{
		bool on = msg->GetData1() != 0;
		for (std::vector<cAdviceInfo>::iterator it = mAdvices.begin(); it != mAdvices.end(); ++it)
			it->advice->SetFlags(0x200, on);
	}
	// fall through
	case 0x8A917759:
	{
		std::map<cRZAutoRefCount<cISC4Advice>, int32_t, cAdviceLess> pending(mCurrentAdvices);
		mCurrentAdvices.clear();
		SendNotification(false, static_cast<cRZUnknown *>(this), 0x8A09FA67, 0);
		mCurrentAdvices = pending;
		for (std::map<cRZAutoRefCount<cISC4Advice>, int32_t, cAdviceLess>::iterator it = mCurrentAdvices.begin(); it != mCurrentAdvices.end(); ++it)
		{
			cISC4Advice *advice = it->first;
			advice->SetFlags(2, false);
			advice->SetFlags(2, true);
			SendNotification(false, advice, 0x8A09FA64, 0);
		}
		break;
	}
	}
	return true;
}

#pragma code_seg(".text$0040EF30")
bool cSC4AdvisorBase::Shutdown()
{
	if (cSC4Advisor::Shutdown())
	{
		if (mBaseSubscribed)
		{
			mBaseSubscribed = false;
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x99EF1142);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x99EF1143);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x26D31EC1);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xEA8AE29A);
			gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0xC2C09554);
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$0040FCE0")
void cSC4AdvisorBase::simulate_day()
{
	if (mUpdateVariables)
	{
		update_variables();
		mUpdateVariables = false;
	}
	cSC4Advisor::simulate_day();
}

#pragma code_seg()

#pragma code_seg()
class cSC4AdvisorCitySituations_00413730 : public cSC4AdvisorBase
{
public:
	virtual bool RetireAdvice(cISC4Advice *advice);
};
#pragma code_seg(".text$00413730")
bool cSC4AdvisorCitySituations_00413730::RetireAdvice(cISC4Advice *advice)
{
    if (advice && advice->CheckFlags(2))
    {
        std::map<cRZAutoRefCount<cISC4Advice>, int32_t, cAdviceLess>::iterator it = mCurrentAdvices.find(advice);
        if (it != mCurrentAdvices.end())
        {
            uint32_t idx = it->second;
            if (idx < mAdvices.size())
            {
                cAdviceInfo *entry = &mAdvices[idx];
                mCurrentAdvices.erase(it);
                on_advice_deactivation(*entry);
            }
        }
        return true;
    }
    return false;
}
#pragma code_seg()
// @place 0040E260 ??$__copy@PAUsAdviceEntry@@PAU1@H@_STL@@YAPAUsAdviceEntry@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z
// @place 0040EB00 ??4?$_Rb_tree@V?$cAdvRef@VcISC4Advice@@@@U?$pair@$$CBV?$cAdvRef@VcISC4Advice@@@@H@_STL@@U?$_Select1st@U?$pair@$$CBV?$cAdvRef@VcISC4Advice@@@@H@_STL@@@3@UcAdviceLess@@V?$allocator@U?$pair@$$CBV?$cAdvRef@VcISC4Advice@@@@H@_STL@@@3@@_STL@@QAEAAV01@ABV01@@Z
// @place 0040FD90 ?_M_insert_overflow@?$vector@UsAdviceEntry@@V?$allocator@UsAdviceEntry@@@_STL@@@_STL@@IAEXPAUsAdviceEntry@@ABU3@ABU__false_type@2@I_N@Z
// @place 0040F0C0 ??0?$_Rb_tree@V?$cAdvRef@VcISC4Advice@@@@U?$pair@$$CBV?$cAdvRef@VcISC4Advice@@@@H@_STL@@U?$_Select1st@U?$pair@$$CBV?$cAdvRef@VcISC4Advice@@@@H@_STL@@@3@UcAdviceLess@@V?$allocator@U?$pair@$$CBV?$cAdvRef@VcISC4Advice@@@@H@_STL@@@3@@_STL@@QAE@ABV01@@Z
// @place 0040E960 ??1?$map@IUsAdviceRow@@U?$less@I@_STL@@V?$allocator@U?$pair@$$CBIUsAdviceRow@@@_STL@@@3@@_STL@@QAE@XZ
// @place 0040DAB0 ?_M_erase@?$_Rb_tree@IU?$pair@$$CBIUsAdviceRow@@@_STL@@U?$_Select1st@U?$pair@$$CBIUsAdviceRow@@@_STL@@@2@U?$less@I@2@V?$allocator@U?$pair@$$CBIUsAdviceRow@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBIUsAdviceRow@@@_STL@@@2@@Z
// @place 00410F00 ?append@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@PBD@Z
