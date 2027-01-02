#ifndef SC4_CSC4POLLUTIONSIMULATOR_H
#define SC4_CSC4POLLUTIONSIMULATOR_H
// cSC4PollutionSimulator: air, water, garbage and radiation pollution, and the garbage and water treatment of the city (0x238 bytes). Names of the class
// and of its functions: Mac build, unless marked. Virtual functions: class table 0x00AB2630 (71 slots), then 0x00AB261C (cIGZMessageTarget2), 0x00AB2600
// (cISC4PropRequester) and 0x00AB25E8 (cIGZSerializable). Names of the fields are ours. They are shown by the constructor (0x006E56E0), Init() (0x006E7130),
// Shutdown() (0x006E5F50), Write() (0x006E3380), Read() (0x006E5270) and the functions named beside them.
// Pollution types, the index of the grids: 0 air, 1 water, 2 garbage, 3 radiation.
#include <list>
#include <vector>
#include <stddef.h>
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4PollutionSimulator.h"
#include "cRZAutoRefCount.h"
#include "cSC4ResponseCurve.h"
#include "RandomIterator.h"
#include "SC4LoadSave.h"
#include "SC4Percentage.h"
#include "SC4Rect.h"

class cIGZMessageServer2;
class cISC4City;
class cISC4EffectsManager;
class cISC4LandfillDeveloper;
class cISC4NeighborsSimulator;
class cISC4OrdinanceSimulator;
class cISC4PowerSimulator;
class cISC4ResidentialSimulator;
class cISC4TrafficSimulator;
class cISC4VisualEffect;
class cISC4ZoneManager;

// What the prop developer asks: how much of its props a part of the city needs. 7 slots; names and types: work/gx/classtables.
class cISC4PropRequester : public cIGZUnknown
{
public:
	virtual int32_t GetRequestedShare(const SC4Rect<int32_t> &cells) const = 0;   // slot 3
	virtual uint32_t GetRequesterSatisfactionId() const = 0;
	virtual bool UsesCustomPropSelector() const = 0;
	virtual uint32_t SelectProp(const std::vector<uint32_t> &props, int32_t x, int32_t z) const = 0;
};

class cSC4PollutionSimulator : public cISC4PollutionSimulator, public cIGZMessageTarget2, public cISC4PropRequester, public cIGZSerializable
{
public:
	typedef SC4OccupantList tOccupantList;   // our name; the nodes come from the allocator service of the game (0x006E45F0)

	// The tract of 8 x 8 cells with the highest average of one type of pollution: its middle cell and that average. Found by
	// UpdatePollutionVisualEffect(); our name.
	struct tWorstTract
	{
		uint16_t cellX;
		uint16_t cellZ;
		uint32_t value;
	};

	cSC4PollutionSimulator();                           // 0x006E56E0
	~cSC4PollutionSimulator();                          // 0x006E4E20, called by Release()

	// cIGZUnknown
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006E2CD0
	virtual uint32_t AddRef();
	virtual uint32_t Release();                         // 0x006E5F20

	// cISC4PollutionSimulator
	virtual bool Init();   // 0x006E7130
	virtual bool Shutdown();   // 0x006E5F50
	virtual cISC4SimGrid<short> *GetPollutionGrid(uint32_t pollutionType);   // 0x006E3360
	virtual uint16_t GetPollutionValue(uint32_t pollutionType, uint32_t cellX, uint32_t cellZ);   // 0x006E37E0
	virtual void GetAirValue(uint32_t cellX, uint32_t cellZ, int32_t &value);   // 0x006E2EF0
	virtual void GetWaterValue(uint32_t cellX, uint32_t cellZ, int32_t &value);   // 0x006E2F10
	virtual void GetGarbageValue(uint32_t cellX, uint32_t cellZ, int32_t &value);   // 0x006E2F30
	virtual int32_t GetAverageAirValue();   // 0x007624C0, slot 10
	virtual int32_t GetAverageWaterValue();   // 0x006E3010
	virtual int32_t GetAverageGarbageValue();   // 0x006E3020
	virtual bool IsAirPolluted(uint32_t cellX, uint32_t cellZ);   // 0x006E2F60
	virtual bool IsWaterPolluted(uint32_t cellX, uint32_t cellZ);   // 0x006E2F90
	virtual bool IsGarbageAccumulated(uint32_t cellX, uint32_t cellZ);   // 0x006E2FC0
	virtual bool IsRadioactive(uint32_t cellX, uint32_t cellZ);   // 0x006E2ED0
	virtual void GetWorstAirTract(uint32_t &cellX, uint32_t &cellZ, int32_t &value);   // 0x006E4FA0
	virtual void GetWorstWaterTract(uint32_t &cellX, uint32_t &cellZ, int32_t &value);   // 0x006E4FD0
	virtual void GetWorstGarbageTract(uint32_t &cellX, uint32_t &cellZ, int32_t &value);   // 0x006E5000
	virtual uint32_t GetGarbageSupply();   // 0x006E3340, slot 20
	virtual int32_t GetLandfillTileCapacity();   // 0x006E4F10
	virtual int32_t GetGarbageCapacity();   // 0x006E5040
	virtual bool IsGarbageUncollected();   // 0x006E2FF0
	virtual int32_t GetTotalGarbageUncollected();   // 0x006E3000
	virtual void SetIsRadioactive(uint32_t cellX, uint32_t cellZ, bool isRadioactive);   // 0x006E3030
	virtual void SetAirValue(uint32_t cellX, uint32_t cellZ, int32_t value);   // 0x006E3070
	virtual void SetWaterValue(uint32_t cellX, uint32_t cellZ, int32_t value);   // 0x006E30B0
	virtual void SetGarbageValue(uint32_t cellX, uint32_t cellZ, int32_t value);   // 0x006E30F0
	virtual void AddToGarbageSupply(int32_t garbage);   // 0x006E32E0
	virtual void SetGarbageCapacity(int32_t capacity);   // 0x006E5050, slot 30
	virtual int32_t GetMonthlyIncineratorCapacity();   // 0x00423710
	virtual int32_t GetMonthlyWasteToEnergyCapacity();   // 0x00798370
	virtual const SC4Percentage &GetRecyclingCenterEffect();   // 0x006E3150
	virtual int64_t GetGarbageAbductedPrevMonth();   // 0x006E4F20
	virtual int64_t GetGarbageProducedPrevMonth();   // 0x006E4F30
	virtual int64_t GetGarbageImportedPrevMonth();   // 0x006E4F40
	virtual int64_t GetGarbageExportedPrevMonth();   // 0x006E4F50
	virtual int64_t GetGarbageRecycledPrevMonth();   // 0x006E4F60
	virtual int64_t GetGarbageIncineratedPrevMonth();   // 0x006E4F70
	virtual int64_t GetGarbageConvertedToEnergyPrevMonth();   // 0x006E4F80, slot 40
	virtual int64_t GetGarbageLandfilledPrevMonth();   // 0x006E4F90
	virtual uint32_t GetIncineratorCount();   // 0x006E50D0
	virtual uint32_t GetWasteToEnergyBuildingCount();   // 0x006E50F0
	virtual uint32_t GetRecyclingCenterCount();   // 0x006E5110
	virtual uint32_t GetWaterTreatmentPlantCount();   // 0x006E5130
	virtual void GetGarbageBuildings(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &buildings);   // 0x006E4C70
	virtual uint32_t GetBuildingGarbageCapacity(cISC4Occupant *occupant);   // 0x006E3160
	virtual float GetGarbageScalingFactor();   // 0x006E3190
	virtual bool IsActiveLandfill(uint32_t cellX, uint32_t cellZ);   // 0x006E31A0
	virtual void SetIsActiveLandfill(uint32_t cellX, uint32_t cellZ, bool isActive);   // 0x006E31C0, slot 50
	virtual void GarbagePutInLandfill(int32_t garbage);   // 0x006E3250
	virtual bool GetMaxCapacity(uint32_t propertyID, cISC4Occupant *occupant, uint32_t &capacity);   // 0x006E2DA0
	virtual bool GetCurrentCapacity(uint32_t propertyID, cISC4Occupant *occupant, uint32_t &capacity);   // 0x006E4300
	virtual bool GetRecyclingCenterMaxCapacity(cISC4Occupant *occupant, SC4Percentage &share);   // 0x006E2D70
	virtual bool GetRecyclingCenterCurrentCapacity(cISC4Occupant *occupant, SC4Percentage &share);   // 0x006E3720
	virtual bool GetCurrentOccupantCondition(cISC4Occupant *occupant, SC4Percentage &share);   // 0x006E4410
	virtual bool GetCurrentOccupantEfficiency(cISC4Occupant *occupant, SC4Percentage &share);   // 0x006E3770
	virtual bool GetIncineratorUsedCapacity(cISC4Occupant *occupant, uint32_t &capacity);   // 0x006E2E70
	virtual bool GetWasteToEnergyUsedCapacity(cISC4Occupant *occupant, uint32_t &capacity);   // 0x006E2EA0
	virtual bool GetIncineratorCurrentCapacity(cISC4Occupant *occupant, uint32_t &capacity);   // 0x006E2DD0, slot 60
	virtual bool GetWasteToEnergyCurrentCapacity(cISC4Occupant *occupant, uint32_t &capacity);   // 0x006E2DF0
	virtual bool GetWaterTreatmentMaxCapacity(cISC4Occupant *occupant, uint32_t &capacity);   // 0x006E2E10
	virtual bool GetWaterTreatmentCurrentCapacity(cISC4Occupant *occupant, uint32_t &capacity);   // 0x006E2E30
	virtual bool GetWaterTreatmentUsedCapacity(cISC4Occupant *occupant, uint32_t &capacity);   // 0x006E2E50
	virtual bool CalcOccupantMaintenanceCost(cISC4Occupant *occupant, int64_t &cost);   // 0x006E4530
	virtual void AddRadiationToCity(cS3DVector3 &position, float amount, float radius);   // 0x006E7040
	virtual int32_t GetMaxAirPollutionLevelForUI();   // 0x006E5060
	virtual int32_t GetMaxWaterPollutionLevelForUI();   // 0x006E5070
	virtual int32_t GetMaxGarbagePollutionLevelForUI();   // 0x006E5080
	virtual int32_t GetMaxRadiationPollutionLevelForUI();   // 0x006E5090, slot 70

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);      // 0x006E8E20

	// cISC4PropRequester
	virtual int32_t GetRequestedShare(const SC4Rect<int32_t> &cells) const;   // 0x006E3BC0
	virtual uint32_t GetRequesterSatisfactionId() const;   // 0x006E5030
	virtual bool UsesCustomPropSelector() const;        // 0x00648EF0
	virtual uint32_t SelectProp(const std::vector<uint32_t> &props, int32_t x, int32_t z) const;   // 0x0088B410

	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);            // 0x006E3380
	virtual bool Read(cIGZIStream &stream);             // 0x006E5270
	virtual uint32_t GetGZCLSID();                      // 0x006E2CC0

	float eatGarbage(float amount, uint32_t &incineratorLeft, uint32_t &wasteToEnergyLeft);   // 0x006E3820, returns how much was taken
	void ResetOccupantListCapacityUsedProperty(tOccupantList &occupants, uint32_t usedProperty, uint32_t lastUsedProperty);   // 0x006E3C80
	void AgeOccupantList(tOccupantList &occupants, uint32_t usedProperty, uint32_t capacityProperty);   // 0x006E3D00
	void ComputeWasteToEnergyListCurrentCapacity();     // 0x006E3F50
	void SetOccupantListUsedCapacity(tOccupantList &occupants, uint32_t capacityProperty, uint32_t usedProperty, uint32_t freeCapacity, uint32_t &remaining, uint32_t count);   // 0x006E3FE0
	void CalcMaintenanceCosts(tOccupantList &occupants);   // 0x006E4100
	void SimulationBegin();                             // 0x006E44B0
	bool AddOrRemoveOccupant(tOccupantList &occupants, cISC4Occupant *occupant, bool isAdded);   // 0x006E45F0
	void DoOccupantChanged(cISC4Occupant *occupant, bool isAdded);   // 0x006E4680
	static bool StaticShutdown(void *context);          // 0x006E5150, registered by StaticInit()
	static bool StaticInit(void *context);              // 0x006E59D0
	void ReadSimulatorTunableValues();                  // 0x006E5B10
	void UpdatePollutionVisualEffect();                 // 0x006E63C0
	void CalculateRecyclingCenterEffect();              // 0x006E6DA0
	void EndOfCycle();                                  // 0x006E7930
	void DoMonthlySimulation();                         // 0x006E7B60
	void DoDailySimulation();                           // 0x006E7FD0

	// Set by ReadSimulatorTunableValues() and StaticInit(). The names are those of the 64-bit Mac build (names/mac64_variables.tsv).
	static uint32_t kMaxGarbageOnValve;                 // 0x00B49B68
	static float mGarbageScalingFactor;                 // 0x00B49B6C
	static uint32_t kGarbageAbductionAmount;            // 0x00B49B70
	static uint32_t kRadiationPollutedThreshold;        // 0x00B49B74
	static uint32_t kWaterPollutedThreshold;            // 0x00B49B78
	static uint32_t kAirPollutedThreshold;              // 0x00B49B7C
	static uint32_t kGarbagePollutedThreshold;          // 0x00B49B80
	static uint32_t kMaxWaterPollutionDelta;            // 0x00B49B84
	static uint32_t kMaxAirPollutionDelta;              // 0x00B49B88
	static float mTrafficAirFactor;                     // 0x00B49B8C, only a candidate in the table: DoDailySimulation() scales the traffic's pollution with it
	static uint16_t mUpdatePeriod;                      // 0x00B49B90, 30 days; the table has the name as a candidate for 0x00B49BA8, which is a flag
	static uint32_t kMaxRadiationPolluteForUI;          // 0x00B49B94
	static uint32_t kMaxGarbagePolluteForUI;            // 0x00B49B98
	static uint32_t kMaxWaterPolluteForUI;              // 0x00B49B9C
	static uint32_t kMaxAirPolluteForUI;                // 0x00B49BA0
	static uint32_t kLandfillTileCapacity;              // 0x00B49BA4
	static bool mbStaticInitialized;                    // 0x00B49BA8, named like the flag of cSC4PoliceSimulator
	static cSC4ResponseCurve *mpPropRequestCurve;       // 0x00B49BAC
	static cSC4ResponseCurve *mpWPEffectAlphaCurve;     // 0x00B49BB0, water pollution
	static cSC4ResponseCurve *mpAPEffectAlphaCurve;     // 0x00B49BB4, air pollution
	static cSC4ResponseCurve *mpRPEffectAlphaCurve;     // 0x00B49BB8, radiation
	static cSC4ResponseCurve *mpGPEffectAlphaCurve;     // 0x00B49BBC, garbage
	static cSC4ResponseCurve *mpGarbageTransportCapacity;   // 0x00B49BC0

	bool isInitialized;                                 // +0x10
	bool isLoaded;                                      // +0x11, set by Read(): Init() then keeps the values
	int32_t refCount;                                   // +0x14
	cISC4City *city;                                    // +0x18
	cIGZMessageServer2 *messageServer;                  // +0x1c
	cISC4OrdinanceSimulator *ordinanceSimulator;        // +0x20
	cISC4ZoneManager *zoneManager;                      // +0x24
	cISC4TrafficSimulator *trafficSimulator;            // +0x28
	cISC4ResidentialSimulator *residentialSimulator;    // +0x2c
	cISC4NeighborsSimulator *neighborsSimulator;        // +0x30
	cISC4PowerSimulator *powerSimulator;                // +0x34
	cISC4EffectsManager *effectsManager;                // +0x38
	cISC4LandfillDeveloper *landfillDeveloper;          // +0x3c
	cISC4SimGrid<short> *sourceGrids[4];                // +0x40, what the buildings give off (0x006E4680); [3] is the radiation itself (0x006E3360)
	cISC4SimGrid<short> *pollutionGrids[4];             // +0x50, the pollution; bit 15 of [2] marks an active landfill (0x006E31C0)
	uint32_t currentCellX;                              // +0x60, where DoDailySimulation() goes on
	uint32_t currentCellZ;                              // +0x64
	tOccupantList waterTreatmentPlants;                 // +0x68
	tOccupantList incinerators;                         // +0x6c
	tOccupantList wasteToEnergyBuildings;               // +0x70
	tOccupantList recyclingCenters;                     // +0x74
	RandomIterator effectTractIterator;                 // +0x78, tracts of 8 x 8 cells
	std::vector<cISC4VisualEffect *> waterEffects;      // +0xa8, one for each of these tracts
	std::vector<cISC4VisualEffect *> airEffects;        // +0xb4
	std::vector<cISC4VisualEffect *> radiationEffects;  // +0xc0
	std::vector<cISC4VisualEffect *> garbageEffects;    // +0xcc
	cRZAutoRefCount<cISC4DepartmentBudget> departmentBudget;   // +0xd8
	cSC4ResponseCurve agingByFunding;                   // +0xdc, for AgeOccupantList(): funding of the department
	cSC4ResponseCurve agingByLoad;                      // +0xec, for AgeOccupantList(): used share of the capacity; recycling centers: garbage for each center
	uint32_t recyclingCenterCount;                      // +0xfc
	uint32_t averageAir;                                // +0x100
	uint32_t averageWater;                              // +0x104
	int32_t totalAir;                                   // +0x108, this and the next ones up to totalRadiation, except lastWaterProduced and lastWaterTreated: of the current cycle
	int32_t totalWater;                                 // +0x10c
	int32_t waterProduced;                              // +0x110
	int32_t waterTreated;                               // +0x114
	int32_t lastWaterProduced;                          // +0x118, of the cycle before
	int32_t lastWaterTreated;                           // +0x11c, of the cycle before
	uint32_t developedTracts;                           // +0x120
	uint32_t totalRadiation;                            // +0x124
	uint16_t averageGarbage;                            // +0x128
	uint32_t incineratorCapacity;                       // +0x12c
	uint32_t wasteToEnergyCapacity;                     // +0x130
	SC4Percentage recyclingCenterEffect;                // +0x134
	uint8_t isGarbageUncollected;                       // +0x138
	uint32_t totalGarbageUncollected;                   // +0x13c
	int64_t garbageProduced;                            // +0x140, this and the next ones up to garbageLandfilled: of the current month
	int64_t garbageImported;                            // +0x148
	int64_t garbageExported;                            // +0x150
	double garbageRecycled;                             // +0x158
	int64_t garbageIncinerated;                         // +0x160
	int64_t garbageConvertedToEnergy;                   // +0x168
	int64_t garbageLandfilled;                          // +0x170
	int64_t lastGarbageProduced;                        // +0x178, this and the next ones up to lastGarbageLandfilled: of the month before
	int64_t lastGarbageImported;                        // +0x180
	int64_t lastGarbageExported;                        // +0x188
	double lastGarbageRecycled;                         // +0x190
	int64_t lastGarbageIncinerated;                     // +0x198
	int64_t lastGarbageConvertedToEnergy;               // +0x1a0
	int64_t lastGarbageLandfilled;                      // +0x1a8
	int32_t garbageExportLimit;                         // +0x1b0, from the deals with neighbors
	uint32_t garbageAbducted;                           // +0x1b4
	uint32_t lastGarbageAbducted;                       // +0x1b8, GetGarbageAbductedPrevMonth()
	uint32_t activeLandfillCells;                       // +0x1bc, 0x006E31C0
	int64_t field_0x1c0;
	int64_t lastGarbageExpenses;                        // +0x1c8, 0x006E7B60
	float garbageCost;                                  // +0x1d0, for one unit of garbage
	uint32_t tractsPerDay;                              // +0x1d4
	RandomIterator tractIterator;                       // +0x1d8, tracts of 2 x 2 cells, for DoDailySimulation()
	bool hasRadiationChanged;                           // +0x208, this and the next three: a message follows at the end of the cycle
	bool hasAirChanged;                                 // +0x209
	bool hasWaterChanged;                               // +0x20a
	bool hasGarbageChanged;                             // +0x20b
	bool showEffects;                                   // +0x20c, of air, radiation and garbage
	tWorstTract worstAir;                               // +0x210
	tWorstTract worstWater;                             // +0x218
	tWorstTract worstGarbage;                           // +0x220
	float efficiency;                                   // +0x228, of all occupants, from the funding (0x006E44B0)
	int32_t garbageSupply;                              // +0x22c
	int32_t garbageCapacity;                            // +0x230
};

typedef char cSC4PollutionSimulator_size[sizeof(cSC4PollutionSimulator) == 0x238 ? 1 : -1];
typedef char cSC4PollutionSimulator_offsets[
	offsetof(cSC4PollutionSimulator, isInitialized) == 0x10 && offsetof(cSC4PollutionSimulator, waterTreatmentPlants) == 0x68 &&
	offsetof(cSC4PollutionSimulator, departmentBudget) == 0xd8 && offsetof(cSC4PollutionSimulator, recyclingCenterEffect) == 0x134 &&
	offsetof(cSC4PollutionSimulator, tractIterator) == 0x1d8 && offsetof(cSC4PollutionSimulator, garbageCapacity) == 0x230 ? 1 : -1];

#endif
