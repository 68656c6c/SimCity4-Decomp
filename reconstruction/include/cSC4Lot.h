#ifndef SC4_CSC4LOT_H
#define SC4_CSC4LOT_H
// cSC4Lot: one lot of the city, with its building, its residents or workers and the trips that start here; 0x8c bytes (the step
// between the blocks of its pool, 0x006BF416). The constructor 0x006C1E50 stores the class tables 0x00AB19B0 (+0), 0x00AB1994 (+4), 0x00AB1930 (+8) and 0x00AB1914 (+0x1c).
// SC4000/SC4Sim/source/SC4Lot.cpp in the Mac builds, which give the class, its bases and the names of most functions. The other names are those of
// the slots in cISC4Lot.h, cISC4TrafficSource.h and cIGZSerializable.h. The names of the fields and of the flags are ours; their meaning follows from
// the functions that return, store or save them.
#include <list>
#include <map>
#include <stddef.h>
#include <vector>
#include "cIGZSerializable.h"
#include "cISC4Lot.h"
#include "cISC4LotConfiguration.h"
#include "cISC4TrafficSource.h"
#include "cRZAutoRefCount.h"
#include "cSC4TripData.h"
#include "cSCPropertyHolder.h"
#include "SC4Percentage.h"
#include "SC4Rect.h"

class cSC4Lot : public cISC4Lot, public cIGZSerializable, public cSCPropertyHolder, public cISC4TrafficSource
{
public:
	// Number of residents or workers for each developer type. Keys of another integer type would name other copies of the map's functions.
	typedef std::map<unsigned long, uint16_t> PopulationMap;
	typedef std::vector<PopulationMap> PopulationVector;

	// GetState(), cISC4Lot::HabitationState in the Mac build. Only what the functions of this class show; 1 (a new lot, 0x0072E520) and 6
	// (0x006BFA00, 0x006C2180) have no known name.
	enum HabitationState
	{
		kStateConstruction = 2,   // leaving it gives the construction resources back (0x006C3100)
		kStateOccupied = 3,       // the only livable state (0x006C2150)
		kStateAbandoned = 4       // takes the vacate reason and sets the populations to 0 (0x006C3100)
	};

	// bits of GetFlags()
	enum Flags
	{
		kFlagLevelled = 0x01,           // the terrain view draws the cells level, at the altitude of the lot (0x006BF220)
		kFlagNeedsPower = 0x08,         // 0x006C21A0
		kFlagHasPower = 0x10,           // 0x006C21B0
		kFlagHistorical = 0x20,         // 0x006C2220
		kFlagVerticesAreLocked = 0x40   // 0x006C2120
	};

	cSC4Lot(int32_t cellX, int32_t cellZ, int32_t width, int32_t depth, int32_t facing);   // 0x006C1E50
	cSC4Lot();   // 0x006C2340
	cSC4Lot(const cSC4Lot &other);   // 0x006C2450
	void *operator new(size_t size);   // 0x006BF430
	void operator delete(void *block);   // expanded in the deleting destructor (0x006C3000)

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);   // 0x006BF190
	virtual uint32_t AddRef();   // 0x004664A0
	virtual uint32_t Release();   // 0x006BF460

	// cISC4Lot
	virtual cISCPropertyHolder *AsPropertyHolder();   // 0x006C2040
	virtual cISC4TrafficSource *AsTrafficSource();   // 0x006C2050
	virtual bool Init();   // 0x006BF490
	virtual bool IsInitialized() const;   // 0x006C2020
	virtual bool Shutdown();   // 0x006C3060
	virtual void PostCityInit();   // 0x006BF200
	virtual cISC4LotConfiguration *GetLotConfiguration();   // 0x00A6CAB0
	virtual void SetLotConfiguration(cISC4LotConfiguration *pConfig);   // 0x0060CB80
	virtual cSC4LotConfigurationObject *GetLotConfigurationObject(cISC4Occupant *pOccupant);   // 0x006BFEA0
	virtual uint32_t GetFlags() const;   // 0x006C2030
	virtual void SetFlags(uint32_t dwFlags);   // 0x006BF220
	virtual void GetBoundingRect(SC4Rect<int32_t> &sRect) const;   // 0x006BF320
	virtual void GetCenter(float *fCenter) const;   // 0x006BF560
	virtual float GetAltitude() const;   // 0x006C2060
	virtual void SetAltitude(float fAltitude);   // 0x006BF5C0
	virtual float GetSlope() const;   // 0x006C2070
	virtual float GetSlopeAtTimeOfConstruction() const;   // 0x006C2080
	virtual void UpdateSlope();   // 0x006BF610
	virtual void GetLocation(int32_t &nPosX, int32_t &nPosZ) const;   // 0x006BF2E0
	virtual void GetSize(uint8_t &nSizeX, uint8_t &nSizeZ) const;   // 0x006BF300
	virtual int32_t GetFacing() const;   // 0x006C2090
	virtual void SetFacing(int32_t nFacing);   // 0x006C20A0
	virtual cISC4BusinessUnit *GetUnit();   // 0x0068D1C0
	virtual void SetUnit(cISC4BusinessUnit *pUnit);   // 0x006C20B0
	virtual bool HasJobAccess() const;   // 0x006BFCE0
	virtual bool HasRoadAccess() const;   // 0x006C20E0
	virtual bool HasOrganicRoadAccess(int32_t ePurposeType) const;   // 0x006C1D10
	virtual void UpdateRoadAccess();   // 0x006C1DA0
	virtual int32_t GetZoneType() const;   // 0x006C20F0
	virtual void UpdateZoneType();   // 0x006BFC40
	virtual int32_t GetState() const;   // 0x006C2100
	virtual void SetState(int32_t dwHabitationState, int32_t eWealthType, int32_t cVacateReason);   // 0x006C3100
	virtual uint32_t GetCondition() const;   // 0x006C2110
	virtual void SetCondition(uint32_t dwBuildingCondition);   // 0x006C26D0
	virtual bool IsInLivableState() const;   // 0x006C2150
	virtual bool HasCapacity() const;   // 0x006C2160
	virtual bool IsInDemolishableState() const;   // 0x006C2180
	virtual uint32_t GetDaysSinceLastStateChange() const;   // 0x006BF630
	virtual uint32_t GetOccupantWealth() const;   // 0x006C21F0
	virtual int64_t GetLandValue() const;   // 0x006BFC60
	virtual bool IsHistorical() const;   // 0x006C2220
	virtual void SetHistorical(bool bHistorical);   // 0x006C2230
	virtual int32_t GetVacateReason() const;   // 0x006C2250
	virtual uint32_t GetBuildingType(bool bForceCalculation) const;   // 0x006BFA00
	virtual void SetBuildingType(uint32_t dwBuildingType);   // 0x006C2200
	virtual cISC4BuildingOccupant *GetBuilding() const;   // 0x006BFA30
	virtual void GetLotOccupants(std::list<cISC4Occupant *> &sOccupants) const;   // 0x006BFF70
	virtual uint16_t GetCapacity(int32_t eWealthType) const;   // 0x006BF9B0
	virtual uint16_t GetCapacity(int32_t eDeveloperType, bool bForceCalculation) const;   // 0x006C05A0
	virtual uint16_t GetAvailableCapacity(int32_t eDeveloperType, bool bForceCalculation) const;   // 0x006C0640
	virtual uint16_t GetPopulation(int32_t eDeveloperType) const;   // 0x006C04A0
	virtual const PopulationVector &GetPopulations() const;   // 0x006C21E0
	virtual bool SetPopulation(int32_t eDeveloperType, uint16_t wPopulation);   // 0x006C1940
	virtual uint16_t GetTravelPopulation(int32_t eDeveloperType) const;   // 0x006C0510
	virtual void ResetTravelPopulation();   // 0x006C0550
	virtual void AddTravelPopulation(cISC4Lot *pLot);   // 0x006C0BA0
	virtual cISC4Lot *GetTravelDesignate() const;   // 0x0081F910
	virtual void SetTravelDesignate(cISC4Lot *pDesignate);   // 0x006BF660
	virtual SC4Percentage GetOccupancy() const;   // 0x006C0CF0
	virtual void GetOccupancyByType(std::map<uint32_t, SC4Percentage> &sOccupancies) const;   // 0x006C10F0
	virtual float GetTravelJobs(int32_t eWealthType) const;   // 0x006BF350
	virtual void GetJobs(float fJobs[]) const;   // 0x006BF800
	virtual bool GetNeedsPower() const;   // 0x006C21A0
	virtual bool GetHasPower() const;   // 0x006C21B0
	virtual void SetHasPower(bool bHasPower);   // 0x006C21C0
	virtual bool GetVerticesAreLocked() const;   // 0x006C2120
	virtual void SetVerticesAreLocked(bool bLocked);   // 0x006C2130

	// cIGZSerializable. The program has the same Write() and Read() in the table of cSCPropertyHolder. Write() is const in the Mac builds, but not in
	// cIGZSerializable.h, so here it replaces only the one of cIGZSerializable.
	virtual bool Write(cIGZOStream &stream);   // 0x006C0080
	virtual bool Read(cIGZIStream &stream);   // 0x006C35F0
	virtual uint32_t GetGZCLSID();   // 0x006BF180, 0xC9BD5D4A

	// cISC4TrafficSource
	virtual std::list<cSC4TripData> *GetTripDataList();   // 0x0080BC20
	virtual void UpdateTrafficVolume();   // 0x006C27E0
	virtual SC4Rect<int32_t> GetSourceCells();   // 0x006C22D0

	virtual ~cSC4Lot();   // 0x006C25D0

	void UpdatePrimaryOccupantWealth();   // 0x006C1430
	void UpdateNeedsPower();   // 0x006BFD20
	void UpdateJobs();   // 0x006BF6A0
	bool CalculateRoadAccess();   // 0x006C1A30
	bool CalculateOrganicRoadAccess(int32_t purposeType);   // 0x006C17E0
	bool CalculateFerryTerminalRoadAccess();   // 0x006C15D0

private:
	void SetNeedsPower(bool needsPower)   // our name; expanded in Read()
	{
		if (needsPower)
			mFlags |= kFlagNeedsPower;
		else
			mFlags &= ~kFlagNeedsPower;
	}

	SC4Rect<uint8_t> mCells;                              // +0x20, the last column and row belong to the lot; GetBoundingRect()
	float mAltitude;                                      // +0x24
	float mSlope;                                         // +0x28
	float mConstructionSlope;                             // +0x2c, set only together with the altitude; GetSlopeAtTimeOfConstruction()
	uint32_t mConfigurationID;                            // +0x30, only from Read() (0x006C35F0) to Init(), which gets the configuration for it
	cRZAutoRefCount<cISC4LotConfiguration> mConfiguration;   // +0x34
	uint32_t mStateChangeDay;                             // +0x38, day number
	uint32_t mBuildingType;                               // +0x3c, 0 if it is not known; GetBuildingType()
	std::map<int32_t, bool> mRoadAccess;                  // +0x40, by purpose type; 0: road access of any kind (0x006C1A30)
	cISC4BusinessUnit *mUnit;                             // +0x4c, with a reference of its own (0x006C20B0)
	cRZAutoRefCount<cISC4Lot> mTravelDesignate;           // +0x50
	// +0x54, one map for each map of capacities in the building's profile (0x006C3100). The const functions GetOccupancy() (0x006C0CF0) and
	// GetOccupancyByType() (0x006C10F0) add the entries that are missing.
	mutable PopulationVector mPopulations;
	PopulationMap mTravelPopulations;                     // +0x60
	float mTravelJobs[3];                                 // +0x6c, for the wealth types 1 to 3; GetTravelJobs()
	bool mInitialized;                                    // +0x78
	uint8_t mFlags;                                       // +0x79
	uint8_t mLocationX;                                   // +0x7a, the corner cell of the lot that belongs to its facing (0x006C1E50)
	uint8_t mLocationZ;
	uint8_t mWidth;                                       // +0x7c, cells along the front: the constructor swaps the sizes for the facings 1 and 3
	uint8_t mDepth;
	uint8_t mFacing;                                      // +0x7e, 0 to 3
	uint8_t mState;                                       // +0x7f, HabitationState
	uint8_t mCondition;                                   // +0x80
	uint8_t mZoneType;                                    // +0x81, zone of the cell in mLocationX and mLocationZ
	uint8_t mOccupantWealth;                              // +0x82, 0 if it is not known
	uint8_t mVacateReason;                                // +0x83
	std::list<cSC4TripData> mTrips;                       // +0x84
	uint8_t mTripStrategyRoll;                            // +0x88, random number below 100, 0xff before Init(); picks the travel strategy of small lots (0x006C27E0)

	friend struct cSC4LotLayout;
};

struct cSC4LotLayout   // checks at compile time, no code
{
	typedef char AtCells[offsetof(cSC4Lot, mCells) == 0x20 ? 1 : -1];
	typedef char AtRoadAccess[offsetof(cSC4Lot, mRoadAccess) == 0x40 ? 1 : -1];
	typedef char AtPopulations[offsetof(cSC4Lot, mPopulations) == 0x54 ? 1 : -1];
	typedef char AtFlags[offsetof(cSC4Lot, mFlags) == 0x79 ? 1 : -1];
	typedef char AtTrips[offsetof(cSC4Lot, mTrips) == 0x84 ? 1 : -1];
	typedef char Size[sizeof(cSC4Lot) == 0x8c ? 1 : -1];
};

#endif
