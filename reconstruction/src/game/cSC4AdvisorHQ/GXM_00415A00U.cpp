#include "cISC4Advice.h"
#include "cSC4Advisor.h"

// ---- cSC4AdvisorHQ_00415A00_00415A00 (vtable 0xA81FDC); member +0xC0 (bool)
extern std::vector<int32_t> gHQVec0_00415A00;    // 0x00B207E8
extern std::vector<int32_t> gHQVec1_00415A00;    // 0x00B207F4
extern std::vector<int32_t> gHQVec2_00415A00;    // 0x00B20800
extern std::vector<int32_t> gHQVec3_00415A00;    // 0x00B2080C
extern std::vector<int32_t> gHQVec4_00415A00;    // 0x00B20818
extern std::vector<int32_t> gHQVec5_00415A00;    // 0x00B20824
extern std::vector<int32_t> gHQVec6_00415A00;    // 0x00B20830
extern std::vector<int32_t> gHQVec7_00415A00;    // 0x00B2083C
extern std::vector<int32_t> gHQVec8_00415A00;    // 0x00B20848
extern std::vector<int32_t> gHQVec9_00415A00;    // 0x00B20854

extern const int32_t gHQA_00415A00[];   // 0x00A81F10 (static data arrays of the vectors' initial contents)

class cSC4AdvisorHQ_00415A00_00415A00 : public cSC4AdvisorBase
{
public:
	cSC4AdvisorHQ_00415A00_00415A00() : mC0_00415A00(false) {}            // inline in the factory (0x00413D40)
	virtual ~cSC4AdvisorHQ_00415A00_00415A00() {}                // scalar deleting destructor at 0x00413D90

	virtual bool Init(int32_t id);             // 0x00415A00
	virtual bool Shutdown();                   // 0x00413EE0
	virtual uint32_t GetGZCLSID();             // 0x00413D30
	virtual bool DoMessage(cIGZMessage2 *msg); // 0x00415960
	virtual void update_variables();           // 0x00415480
	void update_occupant_variables_00415A00();          // 0x00414290
protected:
	bool mC0_00415A00;                                  // +0xC0
};

#pragma code_seg(".text$00415A00")
bool cSC4AdvisorHQ_00415A00_00415A00::Init(int32_t id)
{
	if (cSC4AdvisorBase::Init(id))
	{
		mUpdateVariables = true;
		if (!mC0_00415A00)
		{
			mC0_00415A00 = true;
			gHQVec0_00415A00.insert(gHQVec0_00415A00.end(), gHQA_00415A00 + 0, gHQA_00415A00 + 1);
			gHQVec1_00415A00.insert(gHQVec1_00415A00.end(), gHQA_00415A00 + 1, gHQA_00415A00 + 2);
			gHQVec2_00415A00.insert(gHQVec2_00415A00.end(), gHQA_00415A00 + 2, gHQA_00415A00 + 3);
			gHQVec4_00415A00.insert(gHQVec4_00415A00.end(), gHQA_00415A00 + 7, gHQA_00415A00 + 13);
			gHQVec3_00415A00.insert(gHQVec3_00415A00.end(), gHQA_00415A00 + 3, gHQA_00415A00 + 7);
			gHQVec5_00415A00.insert(gHQVec5_00415A00.end(), gHQA_00415A00 + 13, gHQA_00415A00 + 14);
			gHQVec6_00415A00.insert(gHQVec6_00415A00.end(), gHQA_00415A00 + 14, gHQA_00415A00 + 15);
			gHQVec7_00415A00.insert(gHQVec7_00415A00.end(), gHQA_00415A00 + 15, gHQA_00415A00 + 16);
			gHQVec8_00415A00.insert(gHQVec8_00415A00.end(), gHQA_00415A00 + 16, gHQA_00415A00 + 17);
			gHQVec9_00415A00.insert(gHQVec9_00415A00.end(), gHQA_00415A00 + 17, gHQA_00415A00 + 19);
		}
		return true;
	}
	return false;
}

#pragma code_seg()
