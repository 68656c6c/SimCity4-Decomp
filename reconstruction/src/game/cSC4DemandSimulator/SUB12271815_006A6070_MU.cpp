// cSC4DemandSimulator::UpdateTaxAndEconomyModifiers (name inferred)
#include <map>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vfn_,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

class cIGZDate_006A6070
{
public:
	V16 V4 V4 V1 V1
	virtual unsigned long DayNumber() const;   // +0x68
	unsigned long refCount;
	cIGZDate_006A6070() : refCount(0) {}
};
class cRZDate_006A6070
{
public:
	virtual ~cRZDate_006A6070();
	unsigned long dateNumber;
};
class cGZDate_006A6070 : public cRZDate_006A6070, public cIGZDate_006A6070
{
public:
	cGZDate_006A6070(unsigned long dateNumber);   // 0x912e7b
	virtual ~cGZDate_006A6070();                 // 0x9128bf
};

class cISC4Simulator_006A6070 { public: V4 V1 V1 V1 virtual const cIGZDate_006A6070 *GetSimDate() const; };                 // +0x1c
class cISC4Nation_006A6070 { public: V16 virtual float GetEconomyModifier(int demandType); };                      // +0x40
class cISC4App_006A6070 { public: V16 V16 V1 V1 virtual cISC4Nation_006A6070 *GetNation(); };                               // +0x88
class cISC4HistoryWarehouse_006A6070
{
public:
	V4 V1 V1 V1
	virtual void GetMinMaxAverage(unsigned long id, const cIGZDate_006A6070 &first, const cIGZDate_006A6070 &last, float &lowest, float &highest, float &average);   // +0x1c
};
class cISC4Demand_006A6070
{
public:
	V16 V4 V1 V1 V1
	virtual void SetEconomyModifier(float modifier);    // +0x5c
	V1
	virtual void SetTaxModifier(float modifier); // +0x64
};
class cISC4OrdinanceSimulator_006A6070 { public: V16 V4 V4 V1 virtual float GetCumulativeFactor(unsigned long id, unsigned long index); };  // +0x64
class cSC4ResponseCurve_006A6070 { public: float GetOutputValue(float input); };   // 0x5f4250
typedef std::map<unsigned long, cISC4Demand_006A6070 *> DemandMap_006A6070;   // operator[] is 0x497a00

extern cISC4App_006A6070 *DAT_00b43c94_006A6070;
extern cISC4HistoryWarehouse_006A6070 *DAT_00b43dc0_006A6070;
extern cISC4Simulator_006A6070 *DAT_00b43d5c_006A6070;

class cSC4DemandSimulator_006A6070
{
public:
	V4 V4 V1 V1
	virtual float GetNeutralTaxRate();
	char pad_0x04[0x44];
	cISC4OrdinanceSimulator_006A6070 *ordinances;   // +0x48
	char pad_0x4c[4];
	DemandMap_006A6070 demands;              // +0x50
	char pad_0x5c[0xa0 - 0x5c];
	float offsetCommercial;         // +0xa0
	float offsetIndustrial;         // +0xa4
	char pad_0xa8[0xc];
	cSC4ResponseCurve_006A6070 *curve;       // +0xb4
	int historyDays;                // +0xb8
	void UpdateTaxAndEconomyModifiers();
};
// One block per demand type: the tax effect of the highest tax rate since firstDay (GetMinMaxAverage 0x00476280 returns minimum, maximum, average), then the
// economy modifier of the nation. The commercial and industrial blocks (UPDATE_DEMAND_OFFSET) add an offset.
#define UPDATE_DEMAND(historyId, type) { \
	history->GetMinMaxAverage(historyId, firstDay, *today, lowest, highest, average); \
	float level = highest * 0.1f; \
	float effect = curve->GetOutputValue(level / neutralTaxRate); \
	cISC4Demand_006A6070 *demand = demands[0x20000 + type]; \
	float ordinanceFactor = ordinances->GetCumulativeFactor(0x2a650000 + type, 0) - 1.0f; \
	demand->SetTaxModifier(ordinanceFactor + effect); \
	demand->SetEconomyModifier(nation->GetEconomyModifier(type)); }
#define UPDATE_DEMAND_OFFSET(historyId, type, offset) { \
	history->GetMinMaxAverage(historyId, firstDay, *today, lowest, highest, average); \
	float level = highest * 0.1f; \
	float effect = curve->GetOutputValue(level / neutralTaxRate); \
	cISC4Demand_006A6070 *demand = demands[0x20000 + type]; \
	float ordinanceFactor = ordinances->GetCumulativeFactor(0x2a650000 + type, 0) - 1.0f; \
	demand->SetTaxModifier(ordinanceFactor + effect); \
	float economyModifier = nation->GetEconomyModifier(type) + offset; \
	demand->SetEconomyModifier(economyModifier); }
#pragma code_seg(".text$006A6070")
void cSC4DemandSimulator_006A6070::UpdateTaxAndEconomyModifiers()
{
	cISC4Nation_006A6070 *nation = DAT_00b43c94_006A6070->GetNation();
	cISC4HistoryWarehouse_006A6070 *history = DAT_00b43dc0_006A6070;
	float neutralTaxRate = GetNeutralTaxRate();
	if (neutralTaxRate < 0.1f)
		neutralTaxRate = 0.1f;
	const cIGZDate_006A6070 *today = DAT_00b43d5c_006A6070->GetSimDate();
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
// submitted: noratheexplora; model Claude Opus 5.6
