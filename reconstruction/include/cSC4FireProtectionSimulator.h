#ifndef SC4_CSC4FIREPROTECTIONSIMULATOR_H
#define SC4_CSC4FIREPROTECTIONSIMULATOR_H
// cSC4FireProtectionSimulator (0x108 bytes). SC4000/SC4Sim/source/SC4FireProtectionSimulator.cpp in the Mac builds, which give the names of the functions.
// Order of the virtual functions: class tables 0x00AB1160 (26 slots), 0x00AB1118 (cSC4ProtectionSimulator), 0x00AB10E8 (cISC4DispatchSource) and
// 0x00AB10D0 (cIGZSerializable). Names of the fields are ours. They are shown by the constructor (0x006ADA50) and the functions named beside them.
// "Shared": cSC4PoliceSimulator has the same address in its tables.
#include <stddef.h>
#include "cISC4FireProtectionSimulator.h"
#include "cRZAutoRefCount.h"
#include "cSC4FirePlaneDispatchSource.h"
#include "cSC4ProtectionSimulator.h"
#include "cSC4ResponseCurve.h"
#include "SC4Percentage.h"

class cISC4FlammabilitySimulator;

class cSC4FireProtectionSimulator : public cISC4FireProtectionSimulator, public cSC4ProtectionSimulator
{
public:
	cSC4FireProtectionSimulator();   // 0x006ADA50

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x006ACED0
	virtual uint32_t AddRef();   // 0x0082BE80, shared
	virtual uint32_t Release();   // 0x006AD1B0, shared

	// cISC4FireProtectionSimulator
	virtual bool Init();   // 0x006AE240
	virtual bool Shutdown();   // 0x006AD1E0
	virtual cISC4SimGrid<uint8_t> *GetFireProtectionGrid() const;   // 0x006EFA50, shared
	virtual cISC4DepartmentBudget *GetDepartmentBudget() const;   // 0x00407BA0, shared
	virtual bool IsFireStation(cISC4Occupant *pStation) const;   // 0x006ACF80
	virtual bool GetStationFunding(cISC4Occupant *pStation, int32_t *pFunding, SC4Percentage *pFundingPercent) const;   // 0x006E08D0, shared
	virtual bool SetStationFunding(cISC4Occupant *pStation, const SC4Percentage &sFundingPercent);   // 0x006AD530, shared
	virtual SC4Percentage GetStationEfficiency(cISC4Occupant *pStation);   // 0x006AD430
	virtual bool IsOnStrike();   // 0x006E0120, shared
	virtual SC4Percentage GetChanceOfStrike();   // 0x006AD950
	virtual bool BeginStrike(cISC4Occupant *pStation);   // 0x006AD060
	virtual bool EndStrike();   // 0x006AD100
	virtual uint32_t GetStrikeStartDate();   // 0x006E0130, shared
	virtual uint32_t GetStrikeLength();   // 0x006E0140, shared
	virtual int32_t GetStrikingStations(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list);   // 0x006AE170
	virtual bool IsStationOnStrike(cISC4Occupant *pStation);   // 0x006F6F30, shared
	virtual float GetAverageCoverage();   // 0x006E0200, shared
	virtual const float &GetPercentCoverage();   // 0x004778A0, shared
	virtual bool GetOccupantCoverage(cISC4Occupant *pStation, const SC4Percentage &effectiveness, float &distance, float &radius);   // 0x006AD5E0
	virtual int32_t GetFireStations(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list);   // 0x006E0180, shared
	virtual uint32_t GetFireStationCount();   // 0x006ADA30, shared
	virtual float GetStationDispatchRadius(cISC4Occupant *pStation);   // 0x006E0F60, shared
	virtual uint32_t GetTotalDispatchCount();   // 0x006AD8F0

	// cSC4ProtectionSimulator
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x006AE070
	virtual ~cSC4FireProtectionSimulator();   // 0x006ADB20
	virtual void DoDailySimulation(uint32_t date);   // 0x006ACF70, shared
	virtual void DoMonthlySimulation();   // 0x006AE0C0
	virtual void ProtectionSetStationAvailabilityFlags(cISC4Occupant *station, uint32_t flags);   // 0x006AD190
	virtual bool ProtectionGetStationFunding(cISC4Occupant *station, int32_t *funding);   // 0x006AD6B0
	virtual bool ProtectionGetDispatchEffect(cISC4Occupant *station, ProtectionEffect *effect);   // 0x006AD720
	virtual uint32_t ProtectionGetDispatchType();   // 0x008CD450
	virtual bool ProtectionGetStationEffect(cISC4Occupant *station, ProtectionEffect *effect);   // 0x006AD7C0
	virtual void ProtectionSetStationBaseCallNumber(cISC4Occupant *station, uint32_t callNumber);   // 0x006AD170
	virtual void ProtectionProcessCell(int32_t tractX, int32_t tractZ, int value);   // 0x00657730, empty, shared
	virtual void ProtectionEndOfCycle();   // 0x006AD320

	// cISC4DispatchSource
	virtual bool CanHandleDispatchType(uint32_t type);   // 0x006ACFA0
	virtual bool GetDispatchesAtStation(cISC4Occupant *station, uint32_t *availabilityFlags, uint32_t *baseCallNumber, uint32_t *dispatchCount);   // 0x006ACFB0
	virtual bool GetDispatchAutomataProperties(const cISC4Occupant *station, uint32_t &unknown2, cGZPersistResourceKey &key, uint32_t &unknown4, const cS3DVector3 &position);   // 0x006AD5B0

	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x006AD250
	virtual bool Read(cIGZIStream &stream);   // 0x006AD2A0
	virtual uint32_t GetGZCLSID();   // 0x006ACEC0

	bool UpdateStrikingState(cISC4Occupant *station);   // 0x006ADBC0
	void ReadSimulatorTunableValues();   // 0x006ADDA0

	bool isInitialized;                                       // +0xc0, Init()
	int32_t refCount;                                         // +0xc4
	bool isLoaded;                                            // +0xc8, Read()
	cISC4FlammabilitySimulator *flammabilitySimulator;        // +0xcc, Init()
	cRZAutoRefCount<cSC4FirePlaneDispatchSource> firePlanes;  // +0xd0, Init()
	cSC4ResponseCurve efficiencyCurve;                        // +0xd4, GetStationEfficiency(): of the funding, both in percent
	SC4Percentage maxFundingPercentage;                       // +0xe4, Init() gives it to the department
	float strikeEfficiencyFactor;                             // +0xe8, GetStationEfficiency()
	SC4Percentage strikeEndFunding;                           // +0xec, UpdateStrikingState(): with this funding a strike ends
	cSC4ResponseCurve strikeChanceCurve;                      // +0xf0, GetChanceOfStrike(): of the funding, both in percent
	float noRoadAccessFactor;                                 // +0x100, GetStationEfficiency()
	int32_t maxStrikeDays;                                    // +0x104, UpdateStrikingState()

private:
	struct CheckLayout;
};

struct cSC4FireProtectionSimulator::CheckLayout
{
	typedef char AtInitialized[offsetof(cSC4FireProtectionSimulator, isInitialized) == 0xc0 ? 1 : -1];
	typedef char AtFirePlanes[offsetof(cSC4FireProtectionSimulator, firePlanes) == 0xd0 ? 1 : -1];
	typedef char AtChanceCurve[offsetof(cSC4FireProtectionSimulator, strikeChanceCurve) == 0xf0 ? 1 : -1];
	typedef char Size[sizeof(cSC4FireProtectionSimulator) == 0x108 ? 1 : -1];
};

#endif
