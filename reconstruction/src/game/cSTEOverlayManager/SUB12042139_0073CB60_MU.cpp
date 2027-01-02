#include "cIGZFramework.h"
#include "cIGZMessageServer2.h"
#include "cIS3DTextureBindingFactory.h"
#include "cISTETerrain.h"
#include "cSTEOverlayManager.h"
#include "cSTETerrainView3D.h"

struct cPreferenceValues { char pad_0x00[0xbc]; int32_t field_0xbc; char pad_0xc0[0x1fc - 0xc0]; int32_t shadowDetail; };   // names of the types are ours
struct cPreferences { char pad_0x00[0x18]; cPreferenceValues *values; };   // GM94_00736100_M.cpp uses one more field, at +0x0c
extern cPreferences *DAT_00b43cc4;
extern cIGZMessageServer2 *DAT_00b43ccc;
extern cISTETerrain *DAT_00b43cf4;

cIGZFramework *__cdecl RZGetFramework();
// cRZSysServPtr of the texture service, with the constructor expanded.
struct cTextureServicePtr   // our name
{
	cTextureServicePtr()
	{
		p = 0;
		cIGZFramework *framework = RZGetFramework();
		if (framework)
			framework->GetSystemService(0x1ac0e11a, 0xfac0e219, (void **)&p);
	}
	~cTextureServicePtr();   // 0x004495C0

	cIS3DTextureBindingFactory *p;
};
#pragma code_seg(".text$0073CB60")
void cSTEOverlayManager::Init(cSTETerrainView3D *newView, bool newIsDynamic, bool newIsOnWater)
{
	view = newView;
	isDynamic = newIsDynamic;
	isOnWater = newIsOnWater;
	isInitialized = true;
	{
		cTextureServicePtr service;
		textures = service.p;
	}
	terrain = DAT_00b43cf4;
	cellCountX = terrain->CellCountX();
	cellCountZ = terrain->CellCountZ();
	float size = terrain->CellWidth();
	cellSize = size;
	cellsPerMeter = 1.0f / size;
	terrainSize = cS3DVector3((float)cellCountX, (float)cellCountX, (float)cellCountZ) * size;
	terrainCells = cRZRect(0, 0, cellCountX, cellCountZ);
	{
		cIS3DTextureBindingFactory *factory = textures;
		drawnDecalCount = 0;
		drawnShadowCount = 0;
		vertexBuffer = 0;
		factory->GetBinding(0xaa592b77, (cS3DTextureBinding **)maskTexture.AsPPVoid());
	}
	InitDrawStates();
	if (!isDynamic)
		InitOverlayCells();
	if (cIGZMessageServer2 *server = DAT_00b43ccc)
		server->AddNotification(this, 0xc9f775bb);
	cPreferences *preferences = DAT_00b43cc4;
	shadowDetail = preferences->values->shadowDetail;
	field_0x1c = preferences->values->field_0xbc;
}
#pragma code_seg()
