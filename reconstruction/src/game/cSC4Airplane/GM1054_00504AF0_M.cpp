#include "cISC4OccupantManager.h"
#include "cSC4Airplane.h"

extern cISC4OccupantManager *DAT_00b43d0c;

#pragma code_seg(".text$00504AF0")
bool cSC4Airplane::DoPlayerDriveTick(float elapsed)
{
	bool result = cSC4Automaton::DoPlayerDriveTick(elapsed);
	float seconds = elapsed * 0.001f;
	if (seconds > 0.2f)
		seconds = 0.2f;
	cS3DVector3 oldPosition(position);
	UpdatePhysics(seconds);
	UpdateLighting();
	UpdateEffects();
	FinishMove(true, true);
	float dx = position.x - oldPosition.x;
	float dy = position.y - oldPosition.y;
	float dz = position.z - oldPosition.z;
	actualSpeed = (float)sqrt(dz * dz + dy * dy + dx * dx) / elapsed;
	tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(GetState());
	if (drive)
		DAT_00b43d0c->PositionToOccupantManagerCell(position.x, position.z, drive->cellX, drive->cellZ);
	return result;
}
#pragma code_seg()
