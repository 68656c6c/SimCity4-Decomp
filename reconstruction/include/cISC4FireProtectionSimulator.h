#ifndef SC4_CISC4FIREPROTECTIONSIMULATOR_H
#define SC4_CISC4FIREPROTECTIONSIMULATOR_H
// cISC4FireProtectionSimulator: 26 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <list>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "gzcom.h"

class cISC4DepartmentBudget;
class cISC4Occupant;
template <class T> class cISC4SimGrid;
struct SC4Percentage;

class cISC4FireProtectionSimulator : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cISC4SimGrid<uint8_t> *GetFireProtectionGrid() const = 0;   // cells of 8 bits: 0x00706500 tests al
	virtual cISC4DepartmentBudget *GetDepartmentBudget() const = 0;
	virtual bool IsFireStation(cISC4Occupant *pStation) const = 0;
	virtual bool GetStationFunding(cISC4Occupant *pStation, int32_t *pFunding, SC4Percentage *pFundingPercent) const = 0;   // the Mac builds have pointers, and 0x006E08D0 accepts 0 for both
	virtual bool SetStationFunding(cISC4Occupant *pStation, const SC4Percentage &sFundingPercent) = 0;
	virtual SC4Percentage GetStationEfficiency(cISC4Occupant *pStation) = 0;   // slot 10
	virtual bool IsOnStrike() = 0;
	virtual SC4Percentage GetChanceOfStrike() = 0;
	virtual bool BeginStrike(cISC4Occupant *pStation) = 0;
	virtual bool EndStrike() = 0;
	virtual uint32_t GetStrikeStartDate() = 0;
	virtual uint32_t GetStrikeLength() = 0;
	// The two lists have the allocator that the functions use for them (0x006AE170, 0x006E0180). Both functions return the number of stations.
	virtual int32_t GetStrikingStations(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list) = 0;
	virtual bool IsStationOnStrike(cISC4Occupant *pStation) = 0;
	virtual float GetAverageCoverage() = 0;
	virtual const float &GetPercentCoverage() = 0;   // slot 20; a matched caller reads the result through a pointer
	virtual bool GetOccupantCoverage(cISC4Occupant *pStation, const SC4Percentage &sPercentage, float &fRadiusX, float &fRadiusZ) = 0;
	virtual int32_t GetFireStations(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list) = 0;
	virtual uint32_t GetFireStationCount() = 0;
	virtual float GetStationDispatchRadius(cISC4Occupant *pStation) = 0;
	virtual uint32_t GetTotalDispatchCount() = 0;
};

#endif
