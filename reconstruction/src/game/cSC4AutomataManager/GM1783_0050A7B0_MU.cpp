#include "cISC4OccupantFilter.h"
#include "cSC4AutomataManager.h"
#include "cSC4Automaton.h"

// The view control, as far as it is needed here.
class cView3D_0050A7B0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void GetFilter(cISC4OccupantFilter **filter);   // +0x48, name is ours
};
extern cView3D_0050A7B0 *DAT_00b43dc4_0050A7B0;
extern bool DAT_00b21b9c_0050A7B0;   // cSC4AutomataManager::sbSimSpeedPaused

#pragma code_seg(".text$0050A7B0")
void cSC4AutomataManager::DoAnimationTick(uint32_t time, float elapsed)
{
    CalculateSimSpeedModifier();
    if (automataCount > 0 && !isPaused)
    {
        cISC4OccupantFilter *filter = 0;
        DAT_00b43dc4_0050A7B0->GetFilter(&filter);
        std::list<cISC4Automaton *>::iterator it = automata.begin();
        while (it != automata.end())
        {
            cSC4Automaton *automaton = static_cast<cSC4Automaton *>(*it);
            ++it;
            if (!(automaton->GetFlags() & 4))
            {
                if (automaton->GetMarkedForRemove())
                {
                    RemoveAutomaton(automaton, true);
                    continue;
                }
                if (DAT_00b21b9c_0050A7B0)
                    continue;
                if (!automaton->CheckAutomataFlag(0x210040))
                    continue;
            }
            if (!automaton->CheckAutomataFlag(0x4000000))
            {
                automaton->SetAutomataFlag(0x4000000, true);
                if (!automaton->PostInit())
                    RemoveAutomaton(automaton, false);
            }
            if (automaton->IsInitialized() && !automaton->DoAnimationTick(time, elapsed))
                RemoveAutomaton(automaton, false);
            if (automaton->GetMarkedForRemove() && automaton->GetOpacity() < 0.1f)
                RemoveAutomaton(automaton, true);
            else if (!automaton->CheckAutomataFlag(0x10000) && !IsAutomatonOnscreen(automaton))
                RemoveAutomaton(automaton, false);
        }
        if (filter)
            filter->Release();
    }
}
#pragma code_seg()
