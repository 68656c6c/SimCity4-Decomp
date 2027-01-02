#ifndef SC4_CSC4BUILDINGDEVELOPMENTSIMULATOR_H
#define SC4_CSC4BUILDINGDEVELOPMENTSIMULATOR_H

// cSC4BuildingDevelopmentSimulator: knows all types of buildings and lets the city's zones grow and decline (0xe4 bytes, 0x0069A7A0). Class name, bases,
// nested classes and functions are names of the Mac build unless marked. Virtual functions: class table 0x00AB0AF8 (60 slots), then 0x00AB0AE8
// (cIGZMessageTarget), 0x00AB0AD8 (cIGZMessageTarget2) and 0x00AB0AC0 (cIGZSerializable). Names of the fields are ours. They are shown by the constructor
// (0x0069A000), the destructor (0x00698B30), Init() (0x0069D240), Shutdown() (0x0069A210), Write() (0x00697800), Read() (0x0069ACB0) and the functions
// named beside them.
// The data of the building types is static. Mac names of these members, which the sources here declare as plain globals: mbStaticInitialized 0x00B48540,
// mBuildingExemplarKeyMap 0x00B48548, mBuildingNameMap 0x00B4855C, mExemplarNameMap 0x00B48570, mBuildingProfileMap 0x00B48584, mGrowthMarks 0x00B485E0;
// not certain: mBuildingFamilyMap 0x00B48598, mZoneCapacityMap 0x00B485AC, mFoundationKeyMap 0x00B485B8, mLotRetainingWallKeyMap 0x00B485CC.
#include <hash_map>
#include <list>
#include <map>
#include <vector>
#include <stddef.h>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cIGZMessageTarget.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4GrowthDeveloper.h"
#include "cISC4SimGrid.h"

class cIGZMessageServer2;
class cIGZPersistResourceManager;
class cISC4City;
class cISC4Demand;
class cISC4LandValueSimulator;
class cISC4Lot;
class cISC4LotManager;
class cISC4Occupant;
class cISC4OccupantManager;
class cISC4PowerSimulator;
class cISC4ZoneManager;
class cISCPropertyHolder;
class cISTETerrain;
struct cGZPersistResourceKey;
template <class T> struct SC4Rect;

// Where a building is to be built, and which one (0x24 bytes).
class cISC4BuildingDevelopmentSimulator::ConstructionProfile
{
public:
	int32_t zoneType;               // +0x00, 0x00695430
	int32_t field_0x04;             // from +0x40 of the developer, 0x006B38E0
	int32_t wealth;                 // +0x08, compared with the land value type of the cell, 0x00695430
	int32_t purpose;                // +0x0c, 0x006B38E0
	uint8_t minLandValue;           // +0x10, with both 0 the wealth counts instead, 0x00695430
	uint8_t maxLandValue;           // +0x11
	uint32_t buildingType;          // +0x14, 0x00695570
	int32_t orientation;            // +0x18, 0x00695570
	int32_t cellX;                  // +0x1c
	int32_t cellZ;                  // +0x20
};

// A tract that a developer can build on or leave (0x10 bytes).
class cISC4BuildingDevelopmentSimulator::GrowthProfile
{
public:
	cISC4GrowthDeveloper *developer;   // +0x00
	int32_t tractX;                 // +0x04
	int32_t tractZ;                 // +0x08
	uint8_t stage;                  // +0x0c, growth stage, from the developer's list, 0x006B5F20 and 0x00699440

	bool operator==(const GrowthProfile &other) const   // 0x004C6920
	{
		return developer == other.developer && tractX == other.tractX && tractZ == other.tractZ && stage == other.stage;
	}
};

class cSC4BuildingDevelopmentSimulator : public cISC4BuildingDevelopmentSimulator, public cIGZMessageTarget, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	// One entry of the growth and decline plans (0x14 bytes). The name of the class is ours.
	class Plan
	{
	public:
		Plan() {}
		Plan(uint32_t newDay, int32_t x, int32_t z, cISC4GrowthDeveloper *newDeveloper, uint8_t newStage)
			: day(newDay), tractX(x), tractZ(z), developer(newDeveloper), stage(newStage) {}

		uint32_t day;               // +0x00, date from which it is due
		int32_t tractX;             // +0x04
		int32_t tractZ;             // +0x08
		cISC4GrowthDeveloper *developer;   // +0x0c
		uint8_t stage;              // +0x10, as in GrowthProfile
	};

	struct GrowthProfileHashFunction
	{
		size_t operator()(const GrowthProfile &profile) const   // 0x004C6920
		{
			return ((((reinterpret_cast<uint32_t>(profile.developer) << 6) | (profile.tractX & 0x3f)) << 6 | (profile.tractZ & 0x3f)) << 4) | (profile.stage & 0xf);
		}
	};

	typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > tOccupantList;   // our name
	typedef std::map<uint32_t, cISC4GrowthDeveloper *> tDeveloperMap;   // our name

	cSC4BuildingDevelopmentSimulator();                         // 0x0069A000

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x00695290
	virtual uint32_t AddRef();   // 0x00695330
	virtual uint32_t Release();   // 0x006959B0
	// cISC4BuildingDevelopmentSimulator
	virtual bool Init();   // 0x0069D240
	virtual bool Shutdown();   // 0x0069A210
	virtual bool LocationIsOKForNewBuilding(uint32_t buildingType, float x, float z);   // 0x00695590
	virtual bool AddNewBuildingOccupant(cISC4BuildingOccupant *occupant);   // 0x00695740
	virtual cISC4BuildingOccupant *AddNewBuildingOccupant(uint32_t buildingType, float *position, int32_t orientation);   // 0x00698DE0
	virtual cISC4BuildingOccupant *AddNewBuildingOccupant(uint32_t buildingType, int32_t cellX, int32_t cellZ, int32_t orientation);   // 0x006956A0
	virtual int64_t GetCostOfOccupantDemolition(cISC4BuildingOccupant *occupant, uint32_t);   // 0x00695700
	virtual size_t GetAllBuildingTypes(uint32_t *types, uint32_t &count);   // 0x00697B80
	virtual void GetAllBuildingTypes(std::vector<uint32_t> &types);   // 0x00697C50
	virtual void GetAllBuildingFamilyTypes(std::vector<uint32_t> &types);   // 0x00697D10
	virtual bool GetBuildingKeyFromType(uint32_t buildingType, cGZPersistResourceKey &key);   // 0x00697DD0
	virtual bool IsBuildingTypeValid(uint32_t buildingType);   // 0x00697E30
	virtual bool IsBuildingFamilyTypeValid(uint32_t familyType);   // 0x00697E70
	virtual size_t GetBuildingTypesByFilter(std::hash_set<uint32_t> &types, cISC4BuildingTypeFilter *filter);   // 0x00699C50
	virtual size_t GetBuildingTypesByFamily(std::hash_set<uint32_t> &types, uint32_t family);   // 0x00699D20
	virtual size_t GetBuildingTypesByFamily(std::vector<uint32_t> &types, uint32_t family);   // 0x00697EF0
	virtual bool IsBuildingInFamily(uint32_t buildingType, uint32_t family);   // 0x00697FE0
	virtual size_t GetAllFoundationTypes(std::vector<uint32_t> &types);   // 0x00698050
	virtual bool GetFoundationKeyFromType(uint32_t type, cGZPersistResourceKey &key);   // 0x00698120
	virtual bool AddNewFoundationOccupant(cISC4FoundationOccupant *occupant);   // 0x00695740
	virtual bool AddNewFoundationOccupant(uint32_t type, int32_t usage, float *position, float sizeX, float sizeZ, int32_t orientation, float altitude);   // 0x00695AF0
	virtual bool DemolishFoundationOccupant(cISC4FoundationOccupant *occupant, uint32_t);   // 0x00695770
	virtual int64_t GetCostOfOccupantDemolition(cISC4FoundationOccupant *occupant, uint32_t);   // 0x006AFC80
	virtual bool LoadFoundationProperties(cISC4FoundationOccupant *occupant, uint32_t type);   // 0x006982B0
	virtual size_t GetAllLotRetainingWallTypes(std::vector<uint32_t> &types);   // 0x00698180
	virtual bool GetLotRetainingWallKeyFromType(uint32_t type, cGZPersistResourceKey &key);   // 0x00698250
	virtual bool LoadLotRetainingWallProperties(cISC4LotRetainingWallOccupant *occupant, uint32_t type);   // 0x006983C0
	virtual int32_t GetDeveloperType(int32_t purpose, int32_t wealth) const;   // 0x00698D60
	virtual int32_t GetWealth(int32_t developerType) const;   // 0x00698D80
	virtual cISC4GrowthDeveloper *GetDeveloper(int32_t purpose, int32_t wealth) const;   // 0x006958B0
	virtual cISC4GrowthDeveloper *GetDeveloper(int32_t developerType) const;   // 0x00696C80
	virtual void *GetDevelopers();   // 0x00698CD0, the map `developers`
	virtual cISC4TractDeveloper *GetTractDeveloper();   // 0x0068D1D0
	virtual cISC4LotDeveloper *GetLotDeveloper();   // 0x00698CE0
	virtual cIGZString *GetExemplarName(uint32_t exemplar) const;   // 0x0069AB20
	virtual cIGZString *GetBuildingName(uint32_t buildingType) const;   // 0x0069AB00
	virtual cISC4BuildingOccupant::BuildingProfile &GetBuildingProfile(uint32_t buildingType) const;   // 0x0069CA60
	virtual cISC4BuildingOccupant::BuildingProfile *GetBuildingProfilePtr(uint32_t buildingType) const;   // 0x006985C0
	virtual void *GetBuildingMap() const;   // 0x00698CF0, the grid `buildingMap`
	virtual uint8_t GetBuildingMapKey(uint32_t buildingType) const;   // 0x0069CCB0
	virtual uint8_t GetBuildingMapKey(int32_t purpose, int32_t wealth) const;   // 0x00698D90
	virtual void *GetSpecialBuildings() const;   // 0x00520080, the list `specialBuildings`
	virtual float GetMaxCapacity(int32_t zone, int32_t purpose, int32_t wealth) const;   // 0x00696C20
	// reasonForFailure: 0 zone, 1 land value, 2 wealth, 3 no lot, 4 state of the lot, 5 no power
	virtual bool IsSuitableForConstruction(const ConstructionProfile &profile, int32_t &reasonForFailure) const;   // 0x00695430
	virtual cISC4BuildingOccupant *PlopBuilding(const ConstructionProfile &profile);   // 0x00695570
	virtual int16_t GetFreeConstructionResources() const;   // 0x006958E0
	virtual int16_t GetTotalConstructionResources() const;   // 0x00695910
	virtual bool ClaimConstructionResources(uint16_t amount);   // 0x00695920
	virtual bool ReleaseConstructionResources(uint16_t amount);   // 0x00695980
	virtual int32_t GetDayOfLastSuccessfulBuild(int32_t developerType) const;   // 0x00696CC0
	virtual float GetStagePopulationMultiplier() const;   // 0x00696040
	virtual bool CheatIgnorePlumbing() const;   // 0x00741740
	virtual bool CheatIgnorePower() const;   // 0x00698D00
	virtual bool CheatIgnoreCaps() const;   // 0x00698D10
	virtual bool CheatDebugGrowth() const;   // 0x0098AD60
	virtual bool CheatCoffeeBar() const;   // 0x00698D20
	// Its own, slot 59.
	virtual ~cSC4BuildingDevelopmentSimulator();   // 0x00698B30
	// cIGZMessageTarget
	virtual bool DoMessage(cGZMessage &message);   // 0x004FC900, does nothing
	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x0069CCE0
	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x00697800
	virtual bool Read(cIGZIStream &stream);   // 0x0069ACB0
	virtual uint32_t GetGZCLSID();   // 0x00695280

	static bool StaticInit(void *);                             // 0x0069D1D0
	static bool StaticShutdown(void *);                         // 0x0069B850
	static void InitStaticDataFromExemplar(const cGZPersistResourceKey &key, void *);   // 0x0069D130
	static void InitDynamicDataFromExemplar(const cGZPersistResourceKey &key, void *simulator);   // 0x00699E20
	static void PostBuildingTypesUpdatedMessage();              // 0x00695FD0
	static void CalculateMaxCapacity();                         // 0x0069C370
	static bool GrowthStageFitsInZone(int32_t stage, uint32_t zoneType);   // 0x00695340, our name
	static bool BuildingFitsInZone(uint32_t buildingZoneType, uint32_t zoneType);   // 0x00695390
	static bool AddBuildingData(const cGZPersistResourceKey &key);   // 0x0069D0A0
	static bool AddFoundationData(const cGZPersistResourceKey &key);   // 0x00698F50, name not certain
	static bool AddLotRetainingWallData(const cGZPersistResourceKey &key);   // 0x00698FC0, name not certain
	static void LoadBuildingProperties(cISCPropertyHolder *holder, uint32_t buildingType, bool);   // 0x0069B910
	static void SetBuildingCategoryFlags(cISC4BuildingOccupant::BuildingProfile &profile, cISCPropertyHolder *holder);   // 0x00696B80
	static int32_t GetDeveloperType_Static(int32_t purpose, int32_t wealth);   // 0x00695790
	static int32_t GetWealth_Static(int32_t developerType);     // 0x00695840, name not certain
	static bool IsTractUnmarked(const cISC4GrowthDeveloper::GrowthItem &item);   // 0x0069B070, name not certain

	bool LoadBuildingProperties(cISC4BuildingOccupant *occupant, uint32_t buildingType);   // 0x00698490
	void ReadSimulatorTunableValues();                          // 0x006959E0
	void CreateDeveloper(cISCPropertyHolder *holder);           // 0x006991A0
	void GetStandardCityCellArea(const SC4Rect<float> &area, SC4Rect<int32_t> &cells) const;   // 0x00695610
	void DoIdle(uint32_t phase);                                // 0x00699EA0, does not use the phase; name not certain
	void DoDailySimulation(int32_t day);                        // 0x0069B6D0, does not use the day
	void DoMonthlySimulation();                                 // 0x00696130
	void DoBuildingChanged(cISC4Lot *lot, int32_t wealth, bool added);   // 0x0069CA80
	void DoTerrainChanged(const SC4Rect<int32_t> &cells, uint32_t reason);   // 0x00698610
	void Grow();                                                // 0x0069B0B0
	void PlanGrowth();                                          // 0x00699440, our name
	void ExecuteGrowthPlan();                                   // 0x00699270, name not certain
	void PlanDecline();                                         // 0x00699890, name not certain
	void ExecuteDeclinePlan();                                  // 0x00696A50

	bool isLoaded;                                              // +0x10, set by Read()
	bool isInitialized;                                         // +0x11
	int32_t refCount;                                           // +0x14
	cIGZMessageServer2 *messageServer;                          // +0x18
	cISC4City *city;                                            // +0x1c
	cISC4OccupantManager *occupantManager;                      // +0x20
	cIGZPersistResourceManager *resourceManager;                // +0x24
	cISC4ZoneManager *zoneManager;                              // +0x28
	cISC4LotManager *lotManager;                                // +0x2c
	cISC4LandValueSimulator *landValueSimulator;                // +0x30
	cISC4PowerSimulator *powerSimulator;                        // +0x34
	cISTETerrain *terrain;                                      // +0x38
	int32_t vertexCountX;                                       // +0x3c, cellCountX + 1
	int32_t cellCountX;                                         // +0x40
	int32_t cellCountZ;                                         // +0x44
	cISC4SimGrid<uint8_t> *buildingMap;                         // +0x48, GetBuildingMapKey(purpose, wealth) of the building on each cell, 0 without one, 0x0069CA80
	tOccupantList specialBuildings;                             // +0x4c, 0x0069CCE0
	std::map<int32_t, uint8_t> highestStages;                   // +0x50, highest growth stage built so far, by developer type, 0x0069CA80
	tDeveloperMap developers;                                   // +0x5c, by developer type; find() is called at 0x00497520, operator[] at 0x00497A00
	cISC4TractDeveloper *tractDeveloper;                        // +0x68
	cISC4LotDeveloper *lotDeveloper;                            // +0x6c
	cISC4Demand *constructionResources;                         // +0x70, supply: all there are, demand: those in use, 0x006958E0
	int32_t updateState;                                        // +0x74, 0x00699EA0
	tDeveloperMap::iterator updatedDeveloper;                   // +0x78, 0x00699EA0
	std::list<Plan> growthPlan;                                 // +0x7c, 0x00699440
	std::list<Plan> declinePlan;                                // +0x80, 0x00699890
	// No function found so far puts anything into the next two; Shutdown() and the destructor empty them with 0x00695D90, as PlanGrowth() (0x00699440) does
	// with a local map. They have the type of that map.
	std::map<cISC4GrowthDeveloper *, const cISC4GrowthDeveloper::GrowthItem *> field_0x84;
	std::map<cISC4GrowthDeveloper *, const cISC4GrowthDeveloper::GrowthItem *> field_0x90;
	std::hash_map<GrowthProfile, uint32_t, GrowthProfileHashFunction> failedGrowth;   // +0x9c, day of the last try, 0x00699270; operator[] is called at 0x00698970
	std::map<long, long> lastBuildDays;                         // +0xb0, by developer type, 0x00696CC0. long: operator[] is called at 0x00429760
	uint32_t failedGrowthDelay;                                 // +0xbc, days before a tract in failedGrowth is planned again: the length of the last plan, 0x00699440
	uint32_t minConstructionResources;                          // +0xc0, this and the next four: 0x006959E0
	uint32_t maxConstructionResources;                          // +0xc4
	float constructionResourcesPerDemand;                       // +0xc8, 0x00696130
	int32_t developerWeightOffset;                              // +0xcc, added to the demand when a developer is drawn by lot, 0x00699440
	std::vector<float> stagePopulationMultipliers;              // +0xd0, by difficulty level, 0x00696040
	bool usesGrowthPlan;                                        // +0xdc, with it DoDailySimulation() calls ExecuteGrowthPlan() in place of Grow(); the constructor clears it, code that sets it has not been found yet
	bool cheatIgnorePlumbing;                                   // +0xdd
	bool cheatIgnorePower;                                      // +0xde
	bool cheatIgnoreCaps;                                       // +0xdf
	bool cheatDebugGrowth;                                      // +0xe0
	bool cheatCoffeeBar;                                        // +0xe1
};

typedef char cSC4BuildingDevelopmentSimulator_construction_size[sizeof(cISC4BuildingDevelopmentSimulator::ConstructionProfile) == 0x24 ? 1 : -1];
typedef char cSC4BuildingDevelopmentSimulator_growth_size[sizeof(cISC4BuildingDevelopmentSimulator::GrowthProfile) == 0x10 ? 1 : -1];
typedef char cSC4BuildingDevelopmentSimulator_plan_size[sizeof(cSC4BuildingDevelopmentSimulator::Plan) == 0x14 ? 1 : -1];
typedef char cSC4BuildingDevelopmentSimulator_size[sizeof(cSC4BuildingDevelopmentSimulator) == 0xe4 ? 1 : -1];
typedef char cSC4BuildingDevelopmentSimulator_offsets[
	offsetof(cSC4BuildingDevelopmentSimulator, city) == 0x1c && offsetof(cSC4BuildingDevelopmentSimulator, specialBuildings) == 0x4c &&
	offsetof(cSC4BuildingDevelopmentSimulator, constructionResources) == 0x70 && offsetof(cSC4BuildingDevelopmentSimulator, failedGrowth) == 0x9c &&
	offsetof(cSC4BuildingDevelopmentSimulator, lastBuildDays) == 0xb0 && offsetof(cSC4BuildingDevelopmentSimulator, cheatCoffeeBar) == 0xe1 ? 1 : -1];

#endif
