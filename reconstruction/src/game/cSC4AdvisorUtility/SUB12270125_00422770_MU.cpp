#include <string>
#include <set>
#include "cIGZCOM.h"
#include "cISC4Advice.h"
#include "cISC4AdviceSubject.h"
#include "cISC4AdvisorSystem.h"
#include "cRZString.h"
#include "cSC4Advisor.h"
#include "cIGZMessage2Standard.h"
#include "SC4MessageIDs.h"

cIGZCOM *GZCOM();

extern cISC4AdvisorSystem *gAdvisorSys;   // 0x00B207C0

// ---- stand-in service interfaces (only the used slots)
class cISC4SimpleOccupant_00422770 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_00422770() = 0; virtual void *AsPropertyHolder_00422770() = 0;
	virtual int32_t GetType() = 0;                      // +0x1C
	virtual void S08() = 0; virtual void S09_00422770() = 0; virtual void S10_00422770() = 0; virtual void S11_00422770() = 0;
	virtual void S12() = 0; virtual void S13_00422770() = 0; virtual void S14_00422770() = 0; virtual void S15_00422770() = 0;
	virtual void S16() = 0; virtual void S17_00422770() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsOccupantGroup_00422770(uint32_t group) = 0;   // +0x58
};

// ---- cSC4AdvisorUtility_00422770 (vtable 0xA83B8C); member +0xC0 (bool)
class cSC4AdvisorUtility_00422770 : public cSC4AdvisorBase
{
public:
	cSC4AdvisorUtility_00422770() : mC0_00422770(false) {}       // inline in the factory (0x00420DD0)
	virtual ~cSC4AdvisorUtility_00422770() {}           // scalar deleting destructor at 0x00420E20

	virtual bool Init(int32_t id);             // 0x004229C0
	virtual bool Shutdown();                   // 0x00422AA0
	virtual uint32_t GetGZCLSID();             // 0x00420D30
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x00422770
	virtual void simulate_day_events();        // 0x00422B40
	virtual void update_variables();           // 0x004220A0

	void update_power_variables_00422770();             // 0x00421030 (inferred name)
	void update_neighbor_variables_00422770();          // 0x00421AB0 (inferred name)

protected:
	bool mC0_00422770;                                  // +0xC0
};

#pragma code_seg(".text$00422770")
bool cSC4AdvisorUtility_00422770::DoMessage(cIGZMessage2 *message)
{
	cIGZMessage2Standard *standardMessage = static_cast<cIGZMessage2Standard *>(message);
	cISC4AdvisorSystem *advisorSystem = gAdvisorSys;
	switch (standardMessage->GetType())
	{
	case 0xCA358F85:
		advisorSystem->SetGlobalValue("g_power_strike", 1.0);
		gAdvisorSys->PushEvent(0xEA31A30A, 0);
		break;
	case kSC4MessageInsertOccupant:
	case kSC4MessageRemoveOccupant:
	{
		cISC4SimpleOccupant_00422770 *occupant = static_cast<cISC4SimpleOccupant_00422770 *>(standardMessage->GetVoid1());
		if (occupant->GetType() == 0x278128A0 || occupant->GetType() == 0xC772BF98)
		{
			if (mUpdateFlags == 0)
				post_self_update(0, 0);
			mUpdateFlags |= 3;
		}
		cSC4AdvisorBase::DoMessage(message);
		break;
	}
	case 0xCA358F9C:
		advisorSystem->SetGlobalValue("g_power_strike", 0.0);
		gAdvisorSys->PushEvent(0x2A31A30F, 0);
		break;
	case 0xEA418D8F:
	{
		if (mUpdateFlags == 0)
			post_self_update(0, 0);
		mUpdateFlags |= 4;
		int32_t eventId;
		switch (standardMessage->GetData1())
		{
		case 3: eventId = 0x3A383059; break;
		case 4: eventId = 0x0A383053; break;
		case 5: eventId = 0xAA383052; break;
		case 6: eventId = 0x4A383049; break;
		default: return true;
		}
		cRZAutoRefCount<cISC4AdviceSubject> subject;
		GZCOM()->GetClassObject(0x6A26D049, 0x6A26D050, subject.AsPPVoid());
		subject->SetObject(standardMessage->GetIGZUnknown());
		PushEvent(eventId, subject);
		break;
	}
	case 0xCA8F3DB6:
		if (mUpdateFlags & 3)
			update_power_variables_00422770();
		if (mUpdateFlags & 4)
			update_neighbor_variables_00422770();
		cSC4AdvisorBase::DoMessage(message);
		break;
	default:
		return cSC4AdvisorBase::DoMessage(message);
	}
	return true;
}
#pragma code_seg()
