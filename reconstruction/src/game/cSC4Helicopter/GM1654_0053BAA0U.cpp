#include "cISC4OccupantManager.h"
#include "cSC4Helicopter.h"
#pragma intrinsic(sqrt)

extern cISC4OccupantManager *DAT_00b43d0c_0053BAA0;

#pragma code_seg(".text$0053BAA0")
bool cSC4Helicopter::DoPlayerDriveTick(float elapsed)
{
	float seconds = elapsed * 0.001f;
	if (seconds > 0.2f)
	{
		seconds = 0.2f;
	}
	cS3DVector3 oldPosition;
	oldPosition.x = position.x;
	oldPosition.y = position.y;
	oldPosition.z = position.z;
	tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(GetState());
	TranslatePlayerDriveCommands(drive, elapsed);
	UpdatePhysics(seconds);
	UpdateLighting();
	UpdateEffects();
	UpdateSpotlight();
	FinishMove(true, true);
	float dx = position.x - oldPosition.x;
	float dy = position.y - oldPosition.y;
	float dz = position.z - oldPosition.z;
	actualSpeed = (float)((float)sqrt(dz * dz + dy * dy + dx * dx) / elapsed);
	if (drive)
	{
		DAT_00b43d0c_0053BAA0->PositionToOccupantManagerCell(position.x, position.z, drive->cellX, drive->cellZ);
	}
	return true;
}
#pragma code_seg()
