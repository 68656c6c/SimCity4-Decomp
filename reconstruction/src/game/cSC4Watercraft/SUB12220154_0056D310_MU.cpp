#include "cSC4Watercraft.h"
#pragma intrinsic(sqrt)

extern const float g_b0a18c_0056D310;            // 0x00B0A18C, 1.0f
extern const float kNoDestination_0056D310;      // 0x00A952E0, -1.0f: in commandTimes, the command is not given

__forceinline void Normalize(cS3DVector3 &vector)
{
	float scale = g_b0a18c_0056D310 / vector.Length();
	vector.x *= scale;
	vector.y *= scale;
	vector.z *= scale;
}

#pragma code_seg(".text$0056D310")
bool cSC4Watercraft::DoPlayerDriveTick(float elapsed)
{
	cSC4Automaton::DoPlayerDriveTick(elapsed);
	if (towedBoat) {
		cS3DVector3 towardBoat = towedBoat->position - position;
		Normalize(towardBoat);
		if (towardBoat.Dot(direction) > 0.0f)
			EndTowing();
	}
	tAutomataStatePlayerDrive *drive = static_cast<tAutomataStatePlayerDrive *>(GetState());
	if (drive && drive->commandTimes[0] == kNoDestination_0056D310 && drive->commandTimes[1] == kNoDestination_0056D310 && speed != 0.0f) {
		float sign = Sign(speed);
		bool wasForward = sign > 0.0f;
		float newSpeed = speed - (elapsed * 0.001f) * drag * sign;
		speed = newSpeed;
		bool isForward = Sign(newSpeed) > 0.0f;
		if (wasForward != isForward)
			speed = 0.0f;
	}
	if (Engine_MovementPossible()) {
		float limit = maxTickTime;
		float step = elapsed < 0.0f ? 0.0f : (elapsed > limit ? limit : elapsed);
		Movement_PositionNew(step);
		Engine_DetectCollision();
	}
	return true;
}
#pragma code_seg()
