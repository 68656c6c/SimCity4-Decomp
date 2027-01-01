#ifndef SC4_CSC4RESIDENTIALSIMULATOR_H
#define SC4_CSC4RESIDENTIALSIMULATOR_H

// cSC4ResidentialSimulator: the population, education and health of the city (0x3d0 bytes). Class name, bases, nested structs and functions are names of
// the Mac build unless marked; virtual functions: class table 0x00AB2C10 (64 slots), then 0x00AB2BFC (cIGZMessageTarget2) and 0x00AB2BE4
// (cIGZSerializable). Names of the fields are ours. They are shown by the constructor (0x00700510), Init() (0x006FEAD0), Shutdown() (0x006F97F0),
// Write() (0x006F8C40), Read() (0x007009A0) and the functions named beside them.
#include <list>
#include <vector>
#include <stddef.h>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4ResidentialSimulator.h"
#include "cISC4SimGrid.h"
#include "cRZRandom.h"
#include "cRZString.h"
#include "cSC4ResponseCurve.h"
#include "SC4Percentage.h"
#include "SC4Rect.h"
#include "SC4Point.h"

class cIGZMessageServer2;
class cISC4BudgetSimulator;
class cISC4BuildingDevelopmentSimulator;
class cISC4BuildingOccupant;
class cISC4City;
class cISC4Demand;
class cISC4DepartmentBudget;
class cISC4GrowthDeveloper;
class cISC4OccupantManager;
class cISCPropertyHolder;

// What a query window shows of one school or hospital, or of all (0x40 bytes). Name: Mac build. The fields are filled by 0x006F91C0 and 0x006F7E80 for
// one building and by 0x006FA070 for all; their names are ours.
struct cISC4ResidentialSimulator::tQueryData
{
	cRZString name;                 // +0x00
	uint32_t capacity;              // +0x14, students or patients
	uint32_t demand;                // +0x18
	uint32_t capacityUnits;         // +0x1c, teachers or doctors
	uint32_t demandUnits;           // +0x20
	uint32_t covered;               // +0x24, 0 when unknown
	SC4Percentage grade;            // +0x28
	SC4Percentage staffFunding;     // +0x2c, 100% where a school has no budget item
	int32_t staffExpenses;          // +0x30
	SC4Percentage equipmentFunding; // +0x34, 100% where the budget has no item
	int32_t equipmentExpenses;      // +0x38
	int32_t field_0x3c;
};

// Steps over the cells of a rectangle, row by row (0x20 bytes). Name: Mac build; fields: 0x0060CE90 and 0x0060C8D0, their names are ours.
class ScanningIterator
{
public:
	ScanningIterator();                                 // 0x0060CE90
	void Restart(int32_t startX, int32_t startZ);       // 0x0060C860, our name
	bool GetNext(int32_t &x, int32_t &z);               // 0x0060C8D0, our name

	char state;                                         // 0 before the first cell, 1 on a cell, 2 at the end
	int32_t x, z;                                       // +0x04
	int32_t step;                                       // +0x0c
	SC4Rect<int32_t> area;                              // +0x10, the first and the last column and row
};

class cSC4ResidentialSimulator : public cISC4ResidentialSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	// What the schools and the hospitals have each (0x60 bytes). The first eight fields come from the tunable values (0x006FBAB0).
	struct tDepartmentData
	{
		SC4Percentage defaultFunding;                   // +0x00
		SC4Percentage maximumFunding;                   // +0x04
		SC4Percentage strikeEfficiency;                 // +0x08, 0x006F8710
		int32_t strikeLength;                           // +0x0c, days
		SC4Percentage minimumStaffGrade;                // +0x10, ends a strike, 0x006FA280
		cSC4ResponseCurve staffEfficiency;              // +0x14, 0x006F8710
		cSC4ResponseCurve strikeChance;                 // +0x24, 0x006F9390
		cSC4ResponseCurve equipmentEfficiency;          // +0x34, 0x006F8710
		bool isOnStrike;                                // +0x44
		int32_t strikeStart;                            // +0x48, date
		cISC4DepartmentBudget *budgets[2];              // +0x4c
		SC4Percentage minimumFunding;                   // +0x54
		float field_0x58;
		uint32_t messageType;                           // +0x5c, 0x006F84C0
	};

	// What an ordinance does to the schools or the hospitals (0x34 bytes), 0x006FE0F0.
	struct tOrdinanceEffects
	{
		tOrdinanceEffects() {}
		tOrdinanceEffects(const tOrdinanceEffects &other);   // 0x006FB9F0

		float radiusFactor;                             // +0x00
		cSC4ResponseCurve distanceCurve;                // +0x04
		float strengthFactor;                           // +0x14
		float capacityFactor;                           // +0x18
		cSC4ResponseCurve ageCurve;                     // +0x1c
		std::list<uint32_t> affectedValues;             // +0x2c, the occupant needs one of them in its effect property; empty: all occupants (0x006F94F0). Our name
		float decayFactor;                              // +0x30, 0x006FC0C0
	};

	// Filled by ReadTunablePopulationValues() (0x006FC0C0), used by DoPopulationChange() (0x006FA450); 0x70 bytes.
	struct tPopulationTunableValues
	{
		float eqDecay;                                  // +0x00
		float hqDecay;                                  // +0x04
		int16_t newResidentAge[3];                      // +0x08, this and the other arrays by wealth
		uint8_t inheritedAge;                           // +0x0e
		SC4Percentage inheritedEQ;                      // +0x10
		SC4Percentage inheritedHQ;                      // +0x14
		float newResidentEQ[3];                         // +0x18
		float newResidentHQ[3];                         // +0x24
		float buzzardHQ;                                // +0x30, below it buzzards may appear
		float buzzardHeight;                            // +0x34
		float buzzardHeightJitter;                      // +0x38
		float buzzardChance;                            // +0x3c, percent
		cSC4ResponseCurve pollutionEffect[3];           // +0x40
	};

	cSC4ResidentialSimulator();                         // 0x00700510

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006F6E60
	virtual uint32_t AddRef();                          // 0x004F7BA0
	virtual uint32_t Release();                         // 0x006F7DD0
	// cISC4ResidentialSimulator
	virtual bool Init();                                // 0x006FEAD0
	virtual bool Shutdown();                            // 0x006F97F0
	virtual cISC4SimGrid<uint8_t> *GetProximityMap(int32_t wealth);   // 0x006F6F90
	virtual bool SchoolIsOnStrike();                    // 0x006F6F10
	virtual bool HealthIsOnStrike();                    // 0x006F6F20
	virtual bool EndSchoolStrike();                     // 0x006F9470
	virtual bool EndHealthStrike();                     // 0x006F94B0
	virtual SC4Percentage ChanceOfSchoolStrike();       // 0x006F9670
	virtual SC4Percentage ChanceOfHealthStrike();       // 0x006F9730
	virtual SC4Percentage GetSchoolSystemRating();      // 0x006F9F20
	virtual SC4Percentage GetHealthSystemRating();      // 0x006F9DD0
	virtual int32_t GetSchoolSystemTotals(tQueryData &data, const std::vector<uint32_t> &requiredOccupantGroups);     // 0x006FA240
	virtual int32_t GetHospitalSystemTotals(tQueryData &data, const std::vector<uint32_t> &requiredOccupantGroups);   // 0x006FA260
	virtual int32_t GetPopulation();                    // 0x006F6F70
	virtual int32_t GetTotalCityEducationUpkeepCost();  // 0x004E13E0
	virtual int32_t GetTotalCityHealthUpkeepCost();     // 0x004E13E0
	virtual void SetOccupantFundingPercentages(cISC4Occupant *occupant, const SC4Percentage &staffFunding, const SC4Percentage &equipmentFunding, bool isSchool);   // 0x006F8290
	virtual void GetOccupantFundingPercentages(cISC4Occupant *occupant, SC4Percentage &staffFunding, SC4Percentage &equipmentFunding, bool isSchool);   // 0x006F84B0
	virtual void GetAverageEQGrid(cISC4SimGrid<float> *&grid, float *minimum, float *maximum);   // 0x006FCF30
	virtual void GetAverageHQGrid(cISC4SimGrid<float> *&grid, float *minimum, float *maximum);   // 0x006FCFD0
	virtual void GetEQGrids(cISC4SimGrid<float> *&lowWealth, cISC4SimGrid<float> *&mediumWealth, cISC4SimGrid<float> *&highWealth);   // 0x006F72C0
	virtual void GetHQGrids(cISC4SimGrid<float> *&lowWealth, cISC4SimGrid<float> *&mediumWealth, cISC4SimGrid<float> *&highWealth);   // 0x006F7300
	virtual void GetPopulationGrids(cISC4SimGrid<uint16_t> *&lowWealth, cISC4SimGrid<uint16_t> *&mediumWealth, cISC4SimGrid<uint16_t> *&highWealth);   // 0x006F7340
	virtual bool GetSchoolQueryData(cISC4Occupant *occupant, void *queryData);     // 0x006F91C0
	virtual bool GetHospitalQueryData(cISC4Occupant *occupant, void *queryData);   // 0x006F7E80
	virtual void EstimateCurrentOccupantCapacity(cISC4Occupant *occupant, uint32_t &capacity, uint32_t &units);   // 0x006FD510
	virtual uint8_t GetCellLifeExpectancy(uint32_t cellX, uint32_t cellZ);          // 0x006FC570
	virtual SC4Percentage GetCellWorkforcePercent(uint32_t cellX, uint32_t cellZ);  // 0x006FC6E0
	virtual SC4Percentage GetGlobalWorkforcePercent();  // 0x006FC860
	virtual float GetGlobalEQ();                        // 0x006F7720
	virtual float GetGlobalHQ();                        // 0x006F7870
	virtual uint8_t GetGlobalLE();                      // 0x006FC9E0
	virtual float GetCellEQ(uint32_t cellX, uint32_t cellZ);   // 0x006F79C0
	virtual float GetCellHQ(uint32_t cellX, uint32_t cellZ);   // 0x006F7A10
	virtual float GetCellEQByWealth(uint32_t cellX, uint32_t cellZ, int32_t wealth);   // 0x006F7A60
	virtual float GetCellHQByWealth(uint32_t cellX, uint32_t cellZ, int32_t wealth);   // 0x006F7AB0
	virtual cISC4SimGrid<float> *GetSchoolAverageGradeMap();     // 0x00809240
	virtual cISC4SimGrid<float> *GetHospitalAverageGradeMap();   // 0x00407AC0
	virtual cISC4SimGrid<uint8_t> *GetAverageAgeMap();  // 0x006AAEB0
	virtual uint8_t GetAverageNewAgeByWealth(int32_t wealth);   // 0x006F88B0
	virtual bool GetEQMinAndMaxCellCoords(uint32_t &minCellX, uint32_t &minCellZ, uint32_t &maxCellX, uint32_t &maxCellZ, float &minimum, float &maximum);   // 0x006F7380
	virtual bool GetHQMinAndMaxCellCoords(uint32_t &minCellX, uint32_t &minCellZ, uint32_t &maxCellX, uint32_t &maxCellZ, float &minimum, float &maximum);   // 0x006F7550
	virtual bool GetOccupantCoverage(cISC4Occupant *occupant, const SC4Percentage &grade, float &distance, float &radius);   // 0x006FD260
	virtual int32_t GetSchoolBuildingCount();           // 0x006F9590
	virtual void GetSchoolBuildings(tOccupantList &buildings, std::vector<uint32_t> *requiredOccupantGroups = 0);     // 0x006FADE0
	virtual int32_t GetHospitalBuildingCount();         // 0x006F9600
	virtual void GetHospitalBuildings(tOccupantList &buildings, std::vector<uint32_t> *requiredOccupantGroups = 0);   // 0x006FAE50
	virtual int32_t GetMaxEQ();                         // 0x006FEA40
	virtual int32_t GetMaxHQ();                         // 0x006FEA40
	virtual bool GetGlobalAutoBudgetForSchools();       // 0x006FEA50
	virtual void SetGlobalAutoBudgetForSchools(bool enable);     // 0x006FEA60
	virtual bool GetGlobalAutoBudgetForHospitals();     // 0x006FEA70
	virtual void SetGlobalAutoBudgetForHospitals(bool enable);   // 0x006FEA80
	virtual bool GetAutoBudget(cISC4Occupant *occupant) const;   // 0x006F7D70
	virtual void SetAutoBudget(cISC4Occupant *occupant, bool enable);   // 0x006F7DA0
	virtual bool EstimateIdealFunding(cISC4Occupant *occupant, SC4Percentage &funding);   // 0x006FD680
	virtual void ToggleTractTracking(int32_t, int32_t); // 0x006F7DC0
	// Its own, from slot 60; what slots 62 and 63 are for is not known.
	virtual ~cSC4ResidentialSimulator();                // 0x00700330, calls 0x006FE840
	virtual void GetOtherBuildings(tOccupantList &buildings);   // 0x006FAEC0, our name
	virtual void vfn_0xf8();                            // 0x00407990
	virtual void vfn_0xfc(int32_t, int32_t);            // 0x006F7DC0
	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);      // 0x00700350
	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);            // 0x006F8C40
	virtual bool Read(cIGZIStream &stream);             // 0x007009A0
	virtual uint32_t GetGZCLSID();                      // 0x006F6E50

	void ResetPopulationCounts();                       // 0x006F6EE0, our name
	bool IsBuildingOnStrike(cISC4Occupant *occupant);   // 0x006F6F30, our name
	float GetTractQuotient(cISC4SimGrid<float> **values, cISC4SimGrid<uint16_t> **populations, uint32_t tractX, uint32_t tractZ);   // 0x006F6FC0
	void AverageGrids(cISC4SimGrid<float> **values, cISC4SimGrid<uint16_t> **populations, cISC4SimGrid<float> *average, float *minimum, float *maximum);   // 0x006F70E0
	bool WriteDepartmentData(cIGZOStream &stream, const tDepartmentData &data) const;   // 0x006F7B00
	bool ReadDepartmentData(cIGZIStream &stream, tDepartmentData &data, uint16_t version);   // 0x006F7BA0
	void RecordHistoryData(uint32_t historyID, uint32_t value); // 0x006F7D00
	void GetCoveredTractList(cISC4Occupant *occupant, float radius, float tractWidth, uint32_t tractCountX, uint32_t tractCountZ, std::list<SC4Point<uint32_t> > &tracts);   // 0x006F7E00
	uint8_t GetPollutionTractValue(int32_t pollutionType, uint32_t cellX, uint32_t cellZ, uint32_t tractSize);   // 0x006F7FF0, does not use this
	void PostPopulationChange();                        // 0x006F8070
	bool BeginStrike(tDepartmentData &data, cISC4Occupant *occupant);   // 0x006F84C0
	bool EndStrike(tDepartmentData &data, uint32_t days);   // 0x006F8570
	SC4Percentage GetBaseStaffEfficiency(cISC4Occupant *occupant, bool isSchool);   // 0x006F85F0
	void GetOccupantEfficiencyRatings(cISC4Occupant *occupant, SC4Percentage &staffEfficiency, SC4Percentage &equipmentEfficiency, bool isSchool, bool ignoreStrike);   // 0x006F8710
	int32_t GetPopulationServed(cISC4Occupant *occupant, float radius, uint32_t capacity, cSC4ResponseCurve &ageCurve, cSC4ResponseCurve &wealthCurve,
		cSC4ResponseCurve &distanceCurve, std::list<tOrdinanceEffects> &effects, cISC4SimGrid<uint8_t> *coverage, uint32_t tractCount,
		std::list<SC4Point<uint32_t> > &tracts, cISC4SimGrid<float> *grades);   // 0x006F8F60
	void GetOrdinanceModifiers(cISC4Occupant *occupant, std::list<tOrdinanceEffects> &effects, float &radius, float &capacity, float &strength);   // 0x006F9340, our name
	SC4Percentage GetChanceOfStrike(tDepartmentData &data, const tOccupantList &buildings, uint32_t gradeProperty, uint32_t occupantGroup);   // 0x006F9390
	void GetBuildings(tOccupantList &source, tOccupantList &result, std::vector<uint32_t> *requiredOccupantGroups);   // 0x006FACE0
	bool DoesOrdinanceAffectOccupant(cISC4Occupant *occupant, const tOrdinanceEffects &effects, uint32_t effectProperty);   // 0x006F94F0
	void MarkBuildingCoverage(std::vector<cISC4SimGrid<uint8_t> *> &maps, int32_t mapIndex, cISC4Occupant *occupant, uint32_t radiusProperty, float radiusFactor,
		uint32_t strengthProperty, uint32_t divisor, int32_t &newlyCovered);   // 0x006F9BF0
	int32_t GetSystemTotals(std::vector<tOccupantList> &buildings, tQueryData &data, bool isSchool, const std::vector<uint32_t> &requiredOccupantGroups);   // 0x006FA070
	bool UpdateStrikingState(cISC4Occupant *occupant, tDepartmentData &data, uint32_t staffGradeProperty, uint32_t gradeProperty);   // 0x006FA280
	void DoPopulationChange(const tPopulationTunableValues &values, int32_t tractX, int32_t tractZ);   // 0x006FA450
	void DoMonthlyStrikeCheck(tDepartmentData &data, const std::vector<tOccupantList> &buildings, uint32_t staffGradeProperty, uint32_t gradeProperty, uint32_t occupantGroup);   // 0x006FAFF0
	void DoBuildingChanged(cISC4BuildingOccupant *building, bool added);   // 0x006FB120
	void ReadSimulatorTunableValues();                  // 0x006FBAB0
	void ReadTunablePopulationValues(tPopulationTunableValues &values);   // 0x006FC0C0
	void GetPropertyHolderCurveData(cISCPropertyHolder *holder, cSC4ResponseCurve &ageCurve, cSC4ResponseCurve &wealthCurve, cSC4ResponseCurve &distanceCurve, bool isSchool);   // 0x006FC400
	void GetOrdinanceCurveListsForOccupant(cISC4Occupant *occupant, uint32_t effectProperty, std::list<tOrdinanceEffects> &effects, std::list<cSC4ResponseCurve> &distanceCurves,
		std::list<cSC4ResponseCurve> &ageCurves);     // 0x006FCD70
	void GetOrdinanceEffectListForOccupant(cISC4Occupant *occupant, uint32_t effectProperty, std::list<tOrdinanceEffects> &source, std::list<tOrdinanceEffects> &result);   // 0x006FD070
	void UpdateCoverageMap(std::vector<cISC4SimGrid<uint8_t> *> &maps, int32_t mapIndex, tOccupantList &buildings, std::list<tOrdinanceEffects> &effects, bool isSchool);   // 0x006FD0F0
	void ComputeOccupantGrade(cISC4Occupant *occupant, cISC4SimGrid<uint8_t> *coverage, uint32_t tractCount, cISC4SimGrid<float> *grades, cISC4SimGrid<float> **quotients,
		float maximum, bool isSchool, float &total);   // 0x006FD970
	void GetOrdinanceEffects(std::list<tOrdinanceEffects> &hospitalResult, std::list<tOrdinanceEffects> &schoolResult);   // 0x006FE0F0
	bool DoDailySimulation(uint32_t milliseconds);      // 0x006FF520

	bool isInitialized;                                 // +0x0c
	bool isCityReady;                                   // +0x0d, set when the grids have their size
	int32_t refCount;                                   // +0x10
	cIGZMessageServer2 *messageServer;                  // +0x14
	cISC4City *city;                                    // +0x18
	cISC4OccupantManager *occupantManager;              // +0x1c
	cISC4BuildingDevelopmentSimulator *buildingDevelopmentSimulator;   // +0x20
	cISC4Demand *demand;                                // +0x24
	cISC4GrowthDeveloper *developers[3];                // +0x28, this and the other arrays of three by wealth
	int32_t proximityTractSize;                         // +0x34
	cISC4SimGrid<uint8_t> *proximityMaps[3];            // +0x38
	int32_t populationTractSize;                        // +0x44
	cISC4SimGrid<uint16_t> *populationGrids[3];         // +0x48
	cISC4SimGrid<uint8_t> *averageAgeMap;               // +0x54
	std::vector<cISC4SimGrid<uint8_t> *> schoolCoverage;     // +0x58, one per kind of school (7)
	std::vector<cISC4SimGrid<uint8_t> *> hospitalCoverage;   // +0x64, one per kind of hospital (3)
	cISC4SimGrid<float> *schoolGrades;                  // +0x70
	cISC4SimGrid<float> *hospitalGrades;                // +0x74
	int32_t quotientTractSize;                          // +0x78
	cISC4SimGrid<float> *eqGrids[3];                    // +0x7c
	cISC4SimGrid<float> *hqGrids[3];                    // +0x88
	int32_t updateState;                                // +0x94, 0x006FF520
	float field_0x98;
	float field_0x9c;
	bool buildingsChanged;                              // +0xa0
	int32_t population;                                 // +0xa4
	int32_t newPopulation;                              // +0xa8, added up by DoPopulationChange()
	int32_t schoolCoveredPopulation;                    // +0xac, 0x006F9BF0
	int32_t hospitalCoveredPopulation;                  // +0xb0
	char pad_0xb4[4];
	cRZRandom random;                                   // +0xb8
	cISC4BudgetSimulator *budgetSimulator;              // +0xd0
	tDepartmentData health;                             // +0xd4
	tDepartmentData education;                          // +0x134
	std::list<tOrdinanceEffects> hospitalEffects;       // +0x194
	std::list<tOrdinanceEffects> schoolEffects;         // +0x198
	tOccupantList newSchools;                           // +0x19c, not yet in the lists below
	tOccupantList newHospitals;                         // +0x1a0
	tOccupantList newOtherBuildings;                    // +0x1a4
	std::vector<tOccupantList> schools;                 // +0x1a8, one list per kind
	std::vector<tOccupantList> hospitals;               // +0x1b4
	tOccupantList otherBuildings;                       // +0x1c0
	uint32_t populationByAge[20];                       // +0x1c4
	uint32_t educationByAge[20];                        // +0x214, sum of the EQ
	cSC4ResponseCurve curves[9];                        // +0x264
	uint32_t studentsPerTeacher;                        // +0x2f4
	uint32_t patientsPerDoctor;                         // +0x2f8
	std::vector<uint32_t> schoolTractCounts;            // +0x2fc, by kind
	std::vector<uint32_t> hospitalTractCounts;          // +0x308
	float schoolTotal;                                  // +0x314, of ComputeOccupantGrade()
	float hospitalTotal;                                // +0x318
	float field_0x31c;
	float field_0x320;
	float radiusScale;                                  // +0x324, 0x006FD970
	ScanningIterator tractIterator;                     // +0x328
	int64_t totalLifeExpectancy;                        // +0x348
	tPopulationTunableValues populationValues;          // +0x350
	bool areTunableValuesRead;                          // +0x3c0
	cISC4SimGrid<uint8_t> *workGrid;                    // +0x3c4
	bool globalAutoBudgetForSchools;                    // +0x3c8
	bool globalAutoBudgetForHospitals;                  // +0x3c9
};

typedef char cSC4ResidentialSimulator_department_size[sizeof(cSC4ResidentialSimulator::tDepartmentData) == 0x60 ? 1 : -1];
typedef char cSC4ResidentialSimulator_effects_size[sizeof(cSC4ResidentialSimulator::tOrdinanceEffects) == 0x34 ? 1 : -1];
typedef char cSC4ResidentialSimulator_values_size[sizeof(cSC4ResidentialSimulator::tPopulationTunableValues) == 0x70 ? 1 : -1];
typedef char cSC4ResidentialSimulator_size[sizeof(cSC4ResidentialSimulator) == 0x3d0 ? 1 : -1];
typedef char cSC4ResidentialSimulator_offsets[
	offsetof(cSC4ResidentialSimulator, budgetSimulator) == 0xd0 && offsetof(cSC4ResidentialSimulator, schools) == 0x1a8 &&
	offsetof(cSC4ResidentialSimulator, curves) == 0x264 && offsetof(cSC4ResidentialSimulator, tractIterator) == 0x328 &&
	offsetof(cSC4ResidentialSimulator, globalAutoBudgetForHospitals) == 0x3c9 ? 1 : -1];

#endif
