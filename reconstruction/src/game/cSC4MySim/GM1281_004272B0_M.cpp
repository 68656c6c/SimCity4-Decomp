#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
#include "cSC4MySim.h"
#include "cSCPropertyHelp.h"

extern cGZPersistResourceKey DAT_00b07d98;                  // the exemplar that is used without a choice
extern cIGZPersistResourceManager *gResourceManager;   // 0x00B43CA8

#pragma code_seg(".text$004272B0")
// The model and the button of the pedestrian come from the exemplar, otherwise the model is one for random walks.
bool cSC4MySim::SetPedestrian(const cISCResExemplar *exemplar)
{
	cGZPersistResourceKey modelKey = DAT_00b07d98;
	cISCResExemplar *defaultExemplar = 0;
	if (!exemplar)
	{
		gResourceManager->GetResource(modelKey, 0xa52160f5, (void **)&defaultExemplar, 0, 0);
		exemplar = defaultExemplar;
	}
	mPedestrianButtonID = 0;
	mPedestrianKey = cGZPersistResourceKey();
	if (exemplar)
	{
		if (cSCPropertyHelp::GetPropertyValue(exemplar->AsISCPropertyHolder(), 0x9c80416, modelKey))
			mPedestrianKey = modelKey;
		int32_t buttonID = 0;
		if (cSCPropertyHelp::GetPropertyValue(exemplar->AsISCPropertyHolder(), 0xebfc5e5e, buttonID))
			mPedestrianButtonID = buttonID;
	}
	modelKey = GetRandomWalkModelKey();
	if (mPedestrianKey.instance == 0)
		mPedestrianKey = modelKey;
	mDispatch->SetModelBaseResKey(cSC4MySimDispatch::kModelPedestrian, mPedestrianKey, 0);
	mDispatch->SetModelBaseResKey(cSC4MySimDispatch::kModelRandomWalk, modelKey, 0);
	if (defaultExemplar)
		defaultExemplar->Release();
	return true;
}
#pragma code_seg()
