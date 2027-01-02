#include "cSC4AudioScapeManager.h"

#pragma code_seg(".text$004F51E0")
bool cSC4AudioScapeManager::InsertInstance(uint32_t layerID, uint32_t instanceID, const cS3DVector3 &position, float radius)
{
	return InsertInstance(layerID, 0, false, instanceID, position, radius);
}
#pragma code_seg()
