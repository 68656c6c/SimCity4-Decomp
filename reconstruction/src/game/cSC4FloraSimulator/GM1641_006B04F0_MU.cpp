#include "cISC4Occupant.h"
#include "cS3DVector3.h"
#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006B04F0")
void cSC4FloraSimulator::DoOccupantInserted(cISC4Occupant *occupant, uint32_t occupantType)
{
	float margin;
	if (occupantType == 0x278128a0)
	{
		margin = 2.0f;
	}
	else
	{
		if (occupantType != 0xc772bf98 || !blockingFilter->IsOccupantIncluded(occupant))
			return;
		margin = 0.0f;
	}
	struct
	{
		cS3DVector3 low;
		cS3DVector3 high;
	} box;
	box.low.x = 1.0f;
	box.low.y = 1.0f;
	box.low.z = 1.0f;
	box.high.x = 0.0f;
	box.high.y = 0.0f;
	box.high.z = 0.0f;
	occupant->GetBoundingBox(&box.low, &box.high);
	box.low.x = box.low.x - margin;
	box.low.y = -margin;
	box.low.z = box.low.z - margin;
	box.high.x = box.high.x + margin;
	box.high.y = margin + 1.7014117e+38f;
	box.high.z = box.high.z + margin;
	DemolishFloraInBoundingBox(&box.low.x, &box.high.x, 0);
}
#pragma code_seg()
