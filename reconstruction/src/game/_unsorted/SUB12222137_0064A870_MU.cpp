#include "cSC4PowerPoleOccupant.h"

class cS3DBoundingBox
{
public:
	cS3DVector3 minimum;
	cS3DVector3 maximum;
};
class cSC4PickContext
{
public:
	cS3DVector3 origin;
	cS3DVector3 direction;
	char pad_0x18[0x28 - 0x18];
	float distance;   // +0x28
};
bool IntersectRayBox_0064A870(const cS3DVector3 *origin, const cS3DVector3 *direction, const cS3DVector3 *minimum,
	const cS3DVector3 *maximum, cS3DVector3 *hit);                 // 0x005D6580
float Distance_0064A870(const cS3DVector3 *a, const cS3DVector3 *b);        // 0x005D7660

#pragma code_seg(".text$0064A870")
bool cSC4PowerPoleOccupant::Pick(cSC4PickContext *context)
{
	if (model)
	{
		cS3DBoundingBox box;
		box.minimum.x = 1.0f;
		box.minimum.y = 1.0f;
		box.minimum.z = 1.0f;
		box.maximum.x = 0.0f;
		box.maximum.y = 0.0f;
		box.maximum.z = 0.0f;
		model->GetBounds(box);
		cS3DVector3 minimum;
		minimum.x = box.minimum.x + position.x;
		minimum.y = box.minimum.y + position.y;
		minimum.z = box.minimum.z + position.z;
		cS3DVector3 maximum;
		maximum.x = box.maximum.x + position.x;
		maximum.y = box.maximum.y + position.y;
		maximum.z = box.maximum.z + position.z;
		for (int side = 0; side < 2; ++side)
		{
			for (uint32_t i = 0; i < walls[side].size(); ++i)
			{
				if (walls[side][i].x < minimum.x)
					minimum.x = walls[side][i].x;
				if (walls[side][i].y < minimum.y)
					minimum.y = walls[side][i].y;
				if (walls[side][i].z < minimum.z)
					minimum.z = walls[side][i].z;
				if (walls[side][i].x > maximum.x)
					maximum.x = walls[side][i].x;
				if (walls[side][i].y > maximum.y)
					maximum.y = walls[side][i].y;
				if (walls[side][i].z > maximum.z)
					maximum.z = walls[side][i].z;
			}
		}
		cS3DVector3 hit;
		if (IntersectRayBox_0064A870(&context->origin, &context->direction, &minimum, &maximum, &hit))
		{
			float distance = Distance_0064A870(&context->origin, &hit);
			if (distance < context->distance)
			{
				context->distance = distance;
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
