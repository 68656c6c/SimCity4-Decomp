#include "cSC4AutomataManager.h"

#pragma code_seg(".text$005053F0")
// Only managers of automata that follow the network can send one to a place.
cISC4Automaton *cSC4AutomataManager::Dispatch(cISC4Automaton *automaton, const tDispatchLocation &from, const tDispatchLocation &to, uint32_t flags, uint8_t minLength)
{
	return 0;
}
#pragma code_seg()
