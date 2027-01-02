#include "cSC4TrafficAutomataManager.h"
#include "cISC4Automaton.h"

#pragma code_seg(".text$0054DBF0")
// Makes an automaton of the group and sends it. Without a model key the model is chosen by the first cell of the start.
cISC4Automaton *cSC4TrafficAutomataManager::Dispatch(uint32_t group, const tDispatchLocation &from, const tDispatchLocation &to, uint32_t flags, uint8_t minLength, const cGZPersistResourceKey &modelKey, uint8_t priority)
{
	cGZPersistResourceKey key = modelKey;
	SC4Rect<int32_t> cells;
	tExemplarData *exemplar = 0;
	if (key.instance == 0)
	{
		if (TranslateDispatchLocation(from, cells))
		{
			exemplar = ChooseRandomExemplar(group, 0, cells.left, cells.top);
			if (exemplar)
				key = exemplar->modelKey;
		}
	}
	cISC4Automaton *automaton = CreateAutomatonInternal(group, flags, key, exemplar, priority);
	if (automaton)
	{
		AddAutomaton(automaton);
		cISC4Automaton *dispatched = Dispatch(automaton, from, to, flags, minLength);
		automaton->Release();
		if (!dispatched)
			RemoveAutomaton(automaton, true);
		else if (!isActive)
		{
			if (!automaton->CheckAutomataFlag(0x80))
				dispatched->SetVisible(false);
		}
		automaton = dispatched;
	}
	return automaton;
}
#pragma code_seg()
