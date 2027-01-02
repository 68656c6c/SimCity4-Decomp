#include "cISC4Automaton.h"
#include "cISC4OccupantFilter.h"
#include "cSC4AutomataManager.h"

// The view control, as far as it is needed here.
class cView3D_0050A6B0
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
extern cView3D_0050A6B0 *DAT_00b43dc4;

#pragma code_seg(".text$0050A6B0")
bool cSC4AutomataManager::Activate(bool activate)
{
  isActive = activate;
  cISC4OccupantFilter *filter = 0;
  DAT_00b43dc4->GetFilter(&filter);
  for (std::list<cISC4Automaton *>::iterator it = automata.begin(); it != automata.end(); ++it) {
    cISC4Automaton *automaton = *it;
    if (automaton) {
      if (filter && !filter->IsOccupantIncluded(automaton->AsOccupant())) {
        automaton->SetVisible(false);
        continue;
      }
      automaton->SetVisible(isActive);
    }
  }
  if (filter) filter->Release();
  return isActive;
}
#pragma code_seg()
