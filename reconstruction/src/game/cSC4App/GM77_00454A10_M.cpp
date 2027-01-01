#include "cIGZPersistDBSegment.h"
#include "cIGZPersistResourceManager.h"
#include "cSC4App.h"

extern cIGZPersistResourceManager *DAT_00b43ca8;

#pragma code_seg(".text$00454A10")
void cSC4App::UnregisterCityDBSegment()
{
	if (mCitySegment)
	{
		DAT_00b43ca8->UnregisterDBSegment(*mCitySegment);
		mCitySegment->Shutdown();
		mCitySegment->Close();
		mCitySegment->Release();
		mCitySegment = 0;
	}
}
#pragma code_seg()
