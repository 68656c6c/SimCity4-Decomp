#include "cISC4Advice.h"
#include "cRZMessage2Standard.h"
#include "cRZString.h"
#include "cSC4Advisor.h"
#include "SC4MessageIDs.h"

// ---- stand-in service interfaces (only the used slots)
class cISC4SimpleOccupant_004138E0 : public cIGZUnknown
{
public:
	virtual void S03() = 0; virtual void S04() = 0; virtual void S05_004138E0() = 0; virtual void *AsPropertyHolder_004138E0() = 0;
	virtual uint32_t GetType() = 0;                      // +0x1C
	virtual void S08() = 0; virtual void S09_004138E0() = 0; virtual void S10_004138E0() = 0; virtual void S11_004138E0() = 0;
	virtual void S12() = 0; virtual void S13_004138E0() = 0; virtual void S14_004138E0() = 0; virtual void S15_004138E0() = 0;
	virtual void S16() = 0; virtual void S17_004138E0() = 0; virtual void S18() = 0; virtual void S19() = 0;
	virtual void S20() = 0; virtual void S21() = 0;
	virtual bool IsOccupantGroup_004138E0(uint32_t group) = 0;   // +0x58
};

class cSC4AdvisorFinance_004138E0 : public cSC4AdvisorBase
{
public:
	cSC4AdvisorFinance_004138E0() : mC0_004138E0(false) {}
	virtual ~cSC4AdvisorFinance_004138E0() {}

	virtual bool Init(int32_t id);             // 0x00413970 (folded with cSC4AdvisorCitySituations::Init)
	virtual bool Shutdown();                   // 0x004136A0 (folded)
	virtual uint32_t GetGZCLSID();             // 0x004138D0
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x004138E0
	virtual void update_variables();           // 0x00413A10
protected:
	bool mC0_004138E0;                                  // +0xC0
};
#pragma code_seg(".text$004138E0")
bool cSC4AdvisorFinance_004138E0::DoMessage(cIGZMessage2 *pmsg)
{
	cRZMessage2Standard *msg = (cRZMessage2Standard *)pmsg;
	int32_t type = msg->GetType();
	switch (type)
	{
	case (int32_t)0xCA8F3DB6:
		mUpdateFlags = 0;
		cSC4AdvisorBase::DoMessage(pmsg);
		break;
	case kSC4MessageInsertOccupant:
	case kSC4MessageRemoveOccupant:
	{
		cISC4SimpleOccupant_004138E0 *occ = (cISC4SimpleOccupant_004138E0 *)msg->GetVoid1();
		if (occ->GetType() == 0x278128A0)
		{
			if (mUpdateFlags == 0)
				post_self_update(0, 0);
			mUpdateFlags |= 1;
		}
		cSC4AdvisorBase::DoMessage(pmsg);
		break;
	}
	default:
		return cSC4AdvisorBase::DoMessage(pmsg);
	}
	return true;
}

#pragma code_seg()
