#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceKeyList.h"
#include "cIGZPersistResourceManager.h"
#include "cISC4App.h"
#include "cSC4BuildingDevelopmentSimulator.h"

extern cISC4App *gApp;   // 0x00B43C94
extern cIGZPersistResourceManager *DAT_00b43ca8;
extern bool DAT_00b48540;   // mbStaticInitialized

#pragma code_seg(".text$0069D1D0")
bool cSC4BuildingDevelopmentSimulator::StaticInit(void *)
{
	if (!DAT_00b48540) {
		DAT_00b48540 = true;
		gApp->RegisterShutdownCallbackFunction(&StaticShutdown, 0);
		cIGZPersistResourceManager *resources = DAT_00b43ca8;
		if (resources) {
			cIGZPersistResourceKeyList *exemplars = 0;
			if (resources->GetAvailableResourceListForType(&exemplars, 0x6534284a)) {
				exemplars->EnumKeys(&InitStaticDataFromExemplar, 0);
				exemplars->Release();
			}
		}
		PostBuildingTypesUpdatedMessage();
		CalculateMaxCapacity();
	}
	return true;
}
#pragma code_seg()
