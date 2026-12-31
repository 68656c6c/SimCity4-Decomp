// cSC4CivicBuildingSimulator: one time in a hundred starts the "ape_escape" controller at one building of the first list, and sets
// the condition of the lots of the second list from the funding of their department. Method and list names are inferred.
#include <list>
#include <string>
#include "cISCPropertyHolder.h"
#include "cIGZString.h"
#include "cRZRandom.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4City.h"
#include "cISC4Occupant.h"
#include "cISC4Lot.h"
#include "cISC4LotManager.h"
#include "SC4Percentage.h"

class cRZStr_0069E010 : public cIGZString, public std::string
{
public:
	cRZStr_0069E010(const char *src);   // 0x00408480
	virtual ~cRZStr_0069E010() {}
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual cIGZString &Sprintf(const char *format, ...);
	uint32_t refCount;
};

struct BudgetItem
{
	uint32_t department;
	char pad_0x04[0x18];
	SC4Percentage strength;     // +0x1C; starts at zero, stored as an immediate (0x0069E0FA) while ebx, edi and esi are in use
};
class cISCPropertyHolder;
class cISC4AutomataControllerManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(cIGZString &name, cISC4Occupant *occupant, int);
};
class cISC4DepartmentBudget
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual const SC4Percentage &GetFundingPercentage();   // +0x28
};
extern cISC4City *gCity_0069E010;                         // 0x00B43CEC
extern cISC4BudgetSimulator *gBudgetSimulator_0069E010;   // 0x00B43D64
extern cISC4LotManager *gLotManager_0069E010;             // 0x00B43D08
extern const char *gApeEscapeController_0069E010;         // 0x00B0D1E8, "ape_escape"

class cSC4CivicBuildingSimulator_0069E010
{
public:
	void UpdateBuildings();
	char pad_0x00[0x40];
	std::list<cISC4Occupant *> mEffectBuildings;   // +0x40
	std::list<cISC4Occupant *> mFundedBuildings;   // +0x44
};
#pragma code_seg(".text$0069E010")
void cSC4CivicBuildingSimulator_0069E010::UpdateBuildings()
{
	if (!mEffectBuildings.empty())
	{
		cRZRandom random((uint32_t)-1);
		if (random.RandomDoubleUniform() <= 0.01f)
		{
			uint32_t index = random.RandomUint32Uniform(mEffectBuildings.size());
			std::list<cISC4Occupant *>::iterator it = mEffectBuildings.begin();
			while (it != mEffectBuildings.end() && index != 0)
			{
				++it;
				--index;
			}
			if (it != mEffectBuildings.end())
			{
				cISC4Occupant *building = *it;
				cISC4AutomataControllerManager *controllers = gCity_0069E010->GetAutomataControllerManager();
				if (controllers)
				{
					cRZStr_0069E010 name(gApeEscapeController_0069E010);
					controllers->vfn_0x28(name, building, 0);
				}
			}
		}
	}
	if (!mFundedBuildings.empty())
	{
		cISC4BudgetSimulator *budgetSimulator = gBudgetSimulator_0069E010;
		std::list<cISC4Occupant *>::iterator end = mFundedBuildings.end();
		for (std::list<cISC4Occupant *>::iterator it = mFundedBuildings.begin(); it != end; ++it)
		{
			cISC4Occupant *building = *it;
			BudgetItem item;
			if (budgetSimulator->GetBudgetItemForPurpose(building->AsPropertyHolder(), 0xaa59670c, reinterpret_cast<cISC4BudgetSimulator::BudgetItem &>(item)))
			{
				cISC4DepartmentBudget *budget = budgetSimulator->GetDepartmentBudget(item.department);
				if (budget)
				{
					cISC4Lot *lot = gLotManager_0069E010->GetOccupantLot(building);
					if (lot)
					{
						if (budget->GetFundingPercentage().value < 0.5f)
						{
							if (lot->GetCondition() == 0)
								lot->SetCondition(2);
						}
						else
						{
							if (lot->GetCondition() == 2)
								lot->SetCondition(0);
						}
					}
				}
			}
		}
	}
}
#pragma code_seg()
