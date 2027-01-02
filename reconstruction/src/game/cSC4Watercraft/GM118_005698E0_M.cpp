// flags: o2
// cSC4Watercraft: collision test of a moving boat, with the two small tests it uses.
// The three functions stand in one file: cl keeps the speed on the x87 stack across
// Engine_MovementPossible only when it has seen that body and the one of OutOfBounds.
#include <math.h>
#include "cISC4AEMSEvents.h"
#include "cISC4City.h"
#include "cSC4Watercraft.h"
#include "SC4Rect.h"
#pragma intrinsic(fabs)

class cSC4WatercraftManager
{
public:
	cSC4Watercraft *CollisionDetection(cSC4Watercraft *boat, cS3DVector3 offset, float scale);   // 0x005690D0
};
extern cISC4City *DAT_00b43cec_0056C090;
extern bool DAT_00b22a7c_0056C090;
cISC4AEMSEvents *__cdecl FUN_00602640_0056C090();

// GetBehavior() is declared with a pointer, but gives the number of the state.
__forceinline int32_t ActiveState(cSC4Automaton *automaton) { return reinterpret_cast<int32_t>(automaton->GetBehavior()); }

#pragma code_seg(".text$005681B0")
bool cSC4Watercraft::OutOfBounds()
{
	SC4Rect<int32_t> cells;
	GetBoundingCityCells(cells);
	int32_t cornerZ[4];
	int32_t cornerX[4];
	int32_t bottom = cells.bottom;
	int32_t right = cells.right;
	int32_t top = cells.top;
	int32_t left = cells.left;
	cornerX[0] = left;
	cornerZ[0] = top;
	cornerX[1] = left;
	cornerZ[1] = bottom;
	cornerX[2] = right;
	cornerZ[2] = top;
	cornerX[3] = right;
	cornerZ[3] = bottom;
	for (int32_t i = 0; i < 4; i++)
	{
		if (!DAT_00b43cec_0056C090->CellIsInBounds(cornerX[i], cornerZ[i]))
			return true;
	}
	return false;
}
#pragma code_seg(".text$005698E0")
bool cSC4Watercraft::Engine_MovementPossible()
{
	if (CheckAutomataFlag(1))
		return false;
	if (OutOfBounds())
	{
		PushState(kStateRemove, 0, -1.0f, false, 0, 0, 0);
		return false;
	}
	if (ActiveState(this) != kStateRunAground && ActiveState(this) != kStateSinking)
		return true;
	return false;
}
#pragma code_seg(".text$0056C090")
bool cSC4Watercraft::Engine_DetectCollision()
{
	if (OutOfBounds())
	{
		PushState(kStateRemove, 0, -1.0f, false, 0, 0, 0);
		return true;
	}
	if (ActiveState(this) == 0x10 || (ActiveState(this) != 0x10 && !DAT_00b22a7c_0056C090))
	{
		cSC4WatercraftManager *manager = reinterpret_cast<cSC4WatercraftManager *>(DAT_00b43cec_0056C090->GetWatercraftManager());
		cSC4Watercraft *other = manager->CollisionDetection(this, cS3DVector3(0.0f, 0.0f, 0.0f), 1.0f);
		if (other)
		{
			float impact = (float)fabs(speed - other->speed) / maxSpeed;
			if (impact > (ActiveState(this) == 0x10 ? playerBoatCrashRatio : boatCrashRatio))
			{
				if (ActiveState(this) == 0x10)
				{
					FUN_00602640_0056C090()->EndSound(7);
					FUN_00602640_0056C090()->StartSound(7);
				}
				if (ActiveState(this) != 0x10 && ActiveState(other) != 0x10)
				{
					int32_t otherSize = other->BoatSize();
					if (BoatSize() <= otherSize)
					{
						if (ActiveState(this) != 0x10)
							PushState(kStateFadeOut, 0, -1.0f, false, 0, 0, 0);
						else
						{
							SendCallbackMessage(0xb, 0);
							PushState(kStateSinking, 0, crashDuration, true, 0, 0, 0);
						}
					}
					otherSize = other->BoatSize();
					if (BoatSize() >= otherSize)
					{
						if (ActiveState(other) != 0x10)
							other->PushState(kStateFadeOut, 0, -1.0f, false, 0, 0, 0);
						else
						{
							other->SendCallbackMessage(0xb, 0);
							other->PushState(kStateSinking, 0, other->crashDuration, true, 0, 0, 0);
						}
					}
				}
				else if (ActiveState(this) == 0x10)
				{
					int32_t otherSize = other->BoatSize();
					if (BoatSize() <= otherSize)
					{
						showsCloud = true;
						SendCallbackMessage(0xb, 0);
						PushState(kStateSinking, 0, crashDuration, true, 0, 0, 0);
					}
					otherSize = other->BoatSize();
					if (BoatSize() >= otherSize)
					{
						other->SendCallbackMessage(0xb, 0);
						other->PushState(kStateSinking, 0, other->crashDuration, true, 0, 0, 0);
					}
				}
				else
				{
					int32_t otherSize = other->BoatSize();
					if (BoatSize() <= otherSize)
					{
						SendCallbackMessage(0xb, 0);
						PushState(kStateSinking, 0, crashDuration, true, 0, 0, 0);
					}
					otherSize = other->BoatSize();
					if (BoatSize() >= otherSize)
					{
						other->showsCloud = true;
						other->SendCallbackMessage(0xb, 0);
						other->PushState(kStateSinking, 0, other->crashDuration, true, 0, 0, 0);
					}
				}
				return true;
			}
			Crash_RegressToPreviousLocation();
			float bumpSpeed = speed;
			if (other->Engine_MovementPossible())
				other->speed = bumpSpeed;
			speed = bumpSlowdown * speed;
		}
	}
	if (Crash_InanimateCollisionDetection())
	{
		if ((float)fabs(speed) / maxSpeed > (ActiveState(this) == 0x10 ? playerObstacleCrashRatio : obstacleCrashRatio))
		{
			if (ActiveState(this) == 0x10)
			{
				FUN_00602640_0056C090()->EndSound(7);
				FUN_00602640_0056C090()->StartSound(7);
			}
			Crash_DetermineCase();
			return true;
		}
		Crash_RegressToPreviousLocation();
	}
	return false;
}
#pragma code_seg()
