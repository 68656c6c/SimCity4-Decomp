#include "cISC4Advice.h"
#include "cRZString.h"
#include "cSC4Advisor.h"

// ---- cSC4AdvisorCitySituations (Mac: cSC4AdvisorCitySituations); vtable 0xA81C9C, no members
class cSC4AdvisorCitySituations : public cSC4AdvisorBase
{
public:
	cSC4AdvisorCitySituations() {}           // inline in the factory (0x004136B0)
	virtual ~cSC4AdvisorCitySituations() {}   // (scalar deleting destructor at 0x004136F0)

	virtual bool Init(int32_t id);           // 0x00413970 (shared with Finance)
	virtual bool Shutdown();                 // 0x004136A0
	virtual uint32_t GetGZCLSID();           // 0x00413680
	virtual bool DoMessage(cIGZMessage2 *msg);   // 0x00413690
	virtual bool RetireAdvice(cISC4Advice *advice);   // 0x00413730
	virtual void UpdateMySimAdvices();       // 0x004137C0
};

#pragma code_seg(".text$00413680")
uint32_t cSC4AdvisorCitySituations::GetGZCLSID()
{
	return 0x4BE372CD;
}

#pragma code_seg(".text$004136B0")
cISC4Advisor *CreateAdvisorCitySituations()
{
	return new cSC4AdvisorCitySituations;
}

#pragma code_seg(".text$00413690")
bool cSC4AdvisorCitySituations::DoMessage(cIGZMessage2 *msg)
{
	return cSC4AdvisorBase::DoMessage(msg);
}

#pragma code_seg(".text$004136A0")
bool cSC4AdvisorCitySituations::Shutdown()
{
	return cSC4AdvisorBase::Shutdown();
}

#pragma code_seg(".text$00413970")
bool cSC4AdvisorCitySituations::Init(int32_t id)
{
	mUpdateVariables = true;
	return cSC4AdvisorBase::Init(id);
}

#pragma code_seg()
