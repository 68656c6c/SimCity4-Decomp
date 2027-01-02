#ifndef SC4_CSC4POLICEHELICOPTERDISPATCHSOURCE_H
#define SC4_CSC4POLICEHELICOPTERDISPATCHSOURCE_H
// cSC4PoliceHelicopterDispatchSource (0x28 bytes): the stations that send police helicopters. cSC4PoliceSimulator::Init() (0x006E2740) makes one.
// SC4000/SC4Sim/source/SC4PoliceHelicopterDispatchSource.cpp in the Mac builds, which give the names of the functions.
// Order of the virtual functions: class tables 0x00AB22D0 (18 slots), 0x00AB22BC (4 slots, cIGZMessageTarget2) and 0x00AB22A4 (6 slots, cIGZSerializable).
// Names of the fields are ours. They are shown by the constructor (0x006DFF70), Init() (0x006DF8C0) and the functions named beside them.
// "Shared": cSC4FirePlaneDispatchSource (0x00AB1008), which has the same layout, has the same address in its table. The sources have those functions in that class.
#include <stddef.h>
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC4DispatchManager.h"
#include "SC4LoadSave.h"

class cIGZMessageServer2;
class cISC4City;

class cSC4PoliceHelicopterDispatchSource : public cISC4DispatchSource, public cIGZMessageTarget2, public cIGZSerializable
{
public:
	cSC4PoliceHelicopterDispatchSource();   // 0x006DFF70

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x006AC550, shared
	virtual uint32_t AddRef();   // 0x004F7BA0, shared
	virtual uint32_t Release();   // 0x006DFAF0, shared

	// cISC4DispatchSource
	virtual bool CanHandleDispatchType(uint32_t type);   // 0x006DF760, shared
	virtual bool CanDispatch(float x, float z, bool *canDispatch);   // 0x006AC9C0, shared
	virtual uint32_t GetMaxPossibleDispatchCount();   // 0x006DFB20, shared
	virtual bool GetStations(std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > &list);   // 0x006E0010, shared
	virtual bool GetDispatchesAtStation(cISC4Occupant *station, uint32_t *availabilityFlags, uint32_t *baseCallNumber, uint32_t *dispatchCount);   // 0x006DF770
	virtual cISC4Occupant *DispatchFromNearestStation(float x, float z, uint32_t *callNumber);   // 0x006DFB60, shared
	virtual bool DispatchFromStation(cISC4Occupant *station, uint32_t *callNumber);   // 0x006DFA00
	virtual bool RevokeDispatchFromStation(cISC4Occupant *station, uint32_t callNumber);   // 0x006DF8B0
	virtual bool GetDispatchAutomataProperties(const cISC4Occupant *station, uint32_t &unknown2, cGZPersistResourceKey &key, uint32_t &unknown4, const cS3DVector3 &position);   // 0x006DFAC0

	virtual ~cSC4PoliceHelicopterDispatchSource();   // slot 12, 0x006DFFD0
	virtual void DoOccupantInserted(cISC4Occupant *occupant);   // 0x006DFD20
	virtual void DoOccupantRemoved(cISC4Occupant *occupant);   // 0x006ACB60, shared
	virtual void DoDispatchBegin(uint32_t dispatchID);   // 0x00648F10, empty
	virtual void DoDispatchActivated(uint32_t dispatchID, bool isActive);   // 0x006ACAC0, shared
	virtual void DoDispatchEnd(uint32_t dispatchID);   // slot 17, 0x006DF9C0

	// cIGZMessageTarget2
	virtual bool DoMessage(cIGZMessage2 *message);   // 0x006AC5C0, shared

	// cIGZSerializable
	virtual bool Write(cIGZOStream &stream);   // 0x006AC930, shared
	virtual bool Read(cIGZIStream &stream);   // 0x006DF970
	virtual uint32_t GetGZCLSID();   // 0x006DF750

	// The Mac builds have the next three names, but the pairing is less certain than that of the others.
	bool Init();   // 0x006DF8C0, shared
	bool Shutdown();   // 0x006AC860, shared
	bool ReturnDispatchToStation(cISC4Occupant *station, uint32_t callNumber);   // 0x006DF820

	bool isInitialized;                           // +0x0c, Init()
	int32_t refCount;                             // +0x10
	uint32_t dispatchType;                        // +0x14, CanHandleDispatchType(); 6 for the helicopters
	cISC4City *city;                              // +0x18
	SC4OccupantList stations;                     // +0x1c, GetStations()
	cIGZMessageServer2 *messageServer;            // +0x20
	uint32_t nextCallNumber;                      // +0x24, one more than the highest call number of a helicopter, DoOccupantInserted()

private:
	struct CheckLayout;
};

struct cSC4PoliceHelicopterDispatchSource::CheckLayout
{
	typedef char AtInitialized[offsetof(cSC4PoliceHelicopterDispatchSource, isInitialized) == 0xc ? 1 : -1];
	typedef char AtStations[offsetof(cSC4PoliceHelicopterDispatchSource, stations) == 0x1c ? 1 : -1];
	typedef char Size[sizeof(cSC4PoliceHelicopterDispatchSource) == 0x28 ? 1 : -1];
};

#endif
