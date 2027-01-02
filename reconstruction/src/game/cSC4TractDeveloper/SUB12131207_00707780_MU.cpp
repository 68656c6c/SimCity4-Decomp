#include "cIGZMessageServer2.h"
#include "cISC4City.h"
#include "cISC4LandValueSimulator.h"
#include "cISC4LotConfigurationManager.h"
#include "cISC4LotDeveloper.h"
#include "cISC4LotManager.h"
#include "cISC4PlumbingSimulator.h"
#include "cISC4PowerSimulator.h"
#include "cISC4Simulator.h"
#include "cISC4TrafficSimulator.h"
#include "cISC4ZoneManager.h"
#include "cRZString.h"
#include "cSC4TractDeveloper.h"

extern cISC4City *gCity;                                       // 0x00B43CEC
extern cISC4BuildingDevelopmentSimulator *g_b43d68;            // the building development simulator
extern cISC4LandValueSimulator *gLandValueSimulator;           // 0x00B43D88
extern cISC4LotDeveloper *g_b43d20;                            // the lot developer
extern cISC4LotConfigurationManager *g_b43d18;                 // the lot configuration manager
extern cISC4LotManager *gLotManager;                           // 0x00B43D08
extern cISC4PlumbingSimulator *gPlumbingSimulator;             // 0x00B43D94
extern cISC4PowerSimulator *gPowerSimulator;                   // 0x00B43DA0
extern cISC4TrafficSimulator *gTrafficSimulator;               // 0x00B43DA8
extern cISC4ZoneManager *gZoneManager;                         // 0x00B43D14
extern cIGZMessageServer2 *gMessageServer;                     // 0x00B43CCC
extern cISC4Simulator *gSimulator;                             // 0x00B43D5C
extern bool g_b4afc8_00707780;                                 // mbStaticInitialized

#define SC4_GET_SERVICE(member, service) if (!member) { member = service; if (!member) return false; member->AddRef(); }

#pragma code_seg(".text$00707780")
bool cSC4TractDeveloper::Init()
{
	if (!mbInitialized)
	{
		if (!g_b4afc8_00707780)
			g_b4afc8_00707780 = true;
		ReadSimulatorTunableValues();
		SC4_GET_SERVICE(mCity, gCity)
		SC4_GET_SERVICE(mBuildingDevelopmentSimulator, g_b43d68)
		SC4_GET_SERVICE(mLandValueSimulator, gLandValueSimulator)
		SC4_GET_SERVICE(mLotDeveloper, g_b43d20)
		SC4_GET_SERVICE(mLotConfigurationManager, g_b43d18)
		SC4_GET_SERVICE(mLotManager, gLotManager)
		SC4_GET_SERVICE(mPlumbingSimulator, gPlumbingSimulator)
		SC4_GET_SERVICE(mPowerSimulator, gPowerSimulator)
		SC4_GET_SERVICE(mTrafficSimulator, gTrafficSimulator)
		SC4_GET_SERVICE(mZoneManager, gZoneManager)
		cISC4Simulator *simulator = gSimulator;
		if (!simulator)
			return false;
		cRZString name("cSC4TractDeveloper");
		simulator->AddAgent(static_cast<cIGZMessageTarget2 *>(this), 6, name, 2);
		simulator->AddAgent(static_cast<cIGZMessageTarget2 *>(this), 7, name, 2);
		SC4_GET_SERVICE(mMessageServer, gMessageServer)
		mbInitialized = true;
	}
	return true;
}
#pragma code_seg()
