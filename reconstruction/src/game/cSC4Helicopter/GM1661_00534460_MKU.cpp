#include "cISC4City.h"
#include "cRZRandom.h"
#include "cSC4Helicopter.h"

extern float DAT_00b22898_00534460;   // coordinate of a point that was not set yet
extern cISC4City *DAT_00b43cec_00534460;
extern cRZRandomSuper *DAT_00b21af4_00534460;
inline float GetWidth(cISC4City *city) { return city->CellWidthX() * (float)city->CellCountX(); }
inline float GetDepth(cISC4City *city) { return city->CellWidthZ() * (float)city->CellCountZ(); }

#pragma code_seg(".text$00534460")
bool cSC4Helicopter::PlaceSelf()
{
	if (GetSelfControlling())
	{
		const float &unset = DAT_00b22898_00534460;
		cS3DVector3 newPosition(unset, unset, unset);
		cS3DVector3 newDirection(unset, unset, unset);
		float width = GetWidth(DAT_00b43cec_00534460);
		float depth = GetDepth(DAT_00b43cec_00534460);
		newPosition.x = (float)DAT_00b21af4_00534460->RandomDoubleRangeUniform(width * 0.5f, width * 0.75f);
		newPosition.z = (float)DAT_00b21af4_00534460->RandomDoubleRangeUniform(depth * 0.5f, depth * 0.75f);
		newPosition.y = GetAltitude(newPosition) + 200.0f;
		GetNewDirection(newPosition, newDirection);
		SetPosition(newPosition);
		return true;
	}
	return false;
}
#pragma code_seg()
