#include "cISC43DRender.h"
#include "cSC4Vehicle.h"

extern cISC43DRender *DAT_00b43dd0;

#pragma code_seg(".text$0055BE00")
void cSC4Vehicle::ClearMotionBlur()
{
	cISC43DRender *render = DAT_00b43dd0;
	for (int i = 0; i < 4; i++)
	{
		cIS3DModelInstanceAnimated *model = motionBlurModels[i];
		if (model)
		{
			if (render)
				render->RemoveModel(model->AsModelInstance());
			model->Release();
			motionBlurModels[i] = 0;
		}
	}
}
#pragma code_seg()
