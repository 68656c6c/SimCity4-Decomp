#include "cRZString.h"

// Names inferred; types as in the matched UpdateStrike of cSC4FireProtectionSimulator (006ADBC0).
class cISCPropertyHolder_006E1830;
struct SC4Percentage_006E1830 { float value; SC4Percentage_006E1830() : value(0) {} };
struct sStationInfo_006E1830 { unsigned long id; int field_0x04[3]; long funding; int field_0x14[2]; SC4Percentage_006E1830 strength; };
#define V_006E1830(n) virtual void vfn_##n();
#define V4_006E1830(n) V_006E1830(n##0) V_006E1830(n##1) V_006E1830(n##2) V_006E1830(n##3)
#define V16_006E1830(n) V4_006E1830(n##0) V4_006E1830(n##1) V4_006E1830(n##2) V4_006E1830(n##3)
class cISC4Occupant_006E1830 { public: V4_006E1830(a) V_006E1830(b) V_006E1830(c) virtual cISCPropertyHolder_006E1830 *AsPropertyHolder(); };
class cISC4BudgetSimulator_006E1830 { public: V16_006E1830(a) V16_006E1830(b) V16_006E1830(c) V_006E1830(d) V_006E1830(e) V_006E1830(f) virtual bool GetBudgetItemForPurpose(cISCPropertyHolder_006E1830 *holder, unsigned long type, sStationInfo_006E1830 *info); };
class cIGZDate_006E1830 { public: V16_006E1830(a) V4_006E1830(b) V4_006E1830(c) V_006E1830(d) V_006E1830(e) virtual unsigned long DayNumber(); };
class cISC4Simulator_006E1830 { public: V4_006E1830(a) V_006E1830(b) V_006E1830(c) V_006E1830(d) virtual cIGZDate_006E1830 *GetSimDate(); };
class cISC4AutomataControllerManager_006E1830
{
public:
	V4_006E1830(a) V4_006E1830(b) V_006E1830(c) V_006E1830(d)
	virtual void PostBegin(const cRZString &text, cISC4Occupant_006E1830 *occupant, int option);   // +0x28
	V_006E1830(e)
	virtual void PostEnd(const cRZString &text, cISC4Occupant_006E1830 *occupant);                 // +0x30
};
class cISC4City_006E1830 { public: V16_006E1830(a) V16_006E1830(b) V4_006E1830(c) V4_006E1830(d) V4_006E1830(e) V_006E1830(h) V_006E1830(i) V_006E1830(j) virtual cISC4AutomataControllerManager_006E1830 *GetAutomataControllerManager(); V_006E1830(k) V_006E1830(l) virtual cISC4Simulator_006E1830 *GetSimulator(); };
class cRZRandom_006E1830 { public: double RandomDoubleUniform(); int field_0x00; };
class cSC4ResponseCurve_006E1830 { public: float GetOutputValue(float x); };
extern SC4Percentage_006E1830 gFull_006E1830;      // 0xB0D3FC
extern const char *gStrikeText_006E1830;  // 0xB0D3F8
extern cISC4City_006E1830 *gCity_006E1830;           // 0xB43CEC
bool GetPropertyValue_006E1830(cISCPropertyHolder_006E1830 *holder, unsigned long id, unsigned long *value);
void SetPropertyValue_006E1830(cISCPropertyHolder_006E1830 *holder, unsigned long id, unsigned long value);

class cSC4PoliceSimulator_006E1830
{
public:
	char pad_0x00[0x18];
	cRZRandom_006E1830 random;
	char pad_0x1c[0x6c - 0x1c];
	cISC4City_006E1830 *city;
	int field_0x70;
	cISC4BudgetSimulator_006E1830 *budgetSimulator;
	char pad_0x78[0xb0 - 0x78];
	unsigned long type;
	char pad_0xb4[0x12c - 0xb4];
	unsigned long strikeLength;       // +0x12c
	SC4Percentage_006E1830 minimumStrength;    // +0x130
	cSC4ResponseCurve_006E1830 curve;          // +0x134
	bool UpdateStrike(cISC4Occupant_006E1830 *station);
};
#pragma code_seg(".text$006E1830")
bool cSC4PoliceSimulator_006E1830::UpdateStrike(cISC4Occupant_006E1830 *station)
{
	unsigned long today = city->GetSimulator()->GetSimDate()->DayNumber();
	unsigned long oldStart = 0;
	GetPropertyValue_006E1830(station->AsPropertyHolder(), 0xeaa69f83, &oldStart);
	unsigned long start = oldStart;
	if (start != 0)
	{
		if (today - start > strikeLength)
			start = 0;
		else
		{
			SC4Percentage_006E1830 strength = gFull_006E1830;
			sStationInfo_006E1830 info;
			if (budgetSimulator->GetBudgetItemForPurpose(station->AsPropertyHolder(), type, &info))
				strength = info.strength;
			if (strength.value >= minimumStrength.value)
				start = 0;
		}
	}
	else
	{
		SC4Percentage_006E1830 strength = gFull_006E1830;
		sStationInfo_006E1830 info;
		if (budgetSimulator->GetBudgetItemForPurpose(station->AsPropertyHolder(), type, &info))
			strength = info.strength;
		float chance = curve.GetOutputValue(strength.value * 100.0f);
		if (random.RandomDoubleUniform() < chance * 0.01f)
			start = today;
	}
	if (start != oldStart)
	{
		SetPropertyValue_006E1830(station->AsPropertyHolder(), 0xeaa69f83, start);
		cISC4AutomataControllerManager_006E1830 *controllerManager = gCity_006E1830->GetAutomataControllerManager();
		if (controllerManager)
		{
			if (start != 0)
				controllerManager->PostBegin(gStrikeText_006E1830, station, 0);
			else
				controllerManager->PostEnd(gStrikeText_006E1830, station);
		}
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// submitted: noratheexplora; model Claude Opus 5.6
