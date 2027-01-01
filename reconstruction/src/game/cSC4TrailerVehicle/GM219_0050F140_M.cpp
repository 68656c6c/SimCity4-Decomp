#include "cRZRandom.h"
#include "cSC4Automaton.h"

extern cRZRandomSuper DAT_00b21d78;

class cSC4OccupantGroupTemplate
{
public:
	float GetMaximumSpeed();   // 0x00505300, of this group or of the first one above that has one; name is ours

	char pad_0x00[0xc];
	cSC4OccupantGroupTemplate *parent;   // +0x0c
	uint32_t groupID;                    // +0x10
	char pad_0x14[0x44];
	float minimumSpeed;                  // +0x58, per hour
	float maximumSpeed;                  // +0x5c
};
#pragma code_seg(".text$0050F140")
void cSC4Automaton::SetAutomataGroup(cSC4OccupantGroupTemplate *group)
{
    if (group) {
        automataGroup = group->groupID;
        if (group->minimumSpeed > 0.0f) {
            double high = (group->maximumSpeed > 0.0f ? group->maximumSpeed : (group->parent ? group->parent->GetMaximumSpeed() : 0.0f));
            double low = group->minimumSpeed;
            float newSpeed = (float)DAT_00b21d78.RandomDoubleRangeUniform(low, high) * 0.0002777778f;
            defaultSpeed = newSpeed;
            SetSpeed(newSpeed, 0.0f);
        }
        StopKeyEffects();
        InitKeyEffects();
    }
}
#pragma code_seg()
