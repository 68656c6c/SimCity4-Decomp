// cSC4DemandSimulator::UpdateTaxAndEconomyModifiers (name inferred)
#include <map>
#include "cRZDate.h"
#include "cISC4App.h"
#include "cISC4Demand.h"
#include "cISC4HistoryWarehouse.h"
#include "cISC4Nation.h"
#include "cISC4OrdinanceSimulator.h"
#include "cISC4Simulator.h"
#include "cSC4ResponseCurve.h"

class cIGZDate
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64();
	virtual unsigned long DayNumber() const;   // +0x68
	unsigned long refCount;
	cIGZDate() : refCount(0) {}
};
class cGZDate_006A6070 : public cRZDate, public cIGZDate
{
public:
	cGZDate_006A6070(unsigned long dateNumber);   // 0x912e7b
	virtual ~cGZDate_006A6070();                 // 0x9128bf
};

typedef std::map<unsigned long, cISC4Demand *> DemandMap_006A6070;   // operator[] is 0x497a00

extern cISC4App *DAT_00b43c94_006A6070;
extern cISC4HistoryWarehouse *DAT_00b43dc0_006A6070;
extern cISC4Simulator *DAT_00b43d5c_006A6070;

class cSC4DemandSimulator_006A6070
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual float GetNeutralTaxRate();
	char pad_0x04[0x44];
	cISC4OrdinanceSimulator *ordinances;   // +0x48
	char pad_0x4c[4];
	DemandMap_006A6070 demands;              // +0x50
	char pad_0x5c[0xa0 - 0x5c];
	float offsetCommercial;         // +0xa0
	float offsetIndustrial;         // +0xa4
	char pad_0xa8[0xc];
	cSC4ResponseCurve *curve;       // +0xb4
	int historyDays;                // +0xb8
	void UpdateTaxAndEconomyModifiers();
};
// One block per demand type: the tax effect of the highest tax rate since firstDay (GetMinMaxAverage 0x00476280 returns minimum, maximum, average), then the
// economy modifier of the nation. The commercial and industrial blocks (UPDATE_DEMAND_OFFSET) add an offset.
#define UPDATE_DEMAND(historyId, type) { \
	history->GetMinMaxAverage(historyId, firstDay, *today, lowest, highest, average); \
	float level = highest * 0.1f; \
	float effect = curve->GetOutputValue(level / neutralTaxRate); \
	cISC4Demand *demand = demands[0x20000 + type]; \
	float ordinanceFactor = ordinances->GetCumulativeFactor(0x2a650000 + type, 0) - 1.0f; \
	demand->SetTaxModifier(ordinanceFactor + effect); \
	demand->SetEconomyModifier(nation->GetEconomyModifier(type)); }
#define UPDATE_DEMAND_OFFSET(historyId, type, offset) { \
	history->GetMinMaxAverage(historyId, firstDay, *today, lowest, highest, average); \
	float level = highest * 0.1f; \
	float effect = curve->GetOutputValue(level / neutralTaxRate); \
	cISC4Demand *demand = demands[0x20000 + type]; \
	float ordinanceFactor = ordinances->GetCumulativeFactor(0x2a650000 + type, 0) - 1.0f; \
	demand->SetTaxModifier(ordinanceFactor + effect); \
	float economyModifier = nation->GetEconomyModifier(type) + offset; \
	demand->SetEconomyModifier(economyModifier); }
#pragma code_seg(".text$006A6070")
void cSC4DemandSimulator_006A6070::UpdateTaxAndEconomyModifiers()
{
	cISC4Nation *nation = DAT_00b43c94_006A6070->GetNation();
	cISC4HistoryWarehouse *history = DAT_00b43dc0_006A6070;
	float neutralTaxRate = GetNeutralTaxRate();
	if (neutralTaxRate < 0.1f)
		neutralTaxRate = 0.1f;
	const cIGZDate *today = DAT_00b43d5c_006A6070->GetSimDate();
	cGZDate_006A6070 firstDay(today->DayNumber() - historyDays);
	float lowest, highest, average;
	UPDATE_DEMAND(0xaabaaa9f, 0x1010)
	UPDATE_DEMAND(0xaabaaaa0, 0x1020)
	UPDATE_DEMAND(0xaabaaaa1, 0x1030)
	UPDATE_DEMAND(0xaabaaaa2, 0x3110)
	UPDATE_DEMAND(0xaabaaaa3, 0x3120)
	UPDATE_DEMAND(0xaabaaaa4, 0x3130)
	UPDATE_DEMAND_OFFSET(0xaabaaaa5, 0x3320, offsetCommercial)
	UPDATE_DEMAND_OFFSET(0xaabaaaa6, 0x3330, offsetCommercial)
	UPDATE_DEMAND_OFFSET(0xaabaaaa7, 0x4100, offsetIndustrial)
	UPDATE_DEMAND_OFFSET(0xaabaaaa8, 0x4200, offsetIndustrial)
	UPDATE_DEMAND_OFFSET(0xaabaaaa9, 0x4300, offsetIndustrial)
	UPDATE_DEMAND_OFFSET(0xaabaaaaa, 0x4400, offsetIndustrial)
}
#pragma code_seg()
