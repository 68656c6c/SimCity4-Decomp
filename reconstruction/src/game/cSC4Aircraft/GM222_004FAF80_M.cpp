#include "cISC4City.h"
#include "cISTETerrain.h"
#include "cRZRandom.h"
#include "cSC4Aircraft.h"

extern float DAT_00b21af8;   // coordinate of a point that was not set yet
extern cISC4City *DAT_00b43cec;
extern cISTETerrain *DAT_00b43cf4;
extern cRZRandomSuper *DAT_00b21af4;
extern const double DAT_00a80990;   // 0
extern const float DAT_00a94810;    // 500

#pragma code_seg(".text$004FAF80")
bool cSC4Aircraft::PlaceSelf()
{
	if (GetSelfControlling())
	{
		cS3DVector3 position(DAT_00b21af8, DAT_00b21af8, DAT_00b21af8);
		cISTETerrain *terrain = DAT_00b43cf4;
		int32_t countX = DAT_00b43cec->CellCountX();
		position.x = (float)DAT_00b21af4->RandomDoubleRangeUniform(DAT_00a80990, (double)countX);
		int32_t countZ = DAT_00b43cec->CellCountZ();
		position.z = (float)DAT_00b21af4->RandomDoubleRangeUniform(DAT_00a80990, (double)countZ);
		position.y = terrain->GetAltitude(position.x, position.z) + DAT_00a94810;
		SetPosition(position);
		return true;
	}
	return false;
}
#pragma code_seg()
