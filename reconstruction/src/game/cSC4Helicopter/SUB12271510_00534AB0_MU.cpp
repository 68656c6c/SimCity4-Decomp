// Air drag on a body. Each axis of the body gets its own coefficient, depending on the throttle and the speed over the ground.
#include <math.h>
#pragma intrinsic(fabs)
#include "cSC4Helicopter.h"

#pragma code_seg(".text$00534AB0")
void cSC4Helicopter::Get3dDrag(float throttle, HELI_DATA *data, cS3DVector3 *drag, float groundSpeed)
{
	const cS3DMatrix3 &rotation = data->nodes[1]->transform.rotation;
	cS3DVector3 side, up, front;
	side.x = fabsf(rotation.rows[0][0]);
	side.y = fabsf(rotation.rows[1][0]);
	side.z = fabsf(rotation.rows[2][0]);
	up.x = fabsf(rotation.rows[0][1]);
	up.y = fabsf(rotation.rows[1][1]);
	up.z = fabsf(rotation.rows[2][1]);
	front.x = fabsf(rotation.rows[0][2]);
	front.y = fabsf(rotation.rows[1][2]);
	front.z = fabsf(rotation.rows[2][2]);
	float slowness = 0.0f;
	if (groundSpeed < 100.0f)
		slowness = (100.0f - groundSpeed) * 0.01f;
	// Both parameters are reused for the factors. The binary keeps each factor on the x87 stack over its last product here and in the
	// nose-up step below; cl does that for a parameter, while a local or a temporary is consumed by the last product.
	groundSpeed = (slowness * 0.001f + 0.005f) * throttle + (slowness * 0.005f + 0.004f);
	side *= groundSpeed;
	groundSpeed = (slowness * 0.0009f + 0.0005f) * throttle + (slowness * 0.0003f + 0.0001f);
	front *= groundSpeed;
	throttle = (slowness * 0.001f + 0.04f) * throttle + (slowness * 0.01f + 0.003f);
	up.x = up.x * throttle * 0.25f;
	up.z = up.z * throttle * 0.25f;
	up.y = up.y * throttle;
	if (data->engineRuns == 0 && data->pitch < 0.0f && data->movement.speed > 5.0f)
	{
		// Nose up: more drag on the up axis. The binary negates, then multiplies by 1/900 and by 14.
		throttle = -data->pitch;
		throttle /= 900.0f;
		throttle *= 14.0f;
		float extraX = up.x * throttle;
		up.x += extraX;
		float extraY = up.y * throttle * 2.0f;
		up.y += extraY;
		float extraZ = up.z * throttle;
		up.z += extraZ;
	}
	drag->x = front.x + up.x + side.x;
	drag->y = front.y + up.y + side.y;
	drag->z = front.z + up.z + side.z;
}
#pragma code_seg()
