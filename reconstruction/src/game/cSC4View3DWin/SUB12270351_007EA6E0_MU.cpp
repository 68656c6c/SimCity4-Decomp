// cSC4View3DWin_007EA6E0::UpdateSimulationClock
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"
#include "cRZDate.h"
#include "cISC4Simulator.h"
#include "cGZDate.h"

// cGZDate layout (reconstruction/src/o1/cGZDate/GZDate.cpp): cRZDate {vptr, dateCode},
// cIGZDate vptr at +8, refCount at +0xc.

struct LanguageUtility_007EA6E0 {   // as in 0x0078C3F0: slot 9 formats a time, slot 10 a date
	virtual void vfn_0x00_007EA6E0(); virtual void vfn_0x04_007EA6E0(); virtual void vfn_0x08_007EA6E0(); virtual void vfn_0x0c_007EA6E0();
	virtual void vfn_0x10_007EA6E0(); virtual void vfn_0x14_007EA6E0(); virtual void vfn_0x18_007EA6E0(); virtual void vfn_0x1c_007EA6E0();
	virtual void vfn_0x20_007EA6E0(); virtual void vfn_0x24_007EA6E0();
	virtual void FormatDate(uint32_t month, uint32_t day, uint32_t year, cIGZString &out, int flags);   // +0x28
};
struct LocaleService_007EA6E0 {
	virtual void vfn_0x00_007EA6E0(); virtual void vfn_0x04_007EA6E0(); virtual void vfn_0x08_007EA6E0(); virtual void vfn_0x0c_007EA6E0();
	virtual void vfn_0x10_007EA6E0(); virtual void vfn_0x14_007EA6E0(); virtual void vfn_0x18_007EA6E0(); virtual void vfn_0x1c_007EA6E0();
	virtual void vfn_0x20_007EA6E0(); virtual void vfn_0x24_007EA6E0(); virtual void vfn_0x28_007EA6E0(); virtual void vfn_0x2c_007EA6E0();
	virtual void vfn_0x30_007EA6E0(); virtual void vfn_0x34_007EA6E0(); virtual void vfn_0x38_007EA6E0(); virtual void vfn_0x3c_007EA6E0();
	virtual void vfn_0x40_007EA6E0(); virtual void vfn_0x44_007EA6E0(); virtual void vfn_0x48_007EA6E0(); virtual void vfn_0x4c_007EA6E0();
	virtual void vfn_0x50_007EA6E0(); virtual void vfn_0x54_007EA6E0(); virtual void vfn_0x58_007EA6E0(); virtual void vfn_0x5c_007EA6E0();
	virtual void vfn_0x60_007EA6E0(); virtual void vfn_0x64_007EA6E0(); virtual void vfn_0x68_007EA6E0(); virtual void vfn_0x6c_007EA6E0();
	virtual void vfn_0x70_007EA6E0(); virtual void vfn_0x74_007EA6E0(); virtual void vfn_0x78_007EA6E0(); virtual void vfn_0x7c_007EA6E0();
	virtual void vfn_0x80_007EA6E0(); virtual void vfn_0x84_007EA6E0(); virtual void vfn_0x88_007EA6E0(); virtual void vfn_0x8c_007EA6E0();
	virtual void vfn_0x90_007EA6E0(); virtual void vfn_0x94_007EA6E0();
	virtual LanguageUtility_007EA6E0 *GetLanguageUtility(int index);
};
LocaleService_007EA6E0 *RZGetService0054B7D5_007EA6E0();   // 0x00913D7A
struct Simulator_007EA6E0 {
	virtual void vfn_0x00_007EA6E0(); virtual void vfn_0x04_007EA6E0(); virtual void vfn_0x08_007EA6E0(); virtual void vfn_0x0c_007EA6E0();
	virtual void vfn_0x10_007EA6E0(); virtual void vfn_0x14_007EA6E0(); virtual void vfn_0x18_007EA6E0();
	virtual cIGZDate *GetSimDate();
};
extern cISC4Simulator *DAT_00b43d5c_007EA6E0;
struct TextWin_007EA6E0 {
	virtual void vfn_0x00_007EA6E0(); virtual void vfn_0x04_007EA6E0(); virtual void vfn_0x08_007EA6E0(); virtual void vfn_0x0c_007EA6E0();
	virtual void SetText(const cIGZString &text);
};
class cSC4View3DWin_007EA6E0 {
public:
	char pad_0x0[0x154];
	Simulator_007EA6E0 *simulator;
	char pad_0x158[0x310 - 0x158];
	TextWin_007EA6E0 *clockText;
	void UpdateSimulationClock();
};
#pragma code_seg(".text$007EA6E0")
void cSC4View3DWin_007EA6E0::UpdateSimulationClock()
{
	if (clockText && simulator)
	{
		LanguageUtility_007EA6E0 *fmt = RZGetService0054B7D5_007EA6E0()->GetLanguageUtility(0);
		cIGZDate *simDate = simulator->GetSimDate();
		cRZString text;
		cGZDate start;
		DAT_00b43d5c_007EA6E0->GetSimStartDate(start);
		int years = simDate->Year() - start.Year();
		while (years > 10000)
			years -= 10000;
		fmt->FormatDate(simDate->Month(), simDate->DayOfMonth(), years, text, 0);
		clockText->SetText(text);
	}
}
#pragma code_seg()
