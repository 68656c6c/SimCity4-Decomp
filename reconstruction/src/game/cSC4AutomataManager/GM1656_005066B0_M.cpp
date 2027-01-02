#include "cIGZMessageServer.h"
#include "cIGZMessageServer2.h"
#include "cISC4AutomataControllerManager.h"
#include "cISC4AutomataScriptSystem.h"
#include "cISC4City.h"
#include "cISC4TrafficNetworkMap.h"
#include "cSC4AutomataManager.h"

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
            server->AddNotification(target, 0xa6b79602);
            server->AddNotification(target, 0xa6b79612);
            server->AddNotification(target, 0x6cdb65a);
            server->AddNotification(target, 0x26d31ec1);
            server->AddNotification(target, 0x26d31ec2);
            server->AddNotification(target, 0x99ef1142);
            server->AddNotification(target, 0x99ef1143);
            server->AddNotification(target, 0x2977ae2f);
            server->AddNotification(target, 0x4a7fb807);
            server->AddNotification(target, 0xea298d50);
            server->AddNotification(target, 0xc9f775bb);
            server->AddNotification(target, 0xcad61e00);
            server->AddNotification(target, 0xead61e16);
            server->AddNotification(target, 0xebff18a3);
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
