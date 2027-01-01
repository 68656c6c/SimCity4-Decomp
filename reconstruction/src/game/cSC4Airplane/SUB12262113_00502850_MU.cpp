// Taxis to the start of the runway, turns onto it and accelerates. Returns true once the airplane flies.
#include <math.h>
#include "cSC4Airplane.h"
#pragma intrinsic(sqrt)

extern const float g_one_b098f4_00502850;   // 1.0f, not folded by the original compiler
extern float DAT_00b21b00_00502850;         // coordinate of a point that was not set yet

// codegen-only: __forceinline on operator+=, Normalize, operator- and Cross; the binary has them expanded, with plain inline cl calls them here (tested).
__forceinline void Normalize(cS3DVector3 &vector)
{
	float scale = g_one_b098f4_00502850 / (float)sqrt(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
	vector.x *= scale;
	vector.y *= scale;
	vector.z *= scale;
}

float PointDistanceToRay_00502850(const cS3DVector3 &point, const cS3DVector3 &origin, const cS3DVector3 &runwayDirection);   // 0x005D71F0

#pragma code_seg(".text$00502850")
bool cSC4Airplane::AI_TakeOff(float elapsed)
{
	switch (takeOffPhase)
	{
		case 0:
		{
			landingPhase = 0;
			turnPhase = 0;
			cS3DVector3 start(DAT_00b21b00_00502850, DAT_00b21b00_00502850, DAT_00b21b00_00502850);
			cS3DVector3 runwayDirection(DAT_00b21b00_00502850, DAT_00b21b00_00502850, DAT_00b21b00_00502850);
			PickRunwayDirection(position, start, runwayDirection, false);
			startPoint = position;
			approach[0] = start;
			cS3DVector3 end(runwayDirection * 200.0f);
			end += start;
			approach[1] = end;
			takeOffPhase = 1;
			break;
		}
		case 1:
			if ((approach[0] - position).Length() < 3.0f)
			{
				if (AI_Stop(elapsed))
					takeOffPhase = 2;
			}
			else
			{
				cS3DVector3 runwayDirection(approach[1] - approach[0]);
				Normalize(runwayDirection);
				if (PointDistanceToRay_00502850(position, approach[0], runwayDirection) > 10.0f)
				{
					// too far beside the runway axis: go straight towards it
					cS3DVector3 target((approach[0] - position).Cross(runwayDirection));
					target = runwayDirection.Cross(target);
					target += position;
					AI_Taxi(target, elapsed);
				}
				else
					AI_Taxi(approach[0], elapsed);
			}
			break;
		case 2:
		{
			cS3DVector3 runwayDirection(approach[1] - approach[0]);
			if (AI_TurnToVector(runwayDirection, elapsed))
				takeOffPhase = 3;
			break;
		}
		case 3:
		{
			cS3DVector3 runwayDirection(approach[1] - approach[0]);
			AI_TurnToVector(runwayDirection, elapsed);
			AI_ApproachAltitude(position.y + 100.0f, false, elapsed);
			break;
		}
	}
	return airplaneState == kStateFlying;
}
#pragma code_seg()
