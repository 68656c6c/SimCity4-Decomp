// cSC4FireTruck::SetDispatchState: once the truck has arrived, a fire crew gets out when there is a fire or a toxic spill to fight;
// when its route is blocked, a new crew is made and sent to work at once; in every other state the crew is taken away.
// Names from the Mac symbols; the parameter types of the helpers and the names of the locals are inferred.
#include "cISC4AutomataManager.h"
#include "cISC4City.h"
#include "cRZAutoRefCount.h"
#include "cSC4EmergencyVehicle.h"

class cSC4FireTruck;

// A cISC4Automaton like the truck; only the slots used here are declared, so that cl can create one.
class cSC4SimFireCrew : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	cSC4SimFireCrew(cSC4FireTruck *truck);
	void SetupFireCrew();
	static void *operator new(size_t size);
	char pad_0x004[0x2c4 - 0x4];
};

extern cISC4City *DAT_00b43cec_005336C0;

class cSC4FireTruck : public cSC4EmergencyVehicle
{
public:
	virtual void SetDispatchState(uint32_t state);
	void GetFireCount(int32_t &count, int32_t &total);
	void GetToxicSpillCount(int32_t &count, int32_t &total);
	void CreateFireCrew();
	void ReleaseFireCrew();
	char pad_0x2d8[0x2e0 - 0x2d8];
	cRZAutoRefCount<cSC4SimFireCrew> fireCrew;      // +0x2e0
};

#pragma code_seg(".text$005336C0")
void cSC4FireTruck::SetDispatchState(uint32_t state)
{
	cSC4EmergencyVehicle::SetDispatchState(state);
	if (FindState(0x10))
		return;
	// codegen-only: the flag is inferred. cl folds it, but it leaves a second jump to the last block, which puts that block at the end.
	bool releaseCrew = false;
	switch (GetDispatchState())
	{
	case cISC4DispatchManager::kDispatchHandlingEvent:
	{
		ReleaseFireCrew();
		int32_t fireTotal;
		{
			int32_t count;
			GetFireCount(count, fireTotal);
		}
		{
			int32_t spillTotal, count;
			GetToxicSpillCount(count, spillTotal);
			// GetBehavior() gives the number of the state (0x00509920), its declared result type is wrong
			if (fireTotal > 0 || spillTotal > 0 || reinterpret_cast<uint32_t>(GetBehavior()) == 0x10)
				CreateFireCrew();
		}
		break;
	}
	case cISC4DispatchManager::kDispatchRouteBlocked:
		ReleaseFireCrew();
		fireCrew = new cSC4SimFireCrew(this);
		DAT_00b43cec_005336C0->GetPedestrianManager()->AddAutomaton(reinterpret_cast<cISC4Automaton *>(fireCrew.p));
		fireCrew->SetupFireCrew();
		break;
	default:
		releaseCrew = true;
		break;
	}
	if (releaseCrew)
		ReleaseFireCrew();
}
#pragma code_seg()
