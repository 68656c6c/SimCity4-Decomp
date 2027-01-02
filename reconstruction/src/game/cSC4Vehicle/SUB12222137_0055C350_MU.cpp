#include <math.h>
#include "cSC4Vehicle.h"
#pragma intrinsic(sqrt)

extern float gUnsetComponent_00B22978_0055C350;   // default fill value of an unset vector component

#pragma code_seg(".text$0055C350")
void cSC4Vehicle::Check2DIntersection(float x1, float z1, float x2, float z2, const cS3DVector3 &center,
	float circleRadius, cS3DVector3 &nearest, float &nearestDistance)
{
	cS3DVector3 from(x1, center.y, z1);
	cS3DVector3 to(x2, center.y, z2);
	cS3DVector3 first(gUnsetComponent_00B22978_0055C350), second(gUnsetComponent_00B22978_0055C350);
	unsigned char count = LineIntersectsSphere(from, to, center, circleRadius, first, second);
	if (count == 2)
	{
		float distance = (second - center).Length();
		if (distance < nearestDistance)
		{
			nearestDistance = distance;
			nearest = second;
		}
	}
	else if (count < 1)
		return;
	float distance = (first - center).Length();
	if (distance < nearestDistance)
	{
		nearestDistance = distance;
		nearest = first;
	}
}
#pragma code_seg()
