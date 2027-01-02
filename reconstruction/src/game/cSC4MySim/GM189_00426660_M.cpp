#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
#include "cSC4MySim.h"
#include "cSCPropertyHelp.h"

extern cGZPersistResourceKey DAT_00b07d8c;                  // the exemplar of the car that is used without a choice
extern cIGZPersistResourceManager *gResourceManager;   // 0x00B43CA8

#pragma code_seg(".text$00426660")
// The model and the button of the car come from the exemplar.
bool cSC4MySim::SetCar(const cISCResExemplar *exemplar)
{
	cGZPersistResourceKey modelKey = DAT_00b07d8c;
	cISCResExemplar *defaultExemplar = 0;
	if (!exemplar)
	{
		gResourceManager->GetResource(DAT_00b07d8c, 0xa52160f5, (void **)&defaultExemplar, 0, 0);
		exemplar = defaultExemplar;
	}
	mCarButtonID = 0;
	mCarKey = cGZPersistResourceKey();
	if (exemplar)
	{
		if (cSCPropertyHelp::GetPropertyValue(exemplar->AsISCPropertyHolder(), 0x9c80416, modelKey))
			mCarKey = modelKey;
		int32_t buttonID = 0;
		if (cSCPropertyHelp::GetPropertyValue(exemplar->AsISCPropertyHolder(), 0xebfc5e5e, buttonID))
			mCarButtonID = buttonID;
	}
	mDispatch->SetModelBaseResKey(cSC4MySimDispatch::kModelCar, mCarKey, 0);
	if (defaultExemplar)
		defaultExemplar->Release();
	return true;
}
#pragma code_seg()
