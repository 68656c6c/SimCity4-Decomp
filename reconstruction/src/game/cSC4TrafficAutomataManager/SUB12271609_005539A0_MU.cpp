#include <list>
#include <vector>
#include "cRZRandom.h"
#include "cSC4TrafficAutomaton.h"
class cSC4TrafficAutomataManager_005539A0
{
public:
	void RecallAutomatonFromNetwork(cISC4TrafficNetworkMap::TileInfo *tile, int pathType);
	char pad_0x00[0x50];
	cRZRandomSuper mRandom;                                   // +0x50
};
// Removes one randomly chosen automaton of the given path type that is on the tile. The list reference is needed for the bytes
// (253 bytes without it); the matched 0x004B1C00 is written the same way but is exact with either form.
#pragma code_seg(".text$005539A0")
void cSC4TrafficAutomataManager_005539A0::RecallAutomatonFromNetwork(cISC4TrafficNetworkMap::TileInfo *tile, int pathType)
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
		candidates[mRandom.RandomUint32Uniform(candidates.size())]->Remove(false);
}
#pragma code_seg()
