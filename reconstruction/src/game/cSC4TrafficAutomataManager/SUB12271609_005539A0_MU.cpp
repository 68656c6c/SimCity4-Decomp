#include "cSC4TrafficAutomataManager.h"
#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$005539A0")
// Removes one randomly chosen automaton of the given path type that is on the tile. The list reference is needed for the bytes
// (253 bytes without it); the matched 0x004B1C00 is written the same way but is exact with either form.
void cSC4TrafficAutomataManager::RecallAutomatonFromNetwork(cISC4TrafficNetworkMap::TileInfo *tile, int32_t pathType)
{
	std::list<cSC4TrafficAutomaton *> &automata = tile->automata;
	std::vector<cSC4TrafficAutomaton *> candidates;
	std::list<cSC4TrafficAutomaton *>::iterator end = automata.end();
	for (std::list<cSC4TrafficAutomaton *>::iterator it = automata.begin(); it != end; ++it)
	{
		cSC4TrafficAutomaton *automaton = *it;
		if (((automaton->GetPathKey() >> 24) & 0xf) == pathType && automaton->CheckAutomataFlag(2) && !automaton->CheckAutomataFlag(0x200000)
			&& !automaton->CheckAutomataFlag(0x80) && !automaton->CheckAutomataFlag(0x2000000) && automaton->GetOpacity() > 0.95f)
			candidates.push_back(automaton);
	}
	if (!candidates.empty())
		candidates[random.RandomUint32Uniform(candidates.size())]->Remove(false);
}
#pragma code_seg()
