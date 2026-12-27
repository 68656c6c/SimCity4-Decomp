#include <vector>
#include <list>
#include <hash_set>
#include "cRZAutoRefCount.h"
typedef unsigned int uint32_t;

class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cISC4Occupant_0052AB00;
class cIGZMessageTarget2_0052AB00;
class cISC4Advice_0052AB00
{
public:
	virtual void vfn_0x00_0052AB00();
	virtual void vfn_0x04_0052AB00();
	virtual void vfn_0x08_0052AB00();
	virtual void vfn_0x0c_0052AB00();
	virtual void vfn_0x10_0052AB00();
	virtual void vfn_0x14_0052AB00();
	virtual void vfn_0x18_0052AB00();
	virtual void vfn_0x1c_0052AB00();
	virtual void vfn_0x20_0052AB00();
	virtual void vfn_0x24_0052AB00();
	virtual uint32_t GetGUID();                          // +0x28
};
class cISC4CitySituationAdvice_0052AB00 : public cIGZUnknown
{
public:
	virtual cISC4Advice_0052AB00 *AsAdvice();   // +0x0c
	virtual void vfn_0x10_0052AB00(); virtual void vfn_0x14_0052AB00(); virtual void vfn_0x18_0052AB00(); virtual void vfn_0x1c_0052AB00();
	virtual void vfn_0x20_0052AB00(); virtual void vfn_0x24_0052AB00(); virtual void vfn_0x28_0052AB00(); virtual void vfn_0x2c_0052AB00();
	virtual const std::vector<uint32_t> &GetAutomataGroups_0052AB00();   // +0x30
	virtual void vfn_0x34_0052AB00();
	virtual void vfn_0x38_0052AB00();
	virtual void vfn_0x3c_0052AB00();
	virtual void vfn_0x40_0052AB00();
	virtual void vfn_0x44_0052AB00();
	virtual void vfn_0x48_0052AB00();
	virtual void vfn_0x4c_0052AB00();
	virtual void vfn_0x50_0052AB00();
	virtual void vfn_0x54_0052AB00();
	virtual void vfn_0x58_0052AB00();
	virtual void vfn_0x5c_0052AB00();
	virtual void vfn_0x60_0052AB00();
	virtual void vfn_0x64_0052AB00();
	virtual void vfn_0x68_0052AB00();
	virtual void vfn_0x6c_0052AB00();
	virtual void vfn_0x70_0052AB00();
	virtual void vfn_0x74_0052AB00();
	virtual void vfn_0x78_0052AB00();
	virtual void vfn_0x7c_0052AB00();
	virtual void vfn_0x80_0052AB00();
	virtual void vfn_0x84_0052AB00();
	virtual void vfn_0x88_0052AB00();
	virtual void vfn_0x8c_0052AB00();
	virtual void vfn_0x90_0052AB00();
	virtual void vfn_0x94_0052AB00();
	virtual void vfn_0x98_0052AB00();
	virtual void vfn_0x9c_0052AB00();
	virtual void vfn_0xa0_0052AB00();
	virtual void vfn_0xa4_0052AB00();
	virtual void vfn_0xa8_0052AB00();
	virtual void vfn_0xac_0052AB00();
	virtual void vfn_0xb0_0052AB00();
	virtual void vfn_0xb4_0052AB00();
	virtual void vfn_0xb8_0052AB00();
	virtual void vfn_0xbc_0052AB00();
	virtual void vfn_0xc0_0052AB00();
	virtual void vfn_0xc4_0052AB00();
	virtual void vfn_0xc8_0052AB00();
	virtual void vfn_0xcc_0052AB00();
	virtual void vfn_0xd0_0052AB00();
	virtual void vfn_0xd4_0052AB00();
	virtual bool IsGroupRelevant(std::vector<uint32_t> &groups);   // +0xd8
};
class cISC4Automaton_0052AB00 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0052AB00(); virtual void vfn_0x10_0052AB00();
	virtual cISC4Occupant_0052AB00 *AsOccupant_0052AB00();                 // +0x14
	virtual void vfn_0x18_0052AB00(); virtual void vfn_0x1c_0052AB00(); virtual void vfn_0x20_0052AB00(); virtual void vfn_0x24_0052AB00(); virtual void vfn_0x28_0052AB00(); virtual void vfn_0x2c_0052AB00();
	virtual void vfn_0x30_0052AB00();
	virtual void Remove(bool unknown);                   // +0x34
};
struct AutomatonHash_0052AB00 { size_t operator()(const cISC4Automaton_0052AB00 *automaton) const { return (size_t)automaton; } };
typedef std::hash_set<cISC4Automaton_0052AB00 *, AutomatonHash_0052AB00> AutomatonSet_0052AB00;

// Base of the vehicle, pedestrian and other automata_0052AB00 managers.
class cISC4AutomataManager_0052AB00
{
public:
	virtual void vfn_0x00_0052AB00(); virtual void vfn_0x04_0052AB00(); virtual void vfn_0x08_0052AB00(); virtual void vfn_0x0c_0052AB00(); virtual void vfn_0x10_0052AB00(); virtual void vfn_0x14_0052AB00();
	virtual void vfn_0x18_0052AB00(); virtual void vfn_0x1c_0052AB00(); virtual void vfn_0x20_0052AB00(); virtual void vfn_0x24_0052AB00(); virtual void vfn_0x28_0052AB00(); virtual void vfn_0x2c_0052AB00();
	virtual void vfn_0x30_0052AB00(); virtual void vfn_0x34_0052AB00(); virtual void vfn_0x38_0052AB00(); virtual void vfn_0x3c_0052AB00(); virtual void vfn_0x40_0052AB00(); virtual void vfn_0x44_0052AB00();
	virtual void vfn_0x48_0052AB00(); virtual void vfn_0x4c_0052AB00(); virtual void vfn_0x50_0052AB00(); virtual void vfn_0x54_0052AB00(); virtual void vfn_0x58_0052AB00(); virtual void vfn_0x5c_0052AB00();
	virtual void vfn_0x60_0052AB00(); virtual void vfn_0x64_0052AB00(); virtual void vfn_0x68_0052AB00(); virtual void vfn_0x6c_0052AB00(); virtual void vfn_0x70_0052AB00(); virtual void vfn_0x74_0052AB00();
	virtual void vfn_0x78_0052AB00(); virtual void vfn_0x7c_0052AB00(); virtual void vfn_0x80_0052AB00();
	virtual void ReleaseAutomatonSet(AutomatonSet_0052AB00 &automata_0052AB00);   // +0x84
};

struct cSituationEntry_0052AB00
{
	cRZAutoRefCount<cISC4CitySituationAdvice_0052AB00> situation;
	cRZAutoRefCount<cISC4Automaton_0052AB00> automaton;
	int viewID;
};

class cSC4CitySituationManager_0052AB00
{
public:
	virtual void vfn_0x00_0052AB00(); virtual void vfn_0x04_0052AB00(); virtual void vfn_0x08_0052AB00(); virtual void vfn_0x0c_0052AB00(); virtual void vfn_0x10_0052AB00(); virtual void vfn_0x14_0052AB00();
	virtual void vfn_0x18_0052AB00(); virtual void vfn_0x1c_0052AB00(); virtual void vfn_0x20_0052AB00(); virtual void vfn_0x24_0052AB00(); virtual void vfn_0x28_0052AB00(); virtual void vfn_0x2c_0052AB00();
	virtual void vfn_0x30_0052AB00(); virtual void vfn_0x34_0052AB00(); virtual void vfn_0x38_0052AB00(); virtual void vfn_0x3c_0052AB00(); virtual void vfn_0x40_0052AB00(); virtual void vfn_0x44_0052AB00();
	virtual void vfn_0x48_0052AB00(); virtual void vfn_0x4c_0052AB00(); virtual void vfn_0x50_0052AB00();
	virtual bool InitiateSituationByGuid_0052AB00(uint32_t guid, bool forOccupant, uint32_t automataGroup);   // +0x54
	virtual bool InitiateSituationForOccupant_0052AB00(cISC4Occupant_0052AB00 *occupant, cISC4CitySituationAdvice_0052AB00 *situation);   // +0x58
	virtual bool InitiateSituationByAutomataGroup(uint32_t automataGroup, bool forOccupant, bool createAutomaton);   // +0x5c
	virtual bool StartJoyride_0052AB00(cISC4Automaton_0052AB00 *automaton, bool unknown, cIGZMessageTarget2_0052AB00 *target);   // +0x60
	virtual void vfn_0x64_0052AB00(); virtual void vfn_0x68_0052AB00(); virtual void vfn_0x6c_0052AB00(); virtual void vfn_0x70_0052AB00();
	virtual void vfn_0x74_0052AB00(); virtual void vfn_0x78_0052AB00(); virtual void vfn_0x7c_0052AB00(); virtual void vfn_0x80_0052AB00(); virtual void vfn_0x84_0052AB00(); virtual void vfn_0x88_0052AB00();
	virtual void vfn_0x8c_0052AB00();
	virtual bool InitiateSituation_0052AB00(cISC4CitySituationAdvice_0052AB00 *situation, cISC4Automaton_0052AB00 *automaton, bool unknown);   // +0x90
	virtual void ActivateSituation_0052AB00();                    // +0x94

private:
	bool GetInstancesOfGroup_0052AB00(std::vector<uint32_t> &groups, AutomatonSet_0052AB00 &instances);   // 0x00525640
	bool CanPlayerDrive_0052AB00(cISC4Automaton_0052AB00 *automaton);      // 0x005245F0
	cISC4Automaton_0052AB00 *CreateAutomatonForPlayerDrive_0052AB00(std::vector<uint32_t> &groups);       // 0x005292F0

	char pad_0x04[0x9f8 - 4];
	std::vector<cISC4AutomataManager_0052AB00 *> mAutomataManagers;     // +0x9F8
	std::list<cSituationEntry_0052AB00> mSituations;                    // +0xA04

};

#pragma code_seg(".text$0052AB00")
bool cSC4CitySituationManager_0052AB00::InitiateSituationByAutomataGroup(uint32_t automataGroup, bool forOccupant, bool createAutomaton)
{
	bool result = false;
	std::vector<uint32_t> groups;
	groups.push_back(automataGroup);
	cISC4CitySituationAdvice_0052AB00 *situation = 0;
	for (std::list<cSituationEntry_0052AB00>::reverse_iterator it = mSituations.rbegin(), last = mSituations.rend(); it != last; ++it)
	{
		cSituationEntry_0052AB00 &entry = *it;
		if (entry.situation && entry.situation->IsGroupRelevant(groups))
		{
			situation = entry.situation;
			break;
		}
	}
	if (situation)
		result = InitiateSituationByGuid_0052AB00(situation->AsAdvice()->GetGUID(), forOccupant, automataGroup);
	else if (createAutomaton)
	{
		cRZAutoRefCount<cISC4Automaton_0052AB00> automaton;
		AutomatonSet_0052AB00 automata_0052AB00(100);
		if (GetInstancesOfGroup_0052AB00(groups, automata_0052AB00))
		{
			AutomatonSet_0052AB00::iterator it;
			for (it = automata_0052AB00.begin(); it != automata_0052AB00.end(); ++it)
			{
				cISC4Automaton_0052AB00 *candidate = *it;
				if (candidate && CanPlayerDrive_0052AB00(candidate))
				{
					automaton = candidate;
					break;
				}
			}
			mAutomataManagers[0]->ReleaseAutomatonSet(automata_0052AB00);
		}
		if (!automaton)
			automaton = CreateAutomatonForPlayerDrive_0052AB00(groups);
		if (automaton)
		{
			StartJoyride_0052AB00(automaton, true, 0);
			result = true;
		}
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
