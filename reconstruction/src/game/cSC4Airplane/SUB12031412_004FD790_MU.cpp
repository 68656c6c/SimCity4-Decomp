#include "cISC4EffectsManager.h"
#include "cISTETerrain.h"
#include "cSC4Airplane.h"

struct EWater_004FD790 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual float Height(int a, float x, float z); };
extern cISC4EffectsManager *DAT_00b43d1c_004FD790;
extern cISTETerrain *DAT_00b43cf4_004FD790;

// The steepest slope to what stands within 20 steps of 16 ahead.
#pragma code_seg(".text$004FD790")
float cSC4Airplane::EvaluateClearance(const cS3DVector3 &start, const cS3DVector3 &heading) const
{
	cISTETerrain *terrain = DAT_00b43cf4_004FD790;
	EWater_004FD790 *maps = reinterpret_cast<EWater_004FD790 *>(DAT_00b43d1c_004FD790->GetEffectMaps());
	float steepest = 0.0f;
	cS3DVector3 point;
	point.x = start.x;
	point.y = start.y;
	point.z = start.z;
	for (int i = 1; i <= 20; i++)
	{
		cS3DVector3 step = heading * 16.0f;
		point.x = point.x + step.x;
		point.y = point.y + step.y;
		point.z = point.z + step.z;
		bool inBounds = terrain->LocationIsInBounds(point.x, point.z);
		float height = GetAltitude(point);
		if (inBounds)
			height = maps->Height(1, point.x, point.z);
		float difference = height - start.y;
		float slope = difference / ((float)i * 16.0f);
		if (slope > steepest)
			steepest = slope;
	}
	return steepest;
}
