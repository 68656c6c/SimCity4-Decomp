#include "cISC43DRender.h"
#include "cSC4NetworkOccupant.h"

extern cISC43DRender *DAT_00b43dd0;

#pragma code_seg(".text$0061D540")
void cSC4NetworkOccupantWithPreBuiltModel::SetTranslucency(bool translucent, uint8_t alpha)
{
	cSC4NetworkOccupant::SetTranslucency(translucent, alpha);

	cISC43DRender *render = DAT_00b43dd0;
	float opacity = alpha * (1.0f / 255.0f);
	if (model) {
		SC4DrawAttributes attributes = model->GetDrawAttributes();
		if (translucent) {
			attributes.flags |= 2;
			attributes.opacity = opacity;
		} else {
			attributes.flags &= ~2;
			attributes.opacity = 1.0f;
		}
		model->SetDrawAttributes(attributes);
		if (render->IsModelInserted(model))
			render->ChangeModel(model, 5);
	}
	if (supportModel) {
		SC4DrawAttributes attributes = supportModel->GetDrawAttributes();
		if (translucent) {
			attributes.flags |= 2;
			attributes.opacity = opacity;
		} else {
			attributes.flags &= ~2;
			attributes.opacity = 1.0f;
		}
		supportModel->SetDrawAttributes(attributes);
		if (render->IsModelInserted(supportModel))
			render->ChangeModel(supportModel, 5);
	}
}
#pragma code_seg()
