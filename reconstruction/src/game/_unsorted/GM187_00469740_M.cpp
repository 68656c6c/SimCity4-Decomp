#include "cS3DVector3.h"
#include "cSC4AutomataManager.h"

#pragma code_seg(".text$00469740")
cISC4AutomataManager::tDispatchLocation::tDispatchLocation(const cS3DVector3 &point)
{
	type = 1;
	position.x = point.x;
	position.y = point.y;
	position.z = point.z;
}
#pragma code_seg()
