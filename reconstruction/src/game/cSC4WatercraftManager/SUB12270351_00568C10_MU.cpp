// cSC4WatercraftManager_00568C10: first other automaton whose radius reaches the position
#include <list>
#include <math.h>
#include "cSC4Automaton.h"

extern float DAT_00b22a80_00568C10;                                     // fill value of an unset vector component
extern float DAT_00b0a158_00568C10;
// null-safe access to a list element, expanded in the loop: the binary copies the element and tests the copy again
inline cSC4Automaton *GetAutomaton_00568C10(cSC4Automaton *const &element)
{
	if (element)
		return element;
	return 0;
}
#pragma code_seg(".text$00568C10")

class cSC4WatercraftManager_00568C10 { public: cSC4Automaton *FindOverlapping(cS3DVector3 position, cSC4Automaton *skip); char pad_0x00[0x44]; std::list<cSC4Automaton *> mWatercraft; };
cSC4Automaton *cSC4WatercraftManager_00568C10::FindOverlapping(cS3DVector3 position, cSC4Automaton *skip)
{
	for (std::list<cSC4Automaton *>::iterator it = mWatercraft.begin(); it != mWatercraft.end(); ++it)
	{
		if (*it)
		{
			cSC4Automaton *craft = GetAutomaton_00568C10(*it);
			cS3DVector3 other(DAT_00b22a80_00568C10);
			if (craft && craft != skip)
			{
				craft->GetPosition(other);
				float dx = position.x - other.x;
				float dy = position.y - other.y;
				float dz = position.z - other.z;
				float distance = (float)sqrt(dx * dx + dy * dy + dz * dz);
				if (distance < craft->GetRadius() * DAT_00b0a158_00568C10)
					return craft;
			}
		}
	}
	return 0;
}
#pragma code_seg()
