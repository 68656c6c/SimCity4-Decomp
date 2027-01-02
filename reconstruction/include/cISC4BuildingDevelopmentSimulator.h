#ifndef SC4_CISC4BUILDINGDEVELOPMENTSIMULATOR_H
#define SC4_CISC4BUILDINGDEVELOPMENTSIMULATOR_H
// cISC4BuildingDevelopmentSimulator: 59 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 6, 7, 11, 13, 17 to 19, 21, 27, 42, 43, 45, 47 is not the one of gzcom-dll: the program returns something else, or nothing.
// The functions that return a size_t return how many types there are, those with a filter (slots 17 to 19) how many they found.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include <hash_set>
#include <vector>
#include "gzcom.h"
#include "cISC4BuildingOccupant.h"

struct cGZPersistResourceKey;
class cIGZString;
class cISC4BuildingTypeFilter;
class cISC4FoundationOccupant;
class cISC4GrowthDeveloper;
class cISC4LotDeveloper;
class cISC4LotRetainingWallOccupant;
class cISC4TractDeveloper;

class cISC4BuildingDevelopmentSimulator : public cIGZUnknown
{
public:
	class ConstructionProfile;
	class DeveloperType;
	class GrowthProfile;

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool LocationIsOKForNewBuilding(uint32_t dwBuilding, float fPosX, float fPosZ) = 0;
	virtual bool AddNewBuildingOccupant(cISC4BuildingOccupant *pOccupant) = 0;   // slot 8
	virtual cISC4BuildingOccupant *AddNewBuildingOccupant(uint32_t dwBuilding, float *pfPosition, int32_t nOrientation) = 0;   // slot 7
	virtual cISC4BuildingOccupant *AddNewBuildingOccupant(uint32_t dwBuilding, int32_t nCellX, int32_t nCellZ, int32_t nOrientation) = 0;   // slot 6
	virtual int64_t GetCostOfOccupantDemolition(cISC4BuildingOccupant *pOccupant, uint32_t dwUnknown) = 0;   // slot 10
	virtual size_t GetAllBuildingTypes(uint32_t *pArray, uint32_t &nCount) = 0;   // slot 12
	virtual void GetAllBuildingTypes(std::vector<uint32_t> &sList) = 0;   // slot 11
	virtual void GetAllBuildingFamilyTypes(std::vector<uint32_t> &sList) = 0;
	virtual bool GetBuildingKeyFromType(uint32_t dwType, cGZPersistResourceKey &sKey) = 0;
	virtual bool IsBuildingTypeValid(uint32_t dwType) = 0;
	virtual bool IsBuildingFamilyTypeValid(uint32_t dwFamilyType) = 0;
	virtual size_t GetBuildingTypesByFilter(std::hash_set<uint32_t> &sList, cISC4BuildingTypeFilter *pFilter) = 0;
	virtual size_t GetBuildingTypesByFamily(std::hash_set<uint32_t> &sList, uint32_t dwFamily) = 0;   // slot 19
	virtual size_t GetBuildingTypesByFamily(std::vector<uint32_t> &sList, uint32_t dwFamily) = 0;   // slot 18
	virtual bool IsBuildingInFamily(uint32_t dwBuilding, uint32_t dwFamily) = 0;   // slot 20
	virtual size_t GetAllFoundationTypes(std::vector<uint32_t> &sList) = 0;
	virtual bool GetFoundationKeyFromType(uint32_t dwType, cGZPersistResourceKey &sKey) = 0;
	virtual bool AddNewFoundationOccupant(cISC4FoundationOccupant *pOccupant) = 0;   // slot 24
	virtual bool AddNewFoundationOccupant(uint32_t, int32_t, float *, float, float, int32_t, float) = 0;   // slot 23
	virtual bool DemolishFoundationOccupant(cISC4FoundationOccupant *pOccupant, uint32_t) = 0;
	virtual int64_t GetCostOfOccupantDemolition(cISC4FoundationOccupant *pOccupant, uint32_t dwUnknown) = 0;   // slot 9
	virtual bool LoadFoundationProperties(cISC4FoundationOccupant *pOccupant, uint32_t) = 0;
	virtual size_t GetAllLotRetainingWallTypes(std::vector<uint32_t> &sList) = 0;
	virtual bool GetLotRetainingWallKeyFromType(uint32_t dwType, cGZPersistResourceKey &sKey) = 0;
	virtual bool LoadLotRetainingWallProperties(cISC4LotRetainingWallOccupant *pOccupant, uint32_t) = 0;
	virtual int32_t GetDeveloperType(int32_t purpose, int32_t wealth) const = 0;   // slot 30
	virtual int32_t GetWealth(int32_t developerType) const = 0;
	virtual cISC4GrowthDeveloper *GetDeveloper(int32_t purpose, int32_t wealth) const = 0;   // slot 33
	virtual cISC4GrowthDeveloper *GetDeveloper(int32_t developerType) const = 0;   // slot 32
	virtual void *GetDevelopers() = 0;
	virtual cISC4TractDeveloper *GetTractDeveloper() = 0;
	virtual cISC4LotDeveloper *GetLotDeveloper() = 0;
	virtual cIGZString *GetExemplarName(uint32_t dwExemplar) const = 0;
	virtual cIGZString *GetBuildingName(uint32_t dwBuilding) const = 0;
	virtual cISC4BuildingOccupant::BuildingProfile &GetBuildingProfile(uint32_t dwBuilding) const = 0;
	virtual cISC4BuildingOccupant::BuildingProfile *GetBuildingProfilePtr(uint32_t dwBuilding) const = 0;   // slot 40
	virtual void *GetBuildingMap() const = 0;
	virtual uint8_t GetBuildingMapKey(uint32_t dwBuilding) const = 0;   // slot 43
	virtual uint8_t GetBuildingMapKey(int32_t purpose, int32_t wealth) const = 0;   // slot 42
	virtual void *GetSpecialBuildings() const = 0;
	virtual float GetMaxCapacity(int32_t zone, int32_t purpose, int32_t wealth) const = 0;
	virtual bool IsSuitableForConstruction(const ConstructionProfile &sConstructionProfile, int32_t &nReasonForFail) const = 0;
	virtual cISC4BuildingOccupant *PlopBuilding(const ConstructionProfile &sConstructionProfile) = 0;
	virtual int16_t GetFreeConstructionResources() const = 0;
	virtual int16_t GetTotalConstructionResources() const = 0;
	virtual bool ClaimConstructionResources(uint16_t wResources) = 0;   // slot 50
	virtual bool ReleaseConstructionResources(uint16_t wResources) = 0;
	virtual int32_t GetDayOfLastSuccessfulBuild(int32_t developerType) const = 0;
	virtual float GetStagePopulationMultiplier() const = 0;
	virtual bool CheatIgnorePlumbing() const = 0;
	virtual bool CheatIgnorePower() const = 0;
	virtual bool CheatIgnoreCaps() const = 0;
	virtual bool CheatDebugGrowth() const = 0;
	virtual bool CheatCoffeeBar() const = 0;
};

#endif
