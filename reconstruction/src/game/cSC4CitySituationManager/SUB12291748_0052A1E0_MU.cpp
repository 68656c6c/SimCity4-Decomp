#include <hash_set>
#include <vector>

#define SLOT(n) virtual void vfn_##n();
#define SLOT4(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)
class cISC4CitySituationAdvice_0052A1E0
{
public:
	virtual bool QueryInterface(unsigned id, void **object);
	virtual unsigned AddRef();
	virtual unsigned Release();
	SLOT(0x0c) SLOT4(0x1) SLOT4(0x2)
	virtual const std::vector<unsigned> *GetAutomataGroups() const;   // +0x30
};

class cISC4Automaton_0052A1E0
{
public:
	virtual bool QueryInterface(unsigned id, void **object);
	virtual unsigned AddRef();
	virtual unsigned Release();
	SLOT(0x0c) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT4(0x6) SLOT(0x70) SLOT(0x74) SLOT(0x78)
	virtual bool CheckAutomataFlag(unsigned flag);         // +0x7c
	SLOT4(0x8) SLOT4(0x9) SLOT4(0xa) SLOT4(0xb) SLOT4(0xc) SLOT4(0xd) SLOT(0xe0) SLOT(0xe4) SLOT(0xe8)
	virtual int GetBehavior();
};

struct cPointerHash_0052A1E0
{
	size_t operator()(cISC4Automaton_0052A1E0 *automaton) const { return reinterpret_cast<size_t>(automaton); }
};
typedef std::hash_set<cISC4Automaton_0052A1E0 *, cPointerHash_0052A1E0> cAutomatonSet_0052A1E0;

class cISC4AutomataManager_0052A1E0
{
public:
	SLOT4(0x0) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT4(0x6) SLOT4(0x7) SLOT(0x80)
	virtual void ReleaseAutomatonSet(cAutomatonSet_0052A1E0 &automata);   // +0x84
};
extern cISC4AutomataManager_0052A1E0 *gVehicleManager_0052A1E0;   // 0x00B43D44

template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	~cRZAutoRefCount() { if (p) p->Release(); }
	cRZAutoRefCount(const cRZAutoRefCount &other) : p(other.p) { if (p) p->AddRef(); }
	cRZAutoRefCount &operator=(T *object)
	{
		if (object != p)
		{
			T *old = p;
			if (object)
				object->AddRef();
			p = object;
			if (old)
				old->Release();
		}
		return *this;
	}
	T *p;
};

class cSC4CitySituationManager_0052A1E0
{
public:
	SLOT4(0x0) SLOT4(0x1) SLOT4(0x2) SLOT4(0x3) SLOT4(0x4) SLOT4(0x5) SLOT(0x60) SLOT(0x64) SLOT(0x68) SLOT(0x6c)
	char pad_0x004[0xa04];
	cAutomatonSet_0052A1E0 trackedAutomata;                      // +0xa08
	bool GetInstancesOfGroup(const std::vector<unsigned> &groups, cAutomatonSet_0052A1E0 &automata);   // 0x00525640
	__forceinline bool IsIdle(cISC4Automaton_0052A1E0 *automaton)
	{
		if (automaton && automaton->CheckAutomataFlag(2) && !automaton->CheckAutomataFlag(1) && !automaton->CheckAutomataFlag(0x8000000)
			&& !automaton->CheckAutomataFlag(0x10000000))
		{
			int behavior = automaton->GetBehavior();
			return behavior != 0x34 && behavior != 0x14;
		}
		return false;
	}
	cRZAutoRefCount<cISC4Automaton_0052A1E0> PickAutomaton(cISC4CitySituationAdvice_0052A1E0 *situation);
};
#pragma code_seg(".text$0052A1E0")
// Picks an automaton of the situation's group that is not in use by another situation.
cRZAutoRefCount<cISC4Automaton_0052A1E0> cSC4CitySituationManager_0052A1E0::PickAutomaton(cISC4CitySituationAdvice_0052A1E0 *situation)
{
	cRZAutoRefCount<cISC4Automaton_0052A1E0> result;
	cAutomatonSet_0052A1E0 candidates(100);
	const std::vector<unsigned> *groups = situation->GetAutomataGroups();
	GetInstancesOfGroup(*groups, candidates);
	cAutomatonSet_0052A1E0::iterator it;
	for (it = candidates.begin(); it != candidates.end(); ++it)
	{
		cISC4Automaton_0052A1E0 *automaton = *it;
		if (IsIdle(automaton) && trackedAutomata.count(automaton) == 0)
		{
			result = automaton;
			break;
		}
	}
	gVehicleManager_0052A1E0->ReleaseAutomatonSet(candidates);
	return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
