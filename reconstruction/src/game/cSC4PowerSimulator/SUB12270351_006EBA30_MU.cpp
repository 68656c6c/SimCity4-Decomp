#include <list>
#include <utility>
#include <algorithm>

// Smart pointer as in cRZAutoRefCount.h, but the assignment reads the old object after the comparison.
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}
	cRZAutoRefCount &operator=(T *q)
	{
		if (q != p)
		{
			T *old = p;
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }

private:
	T *p;
};

// Names inferred; SC4Percentage_006EBA30, sStationInfo_006EBA30 and the slot +0xcc as in the matched GetChanceOfStrike (006AD950).
class cISCPropertyHolder_006EBA30;
struct SC4Percentage_006EBA30 { float value; SC4Percentage_006EBA30() : value(0) {} SC4Percentage_006EBA30(float v) : value(v) {} };
struct sStationInfo_006EBA30 { unsigned long id; int field_0x04[3]; long funding; int field_0x14[2]; SC4Percentage_006EBA30 strength; };
#define V_006EBA30(n) virtual void vfn_##n();
#define V4_006EBA30(n) V_006EBA30(n##0) V_006EBA30(n##1) V_006EBA30(n##2) V_006EBA30(n##3)
#define V16_006EBA30(n) V4_006EBA30(n##0) V4_006EBA30(n##1) V4_006EBA30(n##2) V4_006EBA30(n##3)
class cISC4Occupant_006EBA30
{
public:
	V_006EBA30(a)
	virtual unsigned long AddRef();
	virtual unsigned long Release();
	V_006EBA30(b) V_006EBA30(c) V_006EBA30(d)
	virtual cISCPropertyHolder_006EBA30 *AsPropertyHolder();
};
class cISC4BudgetSimulator_006EBA30 { public: V16_006EBA30(a) V16_006EBA30(b) V16_006EBA30(c) V_006EBA30(d) V_006EBA30(e) V_006EBA30(f) virtual bool GetBudgetItemForPurpose(cISCPropertyHolder_006EBA30 *holder, unsigned long type, sStationInfo_006EBA30 *info); };
class cISC4DepartmentBudget_006EBA30 { public: V16_006EBA30(a) V4_006EBA30(b) V4_006EBA30(c) V4_006EBA30(d) virtual bool IsLocallyFundedObjectInDepartment(cISCPropertyHolder_006EBA30 *holder, unsigned long type); };
bool GetPropertyValue_006EBA30(cISCPropertyHolder_006EBA30 *holder, unsigned long id, float *value);

typedef std::pair<unsigned long, cISC4Occupant_006EBA30 *> tPlant_006EBA30;
typedef std::list<tPlant_006EBA30> tPlantList_006EBA30;
class cSC4PowerSimulator_006EBA30
{
public:
	void FindPowerPlants(cISC4Occupant_006EBA30 **weakest, SC4Percentage_006EBA30 *weakestStrength, cISC4Occupant_006EBA30 **mostLoaded, int *mostLoadedPercent);

	char pad_0x00[0x1c];
	cISC4BudgetSimulator_006EBA30 *budgetSimulator;
	cISC4DepartmentBudget_006EBA30 *departmentBudget;
	char pad_0x24[0x298 - 0x24];
	tPlantList_006EBA30 plants;
};
#pragma code_seg(".text$006EBA30")
void cSC4PowerSimulator_006EBA30::FindPowerPlants(cISC4Occupant_006EBA30 **weakest, SC4Percentage_006EBA30 *weakestStrength, cISC4Occupant_006EBA30 **mostLoaded, int *mostLoadedPercent)
{
	cRZAutoRefCount<cISC4Occupant_006EBA30> weak;
	cRZAutoRefCount<cISC4Occupant_006EBA30> loaded;
	float load = 0.0f;
	SC4Percentage_006EBA30 strength(2.0f);
	for (tPlantList_006EBA30::iterator it = plants.begin(), end = plants.end(); it != end; ++it)
	{
		cISCPropertyHolder_006EBA30 *holder = it->second->AsPropertyHolder();
		sStationInfo_006EBA30 info;
		if (budgetSimulator->GetBudgetItemForPurpose(holder, 0xca58e540, &info) && departmentBudget->IsLocallyFundedObjectInDepartment(holder, 0xca58e540) && info.strength.value < strength.value)
		{
			weak = it->second;
			strength = info.strength;
		}
		float output = 0.0f;
		float capacity = 99.0f;
		float maximum = 99.0f;
		GetPropertyValue_006EBA30(holder, 0xc910b4cf, &output);
		GetPropertyValue_006EBA30(holder, 0xea1cf221, &capacity);
		GetPropertyValue_006EBA30(holder, 0xea1cf222, &maximum);
		output /= std::max(maximum, capacity);
		if (load < output)
		{
			loaded = it->second;
			load = output;
		}
	}
	if (loaded && mostLoaded)
	{
		*mostLoaded = loaded;
		loaded->AddRef();
		*mostLoadedPercent = (int)(load * 100.0f);
	}
	if (weak && weakest)
	{
		*weakest = weak;
		weak->AddRef();
		*weakestStrength = strength;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
