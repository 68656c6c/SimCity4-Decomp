#include "cISC4LightingManager.h"
#include "cSC4NetworkOccupant.h"

extern cISC4LightingManager *DAT_00b43ddc;

#pragma code_seg(".text$0061DB00")
bool cSC4NetworkOccupantWithPreBuiltModel::Init()
{
	bool result = true;
	if (!IsInitialized()) {
		result = cSC4NetworkOccupant::Init();
		if (result) {
			cS3DModelInstanceBasic::properties = cS3DModelInstanceBasic::properties & ~0x10u | 0x40;
			SetLit(DAT_00b43ddc->IsNight());
			RecomputeShearTransform();
		}
	}
	return result;
}
#pragma code_seg()
