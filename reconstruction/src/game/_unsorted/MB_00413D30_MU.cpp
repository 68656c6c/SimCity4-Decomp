#include "cISC4Advice.h"
#include "cRZString.h"
#include "cSC4Advisor.h"

// ---- cSC4AdvisorHQ_00413D30 (vtable 0xA81FDC); member +0xC0 (bool)
class cSC4AdvisorHQ_00413D30 : public cSC4AdvisorBase
{
public:
	cSC4AdvisorHQ_00413D30() : mC0_00413D30(false) {}            // inline in the factory (0x00413D40)
	virtual ~cSC4AdvisorHQ_00413D30() {}                // scalar deleting destructor at 0x00413D90

	virtual bool Init(int32_t id);             // 0x00415A00
	virtual bool Shutdown();                   // 0x00413EE0
	virtual uint32_t GetGZCLSID();             // 0x00413D30
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x00415960
	virtual void update_variables();           // 0x00415480
	void update_occupant_variables_00413D30();          // 0x00414290
protected:
	bool mC0_00413D30;                                  // +0xC0
};

#pragma code_seg(".text$00413D30")
uint32_t cSC4AdvisorHQ_00413D30::GetGZCLSID()
{
	return 0x6A5F8755;
}

#pragma code_seg()
