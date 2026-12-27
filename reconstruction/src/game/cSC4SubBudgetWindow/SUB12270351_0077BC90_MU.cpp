#include "cRZString.h"
#include "cRZAutoRefCount.h"
typedef unsigned char uint8_t;

// a fraction kept as a float
struct SC4Percentage_0077BC90
{
	float value;
	SC4Percentage_0077BC90() : value(0) {}
	SC4Percentage_0077BC90(float newValue) : value(newValue) {}
};

class cISC4Occupant_0077BC90 : public cIGZUnknown
{
public:
};

struct cSC4FundingInfo_0077BC90
{
	cSC4FundingInfo_0077BC90();    // 0x00414210
	~cSC4FundingInfo_0077BC90();   // 0x00414250

	cRZString mName;
	uint8_t pad_0x14[0x18];
	SC4Percentage_0077BC90 mStaffFunding;       // +0x2C
	SC4Percentage_0077BC90 field_0x30;
	SC4Percentage_0077BC90 mEquipmentFunding;   // +0x34
	uint8_t pad_0x38[8];
};

class cISC4ResidentialSimulator_0077BC90
{
public:
	virtual void vfn_0x00_0077BC90(); virtual void vfn_0x04_0077BC90(); virtual void vfn_0x08_0077BC90(); virtual void vfn_0x0C_0077BC90();
	virtual void vfn_0x10_0077BC90(); virtual void vfn_0x14_0077BC90(); virtual void vfn_0x18_0077BC90(); virtual void vfn_0x1C_0077BC90();
	virtual void vfn_0x20_0077BC90(); virtual void vfn_0x24_0077BC90(); virtual void vfn_0x28_0077BC90(); virtual void vfn_0x2C_0077BC90();
	virtual void vfn_0x30_0077BC90(); virtual void vfn_0x34_0077BC90(); virtual void vfn_0x38_0077BC90(); virtual void vfn_0x3C_0077BC90();
	virtual void vfn_0x40_0077BC90(); virtual void vfn_0x44_0077BC90(); virtual void vfn_0x48_0077BC90();
	virtual void SetOccupantFundingPercentages(cISC4Occupant_0077BC90 *building, const SC4Percentage_0077BC90 &staff, const SC4Percentage_0077BC90 &equipment, bool isFirstGroup);   // +0x4C
	virtual void vfn_0x50_0077BC90(); virtual void vfn_0x54_0077BC90(); virtual void vfn_0x58_0077BC90(); virtual void vfn_0x5C_0077BC90();
	virtual void vfn_0x60_0077BC90(); virtual void vfn_0x64_0077BC90();
	virtual bool vfn_0x68(cISC4Occupant_0077BC90 *building, cSC4FundingInfo_0077BC90 &info);   // +0x68
	virtual bool vfn_0x6C(cISC4Occupant_0077BC90 *building, cSC4FundingInfo_0077BC90 &info);   // +0x6C
};

class cISC4PoliceSimulator_0077BC90
{
public:
	virtual void vfn_0x00_0077BC90(); virtual void vfn_0x04_0077BC90(); virtual void vfn_0x08_0077BC90(); virtual void vfn_0x0C_0077BC90();
	virtual void vfn_0x10_0077BC90(); virtual void vfn_0x14_0077BC90(); virtual void vfn_0x18_0077BC90(); virtual void vfn_0x1C_0077BC90();
	virtual void SetStationFunding(cISC4Occupant_0077BC90 *building, const SC4Percentage_0077BC90 &level);   // +0x20
};

class cISC4PowerSimulator_0077BC90
{
public:
	virtual void vfn_0x00_0077BC90(); virtual void vfn_0x04_0077BC90(); virtual void vfn_0x08_0077BC90(); virtual void vfn_0x0C_0077BC90();
	virtual void vfn_0x10_0077BC90(); virtual void vfn_0x14_0077BC90(); virtual void vfn_0x18_0077BC90(); virtual void vfn_0x1C_0077BC90();
	virtual void vfn_0x20_0077BC90(); virtual void vfn_0x24_0077BC90(); virtual void vfn_0x28_0077BC90(); virtual void vfn_0x2C_0077BC90();
	virtual void vfn_0x30_0077BC90(); virtual void vfn_0x34_0077BC90(); virtual void vfn_0x38_0077BC90(); virtual void vfn_0x3C_0077BC90();
	virtual void vfn_0x40_0077BC90(); virtual void vfn_0x44_0077BC90(); virtual void vfn_0x48_0077BC90(); virtual void vfn_0x4C_0077BC90();
	virtual void vfn_0x50_0077BC90(); virtual void vfn_0x54_0077BC90(); virtual void vfn_0x58_0077BC90(); virtual void vfn_0x5C_0077BC90();
	virtual void vfn_0x60_0077BC90(); virtual void vfn_0x64_0077BC90(); virtual void vfn_0x68(); virtual void vfn_0x6C();
	virtual void vfn_0x70_0077BC90(); virtual void vfn_0x74_0077BC90(); virtual void vfn_0x78_0077BC90(); virtual void vfn_0x7C_0077BC90();
	virtual void vfn_0x80_0077BC90(); virtual void vfn_0x84_0077BC90(); virtual void vfn_0x88_0077BC90(); virtual void vfn_0x8C_0077BC90();
	virtual void vfn_0x90_0077BC90(); virtual void vfn_0x94_0077BC90(); virtual void vfn_0x98_0077BC90(); virtual void vfn_0x9C_0077BC90();
	virtual void vfn_0xA0_0077BC90(); virtual void vfn_0xA4_0077BC90(); virtual void vfn_0xA8_0077BC90(); virtual void vfn_0xAC_0077BC90();
	virtual void vfn_0xB0_0077BC90(); virtual void vfn_0xB4_0077BC90(); virtual void vfn_0xB8_0077BC90(); virtual void vfn_0xBC_0077BC90();
	virtual void vfn_0xC0_0077BC90(); virtual void vfn_0xC4_0077BC90(); virtual void vfn_0xC8_0077BC90();
	virtual void SetPowerPlantFundingPercentage(cISC4Occupant_0077BC90 *building, const SC4Percentage_0077BC90 &level);   // +0xCC
};

class cISC4FireProtectionSimulator_0077BC90
{
public:
	virtual void vfn_0x00_0077BC90(); virtual void vfn_0x04_0077BC90(); virtual void vfn_0x08_0077BC90(); virtual void vfn_0x0C_0077BC90();
	virtual void vfn_0x10_0077BC90(); virtual void vfn_0x14_0077BC90(); virtual void vfn_0x18_0077BC90(); virtual void vfn_0x1C_0077BC90();
	virtual void vfn_0x20_0077BC90();
	virtual void SetStationFunding(cISC4Occupant_0077BC90 *building, const SC4Percentage_0077BC90 &level);   // +0x24
};

extern cISC4PoliceSimulator_0077BC90 *DAT_00b43d98_0077BC90;
extern cISC4PowerSimulator_0077BC90 *DAT_00b43da0_0077BC90;
extern cISC4FireProtectionSimulator_0077BC90 *DAT_00b43d78_0077BC90;
extern cISC4ResidentialSimulator_0077BC90 *DAT_00b43da4_0077BC90;

class cSC4SubBudgetWindow_0077BC90
{
public:
	bool SetOccupantFundingLevel(cIGZUnknown *occupant, bool setEquipment, float percent);

	uint8_t pad_0x000[0x134];
	uint32_t mBudgetGroup;   // +0x134
};

// Sets the funding of the selected building (percent, 0 to 100) in the
// simulator that belongs to the budget group shown in the window.
#pragma code_seg(".text$0077BC90")
bool cSC4SubBudgetWindow_0077BC90::SetOccupantFundingLevel(cIGZUnknown *occupant, bool setEquipment, float percent)
{
	cRZAutoRefCount<cISC4Occupant_0077BC90> building;
	if (!occupant->QueryInterface(0x26BB767E, building.AsPPVoid()))
		return false;

	switch (mBudgetGroup)
	{
	case 0xCA565486:
		if (!building)
			return false;
		{
			cSC4FundingInfo_0077BC90 info;
			if (DAT_00b43da4_0077BC90->vfn_0x6C(building, info))
			{
				if (setEquipment)
					info.mEquipmentFunding = percent * 0.01f;
				else
					info.mStaffFunding = percent * 0.01f;
				DAT_00b43da4_0077BC90->SetOccupantFundingPercentages(building, info.mStaffFunding, info.mEquipmentFunding, false);
				return true;
			}
		}
		break;
	case 0x0A567BAA:
		if (!building)
			return false;
		if (setEquipment)
			return false;
		DAT_00b43d98_0077BC90->SetStationFunding(building, percent * 0.01f);
		return true;
	case 0xEA567BC3:
		if (!building)
			return false;
		if (setEquipment)
			return false;
		DAT_00b43d78_0077BC90->SetStationFunding(building, percent * 0.01f);
		return true;
	case 0xCA58E540:
		if (!building)
			return false;
		if (setEquipment)
			return false;
		DAT_00b43da0_0077BC90->SetPowerPlantFundingPercentage(building, percent * 0.01f);
		return true;
	case 0xEA5654B6:
		if (!building)
			return false;
		{
			cSC4FundingInfo_0077BC90 info;
			if (DAT_00b43da4_0077BC90->vfn_0x68(building, info))
			{
				if (setEquipment)
					info.mEquipmentFunding = percent * 0.01f;
				else
					info.mStaffFunding = percent * 0.01f;
				DAT_00b43da4_0077BC90->SetOccupantFundingPercentages(building, info.mStaffFunding, info.mEquipmentFunding, true);
				return true;
			}
		}
		break;
	}
	return false;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
