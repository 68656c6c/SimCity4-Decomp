#ifndef SC4_CISC4RESIDENTIALSIMULATOR_H
#define SC4_CISC4RESIDENTIALSIMULATOR_H
// cISC4ResidentialSimulator: 60 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 14, 15, 19 to 25, 28, 29, 34, 42, 47, 49, 53, 55, 57 is not the one of gzcom-dll: the program returns something else, or nothing.
#include <list>
#include <vector>
#include "SC4Percentage.h"
#include "gzcom.h"

class cISC4Occupant;
template <class T> class cGZAllocatorServiceSTLAllocator;
template <class T> class cISC4SimGrid;

class cISC4ResidentialSimulator : public cIGZUnknown
{
public:
	struct tQueryData;   // Mac name, in cSC4ResidentialSimulator.h
	typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > tOccupantList;   // our name

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4SimGrid<uint8_t> *GetProximityMap(int32_t eWealthType) = 0;
	virtual bool SchoolIsOnStrike() = 0;
	virtual bool HealthIsOnStrike() = 0;
	virtual bool EndSchoolStrike() = 0;
	virtual bool EndHealthStrike() = 0;
	virtual SC4Percentage ChanceOfSchoolStrike() = 0;   // slot 10
	virtual SC4Percentage ChanceOfHealthStrike() = 0;
	virtual SC4Percentage GetSchoolSystemRating() = 0;
	virtual SC4Percentage GetHealthSystemRating() = 0;
	virtual int32_t GetSchoolSystemTotals(tQueryData &data, const std::vector<uint32_t> &requiredOccupantGroups) = 0;
	virtual int32_t GetHospitalSystemTotals(tQueryData &data, const std::vector<uint32_t> &requiredOccupantGroups) = 0;
	virtual int32_t GetPopulation() = 0;
	virtual int32_t GetTotalCityEducationUpkeepCost() = 0;
	virtual int32_t GetTotalCityHealthUpkeepCost() = 0;
	virtual void SetOccupantFundingPercentages(cISC4Occupant *pOccupant, const SC4Percentage &staffFunding, const SC4Percentage &equipmentFunding, bool isSchool) = 0;
	virtual void GetOccupantFundingPercentages(cISC4Occupant *pOccupant, SC4Percentage &staffFunding, SC4Percentage &equipmentFunding, bool isSchool) = 0;   // slot 20
	virtual void GetAverageEQGrid(cISC4SimGrid<float> *&pGrid, float *fMin, float *fMax) = 0;
	virtual void GetAverageHQGrid(cISC4SimGrid<float> *&pGrid, float *fMin, float *fMax) = 0;
	virtual void GetEQGrids(cISC4SimGrid<float> *&lowWealth, cISC4SimGrid<float> *&mediumWealth, cISC4SimGrid<float> *&highWealth) = 0;
	virtual void GetHQGrids(cISC4SimGrid<float> *&lowWealth, cISC4SimGrid<float> *&mediumWealth, cISC4SimGrid<float> *&highWealth) = 0;
	virtual void GetPopulationGrids(cISC4SimGrid<uint16_t> *&lowWealth, cISC4SimGrid<uint16_t> *&mediumWealth, cISC4SimGrid<uint16_t> *&highWealth) = 0;
	// pData: a tQueryData; the Mac build takes a reference. It stays void * while 0x00518DC0 describes the data itself.
	virtual bool GetSchoolQueryData(cISC4Occupant *pOccupant, void *pData) = 0;
	virtual bool GetHospitalQueryData(cISC4Occupant *pOccupant, void *pData) = 0;
	virtual void EstimateCurrentOccupantCapacity(cISC4Occupant *pOccupant, uint32_t &capacity, uint32_t &units) = 0;
	virtual uint8_t GetCellLifeExpectancy(uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual SC4Percentage GetCellWorkforcePercent (uint32_t dwCellX, uint32_t dwCellZ) = 0;   // slot 30
	virtual SC4Percentage GetGlobalWorkforcePercent() = 0;
	virtual float GetGlobalEQ() = 0;
	virtual float GetGlobalHQ() = 0;
	virtual uint8_t GetGlobalLE() = 0;
	virtual float GetCellEQ(uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual float GetCellHQ(uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual float GetCellEQByWealth(uint32_t dwCellX, uint32_t dwCellZ, int32_t eWealthType) = 0;
	virtual float GetCellHQByWealth(uint32_t dwCellX, uint32_t dwCellZ, int32_t eWealthType) = 0;
	virtual cISC4SimGrid<float> *GetSchoolAverageGradeMap() = 0;
	virtual cISC4SimGrid<float> *GetHospitalAverageGradeMap() = 0;   // slot 40
	virtual cISC4SimGrid<uint8_t> *GetAverageAgeMap() = 0;
	virtual uint8_t GetAverageNewAgeByWealth(int32_t eWealthType) = 0;
	virtual bool GetEQMinAndMaxCellCoords(uint32_t &dwMinCellX, uint32_t &dwMinCellZ, uint32_t &dwMaxCellX, uint32_t &dwMaxCellZ, float &fMin, float &fMax) = 0;
	virtual bool GetHQMinAndMaxCellCoords(uint32_t &dwMinCellX, uint32_t &dwMinCellZ, uint32_t &dwMaxCellX, uint32_t &dwMaxCellZ, float &fMin, float &fMax) = 0;
	virtual bool GetOccupantCoverage(cISC4Occupant *pOccupant, const SC4Percentage &sEffectiveness, float &fRangeX, float &fRangeZ) = 0;
	virtual int32_t GetSchoolBuildingCount() = 0;
	virtual void GetSchoolBuildings(tOccupantList &buildings, std::vector<uint32_t> *requiredOccupantGroups = 0) = 0;
	virtual int32_t GetHospitalBuildingCount() = 0;
	virtual void GetHospitalBuildings(tOccupantList &buildings, std::vector<uint32_t> *requiredOccupantGroups = 0) = 0;
	virtual int32_t GetMaxEQ() = 0;   // slot 50
	virtual int32_t GetMaxHQ() = 0;
	virtual bool GetGlobalAutoBudgetForSchools() = 0;
	virtual void SetGlobalAutoBudgetForSchools(bool bEnable) = 0;
	virtual bool GetGlobalAutoBudgetForHospitals() = 0;
	virtual void SetGlobalAutoBudgetForHospitals(bool bEnable) = 0;
	virtual bool GetAutoBudget(cISC4Occupant *pOccupant) const = 0;
	virtual void SetAutoBudget(cISC4Occupant *pOccupant, bool bEnable) = 0;
	virtual bool EstimateIdealFunding(cISC4Occupant *pOccupant, SC4Percentage &sFunding) = 0;
	virtual void ToggleTractTracking(int32_t nUnknown1, int32_t nUnknown2) = 0;
};

#endif
