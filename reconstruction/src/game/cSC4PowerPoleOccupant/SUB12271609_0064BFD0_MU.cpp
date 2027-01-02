// The four corners of the floor under the pole, turned by 45 degrees for the diagonal models.
#include <math.h>
#include <vector>
#include "cGZPersistResourceKey.h"
#include "cISCResExemplar.h"
#include "cS3DMatrix3.h"
#include "cSC4PowerPoleOccupant.h"
#include "cSCPropertyHelp.h"

extern const float DAT_00aa9b18_0064BFD0[4];   // u of the four corners
extern const float DAT_00aa9b28_0064BFD0[4];   // v of the four corners

#pragma code_seg(".text$0064BFD0")
void cSC4PowerPoleOccupant::CreateFloor()
{
	float corners[4][2] = { { -1.0f, -1.0f }, { -1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, -1.0f } };
	cS3DMatrix3 turn;
	turn.SetIdentity();
	cGZPersistResourceKey key(0, 0, 0);
	cISCPropertyHolder *holder = GetResExemplar()->AsISCPropertyHolder();
	if (cSCPropertyHelp::GetPropertyValue(holder, 0x27812821, key))
	{
		uint32_t modelRange = key.instance & 0xffff0000;
		if (modelRange == 0x05030000 || modelRange == 0x05040000)
		{
			float cosAngle = cosf(0.78539f);
			float sinAngle = sinf(0.78539f);
			cS3DVector3 xAxis(1.0f, 0.0f, 0.0f);
			cS3DVector3 zAxis(0.0f, 0.0f, 1.0f);
			turn.SetColumn(0, xAxis * cosAngle - zAxis * sinAngle);
			turn.SetColumn(2, xAxis * sinAngle + zAxis * cosAngle);
		}
	}
	floorVertices.clear();
	sVF_V3F_C4UB_T2F vertex;
	vertex.blue = vertex.green = vertex.red = 0xff;
	vertex.alpha = 0xff;
	for (int i = 0; i < 4; ++i)
	{
		// two products as in the binary: corner * 5.0f and corner * 10.0f * 0.5f give other code
		float x = 0.5f * (corners[i][0] * 10.0f);
		float z = 0.5f * (corners[i][1] * 10.0f);
		cS3DVector3 offset(turn.rows[0].x * x + turn.rows[1].x * 0.0f + turn.rows[2].x * z, 0.0f,
			turn.rows[0].z * x + turn.rows[1].z * 0.0f + turn.rows[2].z * z);
		vertex.y = position.y;
		vertex.u = DAT_00aa9b18_0064BFD0[i];
		vertex.v = DAT_00aa9b28_0064BFD0[i];
		vertex.x = offset.x + position.x;
		vertex.z = offset.z + position.z;
		floorVertices.push_back(vertex);
	}
}
#pragma code_seg()
