// 00508D70: cSC4Automaton::DoCollideTick (name from the class tables).
#include "cISC4OccupantManager.h"
#include "cSC4Automaton.h"

extern cISC4OccupantManager *DAT_00b43d0c_00508D70;   // 0x00B43D0C

#pragma code_seg(".text$00508D70")
bool cSC4Automaton::DoCollideTick(float elapsed)
{
	if (CheckAutomataFlag(1))
		return false;
	if (occupantFlags & 2)
		SetVisible(false);
	if (!models.empty())
	{
		cIS3DModelInstance *model = models.front();
		model->GetWorldBounds(reinterpret_cast<cS3DBoundingBox &>(bounds));
	}
	if (occupantFlags & 1)
		DAT_00b43d0c_00508D70->MoveOccupant(this, false);
	if (collideTime > 100.0f)
	{
		SendCallbackMessage(9, 0);
		collideTime = 0.0f;
	}
	return true;
}
#pragma code_seg()
