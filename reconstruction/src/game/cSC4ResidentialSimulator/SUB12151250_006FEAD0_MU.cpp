#include <string>
#include "cRZString.h"
#include "cIGZMessageServer2.h"
#include "cISC4BudgetSimulator.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4City.h"
#include "cISC4Demand.h"
#include "cISC4DemandSimulator.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4GrowthDeveloper.h"
#include "cISC4LineItem.h"
#include "cISC4OccupantManager.h"
#include "cISC4Simulator.h"
#include "cSC4ResidentialSimulator.h"
#include "SC4MessageIDs.h"

struct IStatistics_006FEAD0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual bool Register(unsigned long id, int kind); };   // +0x34
void *G20NewArray_006FEAD0(unsigned n);

// the 0x44-byte sim grids (U8: 00A878C0, U16: 00A87D40, Float32: 00A87C20)
extern char VT_00a80784_006FEAD0[];
struct GridA_006FEAD0 { void *vt0; };
struct GridB_006FEAD0 { void *vt1; __forceinline GridB_006FEAD0() { vt1 = VT_00a80784_006FEAD0; } };
struct GridBase_006FEAD0 : GridA_006FEAD0, GridB_006FEAD0
{
	bool m8;
	int mC;
	unsigned m10;
	int m14;
	int m18;
	char pad_0x1c[0x38 - 0x1c];
	int m38, m3c, m40;
	void *operator new(unsigned n) { return G20NewArray_006FEAD0(n); }
};
extern char VT_00a878c0[], VT_00a878a4[], VT_00a87d40[], VT_00a87d24[], VT_00a87c20[], VT_00a87c04_006FEAD0[];
struct GridU8_006FEAD0 : GridBase_006FEAD0
{
	__forceinline GridU8_006FEAD0() { vt0 = VT_00a878c0; vt1 = VT_00a878a4; m8 = false; mC = 0; m10 = 0x49b9e602; m18 = 0; m38 = 0; m3c = 0; m40 = 0; }
};
struct GridU16_006FEAD0 : GridBase_006FEAD0
{
	__forceinline GridU16_006FEAD0() { vt0 = VT_00a87d40; vt1 = VT_00a87d24; m8 = false; mC = 0; m10 = 0x49b9e604; m18 = 0; m38 = 0; m3c = 0; m40 = 0; }
};
struct GridF32_006FEAD0 : GridBase_006FEAD0
{
	__forceinline GridF32_006FEAD0() { vt0 = VT_00a87c20; vt1 = VT_00a87c04_006FEAD0; m8 = false; mC = 0; m10 = 0x49b9e60a; m18 = 0; m38 = 0; m3c = 0; m40 = 0; }
};

extern bool DAT_00b4af8c_006FEAD0;
extern cISC4City *DAT_00b43cec_006FEAD0;
extern cISC4BuildingDevelopmentSimulator *DAT_00b43d68_006FEAD0;
extern cISC4OccupantManager *DAT_00b43d0c_006FEAD0;
extern cISC4DemandSimulator *DAT_00b43d74_006FEAD0;
extern cIGZMessageServer2 *DAT_00b43ccc_006FEAD0;
extern cISC4Simulator *DAT_00b43d5c_006FEAD0;
extern IStatistics_006FEAD0 *DAT_00b43dc0_006FEAD0;
extern unsigned long DAT_00ab2b7c_006FEAD0[];   // the class IDs of the maps, by kind of school
extern unsigned long DAT_00ab2ba4_006FEAD0[];   // by kind of hospital
extern SC4Percentage DAT_00b0d440_006FEAD0;

inline bool IsOutside(const ScanningIterator &iterator) { return iterator.area.left > 0 || iterator.area.top > 0 || iterator.area.right < 0 || iterator.area.bottom < 0; }
#pragma code_seg(".text$006FEAD0")
bool cSC4ResidentialSimulator::Init()
{
	if (!DAT_00b4af8c_006FEAD0)
		DAT_00b4af8c_006FEAD0 = true;

	if (!city) { city = DAT_00b43cec_006FEAD0; city->AddRef(); }
	if (!buildingDevelopmentSimulator) { buildingDevelopmentSimulator = DAT_00b43d68_006FEAD0; buildingDevelopmentSimulator->AddRef(); }
	if (!occupantManager) { occupantManager = DAT_00b43d0c_006FEAD0; occupantManager->AddRef(); }
	if (!developers[0])
	{
		developers[0] = DAT_00b43d68_006FEAD0->GetDeveloper(0x1010);
		developers[0]->AddRef();
		developers[1] = DAT_00b43d68_006FEAD0->GetDeveloper(0x1020);
		developers[1]->AddRef();
		developers[2] = DAT_00b43d68_006FEAD0->GetDeveloper(0x1030);
		developers[2]->AddRef();
	}
	if (!demand)
	{
		demand = DAT_00b43d74_006FEAD0->GetDemand(0x1000, 0);
		if (!demand)
			return false;
		demand->AddRef();
	}
	if (!messageServer)
	{
		messageServer = DAT_00b43ccc_006FEAD0;
		if (!messageServer)
			return false;
		messageServer->AddRef();
		messageServer->AddNotification(this, kSC4MessageInsertOccupant);
		messageServer->AddNotification(this, kSC4MessageRemoveOccupant);
	}
	if (!budgetSimulator)
	{
		budgetSimulator = city->GetBudgetSimulator();
		budgetSimulator->AddRef();
	}
	cISC4Simulator *simulator = DAT_00b43d5c_006FEAD0;
	if (!simulator)
		return false;
	cRZString name("cSC4ResidentialSimulator");
	simulator->AddAgent(this, 0, name, 2);
	simulator->AddAgent(this, 10, name, 2);
	simulator->AddAgent(this, 6, name, 2);
	simulator->AddAgent(this, 4, name, 2);

	IStatistics_006FEAD0 *stats = DAT_00b43dc0_006FEAD0;
	unsigned long id = 0xca545cca;
	int count = 9;
	do
	{
		stats->Register(id - 0x1f, 2);
		stats->Register(id, 2);
		++id;
	} while (--count);
	stats->Register(0x4a8a3fe2, 2);
	stats->Register(0x4a8a3fe5, 2);

	if (!isCityReady)
	{
		int size = developers[0]->GetPopulationMap()->GetTractSize();
		populationTractSize = size;
		population = 0;
		newPopulation = 0;
		quotientTractSize = size;
		updateState = 0;
		isCityReady = true;
	}
	if (!isInitialized)
	{
		ReadSimulatorTunableValues();
		GetOrdinanceEffects(hospitalEffects, schoolEffects);
	}

	if (!proximityMaps[2])
	{
		proximityMaps[2] = reinterpret_cast<cISC4SimGrid<uint8_t> *>(new GridU8_006FEAD0);
		proximityMaps[2]->AddRef();
		proximityMaps[2]->Init();
		proximityMaps[2]->SetTractSize(proximityTractSize);
		proximityMaps[2]->SetInstanceID(0x49d5bc96);
	}
	if (!proximityMaps[1])
	{
		proximityMaps[1] = reinterpret_cast<cISC4SimGrid<uint8_t> *>(new GridU8_006FEAD0);
		proximityMaps[1]->AddRef();
		proximityMaps[1]->Init();
		proximityMaps[1]->SetTractSize(proximityTractSize);
		proximityMaps[1]->SetInstanceID(0x49d5bca6);
	}
	if (!proximityMaps[0])
	{
		proximityMaps[0] = reinterpret_cast<cISC4SimGrid<uint8_t> *>(new GridU8_006FEAD0);
		proximityMaps[0]->AddRef();
		proximityMaps[0]->Init();
		proximityMaps[0]->SetTractSize(proximityTractSize);
		proximityMaps[0]->SetInstanceID(0x49d5bcb7);
	}
	if (!populationGrids[0])
	{
		for (int i = 0; i < 3; i++)
		{
			populationGrids[i] = reinterpret_cast<cISC4SimGrid<uint16_t> *>(new GridU16_006FEAD0);
			populationGrids[i]->AddRef();
			populationGrids[i]->Init();
			populationGrids[i]->SetTractSize(populationTractSize);
			populationGrids[i]->SetInstanceID(0x69d5c2a0 + i);
		}
	}
	if (!averageAgeMap)
	{
		averageAgeMap = reinterpret_cast<cISC4SimGrid<uint8_t> *>(new GridU8_006FEAD0);
		averageAgeMap->AddRef();
		averageAgeMap->Init();
		averageAgeMap->SetTractSize(populationTractSize);
		averageAgeMap->SetInstanceID(0x69d5c303);
	}
	if (!schoolCoverage[0])
	{
		for (unsigned i = 0; i < schoolCoverage.size(); i++)
		{
			schoolCoverage[i] = reinterpret_cast<cISC4SimGrid<uint8_t> *>(new GridU8_006FEAD0);
			schoolCoverage[i]->AddRef();
			schoolCoverage[i]->Init();
			schoolCoverage[i]->SetTractSize(populationTractSize);
			schoolCoverage[i]->SetInstanceID(DAT_00ab2b7c_006FEAD0[i]);
		}
	}
	if (!hospitalCoverage[0])
	{
		for (unsigned i = 0; i < hospitalCoverage.size(); i++)

		{
			hospitalCoverage[i] = reinterpret_cast<cISC4SimGrid<uint8_t> *>(new GridU8_006FEAD0);
			hospitalCoverage[i]->AddRef();
			hospitalCoverage[i]->Init();
			hospitalCoverage[i]->SetTractSize(populationTractSize);
			hospitalCoverage[i]->SetInstanceID(DAT_00ab2ba4_006FEAD0[i]);
		}
	}
	if (!schoolGrades)
	{
		schoolGrades = reinterpret_cast<cISC4SimGrid<float> *>(new GridF32_006FEAD0);
		schoolGrades->AddRef();
		schoolGrades->Init();
		schoolGrades->SetTractSize(populationTractSize);
		schoolGrades->SetInstanceID(0x69d5c324);
	}
	if (!hospitalGrades)
	{
		hospitalGrades = reinterpret_cast<cISC4SimGrid<float> *>(new GridF32_006FEAD0);
		hospitalGrades->AddRef();
		hospitalGrades->Init();
		hospitalGrades->SetTractSize(populationTractSize);
		hospitalGrades->SetInstanceID(0x69d5c330);
	}
	if (!eqGrids[0])
	{
		for (int i = 0; i < 3; i++)
		{
			eqGrids[i] = reinterpret_cast<cISC4SimGrid<float> *>(new GridF32_006FEAD0);
			eqGrids[i]->AddRef();
			eqGrids[i]->Init();
			eqGrids[i]->SetTractSize(quotientTractSize);
			eqGrids[i]->SetInstanceID(0x69d5c2d0 + i);
		}
	}
	if (!hqGrids[0])
	{
		for (int i = 0; i < 3; i++)
		{
			hqGrids[i] = reinterpret_cast<cISC4SimGrid<float> *>(new GridF32_006FEAD0);
			hqGrids[i]->AddRef();
			hqGrids[i]->Init();
			hqGrids[i]->SetTractSize(quotientTractSize);
			hqGrids[i]->SetInstanceID(0x69d5c2e0 + i);
		}
	}

	if (!health.budgets[0])
	{
		health.budgets[0] = budgetSimulator->CreateDepartmentBudget(0x09188f42, 0x6a357b7f);
		health.budgets[0]->AddRef();
		health.budgets[0]->SetDepartmentName(0x6a3ff01c, 0xca493a56);
		health.budgets[0]->SetMaxAllowedFundingPercentage(health.maximumFunding);
		health.budgets[0]->SetFundingPercentage(health.minimumFunding, 0);
	}
	if (!health.budgets[1])
	{
		health.budgets[1] = budgetSimulator->CreateDepartmentBudget(0xaa538cb3, 0x6a357b7f);
		health.budgets[1]->AddRef();
		health.budgets[1]->SetDepartmentName(0x6a3ff01c, 0xca538d98);
		health.budgets[1]->SetMaxAllowedFundingPercentage(health.maximumFunding);
		health.budgets[1]->SetFundingPercentage(DAT_00b0d440_006FEAD0, 0);
		health.budgets[1]->CreateLineItem(1, true);
		health.budgets[1]->GetLineItem(1)->SetDisplayFlag(1, false);
	}
	if (!education.budgets[0])
	{
		education.budgets[0] = budgetSimulator->CreateDepartmentBudget(0x09188f4c, 0x6a357b7f);
		education.budgets[0]->AddRef();
		education.budgets[0]->SetDepartmentName(0x6a3ff01c, 0x6a493a66);
		education.budgets[0]->SetMaxAllowedFundingPercentage(education.maximumFunding);
		education.budgets[0]->SetFundingPercentage(education.minimumFunding, 0);
	}
	if (!education.budgets[1])
	{
		education.budgets[1] = budgetSimulator->CreateDepartmentBudget(0x4a538cc6, 0x6a357b7f);
		education.budgets[1]->AddRef();
		education.budgets[1]->SetDepartmentName(0x6a3ff01c, 0x8a538dac);
		education.budgets[1]->SetMaxAllowedFundingPercentage(education.maximumFunding);
		education.budgets[1]->SetFundingPercentage(DAT_00b0d440_006FEAD0, 0);
		education.budgets[1]->CreateLineItem(1, true);
		education.budgets[1]->GetLineItem(1)->SetDisplayFlag(1, false);
	}

	int maxZ = populationGrids[0]->GetTractCountZ() - 1;
	int maxX = populationGrids[0]->GetTractCountX() - 1;
	tractIterator.area = SC4Rect<int32_t>(0, 0, maxX, maxZ);
	if (tractIterator.area.right < tractIterator.area.left)
		tractIterator.area.right = tractIterator.area.left;
	if (tractIterator.area.bottom < tractIterator.area.top)
		tractIterator.area.bottom = tractIterator.area.top;
	tractIterator.x = 0;
	tractIterator.z = 0;
	tractIterator.state = 0;
	if (IsOutside(tractIterator))
		tractIterator.state = 2;

	ReadTunablePopulationValues(populationValues);
	totalLifeExpectancy = 0;
	isInitialized = true;
	return true;
}
#pragma code_seg()
