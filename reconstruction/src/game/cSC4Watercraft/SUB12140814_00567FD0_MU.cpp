#include "cSC4Watercraft.h"

extern "C" double acos(double);
#pragma intrinsic(sqrt, acos)
extern const float DAT_00b0a18c_00567FD0;   // 1.0f

__forceinline float Dot_00567FD0(const cS3DVector3 &a, const cS3DVector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }

// The one of the eight directions that is closest to the direction of the boat.
#pragma code_seg(".text$00567FD0")
int32_t cSC4Watercraft::Assist_PickInitialDir()
{
	cS3DVector3 heading(currentDirection.x, currentDirection.y, currentDirection.z);
	float scale = DAT_00b0a18c_00567FD0 / (float)sqrt(Dot_00567FD0(heading, heading));
	heading.x *= scale; heading.y *= scale; heading.z *= scale;
	float towardEast = Dot_00567FD0(heading, cS3DVector3(1.0f, 0.0f, 0.0f));
	float towardSouth = Dot_00567FD0(heading, cS3DVector3(0.0f, 0.0f, 1.0f));
	float angleToEast = (float)acos(Dot_00567FD0(heading, cS3DVector3(1.0f, 0.0f, 0.0f))) * 57.29578f;
	float angleToWest = (float)acos(Dot_00567FD0(heading, cS3DVector3(-1.0f, 0.0f, 0.0f))) * 57.29578f;
	if (towardEast == 0.0f)
	{
		if (towardSouth > 0.0f)
		{
			return 5;
		}
		return 1;
	}
	if (towardEast > 0.0f)
	{
		if (towardSouth == 0.0f)
		{
			return 3;
		}
		if (towardSouth > 0.0f)
		{
			if (angleToEast < 22.5f)
			{
				return 3;
			}
			if (angleToEast < 67.5f)
			{
				return 4;
			}
			return 5;
		}
		if (angleToEast < 22.5f)
		{
			return 3;
		}
		if (angleToEast < 67.5f)
		{
			return 2;
		}
		return 1;
	}
	if (towardSouth == 0.0f)
	{
		return 7;
	}
	if (towardSouth > 0.0f)
	{
		if (angleToWest < 22.5f)
		{
			return 7;
		}
		if (angleToWest < 67.5f)
		{
			return 6;
		}
		return 5;
	}
	if (angleToWest < 22.5f)
	{
		return 7;
	}
	if (angleToWest < 67.5f)
	{
		return 0;
	}
	return 1;
}
#pragma code_seg()
