#include "cIGZMessageServer2.h"
#include "cIGZPersistResourceManager.h"
#include "cISC43DRender.h"
#include "cISC4View3DWin.h"
#include "cSC4ModelMaker.h"
#include "cSC4View3DWin.h"
#include "SC4MessageIDs.h"

class cIGZProperties   // another view of cSC4RenderProperties; the name of the method is a guess
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual int32_t GetInt(int32_t index);   // +0x1c
};

extern cISC4View3DWin *gView3DWin;
extern cIGZMessageServer2 *gMessageServer;
extern cIGZPersistResourceManager *gResourceManager;
extern cIGZProperties *gRenderProperties;
extern int32_t DAT_00b216fc;   // nModelLODOffset

#pragma code_seg(".text$00494800")
bool cSC4ModelMaker::Init()
{
	if (!initialized)
	{
		if (!viewFilter)
		{
			cSC4ViewFilterInformation info;
			info.filter = 0;
			gView3DWin->GetCurrentViewFilterInfo(info);
			if (info.filter)
				viewFilter = info.filter;
		}
		CreateOccupantFilters();
		cIGZMessageServer2 *server = gMessageServer;
		if (server)
		{
			server->AddNotification(this, kSC4MessagePostCityInit);
			server->AddNotification(this, kSC4MessagePreSave);
			server->AddNotification(this, kSC4MessagePostSave);
		}
		if (!resourceManager)
		{
			resourceManager = gResourceManager;
			resourceManager->AddRef();
		}
		if (!renderer)
		{
			renderer = gView3DWin->GetRenderer();
			renderer->AddRef();
		}
		if (renderer)
			viewUtilities = (SC4ViewUtilities *)renderer->GetViewUtilities();
		textureLight.Set(0.0f, 0.0f, 0.0f);
		int32_t offset = gRenderProperties->GetInt(0x16);
		if (offset < 0)
			offset = 0;
		else if (offset > 2)
			offset = 2;
		DAT_00b216fc = offset;
		DetermineLoadRadiusAroundVisibleArea();
		initialized = true;
	}
	return true;
}
#pragma code_seg()
