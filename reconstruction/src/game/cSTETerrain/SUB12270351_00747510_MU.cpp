#include "cSTETerrain.h"
#include "SC4Point.h"

extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
#pragma intrinsic(sin, cos)

extern float DAT_00b4d5e8_00747510;   // second length
extern float DAT_00b4d5ec_00747510;   // first length
extern float DAT_00b0d800_00747510;   // width

#pragma code_seg(".text$00747510")
bool cSTETerrain::IsGoodWaveProducerLocation(float x, float y, float angle) const
{
	if (!field_0xf4)
		return false;

	SC4Point<float> corners[4];
	float length = DAT_00b4d5ec_00747510;
	float halfWidth = DAT_00b0d800_00747510 * 0.5f;
	float normalAngle = angle + 1.5707964f;
	float sideX = (float)cos(normalAngle) * halfWidth;
	float sideY = (float)sin(normalAngle) * halfWidth;
	corners[0].x = sideX + x;
	corners[0].y = sideY + y;
	corners[3].x = x - sideX;
	corners[3].y = y - sideY;
	double heading = angle;   // one load serves both calls (0x00747589)
	float dirX = (float)cos(heading);
	float endX = dirX * length + x;
	float dirY = (float)sin(heading);
	float endY = dirY * length + y;
	corners[1].x = endX + sideX;
	corners[1].y = sideY + endY;
	corners[2].x = endX - sideX;
	corners[2].y = endY - sideY;
	if (!QuadIsInBounds(corners))
		return false;
	if (!ComputeBooleanFnForRect(corners, &cSTETerrain::IsSeaVertex, 0.8f))
		return false;

	length = DAT_00b4d5e8_00747510;
	float x2 = dirX * length + x;
	float y2 = dirY * length + y;
	corners[0].x = sideX + x2;
	corners[0].y = y2 + sideY;
	corners[3].x = x2 - sideX;
	corners[3].y = y2 - sideY;
	if (!QuadIsInBounds(corners))
		return false;
	return ComputeBooleanFnForRect(corners, &cSTETerrain::IsLandVertex, 0.1f);
}
#pragma code_seg()
