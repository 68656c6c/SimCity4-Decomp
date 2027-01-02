#include <hash_map>
#include "cIGZPersistResourceManager.h"
#include "cIS3DTextureBindingFactory.h"
#include "cSC4PowerPoleOccupant.h"

class cS3DTextureBinding
{
public:
	uint32_t Release();   // 0x008090E0, our name
};

typedef std::hash_map<unsigned long, cS3DTextureBinding *> tTextureMap;
extern bool DAT_00b46764_0064CC20;                  // sbInited in the Mac builds
extern cIGZPersistResourceManager *gResourceManager_00B46768_0064AD90;   // spResMan
extern cIS3DTextureBindingFactory *DAT_00b46758;    // spTextureBindingFactory
extern tTextureMap DAT_00b46784;                    // sTexResIdToInfoMap

#pragma code_seg(".text$0064BD80")
bool cSC4PowerPoleOccupant::StaticShutdown(void *)
{
	if (DAT_00b46764_0064CC20)
	{
		DAT_00b46764_0064CC20 = false;
		tTextureMap::iterator last = DAT_00b46784.end();
		for (tTextureMap::iterator texture = DAT_00b46784.begin(); texture != last; ++texture)
		{
			if ((*texture).second)
				(*texture).second->Release();
		}
		DAT_00b46784.clear();
		if (DAT_00b46758)
		{
			DAT_00b46758->Release();
			DAT_00b46758 = 0;
		}
		if (gResourceManager_00B46768_0064AD90)
		{
			gResourceManager_00B46768_0064AD90->Release();
			gResourceManager_00B46768_0064AD90 = 0;
		}
	}
	return true;
}
#pragma code_seg()
