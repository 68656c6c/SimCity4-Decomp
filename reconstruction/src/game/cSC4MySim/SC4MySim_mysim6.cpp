// cSC4MySim: functions that work with the Lua script of the advisors, and the death of the Sim.
#include "cISC4AutomataControllerManager.h"
#include "cISC4City.h"
#include "cSC4MySim.h"

extern cISC4City *gCity;   // 0x00B43CEC

#pragma code_seg(".text$004258F0")
// The script chooses the animation of the Sim while it has nothing to do.
int32_t cSC4MySim::PickIdleOffset()
{
	int32_t top = mLua->GetTop();
	int32_t offset = -1;
	ActivateLuaContext();
	mLua->GetGlobal("game");
	if (mLua->Type(-1) == 5)
	{
		mLua->PushString("mysim_get_idle_animation_offset");
		mLua->RawGet(-2);
		if (mLua->Type(-1) == 6)
		{
			mLua->GetRef(mLuaTable);
			if (!mLua->CallProtected(1, 1))
				offset = (int32_t)mLua->ToNumber(-1);
		}
	}
	mDispatch->SetModelOffset(cSC4MySimDispatch::kModelRandomWalk, offset, false);
	mLua->SetTop(top);
	return offset;
}

#pragma code_seg(".text$00428900")
void cSC4MySim::Die()
{
	if (mState)
	{
		{
			cRZString groupName("my_sim_died");
			gCity->GetAutomataControllerManager()->AddControllersFromOccupantGroup(groupName, 0, &mResidencePosition.x);
		}
		StartGhostEffect();
		LeaveCity();
	}
}

#pragma code_seg(".text$00429040")
void cSC4MySim::CreateLuaTable()
{
	if (mLua)
	{
		mLua->NewTable();
		mLuaTable = mLua->Ref(1);
		UpdateTripVariables(-1, -1, -1, -1, true);
	}
}

#pragma code_seg(".text$00429830")
bool cSC4MySim::ActivateLuaContext()
{
	if (mLua)
	{
		if (!mLuaTable)
			CreateLuaTable();
		if (mLuaTable > 0)
		{
			mLua->GetRef(mLuaTable);
			mLua->SetGlobal("mysim");
			return true;
		}
	}
	return false;
}
#pragma code_seg()
