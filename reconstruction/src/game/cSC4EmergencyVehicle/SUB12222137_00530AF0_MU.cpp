#include "cISC4AEMSEvents.h"
#include "cISC4AutomataControllerManager.h"
#include "cISC4City.h"
#include "cRZString.h"
#include "cSC4EmergencyVehicle.h"

extern cISC4City *DAT_00b43cec_00530AF0;
cISC4AEMSEvents *FUN_00602640_00530AF0();

#pragma code_seg(".text$00530AF0")
void cSC4EmergencyVehicle::ShowEmergencyLights(bool show)
{
	bool shown = emergencyLights != 0;
	if (shown != show)
	{
		cISC4AutomataControllerManager *controllers = DAT_00b43cec_00530AF0->GetAutomataControllerManager();
		if (pulloverController)
		{
			pulloverController->Activate(false);
			controllers->RemoveController(pulloverController);
			pulloverController->Shutdown();
			pulloverController = 0;
		}
		if (show)
		{
			{
				cRZString name("automata_pullover");
				pulloverController = controllers->AddControllerFromTemplateName(AsOccupant(), name, 0);
			}
			LoadAuxiliaryModel(kAuxiliaryModel2, reinterpret_cast<cIS3DModelInstanceAnimated **>(emergencyLights.AsPPVoid()));
		}
		else
		{
			RemoveModelInstance(emergencyLights);
			emergencyLights = 0;
		}
		// GetBehavior() gives the number of the state (0x00509920), its declared result type is wrong
		if (reinterpret_cast<uint32_t>(GetBehavior()) == 0x10)
		{
			if (show)
				FUN_00602640_00530AF0()->StartSound(0xb);
			else
				FUN_00602640_00530AF0()->EndSound(0xb);
		}
	}
}
#pragma code_seg()
