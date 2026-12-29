#include <set>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
typedef unsigned long uint32_t;

class cAutomataGroup_0050CE60
{
public:
	int GetDepth();   // 0x0051C4A0, length of the parent chain
};
class cISC4AutomataScriptSystem_0050CE60 { public: V4 V1 V1 virtual cAutomataGroup_0050CE60 *GetAutomataGroup(uint32_t id); };   // +0x18
class cISC4City_0050CE60 { public: V16 V16 V16 virtual cISC4AutomataScriptSystem_0050CE60 *GetAutomataScriptSystem(); };   // +0xC0
extern cISC4City_0050CE60 *DAT_00b43cec_0050CE60;

class cISC4Automaton_0050CE60 { public: virtual void vfn_0x00(); };
class cISC4Occupant_0050CE60 { public: V16 V4 V4 virtual bool GetOccupantGroups(std::set<uint32_t> &groups); };   // +0x60
class cSC4Automaton_0050CE60 : public cISC4Automaton_0050CE60, public cISC4Occupant_0050CE60
{
public:
	bool PostInit();
private:
	char pad_0x08[0x3C - 0x08];
	bool mIsInitialized;          // +0x3C
	char pad_0x3D[0x1C4 - 0x3D];
	uint32_t mAutomataGroupID;    // +0x1C4
};
#undef V16
#undef V4
#undef V1

#pragma code_seg(".text$0050CE60")
bool cSC4Automaton_0050CE60::PostInit()
{
	if (mIsInitialized && mAutomataGroupID == 0)
	{
		cISC4AutomataScriptSystem_0050CE60 *scriptSystem = DAT_00b43cec_0050CE60->GetAutomataScriptSystem();
		std::set<uint32_t> groups;
		if (scriptSystem && GetOccupantGroups(groups))
		{
			for (std::set<uint32_t>::iterator it = groups.begin(); it != groups.end(); ++it)
			{
				uint32_t id = *it;
				// (the store in both arms was found by trying: with one store after the if, scriptSystem and the set header swap registers)
				if (mAutomataGroupID == 0)
					mAutomataGroupID = id;
				else
				{
					scriptSystem->GetAutomataGroup(id)->GetDepth();
					mAutomataGroupID = id;
				}
			}
		}
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
