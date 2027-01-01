#include "cSC4NetworkOccupant.h"

// The binary repeats these six tests for each of the seven points, with the address of the point taken once.
// codegen-only: __forceinline, a plain inline function stays a call here; plain form tested.
__forceinline void GrowBounds_0061A430(cS3DVector3 *low, cS3DVector3 *high, const cS3DVector3 &point)
{
	if (point.x < low->x)
		low->x = point.x;
	if (point.y < low->y)
		low->y = point.y;
	if (point.z < low->z)
		low->z = point.z;
	if (point.x > high->x)
		high->x = point.x;
	if (point.y > high->y)
		high->y = point.y;
	if (point.z > high->z)
		high->z = point.z;
}

#pragma code_seg(".text$0061A430")
// the box around the occupant's position, its four corners and its ground triangles
void cSC4NetworkOccupant::ComputeBoundingBox(cS3DVector3 *low, cS3DVector3 *high)
{
	GetPosition(low);
	*high = *low;
	for (int corner = 0; corner < 4; corner++)
		GrowBounds_0061A430(low, high, corners[corner].GetPosition());
	for (int i = 0, count = triangles.size(); i < count; i++)
	{
		for (int j = 0; j < 3; j++)
			GrowBounds_0061A430(low, high, triangles[i].vertices[j].GetPosition());
	}
}
#pragma code_seg()
