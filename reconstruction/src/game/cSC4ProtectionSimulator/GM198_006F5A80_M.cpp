#include "cISTETerrain.h"
#include "cSC4ProtectionSimulator.h"

extern cISTETerrain *gTerrain_00B43CF4;
extern cISC4DispatchManager *gDispatchManager_00B43D04;

#pragma code_seg(".text$006F5A80")
bool cSC4ProtectionSimulator::CanDispatch(float x, float z, bool *canDispatch)
{
	int32_t count = GetMaxPossibleDispatchCount();
	if (count > 0)
	{
		cISTETerrain *terrain = gTerrain_00B43CF4;
		if (terrain)
		{
			float altitude = terrain->GetAltitude(x, z);
			if (terrain->GetSeaLevel() < altitude)
			{
				cISC4DispatchManager *dispatchManager = gDispatchManager_00B43D04;
				if (dispatchManager)
				{
					*canDispatch = dispatchManager->GetDispatchCount(ProtectionGetDispatchType()) >= (uint32_t)count;
					return true;
				}
			}
		}
	}
	return false;
}
#pragma code_seg()
