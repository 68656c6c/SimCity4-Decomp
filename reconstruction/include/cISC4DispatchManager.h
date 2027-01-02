#ifndef SC4_CISC4DISPATCHMANAGER_H
#define SC4_CISC4DISPATCHMANAGER_H
// cISC4DispatchManager: 23 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
#include <list>
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cS3DVector3.h"
#include "gzcom.h"

class cISC4Automaton;
class cISC4DispatchSource;
class cISC4Occupant;
class cISC4PylonOccupant;
class cISC4ViewObject3D;
struct cGZPersistResourceKey;

class cISC4DispatchManager : public cIGZUnknown
{
public:
	// What a vehicle that was sent out does. The name of the enum is from the Mac builds, those of the values are ours, after the texts
	// that cSC4EmergencyVehicle::GetDebugExtraText() (0x00532290) has for them.
	enum tDispatchState
	{
		kDispatchAtStation,
		kDispatchRouteBlocked,
		kDispatchDone,
		kDispatchEnRoute,
		kDispatchNoResources,
		kDispatchHandlingEvent,
		kDispatchReturningHome
	};

	// What GetDispatchInfo() tells about a dispatch (0x2c bytes). The names of the fields are ours, from 0x006F5A40, 0x006F5C30 and 0x006F61F0.
	class DispatchInfo
	{
	public:
		int32_t field_0x00;
		int32_t field_0x04;
		uint32_t callNumber;       // +0x08, of the vehicle
		int32_t field_0x0c;
		bool isActive;             // +0x10, the vehicle has an effect where it is
		cS3DVector3 position;      // +0x14
		cISC4Occupant *station;    // +0x20, where the vehicle comes from
		int32_t field_0x24;
		int32_t field_0x28;
	};

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual bool CanDispatch(int32_t type, float param_2, float param_3) = 0;
	virtual uint32_t Dispatch(int32_t type, float param_2, float param_3) = 0;
	virtual bool RevokeDispatchByID(uint32_t id) = 0;
	virtual bool RevokeDispatchByPylon(cISC4PylonOccupant *pPylon) = 0;
	virtual bool RevokeAllDispatches(int32_t type) = 0;
	virtual bool GetDispatchInfo(int32_t type, DispatchInfo &info) = 0;   // slot 10
	virtual uint32_t GetDispatchCount(int32_t type) = 0;
	virtual uint32_t GetDispatchIDArray(int32_t type, uint32_t *buffer, uint32_t &bufferSize) = 0;
	virtual void RegisterDispatchSource(cISC4DispatchSource *pSource) = 0;
	virtual void UnregisterDispatchSource(cISC4DispatchSource *pSource) = 0;
	virtual cISC4DispatchSource *GetDispatchSource(int32_t type) = 0;
	virtual bool BeginDispatchTool(int32_t type) = 0;
	virtual bool EndDispatchTool(int32_t type) = 0;
	virtual cISC4PylonOccupant *GetActivePylon() = 0;
	virtual void SetActivePylon(cISC4PylonOccupant *pPylon) = 0;
	virtual cISC4Automaton *GetAutomatonFromPylon(cISC4PylonOccupant *pPylon) = 0;   // slot 20
	virtual uint32_t GetAvailablePylonCount(int32_t type) = 0;
	virtual cISC4ViewObject3D *GetDispatchVehicleView() = 0;
};

// cISC4DispatchSource: something with stations that send vehicles, 12 slots. gzcom-dll has only the name. The methods are from the Mac builds, their order
// is that of the class tables of cSC4ProtectionSimulator (0x00AB2ADC), cSC4FireProtectionSimulator (0x00AB10E8) and cSC4PoliceSimulator (0x00AB2414).
class cISC4DispatchSource : public cIGZUnknown
{
public:
	virtual bool CanHandleDispatchType(uint32_t type) = 0;   // slot 3
	virtual bool CanDispatch(float x, float z, bool *canDispatch) = 0;
	virtual uint32_t GetMaxPossibleDispatchCount() = 0;
	virtual bool GetStations(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list) = 0;
	// The vehicles that are at the station (a bit for each), the call number of its first vehicle, and how many it has. 0x006ACFB0 accepts 0 for each.
	virtual bool GetDispatchesAtStation(cISC4Occupant *station, uint32_t *availabilityFlags, uint32_t *baseCallNumber, uint32_t *dispatchCount) = 0;
	virtual cISC4Occupant *DispatchFromNearestStation(float x, float z, uint32_t *callNumber) = 0;
	virtual bool DispatchFromStation(cISC4Occupant *station, uint32_t *callNumber) = 0;
	virtual bool RevokeDispatchFromStation(cISC4Occupant *station, uint32_t callNumber) = 0;   // slot 10
	virtual bool GetDispatchAutomataProperties(const cISC4Occupant *station, uint32_t &unknown2, cGZPersistResourceKey &key, uint32_t &unknown4, const cS3DVector3 &position) = 0;
};

#endif
