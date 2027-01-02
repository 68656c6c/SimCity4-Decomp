#ifndef SC4_CSC4POWERSIMULATOR_H
#define SC4_CSC4POWERSIMULATOR_H
// cSC4PowerSimulator (0x3c8 bytes, 0x006F00D0). The class name and its bases are from the Mac builds, which also give the names of the functions, and
// the interface numbers that QueryInterface() answers. Order of the virtual functions: class tables 0x00AB28B8 (52 slots), 0x00AB28A4
// (cIGZMessageTarget2) and 0x00AB288C (cIGZSerializable). Names of the fields are ours. They are shown by the constructor (0x006EF7B0), Read()
// (0x006F0880) and the functions named beside them. "Shared": other classes have the same address in their tables.
#include <list>
#include <stddef.h>
#include <vector>
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4City.h"
#include "cISC4PowerSimulator.h"
#include "cRZRandom.h"
#include "cRZString.h"
#include "cSC4ResponseCurve.h"
#include "SC4Percentage.h"
#include "SC4Rect.h"

class cISC4BudgetSimulator;
class cISC4Demolition;
class cISC4DepartmentBudget;
class cISC4NeighborConnection;
class cISC4NeighborsSimulator;
class cISC4OccupantManager;
struct cISC4PowerPoleOccupant;
class cISC4RegionalCity;
class cISC4ZoneManager;

class cSC4PowerSimulator : public cISC4PowerSimulator, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	// The name is the game's (Mac symbols), the names of the fields are ours.
	struct PowerPlantNode
	{
		int32_t state;   // 0: not reached yet, 1: in the grid that UpdatePowerGrid() works on, 2: done
		cISC4Occupant *plant;
	};

	cSC4PowerSimulator();   // 0x006EF7B0

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006EABC0
	virtual uint32_t AddRef();   // 0x004F7BA0, shared
	virtual uint32_t Release();   // 0x006EB190

	// cISC4PowerSimulator
	virtual bool Init();   // 0x006F03B0
	virtual bool Shutdown();   // 0x006F0110
	virtual void PositionToCell(float x, float z, int32_t &cellX, int32_t &cellZ);   // 0x006EAC40
	virtual void CellToPosition(int32_t cellX, int32_t cellZ, float &x, float &z);   // 0x006EAC90
	virtual void CellToStandardCityCell(int32_t cellX, int32_t cellZ, int32_t &cityCellX, int32_t &cityCellZ) const;   // 0x006EACD0
	virtual void StandardCityCellToCell(int32_t cityCellX, int32_t cityCellZ, int32_t &cellX, int32_t &cellZ) const;   // 0x006EACD0
	virtual uint32_t GetAnnualConsumption();   // 0x006EACF0
	virtual uint32_t GetAnnualConsumptionByPowerType(int32_t powerType);   // 0x006EAD30
	virtual int32_t GetMonthlyRequirement();   // 0x00407AC0, shared
	virtual int32_t GetMonthlyProduction();   // 0x0081F910, shared
	virtual int32_t GetMonthlyImport();   // 0x0040D390, shared
	virtual int32_t GetMonthlyExport();   // 0x006A0050, shared
	virtual int32_t GetMonthlyDemand();   // 0x00477110, shared
	virtual int32_t GetMonthlyConsumption();   // 0x006AAEB0, shared, slot 17
	virtual int32_t GetMonthlyConsumption(int32_t x, int32_t z);   // 0x006EBA10, slot 16
	virtual void GetMonthlyConsumptionMapPtr(std::vector<std::vector<int16_t> > *&vector);   // 0x006EAD40
	virtual bool GetSupplyValue(int32_t x, int32_t z);   // 0x006EAD50, jumps to IsPowered()
	virtual void GetSupplyValueMapPtr(cISC4SimGrid<uint8_t> *&grid);   // 0x006EAD60
	virtual int32_t GetUnpoweredConsumerCount();   // 0x00809240, shared
	virtual int32_t GetPoweredConsumerCount();   // 0x00698CE0, shared
	virtual int32_t GetPowerPlantCount();   // 0x006EF9F0, slot 24
	virtual int32_t GetPowerPlantCount(int32_t powerType);   // 0x006EFA00, slot 23
	virtual void GetPowerPlants(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list);   // 0x006ED120
	virtual uint32_t GetPowerPoleCount();   // 0x006EFA10
	virtual int32_t GetOverworkedPowerPlantCount();   // 0x006EFA20
	virtual int32_t GetAgedPowerPlantCount();   // 0x006EFA30
	virtual int32_t GetDistressedPowerPlantCount();   // 0x006EFA40
	virtual void FindPowerPlants(cISC4Occupant **weakest, SC4Percentage &weakestFunding, cISC4Occupant **mostWorn, int32_t &mostWornPercent);   // 0x006EBA30
	virtual bool IsOccupantPowered(cISC4Occupant *occupant);   // 0x006EB3D0
	virtual bool GetOccupantPowerConsumed(cISC4Occupant *occupant, uint32_t &powerConsumed);   // 0x006EB0D0
	virtual bool GetOccupantPowerProduced(cISC4Occupant *occupant, uint32_t &powerProduced, uint32_t &powerUsed);   // 0x006EB420
	virtual void GetOccupantMaxPowerProduced(cISC4Occupant *occupant, uint32_t &maxPowerProduced);   // 0x006EB110
	virtual cISC4SimGrid<uint8_t> *GetPoweredGrid() const;   // 0x006EFA50, shared, slot 36
	virtual cISC4SimGrid<uint8_t> *GetPoweredGrid();   // 0x006EFA50, shared, slot 35
	virtual bool IsPowered(int32_t x, int32_t z) const;   // 0x006EB070
	virtual bool IsWired(int32_t x, int32_t z) const;   // 0x006EB0A0
	virtual bool IsOnStrike();   // 0x00648EF0, shared
	virtual SC4Percentage GetChanceOfStrike();   // 0x006EB130
	virtual bool BeginStrike();   // 0x00648EF0, shared
	virtual bool EndStrike();   // 0x00648EF0, shared
	virtual int32_t GetStrikeStartDate();   // 0x006EB140
	virtual int32_t GetStrikeLength();   // 0x006EB150
	virtual SC4Percentage GetCurrentPlantEfficiencyPercent(cISC4Occupant *occupant);   // 0x006EB5F0
	virtual SC4Percentage GetCurrentPlantConditionPercent(cISC4Occupant *occupant);   // 0x006EC820
	virtual SC4Percentage *GetStrikeEfficiencyPercent();   // 0x006EFA60
	virtual SC4Percentage *GetFundingPercent();   // 0x006EB180
	virtual bool GetMonthlyPowerGenerationCost(cISC4Occupant *occupant, int64_t &cost);   // 0x006EB2F0
	virtual bool GetPowerPlantFundingPercentage(cISC4Occupant *occupant, SC4Percentage &fundingPercentage);   // 0x006EB520
	virtual bool SetPowerPlantFundingPercentage(cISC4Occupant *occupant, const SC4Percentage &fundingPercentage);   // 0x006EB580

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x006EFB70

	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x006EB6A0
	virtual bool Read(cIGZIStream &stream);   // 0x006F0880
	virtual uint32_t GetGZCLSID();   // 0x006EABB0

	void GetNeighborhoodOfPoint(int32_t x, int32_t z, SC4Rect<int32_t> &cells) const;   // 0x006EAD70
	void ExpandRectToIncludeNeighborhood(SC4Rect<int32_t> &cells) const;   // 0x006EAE20
	void InitMarkAndWireBits();   // 0x006EAED0
	void SetWireBits(const SC4Rect<int32_t> &cells);   // 0x006EAFD0
	void ResetWireBits(const SC4Rect<int32_t> &cells);   // 0x006EB020
	uint32_t GetCurrentPowerProduced(cISC4Occupant *plant);   // 0x006EB1C0
	void AddChangedCells(const SC4Rect<int32_t> &cells);   // 0x006EB230, the name is ours
	void get_connection_cell(const cISC4NeighborConnection *connection, int32_t &cellX, int32_t &cellZ);   // 0x006EB280
	bool CellChanged(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom);   // 0x006EB350
	bool RecomputeInfrastructureCosts();   // 0x006EB490
	void MarkPowerPlantsAsVisited(uint32_t used, uint32_t capacity);   // 0x006EBC10
	void UpdatePoweredLots();   // 0x006EBD00
	void DoOccupantRemoved(cISC4Occupant *occupant);   // 0x006EBF60
	void ApplyPoleFunding(const SC4Percentage &funding);   // 0x006EC3F0
	void DoMonthlySimulation();   // 0x006EC570
	void AgePowerPlant(cISC4Occupant *plant);   // 0x006EC8F0
	void DoOccupantInserted(cISC4Occupant *occupant);   // 0x006ECC50
	void ReadSimulatorTunableValues();   // 0x006ED1C0
	void UpdateWireBits(const SC4Rect<int32_t> &cells, cISC4Occupant *ignoredOccupant);   // 0x006ED6E0
	bool IsNeighborConnectedToCurrentGrid(cISC4RegionalCity *neighbor, bool setVisited, bool setPowered);   // 0x006EDB40
	void DoTerrainHeightsChanged(int32_t *firstCell, int32_t *lastCell);   // 0x006EDDA0
	void UpdatePowerGrid(uint32_t x, uint32_t z);   // 0x006EE110
	void DoIdle(uint32_t);   // 0x006EE960

protected:
	virtual ~cSC4PowerSimulator();   // 0x006F00F0

private:
	struct CheckLayout;

	// Expanded in 0x006EDB40 and 0x006EE110. The name is ours.
	bool IsCellInCurrentGrid(int32_t x, int32_t z) const
	{
		int32_t index = (city->CellCountX() / 32) * z + ((uint32_t)x >> 5);
		return (currentGridBits[index] & (1 << (x & 31))) != 0;
	}

	bool isActive;                                        // +0x0c, Init() to Shutdown()
	bool isInitialized;                                   // +0x0d
	int32_t refCount;                                     // +0x10
	bool areConnectionsReady;                             // +0x14, DoMessage()
	cISC4City *city;                                      // +0x18
	cISC4BudgetSimulator *budgetSimulator;                // +0x1c
	cISC4DepartmentBudget *departmentBudget;              // +0x20
	uint32_t unknown_0x24;                                // +0x24
	cISC4OccupantManager *occupantManager;                // +0x28
	cISC4ZoneManager *zoneManager;                        // +0x2c
	cISC4NeighborsSimulator *neighborsSimulator;          // +0x30
	cISC4Demolition *demolition;                          // +0x34
	int32_t currentMonth;                                 // +0x38, 0 to 11
	int32_t currentProduction;                            // +0x3c, added up by UpdatePowerGrid(), as the next four
	int32_t currentConsumption;                           // +0x40
	int32_t currentImport;                                // +0x44
	int32_t currentExport;                                // +0x48
	int32_t currentDemand;                                // +0x4c
	int32_t monthlyProduction;                            // +0x50, copies of the five fields before, made by DoIdle()
	int32_t monthlyConsumption;                           // +0x54
	int32_t monthlyImport;                                // +0x58
	int32_t monthlyExport;                                // +0x5c
	int32_t monthlyDemand;                                // +0x60
	SC4Percentage reserve;                                // +0x64, share of the production that is not used, DoIdle(); whole percent in old savegames, Read()
	int32_t consumerCount;                                // +0x68
	int32_t poweredConsumerCount;                         // +0x6c
	int32_t unpoweredConsumerCount;                       // +0x70
	int32_t monthlyRequirement;                           // +0x74, what all buildings consume
	int64_t infrastructureCost;                           // +0x78, of the power poles
	cISC4SimGrid<uint8_t> *poweredGrid;                   // +0x80: 0 no wire, 1 wire without power, 2 with power, UpdateWireBits()
	std::vector<std::vector<int16_t> > consumptionMap;    // +0x84
	int32_t monthlyConsumptionByPowerType[12][10];        // +0x90
	int32_t annualConsumption[10];                        // +0x270, by power type, sums of the months
	std::list<PowerPlantNode> powerPlants;                // +0x298, its push_back() is 0x006EC530
	std::vector<cISC4PowerPoleOccupant *> powerPoles;     // +0x29c, its push_back() is 0x007EBD30
	uint32_t unknown_0x2a8;                               // +0x2a8
	SC4Percentage consumptionFactor;                      // +0x2ac, from the ordinances
	uint32_t wireRadius;                                  // +0x2b0, tunable
	float unknown_0x2b4;                                  // +0x2b4, tunable
	uint32_t powerPoleCount;                              // +0x2b8
	uint32_t distressedPoleCount;                         // +0x2bc
	float poleDistress;                                   // +0x2c0, ApplyPoleFunding()
	uint32_t *currentGridBits;                            // +0x2c4, one bit for each cell; the cells of the grid that UpdatePowerGrid() works on
	uint32_t *wireBits;                                   // +0x2c8
	uint32_t bitWordCount;                                // +0x2cc
	uint32_t *newPoweredBits;                             // +0x2d0
	uint32_t *poweredBits;                                // +0x2d4
	bool unknown_0x2d8;                                   // +0x2d8
	bool hasPoweredGridChanged;                           // +0x2d9
	int32_t powerPlantCount;                              // +0x2dc
	int32_t powerPlantCountByType[10];                    // +0x2e0
	int32_t overworkedPowerPlantCount;                    // +0x308, AgePowerPlant(): plants that give more than their capacity
	int32_t agedPowerPlantCount;                          // +0x30c, with an age of at least 0.8
	int32_t distressedPowerPlantCount;                    // +0x310, too old to run
	cRZRandom random;                                     // +0x318
	bool unknown_0x330;                                   // +0x330
	int32_t strikeStartDate;                              // +0x334
	bool isUpdateNeeded;                                  // +0x338, DoIdle()
	bool isNewMonth;                                      // +0x339, DoMonthlySimulation()
	bool hasChangedCells;                                 // +0x33a
	SC4Rect<int32_t> changedCells;                        // +0x33c
	int32_t step;                                         // +0x34c, DoIdle()
	cRZString name;                                       // +0x350
	float unknown_0x364;                                  // +0x364, tunable, as the other fields that follow
	SC4Percentage maxFunding;                             // +0x368, Init()
	SC4Percentage strikeEfficiency;                       // +0x36c
	int32_t unknown_0x370;                                // +0x370
	float unknown_0x374;                                  // +0x374
	cSC4ResponseCurve efficiencyCurve;                    // +0x378, by funding
	cSC4ResponseCurve unknown_0x388;                      // +0x388
	cSC4ResponseCurve agingByFundingCurve;                // +0x398
	cSC4ResponseCurve agingByLoadCurve;                   // +0x3a8
	cSC4ResponseCurve poleFundingCurve;                   // +0x3b8
};

struct cSC4PowerSimulator::CheckLayout
{
	typedef char AtCity[offsetof(cSC4PowerSimulator, city) == 0x18 ? 1 : -1];
	typedef char AtCost[offsetof(cSC4PowerSimulator, infrastructureCost) == 0x78 ? 1 : -1];
	typedef char AtPowerPlants[offsetof(cSC4PowerSimulator, powerPlants) == 0x298 ? 1 : -1];
	typedef char AtPoweredBits[offsetof(cSC4PowerSimulator, poweredBits) == 0x2d4 ? 1 : -1];
	typedef char AtRandom[offsetof(cSC4PowerSimulator, random) == 0x318 ? 1 : -1];
	typedef char AtStep[offsetof(cSC4PowerSimulator, step) == 0x34c ? 1 : -1];
	typedef char AtEfficiencyCurve[offsetof(cSC4PowerSimulator, efficiencyCurve) == 0x378 ? 1 : -1];
	typedef char Size[sizeof(cSC4PowerSimulator) == 0x3c8 ? 1 : -1];
};

#endif
