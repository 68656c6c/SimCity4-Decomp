#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZCOM.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cSC4AdvisorBase.h"
#include "cISC4AdviceSubject.h"

cIGZCOM *GZCOM();


// event subject (location/object) of an advice; only the used slots
                   // 0x00B207C4

// text reference: a cRZString plus a three-word key (class derived from cRZString,
// vtable 0x00A812F8; constructor at 0x00417A30)

// (vtable 0xA812F8; the constructor at 0x00417A30 takes a char*)

// interface cISC4Advice (0x8A09F5F5), method order as in the vtable at 0x00A808B8

// ---- cSC4Advisor (Mac: cSC4Advisor, 0x40D380-0x411000) and its derived class
// cSC4AdvisorBase (Mac name; Windows vtable 0xA812CC). Layout (inferred):
// +0 cRZUnknown (vtable 0xA81204), +8 cISC4Advisor (0xA811B0), +0xC cIGZSerializable
// (0xA81194), +0x10 cIGZMessageTarget2 (0xA81184), members from +0x14.
#include <map>
#include <list>
#include "cISC4Advisor.h"
#include "cISC4DisasterInstanceFire.h"
#include "cISC4Advice.h"
#include "cIGZSerializable.h"

// reference-counting smart pointer with copy semantics (the framework's cRZAutoRefCount
// as used for containers: copy constructor AddRefs, assignment swaps references)

class cIGZMessage2;

class cRZMessage2Standard_004169E0 : public cIGZUnknown
{
public:
	cRZMessage2Standard_004169E0();                    // 0x009134D6
	static void *operator new(unsigned int size);   // 0x009133DA
	char pad_0x4[0x2c - 4];
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool Create(uint32_t iid, void **outPtr) const;
	virtual uint32_t GetType() const;
	virtual void SetType_004169E0(uint32_t type);                 // +0x14
	virtual bool OpEq_004169E0(const cRZMessage2Standard_004169E0 &other) const;
	virtual bool OpLess_004169E0(const cRZMessage2Standard_004169E0 &other) const;
	virtual bool GetHasData1_004169E0() const;
	virtual uint32_t GetData1() const;
	virtual void *GetVoid1() const;
	virtual void SetData1_004169E0(uint32_t data);                // +0x2C
	virtual void SetVoid1_004169E0(void *data);
	virtual bool GetHasData2_004169E0() const;
	virtual uint32_t GetData2() const;
	virtual void *GetVoid2_004169E0() const;
	virtual void SetData2_004169E0(uint32_t data);                // +0x40
	virtual void SetVoid2_004169E0(void *data);
	virtual bool GetHasData3_004169E0() const;
	virtual uint32_t GetData3() const;
	virtual void *GetVoid3_004169E0() const;
	virtual void SetData3_004169E0(uint32_t data);
	virtual void SetVoid3_004169E0(void *data);
	virtual bool GetHasData4_004169E0() const;
	virtual uint32_t GetData4_004169E0() const;
	virtual void *GetVoid4_004169E0() const;
	virtual void SetData4_004169E0(uint32_t data);
	virtual void SetVoid4_004169E0(void *data);
	virtual bool GetHasString_004169E0() const;
	virtual bool GetString_004169E0(uint32_t iid, void **outPtr);
	virtual void SetString_004169E0(cIGZString *str);
	virtual bool GetHasIGZUnknown_004169E0() const;
	virtual cIGZUnknown *GetIGZUnknown();
	virtual void SetIGZUnknown_004169E0(cIGZUnknown *unknown);    // +0x84
};

// the entries of the current-advice list (16 bytes)

class cAdvSysI_004169E0 : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual bool AddAdvisor_004169E0(cISC4Advisor *a) = 0;
	virtual bool RemoveAdvisor_004169E0(int32_t id) = 0;
	virtual cISC4Advisor *GetAdvisor_004169E0(int32_t id) = 0;
	virtual void *GetAdvisors_004169E0() = 0;
	virtual intptr_t GetRandom_004169E0() = 0;
	virtual void *GetScriptingContext_004169E0() = 0;
	virtual bool DoLink_004169E0(const cIGZString &s) = 0;
	virtual bool SetGlobalValue(const char *name, double value) = 0;                      // +0x34
	virtual bool SetGlobalValue(const char *name, cIGZString *value) = 0;
	virtual bool SetLocalValue_004169E0(const char *name, double value, void *subject) = 0;
	virtual bool PushEvent(int32_t evt, void *subject) = 0;
	virtual bool SubscribeToEvent_004169E0(int32_t evt, cISC4Advisor *advisor) = 0;
	virtual bool UnsubscribeFromEvent_004169E0(int32_t evt, cISC4Advisor *advisor) = 0;   // +0x44
};
extern cAdvSysI_004169E0 *gAdvisorSys_004169E0;   // 0x00B207C0

// the derived advisor class (Mac name: cSC4AdvisorBase; vtable 0xA812CC)

class cISC4SimpleOccupant_004169E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_004169E0() = 0; virtual void vfn_0x10_004169E0() = 0; virtual void vfn_0x14_004169E0() = 0; virtual void vfn_0x18_004169E0() = 0;
	virtual uint32_t GetType() = 0;                     // +0x1C
};
// interface 0x6A26D050 of the advice subject (clsid 0x6A26D049); names inferred from the arguments
class cISC4DisasterManagerBase_004169E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_004169E0() = 0; virtual void vfn_0x10_004169E0() = 0;
	virtual uint32_t GetDisasterType() = 0;             // +0x14 (name inferred)
};
class cISC4DisasterInstance_004169E0 : public cIGZUnknown        // 0x22223BA4
{
public:
	virtual void vfn_0x0C_004169E0() = 0;
	virtual cISC4DisasterManagerBase_004169E0 *GetManager() const = 0;   // +0x10
};
struct sDisasterReport_004169E0
{
	uint32_t damagedBuildings;
	int32_t pad_0x04;
	int64_t damageCost;
	char pad_0x10[0x4c];
	float fireEffectiveness;                            // +0x5C
	float policeEffectiveness;                          // +0x60
};
class cISC4DisasterLayer_004169E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_004169E0() = 0; virtual void vfn_0x10_004169E0() = 0; virtual void vfn_0x14_004169E0() = 0; virtual void vfn_0x18_004169E0() = 0;
	virtual void vfn_0x1C_004169E0() = 0; virtual void vfn_0x20_004169E0() = 0; virtual void vfn_0x24_004169E0() = 0; virtual void vfn_0x28_004169E0() = 0;
	virtual void vfn_0x2C_004169E0() = 0; virtual void vfn_0x30_004169E0() = 0; virtual void vfn_0x34_004169E0() = 0; virtual void vfn_0x38_004169E0() = 0;
	virtual void vfn_0x3C_004169E0() = 0; virtual void vfn_0x40_004169E0() = 0; virtual void vfn_0x44_004169E0() = 0;
	virtual sDisasterReport_004169E0 *GetDisasterCost() = 0;           // +0x48 (name inferred)
};
class cISC4City_004169E0 : public cIGZUnknown
{
public:
	virtual void vfn_0x0C_004169E0(); virtual void vfn_0x10_004169E0(); virtual void vfn_0x14_004169E0(); virtual void vfn_0x18_004169E0();
	virtual void vfn_0x1C_004169E0(); virtual void vfn_0x20_004169E0(); virtual void vfn_0x24_004169E0(); virtual void vfn_0x28_004169E0();
	virtual void vfn_0x2C_004169E0(); virtual void vfn_0x30_004169E0(); virtual void vfn_0x34_004169E0(); virtual void vfn_0x38_004169E0();
	virtual void vfn_0x3C_004169E0(); virtual void vfn_0x40_004169E0(); virtual void vfn_0x44_004169E0(); virtual void vfn_0x48_004169E0();
	virtual void vfn_0x4C_004169E0(); virtual void vfn_0x50_004169E0(); virtual void vfn_0x54_004169E0(); virtual void vfn_0x58_004169E0();
	virtual void vfn_0x5C_004169E0(); virtual void vfn_0x60_004169E0(); virtual void vfn_0x64_004169E0(); virtual void vfn_0x68_004169E0();
	virtual void vfn_0x6C_004169E0(); virtual void vfn_0x70_004169E0(); virtual void vfn_0x74_004169E0(); virtual void vfn_0x78_004169E0();
	virtual void vfn_0x7C_004169E0(); virtual void vfn_0x80_004169E0(); virtual void vfn_0x84_004169E0(); virtual void vfn_0x88_004169E0();
	virtual void vfn_0x8C_004169E0(); virtual void vfn_0x90_004169E0(); virtual void vfn_0x94_004169E0(); virtual void vfn_0x98_004169E0();
	virtual void vfn_0x9C_004169E0(); virtual void vfn_0xA0_004169E0(); virtual void vfn_0xA4_004169E0(); virtual void vfn_0xA8_004169E0();
	virtual void vfn_0xAC_004169E0(); virtual void vfn_0xB0_004169E0(); virtual void vfn_0xB4_004169E0(); virtual void vfn_0xB8_004169E0();
	virtual void vfn_0xBC_004169E0(); virtual void vfn_0xC0_004169E0(); virtual void vfn_0xC4_004169E0(); virtual void vfn_0xC8_004169E0();
	virtual void vfn_0xCC_004169E0(); virtual void vfn_0xD0_004169E0(); virtual void vfn_0xD4_004169E0(); virtual void vfn_0xD8_004169E0();
	virtual void vfn_0xDC_004169E0(); virtual void vfn_0xE0_004169E0(); virtual void vfn_0xE4_004169E0(); virtual void vfn_0xE8_004169E0();
	virtual void vfn_0xEC_004169E0(); virtual void vfn_0xF0_004169E0(); virtual void vfn_0xF4_004169E0(); virtual void vfn_0xF8_004169E0();
	virtual void vfn_0xFC_004169E0(); virtual void vfn_0x100_004169E0(); virtual void vfn_0x104_004169E0(); virtual void vfn_0x108_004169E0();
	virtual void vfn_0x10C_004169E0(); virtual void vfn_0x110_004169E0(); virtual void vfn_0x114_004169E0(); virtual void vfn_0x118_004169E0();
	virtual void vfn_0x11C_004169E0();
	virtual cISC4DisasterLayer_004169E0 *GetDisasterLayer();   // +0x120
};
extern cISC4City_004169E0 *gCity_004169E0;                                // 0x00B43CEC
uint32_t CombineGuids_004177B0_004169E0(uint32_t a, uint32_t b);

class cSC4AdvisorSafety_004169E0 : public cSC4AdvisorBase
{
public:
	virtual bool DoMessage(cIGZMessage2 *msg);
	void update_occupant_variables_004169E0();                   // 0x00416030
private:
	bool mC0;
	bool mFireReported;                                 // +0xC1
	bool mRiotReported;                                 // +0xC2
	bool mDisasterSeen;                                 // +0xC3
};

#pragma code_seg(".text$004169E0")
bool cSC4AdvisorSafety_004169E0::DoMessage(cIGZMessage2 *msg2)
{
	cRZMessage2Standard_004169E0 *msg = reinterpret_cast<cRZMessage2Standard_004169E0 *>(msg2);
	cAdvSysI_004169E0 *system = gAdvisorSys_004169E0;
	// Case order is inferred: the original expands AsPPVoid only in the fire and police strike cases, which it does
	// when these two come first. The compiler lays the cases out by value, so the listing does not show the order.
	switch (msg->GetType())
	{
	case 0x68F54CE1:
	{
		system->SetGlobalValue("g_fire_strike", 1.0);
		cRZAutoRefCount<cISC4AdviceSubject> subject;
		GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
		subject->SetObject(msg->GetIGZUnknown());
		system->PushEvent(0x0A31A314, subject);
		break;
	}
	case 0x68F54CE2:
		system->SetGlobalValue("g_fire_strike", 0.0);
		system->PushEvent(0x6A31A319, 0);
		break;
	case 0xA8DAF511:
	{
		system->SetGlobalValue("g_police_strike", 1.0);
		cRZAutoRefCount<cISC4AdviceSubject> subject;
		GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
		subject->SetObject(msg->GetIGZUnknown());
		system->PushEvent(0x6A31A2FE, subject);
		break;
	}
	case 0xA8DAF512:
		system->SetGlobalValue("g_police_strike", 0.0);
		system->PushEvent(0x8A31A303, 0);
		break;
	case 0x69247DC4:
		system->SetGlobalValue("g_transit_strike", 1.0);
		system->PushEvent(0x69247DC4, 0);
		break;
	case 0x69247DC5:
		system->SetGlobalValue("g_transit_strike", 0.0);
		system->PushEvent(0x69247DC5, 0);
		break;
	case 0x077ACCD2:
	{
		int32_t onStrike = msg->GetData2() != 0;
		system->SetGlobalValue("g_health_strike", onStrike);
		cRZAutoRefCount<cISC4AdviceSubject> subject;
		if (onStrike)
		{
			GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
			subject->SetObject(msg->GetIGZUnknown());
		}
		system->PushEvent(onStrike ? 0xAA60FACA : 0x2A60FACF, subject);
		break;
	}
	case 0x077ACCD0:
	{
		int32_t onStrike = msg->GetData2() != 0;
		system->SetGlobalValue("g_school_strike", onStrike);
		cRZAutoRefCount<cISC4AdviceSubject> subject;
		if (onStrike)
		{
			GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
			subject->SetObject(msg->GetIGZUnknown());
		}
		system->PushEvent(onStrike ? 0xEA60FABF : 0x2A60FAC7, subject);
		break;
	}
	case 0xCA1B1E64:
	{
		cRZAutoRefCount<cIGZUnknown> object(msg->GetIGZUnknown());
		cRZAutoRefCount<cISC4DisasterInstance_004169E0> disaster;
		if (object && object->QueryInterface(0x22223BA4, (void **)&disaster.p))
		{
			system->SetGlobalValue("g_disasters_in_progress", 1.0);
			cRZAutoRefCount<cISC4AdviceSubject> subject;
			GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
			uint32_t disasterType = disaster->GetManager()->GetDisasterType();
			uint32_t event = CombineGuids_004177B0_004169E0(0xCA1B1E64, disasterType);
			subject->SetLocation((float)msg->GetData2(), (float)msg->GetData3());
			bool isFire = disasterType == 0x621CDA33;
			system->SetGlobalValue("g_disasters_fire_started", isFire ? 1.0f : 0.0f);
			system->SetGlobalValue("g_disasters_fire_ended", 0.0);
			if (isFire)
			{
				mFireReported = true;
				cRZAutoRefCount<cISC4DisasterInstanceFire> fire;
				disaster->QueryInterface(0x49B43F58, fire.AsPPVoid());
				system->SetGlobalValue("g_disasters_fire_cause_arson", 0.0);
				system->SetGlobalValue("g_disasters_fire_cause_effects", 0.0);
				system->SetGlobalValue("g_disasters_fire_cause_flammability", 0.0);
				switch (fire->GetCause())
				{
				case 2:
					system->SetGlobalValue("g_disasters_fire_cause_arson", 1.0);
					break;
				case 4:
					system->SetGlobalValue("g_disasters_fire_cause_effects", 1.0);
					mDisasterSeen = true;
					break;
				case 5:
					system->SetGlobalValue("g_disasters_fire_cause_flammability", 1.0);
					break;
				case 1:
					mDisasterSeen = true;
					break;
				case 3:
					mDisasterSeen = true;
					break;
				}
			}
			bool isRiot = disasterType == 0xCA380B06;
			if (isRiot)
				mRiotReported = true;
			system->SetGlobalValue("g_disasters_riot_started", isRiot ? 1.0f : 0.0f);
			system->SetGlobalValue("g_disasters_riot_ended", 0.0);
			if (!mDisasterSeen && !isFire && !isRiot && disasterType != 0x4A1332E8)
				mDisasterSeen = true;
			if (!mDisasterSeen)
				system->PushEvent(event, subject);
			else
			{
				uint32_t secondaryEvent = CombineGuids_004177B0_004169E0(0xCC3298DC, disasterType);
				system->PushEvent(secondaryEvent, subject);
			}
		}
		if (!mDisasterSeen)
			system->PushEvent(0xCA3C0412, 0);
		break;
	}
	case 0xAA1B2002:
	{
		// read again here: the original loads the global a second time in this case
		cAdvSysI_004169E0 *system = gAdvisorSys_004169E0;
		sDisasterReport_004169E0 *report = gCity_004169E0->GetDisasterLayer()->GetDisasterCost();
		if (report)
		{
			double damagedBuildings = report->damagedBuildings;   // read before the first call, kept in its own slot
			system->SetGlobalValue("g_disasters_in_progress", 0.0);
			system->SetGlobalValue("g_disasters_damage_building_count", damagedBuildings);
			system->SetGlobalValue("g_disasters_damage_cost", (double)report->damageCost);
			system->SetGlobalValue("g_disasters_police_dispatch_effectiveness", report->policeEffectiveness * 100.0f);
			system->SetGlobalValue("g_disasters_fire_dispatch_effectiveness", report->fireEffectiveness * 100.0f);
			if (mFireReported)
			{
				system->SetGlobalValue("g_disasters_fire_ended", 1.0);
				system->SetGlobalValue("g_disasters_fire_started", 0.0);
			}
			if (mRiotReported)
			{
				system->SetGlobalValue("g_disasters_riot_ended", 1.0);
				system->SetGlobalValue("g_disasters_riot_started", 0.0);
			}
			mFireReported = false;
			mRiotReported = false;
		}
		system->PushEvent(0xAA31A2F7, 0);
		mDisasterSeen = false;
		break;
	}
	case 0x2A614891:
	{
		cIGZUnknown *object = msg->GetIGZUnknown();
		if (object)
		{
			cRZAutoRefCount<cISC4AdviceSubject> subject;
			GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
			system->SetGlobalValue("g_jailbreak", 1.0);
			subject->SetObject(object);
			system->PushEvent(0xCA616650, subject);
		}
		break;
	}
	case 0x2A614892:
	{
		cIGZUnknown *object = msg->GetIGZUnknown();
		if (object)
		{
			cRZAutoRefCount<cISC4AdviceSubject> subject;
			GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
			system->SetGlobalValue("g_jailbreak", 0.0);
			subject->SetObject(object);
			system->PushEvent(0x6A61665A, subject);
		}
		break;
	}
	case 0xAA667CE2:
	{
		cIGZUnknown *object = msg->GetIGZUnknown();
		if (object)
		{
			cRZAutoRefCount<cISC4AdviceSubject> subject;
			GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
			subject->SetObject(object);
			system->PushEvent(0x2A667FC3, subject);
		}
		break;
	}
	case 0xAA552F77:
	{
		cRZAutoRefCount<cISC4AdviceSubject> subject;
		GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
		subject->SetObject(msg->GetIGZUnknown());
		system->PushEvent(0xAA552F77, subject);
		break;
	}
	case 0xEA1F0DCD:
	{
		cRZAutoRefCount<cISC4AdviceSubject> subject;
		GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
		subject->SetLocation((float)msg->GetData1(), (float)msg->GetData2());
		if (!mDisasterSeen)
			system->PushEvent(0x4A31CF15, subject);
		break;
	}
	case 0x99EF1142:
	case 0x99EF1143:
		if (static_cast<cISC4SimpleOccupant_004169E0 *>(msg->GetVoid1())->GetType() == 0x278128A0)
		{
			if (mBC == 0)
				post_self_update(0, 0);
			mBC |= 1;
		}
		cSC4AdvisorBase::DoMessage(msg2);
		break;
	case 0xCA8F3DB6:
		if (mBC & 1)
			update_occupant_variables_004169E0();
		mBC = 0;
		cSC4AdvisorBase::DoMessage(msg2);
		break;
	case 0xCA8DCDB4:
	{
		uint32_t kind = msg->GetData1();
		uint32_t count = msg->GetData2();
		if (msg->GetIGZUnknown())
		{
			switch (kind)
			{
			case 0:
				if (count > 2)
					system->PushEvent(0xCA3FCEFA, 0);
				break;
			case 1:
				if (count > 2)
					system->PushEvent(0xCA3FCEF4, 0);
				break;
			}
		}
		break;
	}
	default:
		return cSC4AdvisorBase::DoMessage(msg2);
	}
	return true;
}
#pragma code_seg()
