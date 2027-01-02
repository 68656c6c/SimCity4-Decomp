#include "cIGZMessageServer2.h"
#include "cIGZPersistResourceManager.h"
#include "cISC43DRender.h"
#include "cISC4LotDeveloper.h"
#include "cISC4LotManager.h"
#include "cISC4OccupantManager.h"
#include "cISTETerrain.h"
#include "cSC4ModelMaker.h"
#include "SC4MessageIDs.h"

extern cIGZMessageServer2 *gMessageServer;

#pragma code_seg(".text$004929F0")
bool cSC4ModelMaker::Shutdown()
{
	if (initialized)
	{
		if (animationCoordinator)
		{
			animationCoordinator->Shutdown();
			animationCoordinator->Release();
			animationCoordinator = 0;
		}
		if (backgroundLoader)
		{
			backgroundLoader->Shutdown();
			backgroundLoader->Release();
			backgroundLoader = 0;
		}
		if (tickManager)
		{
			tickManager->Release();
			tickManager = 0;
		}
		if (terrain)
		{
			terrain->Release();
			terrain = 0;
		}
		if (lotDeveloper)
		{
			lotDeveloper->Release();
			lotDeveloper = 0;
		}
		if (lotManager)
		{
			lotManager->Release();
			lotManager = 0;
		}
		if (occupantManager)
		{
			occupantManager->Release();
			occupantManager = 0;
		}
		if (renderer)
		{
			viewUtilities = 0;
			renderer->Release();
			renderer = 0;
		}
		if (resourceManager)
		{
			resourceManager->Release();
			resourceManager = 0;
		}
		cRZAutoRefCount<cS3DTextureBinding> noTexture;
		std::fill(effectTextures, effectTextures + 5, noTexture);
		cIGZMessageServer2 *server = gMessageServer;
		if (registered)
		{
			registered = false;
			cISC4AnimationTickManager *ticks = SL::ATM();
			if (ticks)
				ticks->RemoveTickableObject(this, 0xc0);
			if (server)
			{
				server->RemoveNotification(this, kSC4MessageCreateOccupant);
				server->RemoveNotification(this, kSC4MessageDestroyOccupant);
				server->RemoveNotification(this, kSC4MessageChangeOccupant);
				server->RemoveNotification(this, kSC4MessageMoveOccupant);
				server->RemoveNotification(this, 0xe99b3d4d);
				server->RemoveNotification(this, kSC4MessageOccupantHighlightChange);
				server->RemoveNotification(this, kSC4MessageMultipleViewChangeBegin);
				server->RemoveNotification(this, kSC4MessageMultipleViewChangeEnd);
				server->RemoveNotification(this, kSC4MessageViewZRChange2);
				server->RemoveNotification(this, kSC4MessageViewZRChange3);
				server->RemoveNotification(this, kSC4MessageViewTChange2);
				server->RemoveNotification(this, kSC4MessagePostViewInit);
				server->RemoveNotification(this, kSC4MessageInsertOccupant);
				server->RemoveNotification(this, kSC4MessageRemoveOccupant);
				server->RemoveNotification(this, kSC4MessageShowOccupant);
				server->RemoveNotification(this, kSC4MessagePostViewFilterChange);
				server->RemoveNotification(this, kSC4MessageBuildingCompletionChange);
				server->RemoveNotification(this, kSC4MessageBuildingVisualStateChange);
				server->RemoveNotification(this, kSC4MessagePropStateChange);
				server->RemoveNotification(this, kSC4MessageDeferOccupantOperations);
				server->RemoveNotification(this, 0xc9da96ea);
				server->RemoveNotification(this, 0xba44eb51);
				server->RemoveNotification(this, kSC4MessageMouseScrollBegin);
				server->RemoveNotification(this, kSC4MessageMouseScrollEnd);
				server->RemoveNotification(this, 0xc9f775bb);
			}
		}
		if (server)
		{
			server->RemoveNotification(this, kSC4MessagePostCityInit);
			server->RemoveNotification(this, kSC4MessagePreSave);
			server->RemoveNotification(this, kSC4MessagePostSave);
		}
		if (viewFilter)
		{
			viewFilter->Release();
			viewFilter = 0;
		}
		if (zoomRotationFilter)
		{
			zoomRotationFilter->Release();
			zoomRotationFilter = 0;
		}
		if (terrainHidingTypes)
		{
			terrainHidingTypes->Release();
			terrainHidingTypes = 0;
		}
		if (modelTypes)
		{
			modelTypes->Release();
			modelTypes = 0;
		}
		deferredOperations.clear();
		initialized = false;
	}
	return true;
}
#pragma code_seg()
