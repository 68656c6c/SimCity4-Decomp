#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$00649E50")
void cSC4PowerPoleOccupant::GetBounds(cS3DBoundingBox &box)
{
	if (model)
		model->GetBounds(box);
}
#pragma code_seg()
