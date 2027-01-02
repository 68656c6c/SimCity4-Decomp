#include <math.h>
#pragma intrinsic(sqrt)
#include "cISC4City.h"
#include "cISTETerrain.h"
#include "cSC4AutomataManager.h"

extern const float DAT_00b09978_00506DC0;   // 1.0f

extern cISC4City *gCity_00506DC0;   // 0x00B43CEC

extern cISTETerrain *gTerrain_00506DC0;   // 0x00B43CF4

// Picks a random point around the centre; with flag 0x40000 the height is random too, without it the point lies on the ground.
#pragma code_seg(".text$00506DC0")
bool cSC4AutomataManager::GetRandomCreationPoint(uint32_t group, const cS3DVector3 &center, float minRadius, float maxRadius, cS3DVector3 &point, uint32_t flags, cS3DVector3 *normal)
{
	if (CanCreateGroup(group))
	{
		// The city pointer is loaded for the first call and copied to edi for the second (0x00506DDA to 0x00506DF6):
		// one call through the global, one through a local set from it, as in the matched 0x00423140 and 0x00567DF0.
		cISC4City *city = gCity_00506DC0;
		float cityWidth = city->CellWidthX() * gCity_00506DC0->CellCountX();
		if (maxRadius < minRadius)
			maxRadius = minRadius;
		else if (maxRadius > cityWidth)
			maxRadius = cityWidth;

		float radius = random.RandomDoubleUniform() * maxRadius - minRadius + minRadius;
		point[0] = random.RandomDoubleUniform() * 2.0 - 1.0;
		if (flags & 0x40000)
			point[1] = random.RandomDoubleUniform();
		else
			point[1] = 0.0f;
		point[2] = random.RandomDoubleUniform() * 2.0 - 1.0;

		// Three separate floats: y and z have slots of their own (the dead minRadius and group arguments) and are read there
		// again for the offset (0x00506EE8, 0x00506EF4); a vector local or Normalize member does not give this.
		float inverse = DAT_00b09978_00506DC0 / point.Length();
		float unitX = point.x * inverse;
		float unitY = point.y * inverse;
		float unitZ = point.z * inverse;
		point.Set(unitX, unitY, unitZ);
		cS3DVector3 offset(unitX * radius, unitY * radius, unitZ * radius);
		point = offset + center;
		if (!(flags & 0x40000))
			point.y = gTerrain_00506DC0->GetAltitude(point[0], point[2]);
		return true;
	}
	return false;
}
#pragma code_seg()
