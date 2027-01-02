#include "cSC4TrafficAutomataManager.h"
#include "cSC4TrafficAutomaton.h"

extern float DAT_00b2293c;

#pragma code_seg(".text$0054ED90")
__forceinline int32_t FloorToInt(float value)
{
	float shifted = (value - 0.5f) + 12582912.0f;
	int32_t result = *reinterpret_cast<int32_t *>(&shifted) - 0x4b400000;
	int32_t next = result + 1;
	if (value == (float)next)
		result = next;
	return result;
}

// Tells the automata on the network piece that goes away, and those with the flag 0x2000 and without 0x20000 that stand on its cells. That removes
// them, unless their class does something else.
bool cSC4TrafficAutomataManager::HandleRemoveNetworkOccupant(cISC4NetworkOccupant *occupant)
{
	bool result = cSC4AutomataManager::HandleRemoveNetworkOccupant(occupant);
	SC4Rect<int32_t> cells;
	if (occupant)
		occupant->AsOccupant()->GetBoundingCityCells(cells);
	for (std::list<cISC4Automaton *>::iterator it = automata.begin(); it != automata.end();)
	{
		cSC4TrafficAutomaton *automaton = static_cast<cSC4TrafficAutomaton *>(*it);
		++it;
		if (automaton->networkOccupant == occupant)
		{
			automaton->SetPath(0, 0, 0, false);
			automaton->HandleNetworkOccupantRemoved();
		}
		else if (automaton->CheckAutomataFlag(0x2000) && !automaton->CheckAutomataFlag(0x20000))
		{
			cS3DVector3 position(DAT_00b2293c, DAT_00b2293c, DAT_00b2293c);
			static_cast<cISC4Automaton *>(automaton)->GetPosition(position);
			int32_t x = FloorToInt(position.x * 0.0625f);
			int32_t z = FloorToInt(position.z * 0.0625f);
			if (cells.Contains(x, z))
				automaton->HandleNetworkOccupantRemoved();
		}
	}
	return result;
}
#pragma code_seg()
