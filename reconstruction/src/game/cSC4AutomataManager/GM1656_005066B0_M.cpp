#include "cIGZMessageServer.h"
#include "cIGZMessageServer2.h"
#include "cISC4AutomataControllerManager.h"
#include "cISC4AutomataScriptSystem.h"
#include "cISC4City.h"
#include "cISC4TrafficNetworkMap.h"
#include "cSC4AutomataManager.h"
#include "SC4MessageIDs.h"

cIGZMessageServer2 *FUN_00602600();

extern cIGZMessageServer2 *DAT_00b43ccc;
extern cIGZMessageServer *DAT_00b43cac;
extern cISC4City *DAT_00b43cec;

#pragma code_seg(".text$005066B0")
bool cSC4AutomataManager::Init()
{
    if (!isInitialized)
    {
        isInitialized = true;
        StaticInit();
        cIGZMessageServer2 *server = DAT_00b43ccc;
        if (server != 0)
        {
            cIGZMessageTarget2 *target = this;
            server->AddNotification(target, kSC4MessageViewZRChange3);
            server->AddNotification(target, kSC4MessageViewTChange3);
            server->AddNotification(target, kSC4MessagePreViewFilterChange);
            server->AddNotification(target, kSC4MessagePostCityInit);
            server->AddNotification(target, kSC4MessagePreCityShutdown);
            server->AddNotification(target, kSC4MessageInsertOccupant);
            server->AddNotification(target, kSC4MessageRemoveOccupant);
            server->AddNotification(target, kSC4MessageBuildingCompletionChange);
            server->AddNotification(target, kSC4MessageSimEmergencyPauseChange);
            server->AddNotification(target, kSC4MessageRemoveAutomataController);
            server->AddNotification(target, 0xc9f775bb);
            server->AddNotification(target, kSC4MessageMouseScrollBegin);
            server->AddNotification(target, kSC4MessageMouseScrollEnd);
            server->AddNotification(target, kSC4MessageOccupantGroupChanged);
        }
        server = FUN_00602600();
        if (server != 0)
            server->AddNotification(this, 0xff);
        if (DAT_00b43cac != 0)
            DAT_00b43cac->AddNotification(this, 0);
        if (trafficNetwork == 0)
        {
            trafficNetwork = DAT_00b43cec->GetTrafficNetwork();
            trafficNetwork->AddRef();
        }
        if (scriptSystem == 0)
        {
            scriptSystem = DAT_00b43cec->GetAutomataScriptSystem();
            scriptSystem->AddRef();
        }
        if (controllerManager == 0)
        {
            controllerManager = DAT_00b43cec->GetAutomataControllerManager();
            controllerManager->AddRef();
        }
        SeedTrackedBuildingsMap();
        ScanExemplars();
    }
    return true;
}
#pragma code_seg()
