#include <hash_set>
#include <vector>
#include "cRZAutoRefCount.h"
#include "cISC4AutomataManager.h"
#include "cISC4Automaton.h"
#include "cISC4CitySituationAdvice.h"

struct cPointerHash_0052A1E0
{
	size_t operator()(cISC4Automaton *automaton) const { return reinterpret_cast<size_t>(automaton); }
};
typedef std::hash_set<cISC4Automaton *, cPointerHash_0052A1E0> cAutomatonSet_0052A1E0;

extern cISC4AutomataManager *gVehicleManager_0052A1E0;   // 0x00B43D44

class cSC4CitySituationManager_0052A1E0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	char pad_0x004[0xa04];
	cAutomatonSet_0052A1E0 trackedAutomata;                      // +0xa08
	bool GetInstancesOfGroup(const std::vector<unsigned> &groups, cAutomatonSet_0052A1E0 &automata);   // 0x00525640
	__forceinline bool IsIdle(cISC4Automaton *automaton)
	{
		if (automaton && automaton->CheckAutomataFlag(2) && !automaton->CheckAutomataFlag(1) && !automaton->CheckAutomataFlag(0x8000000)
			&& !automaton->CheckAutomataFlag(0x10000000))
		{
			int behavior = reinterpret_cast<int>(automaton->GetBehavior());
			return behavior != 0x34 && behavior != 0x14;
		}
		return false;
	}
	cRZAutoRefCount<cISC4Automaton> PickAutomaton(cISC4CitySituationAdvice *situation);
};
#pragma code_seg(".text$0052A1E0")
// Picks an automaton of the situation's group that is not in use by another situation.
cRZAutoRefCount<cISC4Automaton> cSC4CitySituationManager_0052A1E0::PickAutomaton(cISC4CitySituationAdvice *situation)
{
	cRZAutoRefCount<cISC4Automaton> result;
	cAutomatonSet_0052A1E0 candidates(100);
	const std::vector<unsigned> *groups = situation->GetAutomataGroups();
	GetInstancesOfGroup(*groups, candidates);
	cAutomatonSet_0052A1E0::iterator it;
	for (it = candidates.begin(); it != candidates.end(); ++it)
	{
		cISC4Automaton *automaton = *it;
		if (IsIdle(automaton) && trackedAutomata.count(automaton) == 0)
		{
			result = automaton;
			break;
		}
	}
	gVehicleManager_0052A1E0->ReleaseAutomatonSet(reinterpret_cast<void *>(&candidates));
	return result;
}
#pragma code_seg()
