#include <stddef.h>
#include <new>
#include <list>
#include <vector>
#include <set>
#include <hash_map>
#include "cISC4Occupant.h"
#include "cISC4OccupantFilter.h"
#include "cISC4OccupantManager.h"
#include "cGZAllocatorServiceSTLAllocator.h"
#include "cISC4Automaton.h"
#include "cSC4AutomataManager.h"

void *AllocObject_0050F2C0(uint32_t size);   // 0x5E55E0
// unsigned long, not unsigned int: the tree erase this set calls (0x46F820) is the unsigned long instance.
typedef std::set<unsigned long> GroupSet_0050F2C0;
typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_0050F2C0;
struct cSC4OccupantFilterByGroup_0050F2C0 : cISC4OccupantFilter
{
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsOccupantIncluded(cISC4Occupant *pOccupant);
	virtual bool IsOccupantTypeIncluded(uint32_t dwType);
	virtual bool IsPropertyHolderIncluded(cISCPropertyHolder *pProperties);
	char pad_0x04[0x14];
	cSC4OccupantFilterByGroup_0050F2C0(const std::vector<uint32_t> &groups);   // 0x5EA440
	void *operator new(size_t n) { return AllocObject_0050F2C0(n); }
	void operator delete(void *);
};
extern cISC4OccupantManager *gOccupantManager_0050F2C0;    // 0xB43D0C
#pragma code_seg(".text$0050F2C0")
void cSC4AutomataManager::HandlePostCityInit()
{
	if (isLoaded)
	{
		std::list<cISC4Automaton *>::iterator current = automata.begin();
		while (current != automata.end())
		{
			cISC4Automaton *automaton = *current;
			if (automaton->CheckAutomataFlag(0x8000))
			{
				std::list<cISC4Automaton *>::iterator next = automata.erase(current);
				--automataCount;
				RemoveAutomatonInternal(automaton);
				automaton->Shutdown();
				automaton->Release();
				current = next;
			}
			else
			{
				automaton->Init();
				++current;
			}
		}
		if (needsRecount)
		{
			std::vector<uint32_t> groups;
			groups.reserve(sourceBuildingCounts.size());
			std::hash_map<uint32_t, int32_t>::iterator group;
			for (group = sourceBuildingCounts.begin(); group != sourceBuildingCounts.end(); ++group)
			{
				uint32_t id = group->first;
				groups.push_back(id);
				group->second = 0;
			}
			cRZAutoRefCount<cSC4OccupantFilterByGroup_0050F2C0> filter(new cSC4OccupantFilterByGroup_0050F2C0(groups));
			cISC4OccupantManager *occupantManager = gOccupantManager_0050F2C0;
			OccupantList_0050F2C0 occupants;
			if (occupantManager->GetOccupantsByBBox(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), 0, 0, filter, -1))
			{
				OccupantList_0050F2C0::iterator end = occupants.end();
				GroupSet_0050F2C0 occupantGroups;
				for (OccupantList_0050F2C0::iterator it = occupants.begin(); it != end; ++it)
				{
					(*it)->GetOccupantGroups(reinterpret_cast<std::set<uint32_t> &>(occupantGroups));
					for (GroupSet_0050F2C0::iterator id = occupantGroups.begin(); id != occupantGroups.end(); ++id)
					{
						group = sourceBuildingCounts.find(*id);
						if (group != sourceBuildingCounts.end())
							++group->second;
					}
				}
				occupantManager->ReleaseOccupantList(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants));
			}
		}
	}
	HandleViewChanged();
}
#pragma code_seg()
