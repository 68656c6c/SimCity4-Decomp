#include <set>
#include "cSC4Automaton.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
class cSC4OccupantGroupTemplate_0050CE60
{
public:
	int GetGroupHierarchyDepth();   // 0x0051C4A0, length of the parent chain
};
class cISC4AutomataScriptSystem_0050CE60 { public: V4 V1 V1 virtual cSC4OccupantGroupTemplate_0050CE60 *GetAutomataGroup(uint32_t id); };   // +0x18
class cISC4City_0050CE60 { public: V16 V16 V16 virtual cISC4AutomataScriptSystem_0050CE60 *GetAutomataScriptSystem(); };   // +0xC0
extern cISC4City_0050CE60 *DAT_00b43cec_0050CE60;

#undef V16
#undef V4
#undef V1

#pragma code_seg(".text$0050CE60")
bool cSC4Automaton::PostInit()
{
	if (isInitialized && automataGroup == 0)
	{
		cISC4AutomataScriptSystem_0050CE60 *scriptSystem = DAT_00b43cec_0050CE60->GetAutomataScriptSystem();
		std::set<unsigned long> groups;   // not uint32_t: the tree function called at 0x0046F820 is the one of unsigned long
		if (scriptSystem && GetOccupantGroups(reinterpret_cast<std::set<uint32_t> &>(groups)))
		{
			for (std::set<unsigned long>::iterator it = groups.begin(); it != groups.end(); ++it)
			{
				uint32_t id = *it;
				// (the store in both arms was found by trying: with one store after the if, scriptSystem and the set header swap registers)
				if (automataGroup == 0)
					automataGroup = id;
				else
				{
					scriptSystem->GetAutomataGroup(id)->GetGroupHierarchyDepth();
					automataGroup = id;
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
