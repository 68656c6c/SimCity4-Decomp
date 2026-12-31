#include "cISC4Advice.h"
#include "cSC4Advisor.h"

// ---- cSC4AdvisorHQ_00413EE0 (vtable 0xA81FDC); member +0xC0 (bool)
extern std::vector<int32_t> gHQVec0;    // 0x00B207E8
extern std::vector<int32_t> gHQVec1;    // 0x00B207F4
extern std::vector<int32_t> gHQVec2;    // 0x00B20800
extern std::vector<int32_t> gHQVec3;    // 0x00B2080C
extern std::vector<int32_t> gHQVec4;    // 0x00B20818
extern std::vector<int32_t> gHQVec5;    // 0x00B20824
extern std::vector<int32_t> gHQVec6;    // 0x00B20830
extern std::vector<int32_t> gHQVec7;    // 0x00B2083C
extern std::vector<int32_t> gHQVec8;    // 0x00B20848
extern std::vector<int32_t> gHQVec9;    // 0x00B20854

class cSC4AdvisorHQ_00413EE0 : public cSC4AdvisorBase
{
public:
	cSC4AdvisorHQ_00413EE0() : mC0(false) {}            // inline in the factory (0x00413D40)
	virtual ~cSC4AdvisorHQ_00413EE0() {}                // scalar deleting destructor at 0x00413D90

	virtual bool Init(int32_t id);             // 0x00415A00
	virtual bool Shutdown();                   // 0x00413EE0
	virtual uint32_t GetGZCLSID();             // 0x00413D30
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x00415960
	virtual void update_variables();           // 0x00415480
	void update_occupant_variables();          // 0x00414290
protected:
	bool mC0;                                  // +0xC0
};

#pragma code_seg(".text$00413EE0")
bool cSC4AdvisorHQ_00413EE0::Shutdown()
{
	if (mC0)
	{
		mC0 = false;
		gHQVec0.clear();
		gHQVec1.clear();
		gHQVec2.clear();
		gHQVec3.clear();
		gHQVec4.clear();
		gHQVec5.clear();
		gHQVec6.clear();
		gHQVec7.clear();
		gHQVec8.clear();
		gHQVec9.clear();
	}
	return cSC4AdvisorBase::Shutdown();
}

#pragma code_seg()
