#ifndef SC4_CSC4EMERGENCYVEHICLE_H
#define SC4_CSC4EMERGENCYVEHICLE_H
// cSC4EmergencyVehicle (0x2d8 bytes): a vehicle that a station sends out: base class of cSC4FireTruck, cSC4PatrolCar and cSC4Ambulance.
// SC4000/SC4Automata/source/SC4EmergencyVehicle.cpp in the Mac builds, which give the names of the functions and of their argument types.
// Order of the virtual functions: class tables 0x00A981E0 (199 slots), 0x00A98158, 0x00A9813C, 0x00A980D8, 0x00A980C4 and 0x00A980B4.
// Names of the fields are ours. They are shown by the constructor (0x00532190), Shutdown(), Write() and Read(), and the functions named beside them.
#include <stddef.h>
#include "cISC4AutomataController.h"
#include "cISC4DispatchManager.h"
#include "cRZAutoRefCount.h"
#include "cS3DVector3.h"
#include "cSC4Vehicle.h"

class cSC4EmergencyVehicle : public cSC4Vehicle
{
public:
	// States of its own, for SetState() and PushState(); DoStateTick() calls one function for each. The names are ours, after these functions.
	// Two states of the base class are treated here as well: 0x10, driven by the player, and 0x34, in which the lights are on (the rest about it is open).
	enum { kStateEnRoute = 100, kStateRepathing, kStateHandlingEvent, kStateTeleport };

	cSC4EmergencyVehicle();   // 0x00532190

	virtual bool Init();   // 0x0052F130
	virtual bool Shutdown();   // 0x0052F380
	virtual uint16_t GetCallNumber() const;   // 0x00505030
	virtual void SetCallNumber(uint16_t value);   // 0x00505040
	virtual void SetDispatchState(uint32_t value);   // 0x0052FF60, the enum cISC4DispatchManager::tDispatchState in the Mac build
	virtual uint32_t GetDispatchState() const;   // 0x00505020
	virtual void ReturnToSourceOccupant();   // 0x0052F330
	virtual bool HandlePlayerDriveCommand(int32_t command, bool pressed);   // 0x0052F780
	virtual bool DoAnimationTick(uint32_t time, float elapsed);   // 0x0052F3F0
	virtual bool ShouldCollide(cSC4Automaton *other);   // 0x005304B0
	virtual void HandleReachedRouteDestination();   // 0x0052F210
	virtual void HandleDispatched(const cS3DVector3 &position, cISC4Occupant *occupant);   // 0x005329B0
	virtual cRZString &GetDebugExtraText() const;   // 0x00532290
	virtual void UpdateAttraction();   // 0x0052F730
	virtual bool DoStateTick(float elapsed);   // 0x0052F490
	virtual bool HandleEnterState(tAutomataState *state);   // 0x0052F7C0
	virtual bool HandleExitState(const tAutomataState *state);   // 0x0052F1C0
	virtual bool DoPlayerDriveTick(float elapsed);   // 0x0052F1B0, calls the one of cSC4Vehicle
	virtual void HandleNetworkOccupantRemoved();   // 0x0052F300
	virtual const cS3DVector3 &GetDispatchDestination() const;   // 0x00505050
	virtual bool CloseEnoughToDispatchDestination() const;   // 0x0052F9A0
	virtual bool ShowMotionBlur(bool show);   // 0x004FC900, gives true

	// __purecall in the class table; fire trucks 0x008CD450 (gives 1), patrol cars 0x004E13E0 (0), ambulances 0x00505070 (7)
	virtual uint32_t GetDispatchType() const;   // slot 192
	virtual float GetEffectiveRadius() const;   // __purecall too; fire trucks 0x00532BF0, patrol cars 0x00543BC0, ambulances 0x00504BE0
	virtual void ShowEmergencyLights(bool show);   // 0x00530AF0
	virtual bool DoEnRouteTick(float elapsed);   // 0x0052FD50   slot 195
	virtual bool DoRepathingTick(float elapsed);   // 0x0052FE50
	virtual bool DoHandlingEventTick(float elapsed);   // 0x004FC900, gives true
	virtual bool DoTeleportTick(float elapsed);   // 0x0052F570, once it has faded out, it drives back to its source; removed when it has none, is near it, or finds no way

	// cSC4Occupant
	virtual bool Write(cIGZOStream &stream);   // 0x0052FA60
	virtual bool Read(cIGZIStream &stream);   // 0x0052FAE0

	virtual ~cSC4EmergencyVehicle();   // 0x00504EF0, does not release sourceOccupant

	bool ValidateNetworkOccupant();   // 0x0052F870, looks for the piece of network at its position when it has none
	void SendPathBlockedMessage();   // 0x0052F910
	void AppendRouteToNearbyRoad(int32_t cellX, int32_t cellZ, const cS3DVector3 &destination);   // 0x00532660

	cS3DVector3 dispatchDestination;              // +0x2b8, GetDispatchDestination()
	cISC4Occupant *sourceOccupant;                // +0x2c4, counted, the station that sent it, HandleDispatched()
	uint8_t repathAttempts;                       // +0x2c8, GetDebugExtraText() gives the name
	uint16_t callNumber;                          // +0x2ca, GetCallNumber()
	uint32_t dispatchState;                       // +0x2cc, a cISC4DispatchManager::tDispatchState, GetDispatchState()
	cRZAutoRefCount<cIS3DModelInstanceAnimated> emergencyLights;   // +0x2d0, set while they are on, ShowEmergencyLights()
	cRZAutoRefCount<cISC4AutomataController> pulloverController;   // +0x2d4, of the template automata_pullover, ShowEmergencyLights()

private:
	struct CheckLayout;
};

struct cSC4EmergencyVehicle::CheckLayout
{
	typedef char AtDestination[offsetof(cSC4EmergencyVehicle, dispatchDestination) == 0x2b8 ? 1 : -1];
	typedef char AtSource[offsetof(cSC4EmergencyVehicle, sourceOccupant) == 0x2c4 ? 1 : -1];
	typedef char AtCallNumber[offsetof(cSC4EmergencyVehicle, callNumber) == 0x2ca ? 1 : -1];
	typedef char AtState[offsetof(cSC4EmergencyVehicle, dispatchState) == 0x2cc ? 1 : -1];
	typedef char AtLights[offsetof(cSC4EmergencyVehicle, emergencyLights) == 0x2d0 ? 1 : -1];
	typedef char Size[sizeof(cSC4EmergencyVehicle) == 0x2d8 ? 1 : -1];
};

#endif
