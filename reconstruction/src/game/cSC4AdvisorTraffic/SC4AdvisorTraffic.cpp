#include <string>
#include <set>
#include "cISC4Advice.h"
#include "cISC4AdvisorSystem.h"
#include "cRZString.h"
#include "cSC4Advisor.h"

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

extern cISC4AdvisorSystem *gAdvisorSys;   // 0x00B207C0

// ---- stand-in service interfaces (only the used slots)
class cISC4SimpleOccupant : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05() = 0; virtual void *AsPropertyHolder() = 0;
	virtual int32_t GetType() = 0;                      // +0x1C
	virtual void S08() = 0; virtual void S09() = 0; virtual void S10() = 0; virtual void S11() = 0;
	virtual void S12() = 0; virtual void S13() = 0; virtual void S14() = 0; virtual void S15() = 0;
	virtual void S16() = 0; virtual void S17() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsOccupantGroup(uint32_t group) = 0;   // +0x58
};

// ---- cSC4AdvisorTraffic (vtable 0xA82FEC); members +0xC0 set<uint32_t>, +0xCC bool
class cSC4AdvisorTraffic : public cSC4AdvisorBase
{
public:
	cSC4AdvisorTraffic();                      // 0x0041C080
	virtual ~cSC4AdvisorTraffic();             // 0x0041BF60

	virtual bool Init(int32_t id);             // 0x0041B800
	virtual bool Shutdown();                   // 0x0041B850
	virtual uint32_t GetGZCLSID();             // 0x0041B7F0
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x0041D250
	virtual void update_variables();           // 0x0041C1A0
	void update_occupant_variables();          // 0x0041B8D0
protected:
	std::set<uint32_t> mC0;                    // +0xC0
	bool mCC;                                  // +0xCC
};

#pragma code_seg(".text$0041B7F0")
uint32_t cSC4AdvisorTraffic::GetGZCLSID()
{
	return 0x4A3AD3E1;
}

#pragma code_seg(".text$0041C080")
cSC4AdvisorTraffic::cSC4AdvisorTraffic()
	: mCC(false)
{
}

#pragma code_seg(".text$0041BF60")
cSC4AdvisorTraffic::~cSC4AdvisorTraffic()
{
}

#pragma code_seg(".text$0041C170")
cISC4Advisor *CreateAdvisorTraffic()
{
	return new cSC4AdvisorTraffic;
}

#pragma code_seg(".text$0041B800")
bool cSC4AdvisorTraffic::Init(int32_t id)
{
	if (!mCC)
	{
		gMessageServer->AddNotification(static_cast<cIGZMessageTarget2 *>(this), 0x4C04DE69);
		mCC = true;
	}
	mUpdateVariables = true;
	return cSC4AdvisorBase::Init(id);
}

#pragma code_seg(".text$0041B850")
bool cSC4AdvisorTraffic::Shutdown()
{
	if (mCC)
	{
		gMessageServer->RemoveNotification(static_cast<cIGZMessageTarget2 *>(this), 0x4C04DE69);
		mCC = false;
	}
	return cSC4AdvisorBase::Shutdown();
}

#pragma code_seg(".text$0041D250")
bool cSC4AdvisorTraffic::DoMessage(cIGZMessage2 *pmsg)
{
	cRZMessage2Standard *msg = (cRZMessage2Standard *)pmsg;
	switch (msg->GetType())
	{
	case 0x4C04DE69:
		if (msg->GetData1() == 2)
			mC0.erase((uint32_t)msg->GetIGZUnknown());
		else if (msg->GetData1() == 1)
			mC0.insert((uint32_t)msg->GetIGZUnknown());
		if (gAdvisorSys)
			gAdvisorSys->SetGlobalValue("g_car_zot_count", (double)mC0.size());
		return true;
	case 0x99EF1142:
	case 0x99EF1143:
	{
		cISC4SimpleOccupant *occ = (cISC4SimpleOccupant *)msg->GetVoid1();
		if (occ->GetType() == 0x278128A0 || occ->GetType() == 0xC772BF98)
		{
			if (mUpdateFlags == 0)
				post_self_update(0, 0);
			mUpdateFlags |= 3;
		}
		cSC4AdvisorBase::DoMessage(pmsg);
		return true;
	}
	case 0xCA8F3DB6:
		if (mUpdateFlags & 3)
			update_occupant_variables();
		mUpdateFlags = 0;
		cSC4AdvisorBase::DoMessage(pmsg);
		return true;
	}
	return cSC4AdvisorBase::DoMessage(pmsg);
}

#pragma code_seg()
