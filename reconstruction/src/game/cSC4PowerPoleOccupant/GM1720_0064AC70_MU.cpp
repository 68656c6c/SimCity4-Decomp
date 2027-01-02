#include "cISCResExemplar.h"
#include "cSC4PowerPoleOccupant.h"
#include "cSCPropertyHelp.h"

#pragma code_seg(".text$0064AC70")
void cSC4PowerPoleOccupant::SetModelPosition()
{
	if (model)
	{
		cS3DTransform modelTransform;
		model->GetTransform(modelTransform);
		cS3DVector3 ownPosition;
		GetPosition(&ownPosition);
		std::vector<float> offset;
		cISCPropertyHolder *properties = GetResExemplar()->AsISCPropertyHolder();
		cSCPropertyHelp::GetPropertyValue(properties, 0x4835c6a4, offset);
		modelTransform.SetPosition(ownPosition + *reinterpret_cast<const cS3DVector3 *>(offset.begin()));
		model->SetTransform(modelTransform);
	}
}
#pragma code_seg()
