#include <math.h>
#pragma intrinsic(sqrt)
#include "cISC4City.h"
#include "cISC4EffectsManager.h"
#include "cISTETerrain.h"
#include "cSC4Airplane.h"

extern float g35o_one_005000B0;          // 1.0f, numerator of the normalisation

inline float Length(const cS3DVector3 &v) { return (float)sqrt(v.z * v.z + v.y * v.y + v.x * v.x); }
inline cS3DVector3 operator*(float s, const cS3DVector3 &v) { return cS3DVector3(s * v.x, s * v.y, s * v.z); }
inline float Dot_005000B0(const cS3DVector3 &a, const cS3DVector3 &b) { return a.z * b.z + a.y * b.y + a.x * b.x; }
inline cS3DVector3 Cross_005000B0(const cS3DVector3 &a, const cS3DVector3 &b) { return cS3DVector3(a.z * b.y - a.y * b.z, a.x * b.z - a.z * b.x, a.y * b.x - a.x * b.y); }
inline const float &Max(const float &a, const float &b) { return a < b ? b : a; }

extern cISC4City *g35o_w_005000B0;
extern cISC4EffectsManager *g35o_m_005000B0;
extern cISTETerrain *g35o_t_005000B0;
extern cS3DVector3 g35o_up_005000B0;

#pragma code_seg(".text$005000B0")
// Lays out the four points of the landing approach, from the runway outwards.
void cSC4Airplane::PickApproachBox(const cS3DVector3 &runwayStart, const cS3DVector3 &runwayDirection)
{
	cISC4City *city = g35o_w_005000B0;
	float citySize = city->SizeZ();
	float sizeX = city->SizeX();
	citySize = Max(sizeX, citySize);
	float centerZ = city->SizeZ() * 0.5f;
	float centerX = city->SizeX() * 0.5f;
	cS3DVector3 cross = Cross_005000B0(g35o_up_005000B0, runwayDirection);
	cS3DVector3 normal = cross * (g35o_one_005000B0 / Length(cross));
	cS3DVector3 toCenter_005000B0(centerX - runwayStart.x, -runwayStart.y, centerZ - runwayStart.z);
	cS3DVector3 side = Dot_005000B0(normal, toCenter_005000B0) > 0.0f ? normal : -normal;
	cISC4EffectsManager *effectsManager = g35o_m_005000B0;
	cISTETerrain *terrain = g35o_t_005000B0;
	float tallestBuilding = effectsManager->GetTallestBuildingAltitude();
	float landHeight = terrain->MaxHeight();
	float needed = (Max(landHeight, tallestBuilding) - runwayStart.y) / descentSlope;
	float distance;
	if (needed < 500.0f)
		distance = 500.0f;
	else if (needed > citySize)
		distance = citySize;
	else
		distance = needed;
	cS3DVector3 point(runwayStart.x, runwayStart.y, runwayStart.z);
	approach[3] = point;
	point -= distance * runwayDirection;
	ClipToWorld(point);
	float length = Length((point - approach[3]));
	point.y = length * descentSlope + runwayStart.y;
	approach[2] = point;
	point += side * distance;
	ClipToWorld(point);
	length = Length((point - approach[2])) + length;
	point.y = length * descentSlope + runwayStart.y;
	approach[1] = point;
	point += distance * runwayDirection;
	ClipToWorld(point);
	point.y = (Length((point - approach[1])) + length) * descentSlope + runwayStart.y;
	approach[0] = point;
}
#pragma code_seg()
