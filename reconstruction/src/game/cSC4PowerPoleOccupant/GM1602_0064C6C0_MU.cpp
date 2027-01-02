#include <hash_map>
#include "SC4DrawContext.h"
#include "cGZPersistResourceKey.h"
#include "cIS3DTextureBindingFactory.h"
#include "cSC4PowerPoleOccupant.h"

class cS3DTextureBinding
{
public:
	uint32_t Release();   // 0x008090E0, our name
};

typedef std::hash_map<unsigned long, cS3DTextureBinding *> tTextureMap;
extern tTextureMap DAT_00b46784;                     // sTexResIdToInfoMap in the Mac builds, the textures by their instance
extern cIS3DTextureBindingFactory *DAT_00b46758;     // spTextureBindingFactory
extern int DAT_00b0c0a8_0064C800;                    // sCurZoom, the zoom the textures are loaded for

#pragma code_seg(".text$0064C6C0")
void cSC4PowerPoleOccupant::ChangeZoomLevel(SC4DrawContext *context)
{
	tTextureMap::iterator texture = DAT_00b46784.begin();
	cGZPersistResourceKey key;
	key.type = 0x7ab50e44;
	int newZoom = context->zoom;
	if (DAT_00b0c0a8_0064C800 != newZoom)
	{
		DAT_00b0c0a8_0064C800 = newZoom;
		for (; texture != DAT_00b46784.end(); ++texture)
		{
			cS3DTextureBinding **binding = &(*texture).second;
			if (*binding)
			{
				(*binding)->Release();
				*binding = 0;
			}
			key.group = 0x1abe787d;
			key.instance = (*texture).first;
			if (!DAT_00b46758->GetBinding(key, binding))
			{
				key.group = 0x1abe787d;
				DAT_00b46758->GetBinding(key, binding);
			}
		}
	}
	rotation = context->rotation;
	zoom = context->zoom;
	LoadModel();
	CreateFloor();
	CreateWalls();
}
#pragma code_seg()
