#ifndef SC4_CSC4POLICESIMULATOR_H
#define SC4_CSC4POLICESIMULATOR_H
// cSC4PoliceSimulator (0x168 bytes). SC4000/SC4Sim/source/SC4PoliceSimulator.cpp in the Mac builds, which give the names of the functions.
// Order of the virtual functions: class tables 0x00AB2490 (45 slots), 0x00AB2448 (cSC4ProtectionSimulator), 0x00AB2414 (cISC4DispatchSource) and
// 0x00AB23FC (cIGZSerializable). Names of the fields are ours. They are shown by the constructor (0x006E1F80) and the functions named beside them.
// "Shared": cSC4FireProtectionSimulator has the same address in its tables. The sources have those functions in that class.
#include <stddef.h>
#include "cISC4PoliceSimulator.h"
#include "cRZAutoRefCount.h"
#include "cSC4PoliceHelicopterDispatchSource.h"
#include "cSC4ProtectionSimulator.h"
#include "cSC4ResponseCurve.h"
#include "SC4Percentage.h"

class cISC4CrimeSimulator;
class cISCPropertyHolder;

class cSC4PoliceSimulator : public cISC4PoliceSimulator, public cSC4ProtectionSimulator
{
public:
	// The name is the game's (Mac symbols), the names of the values are ours.
	enum kUpdateCrimeType
	{
		kUnsolvedCrime = 0,
		kCrimeWithArrest = 1,
		kNewMonth = 2
	};

	cSC4PoliceSimulator();   // 0x006E1F80

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x006E0060
	virtual uint32_t AddRef();   // 0x0082BE80, shared
	virtual uint32_t Release();   // 0x006AD1B0, shared

	// cISC4PoliceSimulator
	virtual bool Init();   // 0x006E2740
	virtual bool Shutdown();   // 0x006E0310
	virtual cISC4SimGrid<short> *GetPolicePowerGrid() const;   // 0x006EFA50, shared
	virtual cISC4DepartmentBudget *GetDepartmentBudget() const;   // 0x00407BA0, shared
	virtual bool GetStationFunding(cISC4Occupant *pStation, int32_t *pFunding, SC4Percentage *pFundingPercent) const;   // 0x006E08D0, shared
	virtual bool SetStationFunding(cISC4Occupant *pStation, const SC4Percentage &sFundingPercentage);   // 0x006AD530, shared
	virtual cISC4DepartmentBudget *GetJailDepartmentBudget() const;   // 0x00441080
	virtual bool IsOnStrike();   // 0x006E0120, shared
	virtual SC4Percentage GetChanceOfStrike();   // 0x006E0F90
	virtual bool BeginStrike(cISC4Occupant *pStation);   // 0x006E0780
	virtual bool EndStrike();   // 0x006E0830
	virtual uint32_t GetStrikeStartDate();   // 0x006E0130, shared
	virtual uint32_t GetStrikeLength();   // 0x006E0140, shared
	virtual int32_t GetStrikingStations(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list);   // 0x006E1A00
	virtual bool IsStationOnStrike(cISC4Occupant *pStation);   // 0x006F6F30, shared
	virtual float GetAverageCoverage();   // 0x006E0200, shared
	virtual const float &GetPercentCoverage();   // 0x004778A0, shared
	virtual bool GetOccupantCoverage(cISC4Occupant *pStation, const SC4Percentage &effectiveness, float &distance, float &radius);   // 0x006E0940
	virtual int32_t GetPoliceStations(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list);   // 0x006E0180, shared
	virtual bool IsPoliceStation(cISC4Occupant *pBuilding) const;   // 0x006E01C0
	virtual float GetStationDispatchRadius(cISC4Occupant *pStation);   // 0x006E0F60, shared
	virtual uint32_t GetPoliceStationCount();   // 0x006ADA30, shared
	virtual SC4Percentage GetStationEfficiency(cISC4Occupant *pStation);   // 0x006E0E70
	virtual uint32_t GetTotalDispatchCount();   // 0x006E1390
	virtual int32_t ResetUnjailedCriminals();   // 0x006E0A00
	virtual int32_t GetJailCapacity();   // 0x0043FD10, slot 29
	virtual int32_t GetJailCapacity(cISC4Occupant *pJail);   // 0x006E0AC0, slot 28
	virtual int32_t GetJailPopulation();   // 0x00762700
	virtual int32_t GetCriminalCount();   // 0x00423650
	virtual int32_t GetJails(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list);   // 0x006E01A0
	virtual bool IsJail(cISC4Occupant *pBuilding) const;   // 0x006E01E0
	virtual int32_t GetArrestCount();   // 0x0074C6E0
	virtual uint32_t GetJailCount();   // 0x006E14B0
	virtual SC4Percentage GetJailedPercentage();   // 0x006E0B30
	virtual int64_t GetJailCurrentUpkeepCost(cISC4Occupant *pJail);   // 0x006E0A40
	virtual void ProcessMonthlyCrimeStats();   // 0x006E2B50
	virtual bool IsInJailbreak(cISC4Occupant *pJail);   // 0x006E1070
	virtual bool BeginJailbreak(cISC4Occupant *pJail);   // 0x006E1AF0
	virtual bool EndJailbreak(cISC4Occupant *pJail);   // 0x006E1C90
	virtual int32_t GetJailbreakBuildings(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list);   // 0x006E08A0
	virtual uint32_t GetPoliceStationArrestCount(cISC4Occupant *pStation);   // 0x006E14D0
	virtual uint32_t GetPoliceStationCrimeCount(cISC4Occupant *pStation);   // 0x006E1520

	// cSC4ProtectionSimulator
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x006E2920
	virtual ~cSC4PoliceSimulator();   // 0x006E17B0, which calls 0x006E16E0
	virtual void DoDailySimulation(uint32_t date);   // 0x006ACF70, shared
	virtual void DoMonthlySimulation();   // 0x006E2A80
	virtual void DoOccupantInserted(cISC4Occupant *occupant);   // 0x006E1DB0
	virtual void DoOccupantRemoved(cISC4Occupant *occupant);   // 0x006E1570
	virtual void DoOccupantChanged(cISC4Occupant *occupant);   // 0x006E0B80
	virtual void ProtectionSetStationAvailabilityFlags(cISC4Occupant *station, uint32_t flags);   // 0x006E02F0
	virtual bool ProtectionGetStationFunding(cISC4Occupant *station, int32_t *funding);   // 0x006E0C50
	virtual bool ProtectionGetDispatchEffect(cISC4Occupant *station, ProtectionEffect *effect);   // 0x006E0CB0
	virtual uint32_t ProtectionGetDispatchType();   // 0x004E13E0
	virtual bool ProtectionGetStationEffect(cISC4Occupant *station, ProtectionEffect *effect);   // 0x006E0D50
	virtual void ProtectionSetStationBaseCallNumber(cISC4Occupant *station, uint32_t callNumber);   // 0x006E02D0
	virtual void ProtectionProcessCell(int32_t tractX, int32_t tractZ, int value);   // 0x00657730, empty, shared
	virtual void ProtectionEndOfCycle();   // 0x006E0610

	// cISC4DispatchSource
	virtual bool CanHandleDispatchType(uint32_t type);   // 0x006E0210
	virtual bool GetDispatchesAtStation(cISC4Occupant *station, uint32_t *availabilityFlags, uint32_t *baseCallNumber, uint32_t *dispatchCount);   // 0x006E0220
	virtual bool GetDispatchAutomataProperties(const cISC4Occupant *station, uint32_t &unknown2, cGZPersistResourceKey &key, uint32_t &unknown4, const cS3DVector3 &position);   // 0x006E0C00

	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x006E03F0
	virtual bool Read(cIGZIStream &stream);   // 0x006E04E0
	virtual uint32_t GetGZCLSID();   // 0x006E0050

	static bool StaticShutdown(void *context);   // 0x006E0100, registered by Init()
	void ReadSimulatorTunableValues();   // 0x006E2110
	void RecalculateCriminalStatistics();   // 0x006E1240
	void ReleaseCriminals();   // inline in DoMonthlySimulation(), name is ours
	void CheckForStrikeStartOrEnd();   // 0x006E2570
	bool UpdateStrikingState(cISC4Occupant *station);   // 0x006E1830
	void CheckForJailbreakStart();   // 0x006E1190
	void CheckForJailbreakEnd();   // 0x006E11F0
	SC4Percentage GetChanceOfJailbreak(cISC4Occupant *jail);   // 0x006E10C0
	SC4Percentage CalculateJailEfficiency(cISCPropertyHolder *jail);   // 0x006E06E0
	cISC4Occupant *GetNearestStation(int cellX, int cellZ);   // 0x006E13F0
	void UpdatePoliceStationCrimeStats(cISC4Occupant *station, kUpdateCrimeType type);   // 0x006E2610

	bool isInitialized;                                               // +0xc0, Init()
	bool isLoaded;                                                    // +0xc1, Read()
	int32_t refCount;                                                 // +0xc4
	cRZAutoRefCount<cSC4PoliceHelicopterDispatchSource> helicopters;  // +0xc8, Init()
	cISC4CrimeSimulator *crimeSimulator;                              // +0xcc, Init()
	cISC4DepartmentBudget *jailDepartmentBudget;                      // +0xd0, GetJailDepartmentBudget()
	SC4OccupantList jails;                                            // +0xd4, GetJails()
	int32_t jailCapacity;                                             // +0xd8, GetJailCapacity()
	int32_t jailPopulation;                                           // +0xdc, GetJailPopulation()
	int32_t criminals;                                                // +0xe0, GetCriminalCount()
	int32_t arrestsLastMonth;                                         // +0xe4, GetArrestCount(), ProcessMonthlyCrimeStats()
	int32_t crimesLastMonth;                                          // +0xe8, ProcessMonthlyCrimeStats()
	int32_t arrests;                                                  // +0xec, this one and the next: in this month so far, DoMessage()
	int32_t crimes;                                                   // +0xf0
	int32_t unsolvedCrimes;                                           // +0xf4, since the last ResetUnjailedCriminals()
	SC4OccupantList fundedJails;                                      // +0xf8, DoOccupantInserted(): with an entry in the budget
	SC4Percentage maxCriminalsFactor;                                 // +0xfc, ResetUnjailedCriminals(): of the capacity of the jails
	cSC4ResponseCurve efficiencyCurve;                                // +0x100, GetStationEfficiency(): of the funding, both in percent
	cSC4ResponseCurve jailEfficiencyCurve;                            // +0x110, CalculateJailEfficiency(): of the funding, both in percent
	SC4Percentage maxFundingPercentage;                               // +0x120, Init() gives it to the departments
	SC4Percentage releaseFactor;                                      // +0x124, DoMonthlySimulation(): of the criminals, every month
	SC4Percentage strikeEfficiencyFactor;                             // +0x128, GetStationEfficiency()
	int32_t maxStrikeDays;                                            // +0x12c, UpdateStrikingState()
	SC4Percentage strikeEndFunding;                                   // +0x130, UpdateStrikingState(): with this funding a strike ends
	cSC4ResponseCurve strikeChanceCurve;                              // +0x134, GetChanceOfStrike(): of the funding, both in percent
	int32_t arrestThreshold;                                          // +0x144, DoMessage(): with more protection a crime leads to an arrest
	cSC4ResponseCurve jailbreakChanceCurve;                           // +0x148, GetChanceOfJailbreak(): of the jailed percentage, both in percent
	float minEscapeFactor;                                            // +0x158, BeginJailbreak(): of the capacity of the jail
	float maxEscapeFactor;                                            // +0x15c
	SC4Percentage jailbreakEndPercentage;                             // +0x160, CheckForJailbreakEnd(): of the jailed percentage
	SC4OccupantList jailbreaks;                                       // +0x164, GetJailbreakBuildings()

private:
	struct CheckLayout;
};

struct cSC4PoliceSimulator::CheckLayout
{
	typedef char AtInitialized[offsetof(cSC4PoliceSimulator, isInitialized) == 0xc0 ? 1 : -1];
	typedef char AtHelicopters[offsetof(cSC4PoliceSimulator, helicopters) == 0xc8 ? 1 : -1];
	typedef char AtJails[offsetof(cSC4PoliceSimulator, jails) == 0xd4 ? 1 : -1];
	typedef char AtEfficiencyCurve[offsetof(cSC4PoliceSimulator, efficiencyCurve) == 0x100 ? 1 : -1];
	typedef char AtChanceCurve[offsetof(cSC4PoliceSimulator, strikeChanceCurve) == 0x134 ? 1 : -1];
	typedef char Size[sizeof(cSC4PoliceSimulator) == 0x168 ? 1 : -1];
};

#endif
