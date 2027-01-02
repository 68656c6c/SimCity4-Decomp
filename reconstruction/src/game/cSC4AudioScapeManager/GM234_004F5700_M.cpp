#include "cIGZFramework.h"
#include "cSC4AudioScapeManager.h"

cIGZFramework *RZGetFramework();

#pragma code_seg(".text$004F5700")
bool cSC4AudioScapeManager::Shutdown()
{
	if (mInitialized)
	{
		mLayerSection.Lock();
		while (!mLayers.empty())
			DestroyLayer(mLayers.front()->mID);
		cIGZFramework *framework = RZGetFramework();
		if (framework)
		{
			framework->RemoveFromTick(this);
			framework->RemoveSystemService(this);
		}
		mSndSys.AsPPVoid();
		mSoundManager.AsPPVoid();
		gSndSys.AsPPVoid();
		mInitialized = false;
		cIGZCriticalSection *section = &mLayerSection;
		section->Unlock();
	}
	return true;
}
#pragma code_seg()
