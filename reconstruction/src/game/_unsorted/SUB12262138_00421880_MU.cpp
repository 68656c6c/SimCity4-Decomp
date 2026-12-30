// codegen-only: plain form tested (8 bytes longer: extra vtable stores, each novtable tested alone).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include "cRZAutoRefCount.h"
#include "cRZString.h"

class cIGZNumberFormatter_00421880
{
public:
	virtual void vfn_0x00_00421880();
	virtual void vfn_0x04_00421880();
	virtual void vfn_0x08_00421880();
	virtual void vfn_0x0c_00421880();
	virtual void vfn_0x10_00421880();
	virtual void vfn_0x14_00421880();
	virtual void vfn_0x18_00421880();
	virtual void vfn_0x1c_00421880();
	virtual void vfn_0x20_00421880();
	virtual void vfn_0x24_00421880();
	virtual void vfn_0x28_00421880();
	virtual void vfn_0x2c_00421880();
	virtual void vfn_0x30_00421880();
	virtual void vfn_0x34_00421880();
	virtual void vfn_0x38_00421880();
	virtual void vfn_0x3c_00421880();
	virtual void vfn_0x40_00421880();
	virtual void vfn_0x44_00421880();
	virtual void MakeNumberString(__int64 number, cIGZString &out);   // 0x48
};
class cIGZLanguageManager_00421880
{
public:
	virtual void vfn_0x00_00421880();
	virtual void vfn_0x04_00421880();
	virtual void vfn_0x08_00421880();
	virtual void vfn_0x0c_00421880();
	virtual void vfn_0x10_00421880();
	virtual void vfn_0x14_00421880();
	virtual void vfn_0x18_00421880();
	virtual void vfn_0x1c_00421880();
	virtual void vfn_0x20_00421880();
	virtual void vfn_0x24_00421880();
	virtual void vfn_0x28_00421880();
	virtual void vfn_0x2c_00421880();
	virtual void vfn_0x30_00421880();
	virtual void vfn_0x34_00421880();
	virtual void vfn_0x38_00421880();
	virtual void vfn_0x3c_00421880();
	virtual void vfn_0x40_00421880();
	virtual void vfn_0x44_00421880();
	virtual void vfn_0x48_00421880();
	virtual void vfn_0x4c_00421880();
	virtual void vfn_0x50_00421880();
	virtual void vfn_0x54_00421880();
	virtual void vfn_0x58_00421880();
	virtual void vfn_0x5c_00421880();
	virtual void vfn_0x60_00421880();
	virtual void vfn_0x64_00421880();
	virtual void vfn_0x68_00421880();
	virtual void vfn_0x6c_00421880();
	virtual void vfn_0x70_00421880();
	virtual void vfn_0x74_00421880();
	virtual void vfn_0x78_00421880();
	virtual void vfn_0x7c_00421880();
	virtual void vfn_0x80_00421880();
	virtual void vfn_0x84_00421880();
	virtual void vfn_0x88_00421880();
	virtual void vfn_0x8c_00421880();
	virtual void vfn_0x90_00421880();
	virtual void vfn_0x94_00421880();
	virtual cIGZNumberFormatter_00421880 *GetLanguageUtility(int language);   // 0x98
};
class cISC4NeighborCity_00421880
{
public:
	virtual void vfn_0x00_00421880();
	virtual void vfn_0x04_00421880();
	virtual void vfn_0x08_00421880();
	virtual void vfn_0x0c_00421880();
	virtual void vfn_0x10_00421880();
	virtual void vfn_0x14_00421880();
	virtual void vfn_0x18_00421880();
	virtual void vfn_0x1c_00421880();
	virtual void vfn_0x20_00421880();
	virtual void vfn_0x24_00421880();
	virtual void vfn_0x28_00421880();
	virtual void vfn_0x2c_00421880();
	virtual void vfn_0x30_00421880();
	virtual void vfn_0x34_00421880();
	virtual void vfn_0x38_00421880();
	virtual void vfn_0x3c_00421880();
	virtual void vfn_0x40_00421880();
	virtual void vfn_0x44_00421880();
	virtual void vfn_0x48_00421880();
	virtual void vfn_0x4c_00421880();
	virtual void vfn_0x50_00421880();
	virtual void vfn_0x54_00421880();
	virtual void vfn_0x58_00421880();
	virtual void vfn_0x5c_00421880();
	virtual void vfn_0x60_00421880();
	virtual void vfn_0x64_00421880();
	virtual void vfn_0x68_00421880();
	virtual void vfn_0x6c_00421880();
	virtual void vfn_0x70_00421880();
	virtual void vfn_0x74_00421880();
	virtual void vfn_0x78_00421880();
	virtual void vfn_0x7c_00421880();
	virtual void vfn_0x80_00421880();
	virtual void GetName(cIGZString &out);   // 0x84
};
class cISC4NeighborDeal_00421880 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00421880();
	virtual void vfn_0x10_00421880();
	virtual void vfn_0x14_00421880();
	virtual void vfn_0x18_00421880();
	virtual cISC4NeighborCity_00421880 *GetCityOnOtherSideOfConnection();   // 0x1c
	virtual void vfn_0x20_00421880();
	virtual void vfn_0x24_00421880();
	virtual int GetAmount();   // 0x28
	virtual void vfn_0x2c_00421880();
	virtual void vfn_0x30_00421880();
	virtual void vfn_0x34_00421880();
	virtual void vfn_0x38_00421880();
	virtual void vfn_0x3c_00421880();
	virtual void vfn_0x40_00421880();
	virtual void vfn_0x44_00421880();
	virtual void vfn_0x48_00421880();
	virtual void vfn_0x4c_00421880();
	virtual void vfn_0x50_00421880();
	virtual void vfn_0x54_00421880();
	virtual __int64 GetCost();   // 0x58
};
class cISC4AdviceSubject_00421880
{
public:
	virtual void vfn_0x00_00421880();
	virtual void vfn_0x04_00421880();
	virtual void vfn_0x08_00421880();
	virtual void vfn_0x0c_00421880();
	virtual void vfn_0x10_00421880();
	virtual void vfn_0x14_00421880();
	virtual void vfn_0x18_00421880();
	virtual void vfn_0x1c_00421880();
	virtual cIGZUnknown *GetTarget();   // 0x20
};
class cISC4Advice_00421880 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_00421880();
	virtual void vfn_0x10_00421880();
	virtual void vfn_0x14_00421880();
	virtual void vfn_0x18_00421880();
	virtual void vfn_0x1c_00421880();
	virtual void vfn_0x20_00421880();
	virtual void vfn_0x24_00421880();
	virtual void vfn_0x28_00421880();
	virtual void vfn_0x2c_00421880();
	virtual void vfn_0x30_00421880();
	virtual void vfn_0x34_00421880();
	virtual void vfn_0x38_00421880();
	virtual void vfn_0x3c_00421880();
	virtual void vfn_0x40_00421880();
	virtual void vfn_0x44_00421880();
	virtual void vfn_0x48_00421880();
	virtual void vfn_0x4c_00421880();
	virtual void vfn_0x50_00421880();
	virtual void vfn_0x54_00421880();
	virtual void vfn_0x58_00421880();
	virtual void vfn_0x5c_00421880();
	virtual void vfn_0x60_00421880();
	virtual cISC4AdviceSubject_00421880 *GetEventSubject();   // 0x64
};
class cISC4DetokenizerContext_00421880
{
public:
	virtual void vfn_0x00_00421880();
	virtual void vfn_0x04_00421880();
	virtual void vfn_0x08_00421880();
	virtual void vfn_0x0c_00421880();
	virtual void vfn_0x10_00421880();
	virtual void vfn_0x14_00421880();
	virtual void vfn_0x18_00421880();
	virtual void vfn_0x1c_00421880();
	virtual void vfn_0x20_00421880();
	virtual void vfn_0x24_00421880();
	virtual void vfn_0x28_00421880();
	virtual void vfn_0x2c_00421880();
	virtual void vfn_0x30_00421880();
	virtual void vfn_0x34_00421880();
	virtual void vfn_0x38_00421880();
	virtual void vfn_0x3c_00421880();
	virtual void vfn_0x40_00421880();
	virtual void vfn_0x44_00421880();
	virtual void vfn_0x48_00421880();
	virtual void vfn_0x4c_00421880();
	virtual cISC4Advice_00421880 *GetAdvice();   // 0x50
};
cIGZLanguageManager_00421880 *RZ_LM_00421880();
void SC4MakeMoneyString_00421880(__int64 amount, cIGZString &out);
extern cRZString DAT_00b20d5c_00421880;   // token of the neighbour's name
extern cRZString DAT_00b20d70_00421880;   // token of the amount
extern cRZString DAT_00b20d84_00421880;   // token of the monthly cost
#pragma code_seg(".text$00421880")
// replaces a token in the text of a neighbour deal's advice
bool gNeighborDealAdviceDetokenizerFunction_00421880(cIGZString &token, cIGZString &out, cISC4DetokenizerContext_00421880 *context)
{
	bool done = false;
	cRZString name(token);
	name.MakeLower();
	cIGZNumberFormatter_00421880 *formatter = RZ_LM_00421880()->GetLanguageUtility(0);
	cRZAutoRefCount<cIGZUnknown> dealAdvice;
	cISC4Advice_00421880 *advice = context->GetAdvice();
	if (!advice || !advice->QueryInterface(0xea3848ba, dealAdvice.AsPPVoid()))
		return false;
	cRZAutoRefCount<cISC4NeighborDeal_00421880> deal;
	cISC4AdviceSubject_00421880 *subject = advice->GetEventSubject();
	if (!subject || !subject->GetTarget() || !subject->GetTarget()->QueryInterface(0x773fef1, deal.AsPPVoid()))
		return false;
	if (name.IsEqual(&DAT_00b20d5c_00421880, false))
	{
		cISC4NeighborCity_00421880 *neighbor = deal->GetCityOnOtherSideOfConnection();
		if (neighbor)
		{
			neighbor->GetName(out);
			done = true;
		}
	}
	else if (name.IsEqual(&DAT_00b20d70_00421880, false))
	{
		formatter->MakeNumberString(deal->GetAmount(), out);
		done = true;
	}
	else if (name.IsEqual(&DAT_00b20d84_00421880, false))
	{
		SC4MakeMoneyString_00421880(deal->GetCost(), out);
		done = true;
	}
	return done;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
