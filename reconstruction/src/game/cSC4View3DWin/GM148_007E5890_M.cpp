#include "cIS3DModelInstance.h"
#include "cISC43DRender.h"
#include "cSC4View3DWin.h"

#pragma code_seg(".text$007E5890")
bool cSC4View3DWin::PickOccupant(int32_t screenX, int32_t screenZ, cISC4Occupant *&occupantOut)
{
	bool found = false;
	occupantOut = 0;
	if (renderer)
	{
		cIS3DModelInstance *model = 0;
		if (renderer->Pick(screenX, screenZ, 0, model))
		{
			cISC4Occupant *occupant;
			cIGZUnknown *owner = model->GetOwner();
			if (owner && owner->QueryInterface(0x26bb767e, reinterpret_cast<void **>(&occupant)))
			{
				occupantOut = occupant;
				found = true;
			}
			model->Release();
		}
	}
	return found;
}
#pragma code_seg()
