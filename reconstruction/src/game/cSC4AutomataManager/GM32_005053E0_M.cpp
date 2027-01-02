#include "cSC4AutomataManager.h"

#pragma code_seg(".text$005053E0")
// Only managers of automata that follow the network can send one to a place.
cISC4Automaton *cSC4AutomataManager::Dispatch(uint32_t group, const tDispatchLocation &from, const tDispatchLocation &to, uint32_t flags, uint8_t minLength, const cGZPersistResourceKey &modelKey, uint8_t priority)
{
	return 0;
}
#pragma code_seg()
