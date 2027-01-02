#ifndef SC4_CSC4PROTECTIONSIMULATOR_H
#define SC4_CSC4PROTECTIONSIMULATOR_H
// cSC4ProtectionSimulator (0xb8 bytes): what the simulators of the fire stations and of the police stations have in common. They have this class at +8.
// SC4000/SC4Sim/source/SC4ProtectionSimulator.cpp in the Mac builds, which give the names of the functions and of ProtectionEffect.
// Order of the virtual functions: class tables 0x00AB2B10 (18 slots), 0x00AB2ADC (12 slots, cISC4DispatchSource) and 0x00AB2AC4 (6 slots, cIGZSerializable);
// the names of the slots that are empty here are from the tables of cSC4FireProtectionSimulator (0x00AB1118) and cSC4PoliceSimulator (0x00AB2448).
// Names of the fields are ours. They are shown by the constructor (0x006F6900), ProtectionInit() (0x006F6BC0) and the functions named beside them.
#include <stddef.h>
#include <vector>
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4DispatchManager.h"
#include "cISC4SimGrid.h"
#include "cRZRandom.h"
#include "RandomIterator.h"
#include "SC4LoadSave.h"

class cIGZMessageServer2;
class cISC4BudgetSimulator;
class cISC4City;
class cISC4DepartmentBudget;
class cISC4ZoneManager;

class cSC4ProtectionSimulator : public cIGZMessageTarget2, public cISC4DispatchSource, public cIGZSerializable
{
public:
	// What a station, or a vehicle that it has sent, does for the places around it. The names of the fields are ours.
	struct ProtectionEffect
	{
		float x;                                  // +0x00
		float z;
		float radius;                             // +0x08, AdjustProtectionEffect() multiplies this one and the next two
		int32_t strength;                         // +0x0c, in the middle
		int32_t strengthAtEdge;                   // +0x10
		int32_t field_0x14;
	};

	cSC4ProtectionSimulator();   // 0x006F6900

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x006F62C0

	virtual ~cSC4ProtectionSimulator();   // slot 4, 0x006F65D0
	virtual void DoDailySimulation(uint32_t date);   // 0x006F6A70
	virtual void DoMonthlySimulation();   // 0x00407990, empty
	virtual void DoOccupantInserted(cISC4Occupant *occupant);   // 0x006F6610
	virtual void DoOccupantRemoved(cISC4Occupant *occupant);   // 0x006F64F0
	virtual void DoOccupantChanged(cISC4Occupant *occupant);   // 0x006F6250
	virtual void ProtectionSetStationAvailabilityFlags(cISC4Occupant *station, uint32_t flags) = 0;   // slot 10, a bit for each vehicle
	virtual bool ProtectionGetStationFunding(cISC4Occupant *station, int32_t *funding) = 0;
	virtual bool ProtectionGetDispatchEffect(cISC4Occupant *station, ProtectionEffect *effect) = 0;
	virtual uint32_t ProtectionGetDispatchType() = 0;
	virtual bool ProtectionGetStationEffect(cISC4Occupant *station, ProtectionEffect *effect) = 0;
	virtual void ProtectionSetStationBaseCallNumber(cISC4Occupant *station, uint32_t callNumber) = 0;
	virtual void ProtectionProcessCell(int32_t tractX, int32_t tractZ, int value) = 0;
	virtual void ProtectionEndOfCycle() = 0;   // slot 17

	// cISC4DispatchSource
	virtual bool CanDispatch(float x, float z, bool *canDispatch);   // 0x006F5A80
	virtual uint32_t GetMaxPossibleDispatchCount();   // 0x006F5B00
	virtual bool GetStations(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list);   // 0x006F6A50, a name from the class tables of the Mac builds that fits what it does
	virtual cISC4Occupant *DispatchFromNearestStation(float x, float z, uint32_t *callNumber);   // 0x006F5B40
	virtual bool DispatchFromStation(cISC4Occupant *station, uint32_t *callNumber);   // 0x006F5570
	virtual bool RevokeDispatchFromStation(cISC4Occupant *station, uint32_t callNumber);   // 0x006F56E0

	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x006F5850
	virtual bool Read(cIGZIStream &stream);   // 0x006F5920

	bool ProtectionInit();   // 0x006F6BC0
	bool ProtectionShutdown();   // 0x006F56F0
	static void __stdcall AdjustProtectionEffect(ProtectionEffect *effect, float factor);   // 0x006F56A0
	bool ReturnDispatchToStation(cISC4Occupant *station, uint32_t callNumber);   // 0x006F5620
	void DoDispatchActivated(uint32_t dispatchID, bool isActive);   // 0x006F61F0
	void DoDispatchEnd(uint32_t dispatchID);   // 0x006F5A40
	void UpdateUnadjustedProtectionGrid();   // 0x006F5C30
	void UpdateBothGridsByPosition(float x, float z, float radius);   // 0x006F6110
	uint32_t CopyOccupants(SC4OccupantList &to, const SC4OccupantList &from);   // 0x006DFC70, name is ours; returns their number
	// The Mac builds have these three names, but the pairing is less certain than that of the others.
	int CalculateAndWriteAdjustedGridDataByCell(int32_t tractX, int32_t tractZ, const std::vector<std::vector<int16_t> > &unadjusted, std::vector<std::vector<uint8_t> > &adjusted);   // 0x006F5E40
	void CalculateAndWriteAdjustedGridDataByCell(int32_t tractX, int32_t tractZ, int32_t radius, const std::vector<std::vector<int16_t> > &unadjusted, std::vector<std::vector<uint8_t> > &adjusted);   // 0x006F5EB0
	bool IsProtectionGridCellZoned(int32_t tractX, int32_t tractZ, const std::vector<std::vector<int8_t> > &zones);   // 0x006F6180

	cRZRandom random;                             // +0x10
	int32_t tractsPerDay;                         // +0x28, DoDailySimulation()
	int32_t tractSize;                            // +0x2c, in cells, IsProtectionGridCellZoned()
	int32_t daysPerCycle;                         // +0x30, ProtectionInit()
	RandomIterator tractIterator;                 // +0x34
	cISC4City *city;                              // +0x64
	cIGZMessageServer2 *messageServer;            // +0x68
	cISC4BudgetSimulator *budgetSimulator;        // +0x6c
	cISC4ZoneManager *zoneManager;                // +0x70
	cISC4DepartmentBudget *departmentBudget;      // +0x74, cSC4FireProtectionSimulator::GetDepartmentBudget()
	cISC4SimGrid<uint8_t> *protectionGrid;        // +0x78, cSC4FireProtectionSimulator::GetFireProtectionGrid()
	cISC4SimGrid<int16_t> *unadjustedGrid;        // +0x7c, before the multiplication by adjustment
	SC4OccupantList stations;                     // +0x80, GetStations()
	int32_t zonedTracts;                          // +0x84, this one and the next two: in this cycle so far, DoDailySimulation()
	int32_t zonedTotal;                           // +0x88
	int32_t coveredTracts;                        // +0x8c
	float averageCoverage;                        // +0x90, cSC4FireProtectionSimulator::GetAverageCoverage()
	float percentCoverage;                        // +0x94, cSC4FireProtectionSimulator::GetPercentCoverage()
	float adjustment;                             // +0x98, CalculateAndWriteAdjustedGridDataByCell()
	bool isOnStrike;                              // +0x9c, cSC4FireProtectionSimulator::IsOnStrike()
	uint32_t strikeStartDate;                     // +0xa0, cSC4FireProtectionSimulator::GetStrikeStartDate()
	uint32_t nextCallNumber;                      // +0xa4, one more than the highest call number of a vehicle, DoOccupantInserted()
	uint32_t budgetPurpose;                       // +0xa8, of the stations, for GetBudgetItemForPurpose()
	int32_t field_0xac;
	int32_t field_0xb0;

private:
	struct CheckLayout;
};

struct cSC4ProtectionSimulator::CheckLayout
{
	typedef char EffectSize[sizeof(ProtectionEffect) == 0x18 ? 1 : -1];
	typedef char AtRandom[offsetof(cSC4ProtectionSimulator, random) == 0x10 ? 1 : -1];
	typedef char AtIterator[offsetof(cSC4ProtectionSimulator, tractIterator) == 0x34 ? 1 : -1];
	typedef char AtStations[offsetof(cSC4ProtectionSimulator, stations) == 0x80 ? 1 : -1];
	typedef char AtPurpose[offsetof(cSC4ProtectionSimulator, budgetPurpose) == 0xa8 ? 1 : -1];
	typedef char Size[sizeof(cSC4ProtectionSimulator) == 0xb8 ? 1 : -1];
};

#endif
