#ifndef SC4_CISC4POLLUTIONSIMULATOR_H
#define SC4_CISC4POLLUTIONSIMULATOR_H
// cISC4PollutionSimulator: 71 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// The result of slots 7, 8, 9, 17, 18, 19, 25 to 30, 33 to 41, 46, 50 and 51 is not the one of gzcom-dll: 33 returns the address of the value, 34 to 41 return
// 64 bits (edx is set too), the others nothing. Slots 35 to 41 have the names of the Mac build. Slots 26 to 28 pass the whole 32 bits of the value on
// (0x006E3070, 0x006E30F0; int in the Mac build), 65 reads and writes a signed 64-bit number (0x006E4530).
#include <list>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "gzcom.h"

class cISC4Occupant;
template <class T> class cISC4SimGrid;
struct cS3DVector3;
struct SC4Percentage;

class cISC4PollutionSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4SimGrid<short> *GetPollutionGrid(uint32_t dwPollutionType) = 0;
	virtual uint16_t GetPollutionValue(uint32_t dwPollutionType, uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual void GetAirValue(uint32_t dwCellX, uint32_t dwCellZ, int32_t &nValue) = 0;
	virtual void GetWaterValue(uint32_t dwCellX, uint32_t dwCellZ, int32_t &nValue) = 0;
	virtual void GetGarbageValue(uint32_t dwCellX, uint32_t dwCellZ, int32_t &nValue) = 0;
	virtual int32_t GetAverageAirValue() = 0;   // slot 10
	virtual int32_t GetAverageWaterValue() = 0;
	virtual int32_t GetAverageGarbageValue() = 0;
	virtual bool IsAirPolluted(uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual bool IsWaterPolluted(uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual bool IsGarbageAccumulated(uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual bool IsRadioactive(uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual void GetWorstAirTract(uint32_t &dwCellX, uint32_t &dwCellZ, int32_t &nValue) = 0;
	virtual void GetWorstWaterTract(uint32_t &dwCellX, uint32_t &dwCellZ, int32_t &nValue) = 0;
	virtual void GetWorstGarbageTract(uint32_t &dwCellX, uint32_t &dwCellZ, int32_t &nValue) = 0;
	virtual uint32_t GetGarbageSupply() = 0;   // slot 20
	virtual int32_t GetLandfillTileCapacity() = 0;
	virtual int32_t GetGarbageCapacity() = 0;
	virtual bool IsGarbageUncollected() = 0;
	virtual int32_t GetTotalGarbageUncollected() = 0;
	virtual void SetIsRadioactive(uint32_t dwCellX, uint32_t dwCellZ, bool bRadioactive) = 0;
	virtual void SetAirValue(uint32_t dwCellX, uint32_t dwCellZ, int32_t nValue) = 0;
	virtual void SetWaterValue(uint32_t dwCellX, uint32_t dwCellZ, int32_t nValue) = 0;
	virtual void SetGarbageValue(uint32_t dwCellX, uint32_t dwCellZ, int32_t nValue) = 0;
	virtual void AddToGarbageSupply(int32_t nGarbage) = 0;
	virtual void SetGarbageCapacity(int32_t nCapacity) = 0;   // slot 30
	virtual int32_t GetMonthlyIncineratorCapacity() = 0;
	virtual int32_t GetMonthlyWasteToEnergyCapacity() = 0;
	virtual const SC4Percentage &GetRecyclingCenterEffect() = 0;
	virtual int64_t GetGarbageAbductedPrevMonth() = 0;
	virtual int64_t GetGarbageProducedPrevMonth() = 0;
	virtual int64_t GetGarbageImportedPrevMonth() = 0;
	virtual int64_t GetGarbageExportedPrevMonth() = 0;
	virtual int64_t GetGarbageRecycledPrevMonth() = 0;
	virtual int64_t GetGarbageIncineratedPrevMonth() = 0;
	virtual int64_t GetGarbageConvertedToEnergyPrevMonth() = 0;   // slot 40
	virtual int64_t GetGarbageLandfilledPrevMonth() = 0;
	virtual uint32_t GetIncineratorCount() = 0;
	virtual uint32_t GetWasteToEnergyBuildingCount() = 0;
	virtual uint32_t GetRecyclingCenterCount() = 0;
	virtual uint32_t GetWaterTreatmentPlantCount() = 0;
	virtual void GetGarbageBuildings(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &sList) = 0;
	virtual uint32_t GetBuildingGarbageCapacity(cISC4Occupant *pOccupant) = 0;
	virtual float GetGarbageScalingFactor() = 0;
	virtual bool IsActiveLandfill(uint32_t dwCellX, uint32_t dwCellZ) = 0;
	virtual void SetIsActiveLandfill(uint32_t dwCellX, uint32_t dwCellZ, bool bActive) = 0;   // slot 50
	virtual void GarbagePutInLandfill(int32_t nGarbage) = 0;
	virtual bool GetMaxCapacity(uint32_t dwProperty, cISC4Occupant *pOccupant, uint32_t &dwResult) = 0;
	virtual bool GetCurrentCapacity(uint32_t dwProperty, cISC4Occupant *pOccupant, uint32_t &dwResult) = 0;
	virtual bool GetRecyclingCenterMaxCapacity(cISC4Occupant *pOccupant, SC4Percentage &sCapacity) = 0;
	virtual bool GetRecyclingCenterCurrentCapacity(cISC4Occupant *pOccupant, SC4Percentage &sCapacity) = 0;
	virtual bool GetCurrentOccupantCondition(cISC4Occupant *pOccupant, SC4Percentage &sCapacity) = 0;
	virtual bool GetCurrentOccupantEfficiency(cISC4Occupant *pOccupant, SC4Percentage &sCapacity) = 0;
	virtual bool GetIncineratorUsedCapacity(cISC4Occupant *pOccupant, uint32_t &dwCapacity) = 0;
	virtual bool GetWasteToEnergyUsedCapacity(cISC4Occupant *pOccupant, uint32_t &dwCapacity) = 0;
	virtual bool GetIncineratorCurrentCapacity(cISC4Occupant *pOccupant, uint32_t &dwCapacity) = 0;   // slot 60
	virtual bool GetWasteToEnergyCurrentCapacity(cISC4Occupant *pOccupant, uint32_t &dwCapacity) = 0;
	virtual bool GetWaterTreatmentMaxCapacity(cISC4Occupant *pOccupant, uint32_t &dwCapacity) = 0;
	virtual bool GetWaterTreatmentCurrentCapacity(cISC4Occupant *pOccupant, uint32_t &dwCapacity) = 0;
	virtual bool GetWaterTreatmentUsedCapacity(cISC4Occupant *pOccupant, uint32_t &dwCapacity) = 0;
	virtual bool CalcOccupantMaintenanceCost(cISC4Occupant *pOccupant, int64_t &nCost) = 0;
	virtual void AddRadiationToCity(cS3DVector3 &sCenter, float fAmount, float fRadius) = 0;
	virtual int32_t GetMaxAirPollutionLevelForUI() = 0;
	virtual int32_t GetMaxWaterPollutionLevelForUI() = 0;
	virtual int32_t GetMaxGarbagePollutionLevelForUI() = 0;
	virtual int32_t GetMaxRadiationPollutionLevelForUI() = 0;   // slot 70
};

#endif
