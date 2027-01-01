// flags: /G6
#include "cSC4Automaton.h"

struct tPathQueue_005304B0                                    // std::deque of path nodes, see 0x00530130
{
	uint32_t size() const;                           // 0x00530130
	char pad_0x00[0x28];
};
class cSC4EmergencyVehicle_005304B0 : public cSC4Automaton
{
public:
	bool ShouldCollide(cSC4Automaton *other);

	char pad_0x1e4[0x204 - 0x1e4];
	tPathQueue_005304B0 path;                                 // +0x204
	int firstTarget;                                 // +0x22c, start position of the target queue
	char pad_0x230[0xc];
	int lastTarget;                                  // +0x23c, end position of the target queue
};

// An emergency vehicle on duty only collides with others on duty: always while the other one does not have flag 0x20,
// otherwise when this one has no targets left and is near the end of its path.
#pragma code_seg(".text$005304B0")
bool cSC4EmergencyVehicle_005304B0::ShouldCollide(cSC4Automaton *other)
{
	bool result = false;
	if (!CheckAutomataFlag(0x80))
		result = cSC4Automaton::ShouldCollide(other);
	else if (other != this && other && other->CheckAutomataFlag(0x80))
	{
		if (!other->CheckAutomataFlag(0x20))
			result = true;
		else if (lastTarget == firstTarget && path.size() < 3)
			result = true;
	}
	return result;
}
#pragma code_seg()
