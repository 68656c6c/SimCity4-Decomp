#include "cSC4AutomataManager.h"

#pragma code_seg(".text$0050CDA0")
// Makes an automaton by the manager that its group belongs to.
cISC4Automaton *cSC4AutomataManager::StaticCreateAutomaton(uint32_t group, const cS3DVector3 &position, uint32_t flags, const cGZPersistResourceKey &modelKey, cIGZMessageTarget2 *callback, uint8_t priority)
{
	cISC4Automaton *automaton = 0;
	cISC4AutomataManager *manager = GetAutomataManagerForGroup(group);
	if (manager)
		automaton = manager->CreateAutomaton(group, position, flags, modelKey, callback, priority, 0);
	return automaton;
}
#pragma code_seg()
