#include "cIGZCmdLine.h"
#include "cIGZFramework.h"
#include "cIGZMessageServer2.h"
#include "cISC4BuildingDevelopmentSimulator.h"
#include "cISC4LotDeveloper.h"
#include "cISC4LotManager.h"
#include "cISC4OccupantManager.h"
#include "cISC4View3DWin.h"
#include "cISTETerrain.h"
#include "cRZString.h"
#include "cSC4ModelMaker.h"
#include "cSC4View3DWin.h"
#include "SC4LoadSave.h"
#include "SC4MessageIDs.h"
#include "SC4ViewUtilities.h"
#include <new>

extern cISC4BuildingDevelopmentSimulator *gBuildingDevelopmentSimulator;
extern cISC4LotManager *gLotManager;
extern cIGZMessageServer2 *gMessageServer;
extern cISC4OccupantManager *gOccupantManager;
extern cISTETerrain *gTerrain;
extern cISC4View3DWin *gView3DWin;
extern SC4ViewUtilities *DAT_00b43dd8;
cIGZFramework *RZGetFramework();   // 0x008793EC

// Takes what a loaded city has, makes the models of its occupants and registers for its messages.
#pragma code_seg(".text$00494DA0")
void cSC4ModelMaker::DoPostCityInit()
{
	cIGZCmdLine *commandLine = RZGetFramework()->CommandLine();
	cRZString value;
	if (commandLine->IsSwitchPresent(cRZString("backgroundLoader"), value, true))
	{
		value.MakeLower();
		if (value == "off")
			usesBackgroundLoader = false;
		else if (value == "on")
			usesBackgroundLoader = true;
	}
	if (commandLine->IsSwitchPresent(cRZString("IgnoreMissingModelDataBugs"), value, true))
	{
		value.MakeLower();
		if (value == "off")
			ignoresMissingModelData = false;
		else if (value == "on")
			ignoresMissingModelData = true;
	}
	if (usesBackgroundLoader)
	{
		backgroundLoader = new cSC4ModelBackgroundLoader;
		backgroundLoader->AddRef();
		backgroundLoader->Init(this);
	}
	if (!animationCoordinator)
	{
		animationCoordinator = new cSC4AnimationCoordinator;
		animationCoordinator->AddRef();
		animationCoordinator->Init();
	}
	if (!occupantManager)
	{
		occupantManager = gOccupantManager;
		occupantManager->AddRef();
	}
	if (!lotManager)
	{
		lotManager = gLotManager;
		lotManager->AddRef();
	}
	if (!lotDeveloper)
	{
		lotDeveloper = gBuildingDevelopmentSimulator->GetLotDeveloper();
		lotDeveloper->AddRef();
	}
	if (!terrain)
	{
		terrain = gTerrain;
		terrain->AddRef();
		cityWidth = terrain->CellCountX();
		cityDepth = terrain->CellCountZ();
		cityCells.Set(0, 0, cityWidth - 1, cityDepth - 1);
	}
	if (!tickManager)
	{
		tickManager = SL::ATM();
		tickManager->AddRef();
	}
	SC4ViewUtilities *utilities = DAT_00b43dd8;
	if (utilities)
	{
		zoom = newZoom = utilities->zoom;
		rotation = newRotation = utilities->rotation;
	}
	UpdateModelLoadRect();
	if (viewFilter)
	{
		viewFilter->Release();
		viewFilter = 0;
	}
	cSC4ViewFilterInformation info;
	info.filter = 0;
	gView3DWin->GetCurrentViewFilterInfo(info);
	if (info.filter)
		viewFilter = info.filter;
	SC4OccupantList occupants;
	occupantManager->GetOccupantsByOccupantManagerCells((std::list<cISC4Occupant *> &)occupants, 0, 0, modelTypes, -1);
	if (!occupants.empty())
	{
		SC4OccupantList::iterator it = occupants.begin();
		SC4OccupantList::iterator end = occupants.end();
		for (; it != end; ++it)
		{
			cISC4Occupant *occupant = *it;
			bool visible = occupant->IsFlagSet(4);
			uint32_t occupantType = occupant->GetType();
			DoOccupantCreated(occupant, visible, occupantType);
			DoOccupantShown(occupant, visible, occupantType);
			occupant->Release();
		}
	}
	cIGZMessageServer2 *server = gMessageServer;
	if (server)
	{
		server->AddNotification(this, kSC4MessageCreateOccupant);
		server->AddNotification(this, kSC4MessageDestroyOccupant);
		server->AddNotification(this, kSC4MessageChangeOccupant);
		server->AddNotification(this, kSC4MessageMoveOccupant);
		server->AddNotification(this, 0xe99b3d4d);
		server->AddNotification(this, kSC4MessageOccupantHighlightChange);
		server->AddNotification(this, kSC4MessageMultipleViewChangeBegin);
		server->AddNotification(this, kSC4MessageMultipleViewChangeEnd);
		server->AddNotification(this, kSC4MessageViewZRChange2);
		server->AddNotification(this, kSC4MessageViewZRChange3);
		server->AddNotification(this, kSC4MessageViewTChange2);
		server->AddNotification(this, kSC4MessagePostViewInit);
		server->AddNotification(this, kSC4MessageInsertOccupant);
		server->AddNotification(this, kSC4MessageRemoveOccupant);
		server->AddNotification(this, kSC4MessageShowOccupant);
		server->AddNotification(this, kSC4MessagePostViewFilterChange);
		server->AddNotification(this, kSC4MessageBuildingCompletionChange);
		server->AddNotification(this, kSC4MessageBuildingVisualStateChange);
		server->AddNotification(this, kSC4MessagePropStateChange);
		server->AddNotification(this, kSC4MessageDeferOccupantOperations);
		server->AddNotification(this, 0xc9da96ea);
		server->AddNotification(this, 0xba44eb51);
		server->AddNotification(this, kSC4MessageMouseScrollBegin);
		server->AddNotification(this, kSC4MessageMouseScrollEnd);
		server->AddNotification(this, 0xc9f775bb);
	}
	cISC4AnimationTickManager *ticks = SL::ATM();
	if (ticks)
		ticks->AddTickableObject(this, 0xc0);
	registered = true;
}
#pragma code_seg()
