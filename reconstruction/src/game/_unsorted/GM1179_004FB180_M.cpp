#include "cISC4City.h"
#include "cISTETerrain.h"
#include "cSC4Aircraft.h"

extern cISTETerrain *DAT_00b43cf4;
extern cISC4City *DAT_00b43cec;

// Keeps the position within 1000 around the city, and its height between 0 and 1000 above the highest ground.
#pragma code_seg(".text$004FB180")
void cSC4Aircraft::ClipToWorld(cS3DVector3 &position) const
{
	float maxY = DAT_00b43cf4->MaxHeight() + 1000.0f;
	cISC4City *city = DAT_00b43cec;
	float maxX = city->SizeX() + 1000.0f;
	float maxZ = city->SizeZ() + 1000.0f;
	float value = position.x;
	if (value < -1000.0f) value = -1000.0f;
	else if (value > maxX) value = maxX;
	position.x = value;
	value = position.y;
	if (value < 0.0f) value = 0.0f;
	else if (value > maxY) value = maxY;
	position.y = value;
	value = position.z;
	if (value < -1000.0f) value = -1000.0f;
	else if (value > maxZ) value = maxZ;
	position.z = value;
}
#pragma code_seg()
