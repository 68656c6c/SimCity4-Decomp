#include "cSC4Helicopter.h"

extern float DAT_00b09964_0053C5E0;
// State 0x34, following another automaton. Our name.
struct tAutomataStateFollow_0053C5E0 : public tAutomataState
{
	cISC4Automaton *leader;                       // +0x28
};

#pragma code_seg(".text$0053C5E0")
bool cSC4Helicopter::DoAnimationTick(uint32_t time, float elapsed)
{
	UpdateOpacity(elapsed);
	UpdateAnimation(elapsed);
	DoStateTick(elapsed);
	UpdateActiveSound(elapsed);
	bool slowed = isPlayerDriven == 0;
	tAutomataStateFollow_0053C5E0 *follow = static_cast<tAutomataStateFollow_0053C5E0 *>(FindState(0x34));
	if (follow)
	{
		cISC4Automaton *leader = follow->leader;
		if (leader && leader->FindState(0x10))
		{
			slowed = false;
		}
	}
	elapsed *= 0.001f;
	if (slowed)
	{
		elapsed = DAT_00b09964_0053C5E0 * elapsed;
	}
	if (elapsed > 0.2f)
	{
		elapsed = 0.2f;
	}
	if (reinterpret_cast<int32_t>(GetBehavior()) != 0x10)   // the type of the state; 0x10: the player drives
	{
		AI_PursueGoal(elapsed);
		UpdatePhysics(elapsed);
		UpdateLighting();
		UpdateEffects();
		UpdateSpotlight();
		FinishMove(true, true);
	}
	UpdateGhostModel();
	return true;
}
#pragma code_seg()
